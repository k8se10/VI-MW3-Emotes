# VI-MW3-Emotes

Fortnite-style emotes for two games, kept in one place:

| Game | Where | State |
|---|---|---|
| **Grand Theft Auto VI** | the rest of this page | [VI Emotes](https://github.com/skicarver522/VI-Emotes) v1.2.1 plus the changes below |
| **Call of Duty: Modern Warfare 3 (2011)** | [`mw3/`](mw3/README.md) | a plugin for [NCP](https://github.com/k8se10/MW32011NCP), Campaign, Spec Ops and Survival only |

This is a maintained fork of [skicarver522/VI-Emotes](https://github.com/skicarver522/VI-Emotes), who made the GTA VI
version. The optional extra emotes come from [CheesyPoofs346/VI-Emotes](https://github.com/CheesyPoofs346/VI-Emotes).

**Changed from upstream, in the GTA VI version:**

- Party music comes from the dancers, with direction, and NPCs can put their weapons away while they dance.
- The emote wheel no longer lets its buttons through to the game.
- Imported emotes loop at their true point, dance and song.

**No emotes are in this repository.** Clips, music, icons and props are downloaded from their authors' own releases.

**Licences:** MIT ([`LICENSE`](LICENSE)), except the MW3 plugin's own code in `mw3/`, which keeps NCP's licence
([`mw3/ncp/LICENSE`](mw3/ncp/LICENSE)): free to use, change and share with credit, never to be sold. The parts of it that
come from VI Emotes stay MIT ([`mw3/LICENSE-VI-Emotes.txt`](mw3/LICENSE-VI-Emotes.txt)).

There is no release here yet. The GTA VI install steps below still use upstream's downloads, without the changes above.

---

# VI Emotes (GTA VI)

Fortnite-style emote wheel and custom skeletal pose engine for **GTA VI (build 1.0.2.1)** running on **VODKA 0.7.6+** or **larp-more-better 0.6.1+** with **[VISE 0.6.2+](https://github.com/letilav0/VISE)**.

> Documentazione in italiano disponibile in [`scripts/vi_emotes/LEGGIMI.txt`](scripts/vi_emotes/LEGGIMI.txt).

## Features

- **129 Emotes (17 Wheel Pages)** retargeted onto GTA VI's live ped skeleton via a native C++20 pose engine (`vi-emotes-pose.asi`), including **14 new Fortnite emotes** on the first pages: **Office Chariot** *(Experimental Prop Emote)*, **BIRDBRAIN**, **Miku Miku ni Shite Ageru**, **Peko Rap** *(traversal)*, **PINKY UP**, **IShowFlip**, **REDRED**, **SHE DID IT AGAIN**, **She Bugging (Whatchu Gonna Do)**, **Music Box Mannequin** *(traversal)*, **Cry For Me**, **6 Foot 7 Foot**, **It's Me**, and **Jump**.
- **Experimental Prop Emote Engine (`EXP` badge)**: spawns, ground-aligns, and live-tracks GTA VI world props directly onto the ped's real-time skeleton (`SKEL_L_Thigh` / `SKEL_R_Thigh`) with zero timer drift — debuting with **Office Chariot** *(marked `EXP` / `EXPERIMENTAL PROP` on the wheel)*.
- **Zero-Stutter Emote Switching & Seamless Blends**: asynchronous background WAV loader in XAudio2, 64-clip RAM cache, background wheel icon pre-warming, and eliminated crossed-arms GTA idle pose flashes between emote switches.
- **Improved Arm, Shoulder & Cloth Stability**: eliminated progressive shoulder/forearm twist drift across loops and emote switches while keeping shirt sleeves and simulated cloth clean. Since **v1.2.1** forearms and clavicles keep the roll the clips were authored with (v1.1.1 look), GTA VI's standing idle stances (crossed arms, hands on hips) are blocked during emotes, and arm tuning is exposed in `plugins/vi-emotes-pose.ini`.
- **Rotation Lock (`Lock rotation during emotes` — ON by default)**: the character keeps facing the same way while you turn the camera during an emote (walking emotes still turn while they walk).
- **True Pause Menu Sync (Audio + Animation)**: built-in XAudio2 gapless intro+loop music engine with an OS-level GTA VI pause-state watcher — opening the Pause Menu freezes both the song and every dancing skeleton on the exact frame/sample and resumes in lockstep when unpaused.
- **Walking / Traversal Emotes** (`W` or Left Stick): seamless phase-matched transitions between standing and moving clips with steady, slope-safe locomotion speed.
- **Simulated Cloth & Expressions Sync**: hooks GTA VI's `cloth_job` (`0x048B0590`), `crExpressions` (`0x0435EC20`), `eval_pose` (`0x04DA5740`), and LOD `fast_pose_job` (`0x048AB040`) so clothing physics and muscle/roll helpers follow every emote cleanly.
- **Party Mode / NPC Sync (up to 500 NPCs)**:
  - Queries GTA VI's spatial ped grid (`0x04F8D270`) and `CPed` entity pool (`g_EntityPools`) with continuous 1.0 s budget-safe area rescans.
  - Interrupts active NPC scenarios/sitting/lying down, freezes synced NPCs in place, and locks AI state transitions while immediately releasing/unfreezing any NPC hit by a vehicle, damaged, ragdolled, or killed.
  - **Persistent Sync**: synced NPCs keep dancing even after you exit your own emote (e.g., jumping or moving) until you manually unlock them (`Y` / Triangle or Reset).
  - **Self-Healing Sync (v1.2.1)**: NPCs that change LOD (crowd <-> near), lose or rebuild their skeleton, or are briefly unresolvable while you move are re-armed automatically and rejoin in time with everyone, instead of freezing or dropping out of the party.
  - **Music From the Dancers**: party music comes from everyone who is dancing near the camera, not from the spot where the emote started. It is heard from the left or right, fades with distance, stays with the NPCs after you leave, and goes on silently in time while nobody is near.
  - **Walls Muffle Party Music** *(optional, OFF by default)*: quieter and duller when a wall is between you and the dancers.
  - **Hide NPC Weapons** *(ON by default)*: synced NPCs put their weapon out of sight until they stop dancing.
- **Reset / Unstuck Button**: instant recovery (`R` on keyboard, `Square` / `X` on controller inside the wheel, or VISE menu) stops all audio, clears any stuck state, and releases all synced NPCs.
- **Seamless Cyclic Loops & Post-Pose IK Guard**: C1-smooth multiplicative loop-seam closure plus Arm & Head/Look-At IK suppression so camera movement never twists arms or head.
- **Full Keyboard + Mouse & Controller Support**: Fortnite-style mouse-wheel page switching, live in-game rebinding for both KB/Mouse and controller from the VISE menu, clean VISE/Kerosene input suppression while the wheel is open (`L1`/`R1` page cycling no longer conflicts with other menus), automatic vehicle-safe wheel toggle (off in vehicles by default so it never interferes with the car radio), optional **`Quick-tap emote`** mode (off by default — hold-only wheel prevents accidental emotes in menus/phone), plus native PlayStation (DualSense / DualShock) and Xbox controller bindings.
- **Clean HUD & VISE Menu Integration** (`Insert > Extensions & Custom Menus > VI Emotes`): wheel slow-motion and bottom status/sync popups are off by default and toggleable in the menu.

## Installation

### Step 1: Install VISE 0.6.2+ (Required)

> **Important:** `vi-emotes-pose.asi` requires **VISE 0.6.2+** (ABI 1.7). Older VISE builds (ABI 1.6) will reject the pose plugin with `abi_mismatch` and fall back to basic GTA dances without custom animations.

1. Close the game and download the latest **`VISE-Runner-Bundle-*-windows-x64.zip`** from **[letilav0/VISE Releases](https://github.com/letilav0/VISE/releases/latest)**.
2. Extract the VISE zip to a temporary folder (do **not** extract it directly on top of your runner yet).
3. Double-click **`Install-VISE.cmd`** and select your runner folder (**VODKA** or **larp / larp-more-better**):
   - The installer automatically places VISE in the right directory (the **VODKA root folder**, or **`bin/`** inside **larp / larp-more-better**).
   - If you also use **Kerosene**, pick the **Kerosene + VISE** option inside `Install-VISE.cmd` so both run cleanly through VISE's `ViceHook.dll` bridge (`Insert` = VISE Menu, `F4` = Kerosene).
   - Keep VISE's `xinput1_4.dll` in place (do not overwrite it with another loader).

### Step 2: Install VI Emotes

1. Download from the [Releases](https://github.com/skicarver522/VI-Emotes/releases) page:
   - **Fresh install:** **`VI-Emotes-v1.2.1.zip`** (full package with all 129 emotes, audio, icons, and plugin).
   - **Already on v1.2:** **`VI-Emotes-v1.2.1-hotfix.zip`** (lightweight hotfix with the updated `vi-emotes-pose.asi`, `vi-emotes-pose.ini`, and `scripts/vi_emotes.luau` — just extract & overwrite).
   - **Still on v1.1 / v1.1.1:** install the full **`VI-Emotes-v1.2.1.zip`**.
2. Extract the archive directly into your **VISE root folder** (VODKA root, or `bin/` on `larp-more-better`) so the files land in:
   ```
   plugins/vi-emotes-pose.asi
   plugins/vi-emotes-pose.ini
   scripts/vi_emotes.luau
   scripts/lib/vi_emotes_rdr.luau
   scripts/lib/vi_emotes_list.luau
   scripts/vi_emotes/LEGGIMI.txt
   scripts/vi_emotes/poses/*.vian
   scripts/vi_emotes/rdr/...
   scripts/vi_emotes/ui/...
   ```
3. Launch the game. Look for `vi-emotes-pose: ready (..., xaudio2 music ready, pause watcher ready)` and `[VI Emotes] body animations: vi-emotes-pose 1.0.23` in `vise.log`.

## Controls

### Keyboard & Mouse
| Input | Action |
|---|---|
| **Hold `B`** | Open emote wheel (release to play selected emote) |
| **Tap `B`** *(optional)* | Stop player emote / replay last emote *(enable `Quick-tap emote` in VISE menu; OFF by default)* |
| **`1`–`8`** / **Mouse** | Select wheel slot (`0` clears selection) |
| **Mouse Wheel** / **`, .`** / **`PgUp` `PgDn`** | Previous / next wheel page |
| **`Y`** | Toggle Party Mode (NPC sync ON/OFF & unlock synced NPCs) |
| **`R`** *(while wheel is open)* | **Reset / Unstuck** (stop emote, music & unlock all NPCs) |
| **`W`** | Walk during traversal emotes (marked `W` on the wheel) |
| **`A` `S` `D` `Space`** | Exit player emote (synced NPCs keep dancing until unlocked) |

### Controller (PlayStation / Xbox)
| Input | Action |
|---|---|
| **Hold `D-Pad Left`** | Open emote wheel (release to play) |
| **Tap `D-Pad Left`** *(optional)* | Stop player emote / replay last emote *(enable `Quick-tap emote` in VISE menu; OFF by default)* |
| **Right Stick** | Aim wheel slot |
| **`L1` / `R1`** (`LB` / `RB`) | Previous / next wheel page |
| **`Circle`** (`B`) | Cancel wheel |
| **`Triangle`** (`Y`) | Toggle Party Mode / unlock NPCs while wheel is open |
| **`Square`** (`X`) | **Reset / Unstuck** while wheel is open |
| **Left Stick** | Walk (traversal emotes) or exit player emote |

Custom bindings can be changed directly in-game via **`Insert` -> `Extensions & Custom Menus` -> `VI Emotes` -> `Wheel key (KB/Mouse)` / `Wheel button (Pad)`** (`ESC` cancels, `Backspace` resets to default), or edited in `scripts/.data/vi_emotes.json` (`wheel_key`, `sync_key`, `pad_button`). The **`Wheel in vehicles`** toggle (off by default) and **`Lock rotation during emotes`** (on by default) are also in the same menu.

## Arm Tuning (`plugins/vi-emotes-pose.ini`)

`vi-emotes-pose.ini` is re-read every time you start an emote (edit, save, play an emote again — no restart needed):

- `elbow_hinge=0` — `1` restores v1.2's forced elbow hinge with GTA VI's bind forearm twist.
- `clavicle_clamp=0` — `1` restores v1.2's clavicle soft-clamp (~32° from bind).
- `helper_reset=1` — arm/shoulder helper bones: `0` always live (v1.1.1), `1` guard (default), `2` pinned to bind every frame (v1.2, flat shoulders).
- `helper_max_deg=75` / `helper_max_mm=80` — guard limits for `helper_reset=1`.

## Performance / Lowering Dancing NPCs (Party Mode)

By default, Party Mode (`Y`) recruits up to **500 NPCs** within **500 m**. If you experience FPS drops in crowded areas, you can lower both limits at any time:

- **In-game via VISE Menu**: press **`Insert`** -> **`Extensions & Custom Menus`** -> **`VI Emotes`**, then adjust:
  - **`Max NPCs`** (cycles `50`–`500` in steps of `+50`; wraps back to `50` after `500`)
  - **`NPC sync radius`** (cycles `50`–`500 m` in steps of `+50`)
- **Custom exact values via config file**: close the game and edit `scripts/.data/vi_emotes.json`, setting e.g. `"sync_max": 25` (range `1`–`500`) and `"sync_radius": 30` (range `10`–`500`).

## Building from Source

Requires **Visual Studio 2022 Build Tools** (MSVC x64) on Windows.

```cmd
cd poseplug\build
call p.cmd
call t.cmd
```

- `p.cmd` builds `vi-emotes-pose.asi` (`/std:c++20 /O2 /W4 /WX`, static CRT).
- `t.cmd` builds the offline math/retargeting test harnesses (`test_core.exe` and `test_v3.exe`).

Run offline tests (requires a `.vian` clip):
```cmd
poseplug\build\test_v3.exe path\to\clip.vian
```

## Repository Layout

- `scripts/vi_emotes.luau` — Wheel UI/HUD, keyboard/mouse/controller input, traversal locomotion, audio bridge, Party Mode NPC sync, Reset/Unstuck, and VISE menu integration.
- `scripts/lib/vi_emotes_rdr.luau` — 129-emote catalog metadata.
- `poseplug/src/plugin.cpp` — Native VISE plugin (pose/fast-pose/expr/cloth hooks, spatial ped grid + pool scanner, mouse wheel hook, XAudio2 gapless music player, OS-level GTA VI pause-state watcher, per-slot frame dedup).
- `poseplug/vi-emotes-pose.ini` — Default arm tuning file shipped as `plugins/vi-emotes-pose.ini`.
- `poseplug/src/pose_core.hpp` — Pure C++20 `.vian` loader, C1 cyclic loop closure, RAGE skeleton retargeter, live root & missing-track FK compensation, and foot grounding.
- `poseplug/test/` — Offline mathematical verification suite.
- `converter/` — Python tools (`rdr_to_vian.py`, `rdr_ycd.py`, `rdr_skel.py`) for converting RDR2 `.ycd` emote clips into `.vian`.
- `third_party/vise/` — VISE C/C++ plugin SDK headers (MIT licensed).

## Requirements & Compatibility

- **GTA VI Xbox Series X build `1.0.2.1`** running on **VODKA 0.7.6+** or **larp-more-better 0.6.1+** (including combined **VISE 0.6.2+ & Kerosene 0.13.0-alpha** setups)
- **VISE 0.6.2+** (all native RVAs are signature-verified at startup before hooking; updating to VISE 0.6.2+ also resolves the earlier DX12 overlay conflict with VODKA's `MFGUnlocker` / `XeMFG`)

## Credits

- Built on **[VISE](https://github.com/letilav0/VISE)** by `letilav0` (MIT License).
- Based on the Red Dead Redemption 2 **[Emote Wheel and HUD](https://www.nexusmods.com/reddeadredemption2/mods/11628?tab=files&file_id=34928)** mod on Nexus Mods (emote catalog, assets, and animation conversion base).
