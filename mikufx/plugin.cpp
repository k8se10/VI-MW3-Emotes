// vi-miku-fx: draws the Miku Miku Beam in GTA VI with real light, at the screen's own resolution.
//
// The script (vi_emotes_miku.luau) works out where everything is and sends it here every tick as "vi_emotes:miku". A thread
// draws it on the graphics card and VISE's overlay shows the picture. While this works it answers "vi_emotes:miku_status",
// and the script stops drawing its own simpler version. Needs VISE 0.9.0 (ABI 1.10) for canvases; on an older one it loads
// and does nothing, and the script carries on as before.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <cstdio>
#include <mutex>
#include <string>
#include <thread>
#include "gpu.hpp"
#include "sdk/vise.h"
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")

using namespace mikufx;
namespace {

constexpr int kTile = 960, kTallest = 1440; // a canvas is at most 1024 wide and high
struct Picture {
    State state;
    int w = 0, h = 0;
    unsigned long long number = 0;
    std::vector<std::vector<unsigned char>> tiles; // left to right, then down
};

const vise_host_api_v1* g_host = nullptr;
vise_handle_t g_event{}, g_hud{};
std::mutex g_lock; // everything below, except the atomics
std::condition_variable g_wake;
std::thread g_thread;
bool g_stop = false, g_fresh = false;
State g_state;
unsigned long long g_stateAt = 0;
int g_w = 0, g_h = 0; // the overlay's size
Picture g_front, g_back; // shown, and being drawn: the thread alone touches g_back
std::string g_note;      // one line for the log, written from the tick thread
std::atomic<unsigned long long> g_shownAt{ 0 }, g_saidAt{ 0 };
std::atomic<float> g_ms{ 0 };
// The overlay thread's own
std::vector<unsigned> g_tiles;
int g_tilesW = 0, g_tilesH = 0;
unsigned long long g_uploaded = 0;

vise_str_view_t View(const char* text) { return { text, strlen(text) }; }
void Log(const char* text) { g_host->log(g_host->ctx, VISE_LOG_INFO, View(text)); }

bool Parse(const char* p, size_t n, State& s)
{
    // {"v":[numbers]} in the order of the fields below
    std::string text(p, n);
    const size_t open = text.find('[');
    if (open == std::string::npos) return false;
    float v[39];
    const char* at = text.c_str() + open + 1;
    for (float& f : v) {
        char* end;
        f = std::strtof(at, &end);
        if (end == at || !std::isfinite(f)) return false;
        at = end;
        while (*at == ',' || *at == ' ') ++at;
    }
    int i = 0;
    const auto one = [&] { return v[i++]; };
    const auto three = [&] { const V r{ v[i], v[i + 1], v[i + 2] }; i += 3; return r; };
    s.right = three(); s.up = three(); s.ahead = three(); s.camera = three(); // 12
    s.fx = one(); s.fy = one(); s.t = one(); s.facing = one();                // 16
    s.feet = three(); s.chest = three();                                      // 22
    s.beam = one() != 0; s.wall = one() != 0;                                 // 24
    s.charge = one(); s.power = one(); s.time = one(); s.length = one();      // 28
    s.from = three(); s.way = three();                                        // 34
    s.digit = static_cast<int>(one()); s.age = one(); s.mark = three();       // 39
    return s.fx > 0.01f && s.fy > 0.01f && s.digit >= 0 && s.digit <= 3;
}

void VISE_CALL OnEvent(void*, vise_str_view_t, vise_str_view_t json)
{
    State s;
    if (!json.data || json.len > 8192 || !Parse(json.data, json.len, s)) return;
    const unsigned long long now = GetTickCount64();
    std::string note;
    {
        std::lock_guard<std::mutex> l(g_lock);
        g_state = s;
        g_stateAt = now;
        g_fresh = true;
        note.swap(g_note);
    }
    g_wake.notify_one();
    if (!note.empty()) Log(note.c_str());
    if (now - g_shownAt < 300 && now - g_saidAt > 200) {
        g_saidAt = now;
        char text[64];
        const int n = snprintf(text, sizeof(text), "{\"drawn\":true,\"ms\":%.2f}", g_ms.load());
        g_host->emit_event(g_host->ctx, View("vi_emotes:miku_status"), { text, static_cast<size_t>(n) }, VISE_EVENT_EMIT_EXCLUDE_SELF);
    }
}

void Work()
{
    Gpu gpu;
    Scene scene;
    bool open = false, said = false;
    unsigned long long last = 0, number = 0;
    for (;;) {
        State s;
        int w, h;
        {
            std::unique_lock<std::mutex> l(g_lock);
            g_wake.wait(l, [] { return g_stop || (g_fresh && g_w > 0); });
            if (g_stop) return;
            g_fresh = false;
            s = g_state; w = g_w; h = g_h;
        }
        if (!open) {
            if (!gpu.Open()) {
                std::lock_guard<std::mutex> l(g_lock);
                g_note = "vi-miku-fx: cannot draw, " + gpu.error + ". The script draws its own version.";
                return;
            }
            open = true;
        }
        if (h > kTallest) { w = w * kTallest / h; h = kTallest; }
        const unsigned long long now = GetTickCount64();
        if (now - last > 500) scene.Reset(); // a new performance
        const float dt = last && now - last < 100 ? (now - last) / 1000.0f : 0.016f;
        last = now;
        const auto begun = std::chrono::steady_clock::now();
        const auto& shapes = scene.Build(s, dt);
        const int across = (w + kTile - 1) / kTile, down = (h + kTile - 1) / kTile;
        g_back.tiles.resize(static_cast<size_t>(across) * down);
        const bool ok = gpu.Draw(s, shapes, w, h, [&](const unsigned char* p, size_t row) {
            for (int i = 0; i < across * down; ++i) {
                const int x0 = i % across * kTile, y0 = i / across * kTile, tw = std::min(kTile, w - x0), th = std::min(kTile, h - y0);
                auto& tile = g_back.tiles[i];
                tile.resize(static_cast<size_t>(tw) * th * 4);
                for (int y = 0; y < th; ++y) memcpy(&tile[static_cast<size_t>(y) * tw * 4], p + (y0 + y) * row + static_cast<size_t>(x0) * 4, static_cast<size_t>(tw) * 4);
            }
        });
        if (!ok) {
            std::lock_guard<std::mutex> l(g_lock);
            g_note = "vi-miku-fx: stopped drawing, " + gpu.error + ". The script draws its own version.";
            return;
        }
        g_ms = std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - begun).count();
        g_back.state = s; g_back.w = w; g_back.h = h; g_back.number = ++number;
        std::lock_guard<std::mutex> l(g_lock);
        std::swap(g_front, g_back);
        if (!said) {
            said = true;
            char text[96];
            snprintf(text, sizeof(text), "vi-miku-fx: drawing at %d x %d", w, h);
            g_note = text;
        }
    }
}

