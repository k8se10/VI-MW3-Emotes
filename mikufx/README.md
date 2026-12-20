# vi-miku-fx

Draws the Miku Miku Beam in GTA VI with real light and at the screen's own resolution, using the same shader maths as the
[MW3 version](../mw3/README.md#miku-miku-beam).

**Status:** works in an offline test; not yet confirmed in game. The script that drives it is not in this repository yet, so
the plugin does nothing useful on its own.

- Needs [VISE](https://github.com/letilav0/VISE) 0.9.0 or newer, for canvases.
- It draws offscreen on a small Direct3D 11 device of its own and hands VISE the finished picture. At 1920x1080 that took
  about 1.2 ms a frame on an RTX 2080 Ti, with no game running beside it.
- It is drawn over the game, so walls and people do not hide it.

| File | What it does |
|---|---|
| `plugin.cpp` | Messages from the script, the drawing thread, VISE's canvases |
| `scene.hpp` | One moment of the emote as a list of flat shapes, and the particles |
| `shader.hpp`, `gpu.hpp` | What each shape looks like, and drawing them into a picture |
| `test.cpp` | Draws six moments into files and times them |
| `test_host.cpp` | Runs the built plugin against a stand-in for VISE |
| `sdk/` | VISE 0.9.0's plugin header (MIT) |

Build: `build.bat` from a 64-bit Visual Studio command prompt.
