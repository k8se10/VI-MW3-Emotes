// The Miku Miku Beam's shapes and colours, as in the MW3 version (mw3/beam.hpp). Every shape is one flat rectangle in the
// world; `kind` picks what is drawn on it. Output is premultiplied light and cover; Finish turns it into a plain picture.
#pragma once
namespace mikufx {
inline const char kShader[] = R"HLSL(
cbuffer Frame : register(b0) {
    float4 right, up, ahead;      // the camera's axes; w of right and up: focal length in screen widths and heights
    float4 from, way, eyeEnd;     // the beam: start, direction, the camera seen from its end (w: wall)
    float4 power;                 // power, charge, time, length
    float4 size;                  // picture width, height
};
struct Shape { float4 m, x, y, p, c; }; // middle + kind, half axes + parameters 0 and 1, parameters 2-5, colour
StructuredBuffer<Shape> shapes : register(t0);
struct P { float4 pos : SV_Position; float2 c : TEXCOORD0; nointerpolation uint id : TEXCOORD1; };

static const float3 Teal = float3(0.10, 0.95, 0.85), Pink = float3(1.00, 0.25, 0.62), White = float3(1, 1, 1);
float ramp(float x, float a, float b) { x = saturate((x - a) / (b - a)); return x * x * (3 - 2 * x); }
float bump(float x, float a, float b, float c) { return ramp(x, a, b) * (1 - ramp(x, b, c)); }
float hash(float x) { return frac(sin(x * 91.7) * 43758.55); }
float over(float edge, float x, float px) { return saturate((x - edge) / px + 0.5); }
float seg(float2 p, float2 a, float2 b) { p -= a; b -= a; return length(p - b * saturate(dot(p, b) / dot(b, b))); }

P Corner(uint v : SV_VertexID, uint id : SV_InstanceID)
{
    Shape s = shapes[id];
    P o;
    o.id = id;
    float2 c = float2(v & 1 ? 1 : -1, v & 2 ? 1 : -1);
    if (s.m.w == 0) { o.pos = float4(c, 0.5, 1); o.c = c; return o; }
    if (s.m.w == 4 || s.m.w == 7) c.y = c.y * 0.5 + 0.5; // these stand on their middle
    o.c = c;
    float3 p = s.m.xyz + s.x.xyz * c.x + s.y.xyz * c.y;
    float z = dot(p, ahead.xyz);
    o.pos = float4(dot(p, right.xyz) * right.w * 2, dot(p, up.xyz) * up.w * 2, z * 0.5, z);
    return o;
}

float4 Beam(float2 c)
{
    float3 ray = ahead.xyz + right.xyz * (c.x * 0.5 / right.w) + up.xyz * (c.y * 0.5 / up.w), eye = -from.xyz;
    float a = dot(ray, ray), b = dot(ray, way.xyz), r = dot(ray, eye), w = dot(way.xyz, eye), inch = 1 / (up.w * size.y);
    float3 light = 0;
    float cover = 0;
    if (power.x > 0.001) {
        float q = clamp((a * w - b * r) / max(a - b * b, 1e-4 * a), 0, power.w), t = max(0, (q * b - r) / a);
        q = clamp(w + b * t, 0, power.w);
        float3 gap = eye + ray * t - way.xyz * q;
        float off2 = dot(gap, gap), plain = 17 * power.x * (0.45 + 0.55 * saturate(q / 45));
        light = Teal * (0.16 * power.x * (1 + 0.06 * sin(power.z * 61)) / (1 + off2 / 3600)); // in the air around it
        float run = q * 0.045 - power.z * 26, wave = sin(run) * 0.06 + sin(run * 2.7 + 1.3) * 0.05 + sin(power.z * 71) * 0.03;
        float wide = max(plain * (1 + wave), t * inch * 1.5), x = sqrt(off2) / wide, px = t * inch / wide;
        float core = 1 - ramp(x, 0.36, 0.62 + px), body = 1 - ramp(x, 0.80, 0.92 + px), edge = ramp(x, 0.70, 0.84) * (1 - ramp(x, 1.00, 1.16 + px));
        float3 lit = lerp((Teal + 0.12) * (0.92 + 0.12 * sin(run * 1.7 + x * 9)), White * 1.15, core) * body;
        lit = lerp(lit, Pink * 1.1, edge * 0.85);
        float steady = min(x, sqrt(off2) / max(plain, t * inch * 1.5)), out1 = max(steady - 0.9, 0); // the glow does not wobble
        lit += lerp(Teal, Pink, saturate(1.9 - steady)) * ((exp(-out1 * 1.5) * 0.55 + exp(-out1 * 0.45) * 0.22) * (1 - body));
        light += lit * power.x;
        cover = max(body * 0.92, edge * 0.8) * power.x;
    }
    float ball = 3 + 8 * power.y + 10 * power.x;
    float3 g = eye + ray * max(0, -r / a);
    float b2 = dot(g, g) / (ball * ball);
    light += (Teal * (exp(-b2) * 1.4 + exp(-b2 * 0.15) * 0.25) + White * exp(-b2 * 5)) * (power.y * 1.3 + power.x);
    if (eyeEnd.w > 0 && power.x > 0.001) {
        float wide = 34 + 6 * sin(power.z * 47);
        g = eyeEnd.xyz + ray * max(0, -dot(ray, eyeEnd.xyz) / a);
        b2 = dot(g, g) / (wide * wide);
        light += (Teal * (exp(-b2) + exp(-b2 * 0.15) * 0.3) + White * exp(-b2 * 4)) * (power.x * 1.2);
    }
    return float4(light, saturate(cover));
}

float digit(float2 p, int n)
{
    p.x -= p.y * 0.22;
    if (n == 1) return min(seg(p, float2(0, 0.36), float2(0, -0.36)), seg(p, float2(0, 0.36), float2(-0.2, 0.2))) - 0.055;
    float d = min(min(seg(p, float2(-0.2, 0.36), float2(0.2, 0.36)), seg(p, float2(-0.2, -0.36), float2(0.2, -0.36))), seg(p, float2(-0.2, 0), float2(0.2, 0)));
    float rest = n == 2 ? min(seg(p, float2(0.2, 0.36), float2(0.2, 0)), seg(p, float2(-0.2, 0), float2(-0.2, -0.36))) : seg(p, float2(0.2, 0.36), float2(0.2, -0.36));
    return min(d, rest) - 0.055;
}
float4 Count(float2 c, float px, int n, float a)
{
    float2 q = c * 2.2;
    float p = px * 2.2, alive = 1 - ramp(a, 0.88, 0.95), glitch = bump(a, 0.82, 0.86, 0.90);
    float stretch = max(0.02, (1 + 0.35 * bump(a, 0.79, 0.83, 0.88)) * (1 - ramp(a, 0.86, 0.93))), grow = 0.55 + 0.45 * ramp(a, 0, 0.06);
    float2 g = float2((q.x + (hash(floor(q.y * 14) + floor(a * 60)) - 0.5) * 0.35 * glitch) / grow, q.y / (grow * stretch));
    float d = digit(g, n) * grow, tube = 1 - ramp(abs(d + 0.025), 0, max(0.035, p * 1.5)), fill = 1 - over(0, d, p);
    float num = max(tube, fill * (0.25 + 0.2 * sin(q.y * 140))) * alive, pink = bump(a, 0.02, 0.05, 0.10), white = bump(a, 0.07, 0.12, 0.24);
    float3 numC = lerp(lerp(Teal + 0.15, Pink * 1.2, pink), White, white);
    float glow = max(d, 0), halo = (exp(-glow * 18) * (0.45 + 0.45 * bump(a, 0.5, 0.62, 0.86)) + exp(-glow * 5) * 0.22) * alive;
    float r = length(q), R = 0.8 * ramp(a, 0.06, 0.18);
    float disc = (1 - over(R - 0.015, r, max(p, 0.02))) * bump(a, 0.07, 0.13, 0.34) * (1 - 0.85 * ramp(a, 0.2, 0.34));
    float rim = exp(-(r - R) * (r - R) * 400) * bump(a, 0.08, 0.15, 0.40);
    float turn = (atan2(q.y, q.x) / 6.2831853 + 0.5) * 56, i = floor(turn), f = turn - i, w = 56 * p / (6.2831853 * max(r, 0.05)), l = 0.06 + 0.22 * frac(hash(i) * 7.1 + a * 3);
    float ring = bump(a, 0.26, 0.34, 0.58) * over(0.02, f, w) * (1 - over(0.5, f, w)) * over(0.86, r, p) * (1 - over(0.86 + l, r, p)) * (hash(i + 17) <= 1 - ramp(a, 0.38, 0.56));
    float streak = (exp(-(q.x * q.x * 6 + q.y * q.y * 600)) + exp(-r * r * 80)) * bump(a, 0.86, 0.91, 1.0) * (1 - alive), edge = 1 - ramp(length(c), 0.8, 1);
    float3 light = numC * num + Teal * halo + lerp(Teal * 1.1, White, white) * disc + White * rim + Teal * (ring * 1.3) + (Teal + 0.5) * (streak * 1.5);
    return float4(light, saturate(max(max(num, disc * 0.85), max(rim, max(ring, streak))))) * edge;
}
float4 Star(float2 c, float px, float strength, float dots, float middle)
{
    float2 q = c * 1.15;
    float r = length(q), p = px * 1.15, th = abs(frac(atan2(q.x, q.y) / 1.2566371 + 0.5) - 0.5) * 2 * 0.6283185, s, k;
    sincos(th, s, k);
    float edge = 0.8 * 0.36 * 0.5877853 / (0.36 * 0.5877853 * k - s * (0.36 * 0.8090170 - 0.8)), d = (r - edge) * 0.7;
    float outline = exp(-abs(d) * 40) + 0.35 * exp(-abs(d) * 9), inside = 1 - over(0, d, p);
    float spots = inside * (1 - ramp(length(frac(c * 14) - 0.5), 0.1, 0.2 + 0.15 * (1 - length(c)))) * dots, core = exp(-dot(c, c) * 6) * inside * middle;
    float3 light = Teal * (outline * 1.2 + spots * 0.6) + float3(0.85, 1.0, 0.35) * core;
    return float4(light, saturate(max(min(outline, 1) * 0.8, max(spots * 0.6, core)))) * (strength * (1 - ramp(max(abs(c.x), abs(c.y)), 0.85, 1)));
}
float4 Bars(float2 c, float px, float strength, float t, float block)
{
    float across = (c.x * 0.5 + 0.5) * 16, i = floor(across) + block * 16, f = frac(across), y = c.y * 0.5 + 0.5;
    float h = 0.3 + 0.65 * abs(sin(t * (2 + hash(i) * 5) + hash(i + 3) * 6.28)), w = px * 8, cell = frac(y * 14);
    float bar = over(0.04, f, w) * (1 - over(0.78, f, w)), on = bar * (1 - over(h, y, px)) * over(0.05, cell, px * 7) * (1 - over(0.82, cell, px * 7));
    float top = exp(-abs(y - h) * 30) * bar * 0.6, haze = 0.10 * (1 - y) * (1 - c.x * c.x);
    return float4(lerp(Teal * 1.2, float3(0.6, 1.0, 0.95), y) * (on + top) + Teal * haze, saturate(on * (0.55 + 0.45 * (1 - y)) + top)) * strength;
}
float4 Spot(float2 c, float strength, float tint)
{
    float x = c.x / (0.15 + 0.85 * c.y), beam = exp(-x * x * 3) * (1 - c.y) * (0.35 + 0.65 * exp(-c.y * 2)), source = exp(-(c.x * c.x * 40 + c.y * c.y * 400));
    return float4((lerp(Teal, float3(0.9, 1.0, 0.7), tint) * (beam * 0.6) + source) * (strength * ramp(c.y, 0, 0.035) * (1 - ramp(abs(c.x), 0.85, 1))), 0);
}
float4 Burst(float2 c, float px, float flash, float rays, float ring, float w)
{
    float r = length(c), ang = atan2(c.y, c.x), edge = 1 - ramp(r, 0.8, 1);
    float ray = (pow(abs(sin(ang * 12 + w)), 12) * exp(-r * 2.2) + pow(abs(sin(ang * 7 - w * 0.7)), 20) * exp(-r * 1.5) * 0.7) * rays * edge;
    float turn = (ang / 6.2831853 + 0.5) * 64, i = floor(turn), f = turn - i, l = 0.05 + 0.15 * frac(hash(i) * 7.1 + w * 0.5), q = 64 * px / (6.2831853 * max(r, 0.01));
    float bar = (over(0.02, f, q) * (1 - over(0.5, f, q)) * over(0.45, r, px) * (1 - over(0.45 + l, r, px)) + exp(-(r - 0.43) * (r - 0.43) * 900) * 0.6 + exp(-(r - 0.45) * (r - 0.45) * 60) * 0.2) * ring;
    float fl = (exp(-r * r * 10) * 2 + exp(-r * r * 40) * 3) * flash * edge;
    return float4(Teal * (ray + bar * 1.2) + (Teal + 0.6) * fl, saturate(max(fl, bar * 0.8)));
}
float4 Floor(float2 c, float reach, float big, float shock, float show, float t)
{
    float r = length(c) * reach;
    float burst = exp(-(r - big) * (r - big) * 0.02) * shock;
    float4 d = r - float4(42, 50, 30, 44);
    float rings = dot(exp(-d * d * float4(0.12, 0.25, 0.36, 0.006)), float4(1, 0.7, 0.4, 0.22)) * show;
    return float4((Teal * (rings + burst + exp(-r * r / 900) * show * 0.3) + Pink * (burst * 0.4)) * ((1 + 0.1 * sin(t * 20)) * (1 - ramp(r / reach, 0.95, 1))), 0);
}
float4 Sparkle(float2 c, int kind, float3 colour, float alpha)
{
    float2 a = abs(c);
    float s;
    if (kind == 0) { s = saturate(1 - dot(c, c)); s *= s; }
    else if (kind == 1) s = saturate(1 - (a.x * a.y * 40 + dot(c, c)));
    else if (kind == 2) {
        float2 h = (c + float2(0.28, 0.58)) / float2(0.36, 0.26);
        float stem = c.y > -0.58 && c.y < 0.9 ? 1 - ramp(abs(c.x - 0.02), 0.06, 0.10) : 0, flag = c.x > 0 && c.x < 0.55 ? 1 - ramp(abs(0.78 - c.y - (c.x - 0.02) * 0.9), 0.10, 0.16) : 0;
        s = max(1 - ramp(dot(h, h), 0.75, 1), max(stem, flag));
    } else s = saturate((0.5 - max(a.x * 0.866 - c.y * 0.5, c.y)) * 6);
    return float4(colour * s, kind >= 2 ? s * 0.5 : 0) * alpha;
}
float4 Draw(P i) : SV_Target
{
    Shape s = shapes[i.id];
    float px = i.pos.w / (length(s.x.xyz) * up.w * size.y);
    switch ((int)s.m.w) {
    case 0: return Beam(i.c);
    case 1: return Count(i.c, px, (int)s.x.w, s.y.w);
    case 2: return Star(i.c, px, s.x.w, s.y.w, s.p.x);
    case 3: return Bars(i.c, px, s.x.w, s.y.w, s.p.x);
    case 4: return Spot(i.c, s.x.w, s.y.w);
    case 5: return Burst(i.c, px, s.x.w, s.y.w, s.p.x, s.p.y);
    case 6: return Floor(i.c, s.x.w, s.y.w, s.p.x, s.p.y, s.p.z);
    case 7: { float k = s.x.w * (1 - i.c.y), core = exp(-i.c.x * i.c.x * 140); return float4((Teal * exp(-i.c.x * i.c.x * 12) + core) * (k * 1.4), core * k); }
    default: return Sparkle(i.c, (int)s.x.w, s.c.rgb, s.y.w);
    }
}

Texture2D<float4> lightMap : register(t0);
float4 Whole(uint v : SV_VertexID) : SV_Position { return float4(v == 1 ? 3 : -1, v == 2 ? 3 : -1, 0.5, 1); }
// Cover is the larger of the cover and the brightest colour, so light always shows when the picture is laid over the game.
float4 Finish(float4 pos : SV_Position) : SV_Target
{
    float4 l = lightMap.Load(int3(pos.xy, 0));
    float a = saturate(max(l.a, max(l.r, max(l.g, l.b))));
    if (a < 0.0015) return 0;
    float noise = frac(52.9829189 * frac(dot(pos.xy, float2(0.06711056, 0.00583715)))) - 0.5; // instead of steps in faint glow
    return float4(saturate(l.rgb / a), saturate(a + noise / 255));
}
)HLSL";
}
