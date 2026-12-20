# GTA VI, with the extra emotes and the Miku Miku Beam

What this fork adds on top of [CheesyPoofs346's release](https://github.com/CheesyPoofs346/VI-Emotes/releases): over 1,100 extra
emotes with their props, the true loops, music from the dancers, and a Miku Miku Beam that fires. This is the version in the
videos.

**Based on VI Emotes v1.2.1**, as CheesyPoofs346's release is; v2.0's group emotes and Conga Line are in the main version, not here yet.

**Status:** works in game (GTA VI 1.0.2.1 on VODKA 0.8.1 with VISE 0.9.0).

## Install

1. Install [VISE](https://github.com/letilav0/VISE) 0.9.0 or newer and CheesyPoofs346's full release, with its props, as its page
   says. The emotes themselves come from there and are not in this repository.
2. Copy `scripts/vi_emotes.luau` and `scripts/vi_emotes_miku.luau` from here into the game's `scripts` folder, replacing the first.
3. Build [`poseplug/`](poseplug) and [`../mikufx/`](../mikufx) (run each `build.bat` from a 64-bit Visual Studio command prompt) and
   copy both `.asi` files, and `mikufx/vi-miku-fx.ini`, into `plugins`, replacing the pose plugin.
4. Turn DLSS on in VODKA (DLAA counts). Without it the beam is drawn on top of the game instead of in it.

Keep copies of the two files you replace: putting them back undoes everything.

## Miku Miku Beam

- **1, 2, 3** on the beat, then the beam, for four and a half seconds, with the stage show around it.
- The **left stick** turns her to aim. She cannot walk, and only **jump** ends it.
- It hits people and vehicles 1,000 times a minute, throws them down the beam, and vehicles blow up. It never hurts you or anyone
  dancing, and you take 80% less damage meanwhile.
- People, cars and walls hide it, and the game's own exposure and glow act on it.
- The numbers are at the top of `vi_emotes_miku.luau`; the look is in `plugins/vi-miku-fx.ini`.

Known gaps: people it hits are pushed but do not go limp yet, as the game refuses the request. Without `vi-miku-fx` a simpler
version is drawn, which needs pictures that are not here.

## What is whose

The emote script, the pose plugin and the props are from [skicarver522](https://github.com/skicarver522/VI-Emotes) and
[CheesyPoofs346](https://github.com/CheesyPoofs346/VI-Emotes), MIT, with our changes. The beam is ours, also MIT.