void VISE_CALL OnHud(void*, const vise_draw_api_v1* d)
{
    if (!d || d->size < offsetof(vise_draw_api_v1, destroy_canvas) + sizeof(void*) || d->viewport_width < 64 || d->viewport_height < 64) return;
    const unsigned long long now = GetTickCount64();
    std::lock_guard<std::mutex> l(g_lock);
    g_w = static_cast<int>(d->viewport_width);
    g_h = static_cast<int>(d->viewport_height);
    if (!g_front.number || now - g_stateAt > 250) return; // not dancing, or paused
    const int across = (g_front.w + kTile - 1) / kTile, down = (g_front.h + kTile - 1) / kTile;
    if (g_tilesW != g_front.w || g_tilesH != g_front.h) {
        for (const unsigned id : g_tiles) d->destroy_canvas(d->ctx, id);
        g_tiles.clear();
        g_tilesW = g_front.w; g_tilesH = g_front.h; g_uploaded = 0;
        for (int i = 0; i < across * down; ++i)
            g_tiles.push_back(d->create_canvas(d->ctx, std::min(kTile, g_front.w - i % across * kTile), std::min(kTile, g_front.h - i / across * kTile)));
    }
    // The picture is a frame or so old: slide it to where the camera has turned since.
    const State &was = g_front.state, &is = g_state;
    const float z = dot(was.ahead, is.ahead);
    float dx = 0, dy = 0;
    if (z > 0.9f) {
        dx = std::round(dot(was.ahead, is.right) / z * is.fx * d->viewport_width); // whole pixels: no seams between tiles
        dy = std::round(-dot(was.ahead, is.up) / z * is.fy * d->viewport_height);
    }
    const float sx = d->viewport_width / g_front.w, sy = d->viewport_height / g_front.h;
    bool all = !g_tiles.empty();
    for (int i = 0; i < static_cast<int>(g_tiles.size()); ++i) {
        const int x = i % across * kTile, y = i / across * kTile, w = std::min(kTile, g_front.w - x), h = std::min(kTile, g_front.h - y);
        if (g_uploaded != g_front.number) all &= d->update_canvas(d->ctx, g_tiles[i], g_front.tiles[i].data(), g_front.tiles[i].size(), static_cast<uint32_t>(w) * 4) != 0;
        all &= d->draw_canvas(d->ctx, g_tiles[i], x * sx + dx, y * sy + dy, w * sx, h * sy, 1, 1, 1, 1) != 0;
    }
    g_uploaded = g_front.number;
    if (all) g_shownAt = now;
}

} // namespace

VISE_PLUGIN_ENTRY(const vise_host_api_v1* host, vise_plugin_info_v1* info)
{
    if (!vise_host_compatible(host)) return VISE_ERR_ABI_MISMATCH;
    if (g_host) return VISE_ERR_ALREADY_REGISTERED;
    if (!info) return VISE_ERR_INVALID_ARG;
    *info = { sizeof(*info), VISE_ABI_MAJOR, VISE_ABI_MINOR, View("vi-miku-fx"), View("1.0.0"), View("k8se10") };
    g_host = host;
    if (host->register_hud(host->ctx, &OnHud, nullptr, &g_hud) != VISE_OK || host->subscribe_event(host->ctx, View("vi_emotes:miku"), &OnEvent, nullptr, &g_event) != VISE_OK) {
        Log("vi-miku-fx: this VISE has no overlay for plugins; the script draws its own version");
        return VISE_OK;
    }
    g_thread = std::thread(Work);
    Log("vi-miku-fx: ready");
    return VISE_OK;
}

VISE_PLUGIN_SHUTDOWN(const vise_host_api_v1* host)
{
    if (!g_host || g_host != host) return;
    if (vise_handle_valid(g_event)) host->unsubscribe_event(host->ctx, g_event);
    if (vise_handle_valid(g_hud)) host->unregister_hud(host->ctx, g_hud);
    { std::lock_guard<std::mutex> l(g_lock); g_stop = true; }
    g_wake.notify_all();
    if (g_thread.joinable()) g_thread.join();
    g_host = nullptr;
}
