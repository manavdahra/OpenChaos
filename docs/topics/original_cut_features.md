# Cut and disabled features in the original code

Facts about the status of features in the pre-release codebase.

---

## Status of the codebase

`original_game/` is a **pre-release snapshot**, not the final release.
From Mike Diskett's README:
> *"This is a snapshot of the source code recently retreived from an old SourceSafe backup"*
> *"the source data used by the editor/Engine is likely somewhat different to the data used by the final disk image"*

- Some features are commented out here but **work in the final PS1/PC game**
- Bugs and rendering artifacts in this version may be fixed in the final
- **Don't assume "commented-out code = cut feature"**
- Reference: the Steam PC resources + the user's memories of the PS1 final
- If needed — a YouTube longplay or a PS1 emulator (the user will check a specific level)

---

## Features confirmed by Mike Diskett as "never shipped"

> *"Theres code for features that never shipped like a motorbike and a grappling hook with rope physics"*
> *"once upon a time the building all had procedural internals, also sewer systems.."*

| Feature | Code in the base | Status |
|------|-----------|--------|
| Motorbike (BIKE) | bike.cpp, ~15 files | Didn't make it into the final game |
| Grappling hook | hook.cpp (256-point rope) | Didn't make it into the final game |
| Sewers | sewer.cpp, ns.cpp | Didn't make it into the final game |
| Procedural interiors | building.cpp (partially) | Didn't make it into the final game. ⚠️ Not to be confused with the hand-placed level interiors (police station etc.) — they are in the level data and work |

---

## Other cut/disabled features

| Feature | Status in the codebase |
|------|----------------------|
| Multiplayer / split-screen | Planned (CTF mode, MAX_PLAYERS=2), disabled in the final |
| GS_REPLAY (demo/replay mode) | Present in the code, didn't make it into the game |
| Zipwire / cables | Commented out in the pre-release — **a pre-release artifact, present in the final game** (confirmed: first level, the training course) |
| Cloth simulation (cloth.cpp) | `CLOTH_process()` — function body in `#if 0`. Verlet integration, spring links. The structures and API exist, the logic is disabled |
| Indoor navigation AI (inside2.cpp) | `INSIDE2_mav_nav_calc()` — ~400 lines in `#if 0`. NPC navigation inside buildings |
| Heartbeat HUD (panel.cpp) | `PANEL_do_heartbeat()` — ~260 lines in `#if 0`. A heart-rate monitor. Replaced by a regular HP bar (confirmed by TCRF) |
| 3D compass (panel.cpp) | `PANEL_draw_compass()` + `PANEL_draw_compass_angle()` — ~100 lines in `#if 0`. HUD compass |
| Enemy portraits (overlay.cpp) | `track_enemy()` — body in `#ifdef OLD_POO`. The old HUD system: face portraits + an HP bar in the screen corner. Replaced by a floating HP bar above the head (PANEL_draw_local_health) |
| Damage numbers (DAMAGE_TEXT) | `#ifdef DAMAGE_TEXT` blocks in aeng.cpp. Floating damage numbers above characters in 3D. Removed in the final (confirmed by TCRF) |
| TCP/IP console (console.cpp) | ~215 lines in `#if 0 / #ifndef FINAL`. A remote debug console |
| 3D fonts (Font3D) | font3d.h/font3d.cpp — the whole class in `#if 0`. Used in briefing, pause, startscr — all calls are dead |
| Aureal A3D sound | `USE_A3D` in Sound.h, A3DManager.cpp. Aureal 3D audio. The company went bankrupt in 2000, the technology is dead |
| Force Feedback | FFManager.h/FFManager.cpp — not implemented (empty files, only a skeleton) |
| Ray system | ray.cpp — ~1400 lines in `#if 0` ("Intel C compiler barfs"). RAY_ functions are not called anywhere |
| ENV system | Env.cpp — all contents (ENV_load etc.) in `#if 0` |
| Attract mode (DDEngine) | DDEngine/Source/Attract.cpp — demo mode, cut |
| Balloons (Balloon.cpp) | The code is complete, but `load_prim_object(PRIM_OBJ_BALLOON)` is commented out in ob.cpp. The user didn't see balloons in a PC longplay |
| Old camera (cam.cpp) | The whole file in `#ifdef DOG_POO` — never compiled. Replaced by FC (Final Camera) in fc.cpp |
| Old AI commands (Command.cpp) | Legacy AI command system. Replaced by PCOM in the final. Not in the vcxproj |
| Software renderer (sw.cpp/tom.cpp) | Included tom.cpp 3 times to generate variants. Not in the vcxproj, dead |
| Thug old AI (Thug.cpp) | `fn_thug_normal()` — body in `#if 0`. Old waypoint AI for bandits |

---

## Unused objects (the files exist, unavailable in the game)

- **Bat** (`anim001.all`) — has AI, no textures; doesn't spawn (only in the demo)
- **Gargoyle** (`anim002.all`, `gargoyle1.all`) — works, not used in missions
- **Tank** (`prim099`), **Plane** (`prim388`) — models without native textures

---

## Prototype vs final differences (from TCRF)

- Prototype: heart-rate monitor + colored damage frame → final: a regular HP bar
- Prototype: damage numbers above enemies → removed in the final
- Prototype: neck snap from behind → final: a regular hit to the neck
- Prototype: treasure items → final: police badges
- Prototype: multiplayer in the main menu → final: removed
