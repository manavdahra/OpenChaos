# Debug keys (debug hotkeys)

All dev-only keys in the game are hidden behind the **`bangunsnotgames`** mode
(the `allow_debug_keys` flag in `game_tick_globals.cpp`). This is
deliberate: the final 1.0 build must not show the player any
debug functionality, not even through an accidental key press.

Starting a mission straight from the command line and setting it up with a script of console commands
(`--mission`, `--script`, `--debug`; console commands `model`, `skeleton`, `thug`, `slowmo`): [dev_launch.md](dev_launch.md).

## How to turn the mode on

1. In the game, press **F9** — the console input opens.
2. Type `bangunsnotgames` and press Enter.
3. The legend of all keys pops up automatically for 5 seconds.
4. **F1** afterwards — show the legend again (5 s).
5. Typing `bangunsnotgames` again turns the mode off.

F9 is the only key that works **without** `allow_debug_keys`
(otherwise there would be no way to turn the mode on).

## Current list of keys

The full list is in the legend code:
[`new_game/src/engine/debug/debug_help/debug_help.cpp`](../../new_game/src/engine/debug/debug_help/debug_help.cpp)
(the `s_rows` array). It is also what F1 shows in the game — **it is the source
of truth**. If you add a new debug key, be sure to add it
to the legend too, otherwise the user won't know about it.

A short snapshot as of 2026-04-17:

| Key          | Action                                   |
|--------------|------------------------------------------|
| F1           | show this legend (5 s)                   |
| F2           | toggle CRT scanline shader               |
| F3           | load game (Shift+F3 = save, `poo.sav`)   |
| F4           | toggle clouds                            |
| F8           | toggle single-step mode                  |
| F9           | console (not gated)                      |
| F10          | farfacet debug split view                |
| F11          | input debug panel                        |
| F12          | spawn weapons around player + heal 9999  |
| Shift+F12    | cheat toggle (FPS is printed at the top) |
| Insert       | step once (in single-step)               |
| Ctrl         | lock debug overlay (force-visible)       |
| Ctrl+L       | toggle outside / ambient lighting        |
| Ctrl+Q       | quit                                     |
| ~            | toggle detail level (low / high)         |
| ;            | toggle slow-motion                       |
| =            | combat test: +1 enemy (turns the mode on)|
| -            | combat test: -1 enemy (0 = off)          |
| \            | combat test: cycle the armament tier     |
| B            | toggle the debug skeleton (lines + balls, paired L/R colors) |
| L            | toggle dynamic light at player           |
| N            | change Darci's model (cycles through 15 types)|
| T            | warehouse debug (doors, MAV arrows)      |
| V            | show version string (fade-out)           |
| P            | save game to `save.me` (+ also: camera-2 follow toggle — both handlers) |
| /            | toggle stealth debug                     |
| `[` / `]`    | camera-2: focus prev / next person (turns on splitscreen) |
| O            | spawn a random object in front of Darci  |
| E            | spawn vehicle (cycles through VEH types) |
| G            | teleport Darci to the mouse cursor       |
| Shift+A      | spawn fight-test thug (cycles by skill)  |
| Shift+I      | spawn a bodyguard who follows Darci      |
| Shift+J      | Darci: random dance + sit on a bench     |
| Shift+G      | give Darci a gun (FLAGS_HAS_GUN)         |
| Shift+H      | save a top-down map to TGA (`plan_view_shot`) |
| Shift+O      | spawn civilian chopper above Darci       |
| Shift+M      | spawn mine at mouse cursor               |
| Shift+D      | debugger trap (`ASSERT(2+2==5)`)         |
| J (hold)     | MAV navigation overlay around Darci      |
| I (hold)     | WAND navigation overlay around Darci     |
| W (hold)     | spawn water particles in front of Darci  |
| . (hold)     | spawn smoke particles above Darci        |
| U (hold)     | barrel-hit sphere damage at Darci        |
| Q (hold)     | ROAD_debug overlay                       |
| Shift+Y (h)  | fastnav debug overlay at Darci           |
| Num 7        | cycle the pyro type (for Num5)           |
| Num 5        | spawn the current pyro at Darci          |
| Num 2        | immolate chopper 1                       |
| Num 3        | place / connect fire-pool line marker    |

## Combat test mode (`-` / `=` / `\`)

A test bench for combat. Module
[`new_game/src/combat/combat_test_mode.cpp`](../../new_game/src/combat/combat_test_mode.cpp).

- `=` — +1 to the target enemy count (turns the mode on, spawns immediately).
- `-` — −1 (doesn't kill live enemies above the target, just stops respawning;
  0 = mode off).
- `\` — cycle the armament tier 0..4 (affects future spawns):
  0 no weapons, 1 knives/bats, 2 + sometimes a pistol, 3 pistols/less often
  shotgun-machine gun + grenades, 4 shotgun/machine gun + grenades, 30% MIB.

Bandits spawn in a small ring around the player, already aggroed.
Kill one — after ~5 s (game time) they are respawned up to the target. The state
is reset on level reload. Everything is behind `bangunsnotgames`.

## Refactoring history (2026-04-17)

All the keys above used to be scattered across the code with different "gate"
statuses. Cleaned up in one iteration:
- **Removed:** F2 gamepad debug overlay (the functionality moved to the input
  debug panel on F11).
- **Rebound:** F11 cloud toggle → F4 (F11 used to do two things
  at once — the panel + clouds — which made it impossible to check the clouds);
  `'` (quote) → F8 (toggle step mode); `,` (comma) → Insert (step once).
  The reason for rebinding the step-mode keys — punctuation in the legend is opaque
  ("what does `'` even mean?").
- **Gated:** F11 panel, Ctrl+Q, Ctrl+L, Shift+F12, V, step-mode
  keys — they used to work without `bangunsnotgames`.
- **New:** F1 help legend + 5 s auto-show when the mode is activated.
  Module: [`new_game/src/engine/debug/debug_help/`](../../new_game/src/engine/debug/debug_help/).

## Unfinished for 1.0

See [`known_issues_and_bugs.md`](../../archive/known_issues_and_bugs/known_issues_and_bugs.md),
section "Settings and configuration" — the task "go through all the code and
make sure nothing debug-related sticks out in the release". The first iteration
is done (the keys above), but what remains is an audit of the console commands (`win`,
`lose`, `cam`, `tels`, `crinkles` etc.), the `ControlFlag && ShiftFlag`
debug branches inside process_controls, and a check that debug
overlays (`stealth_debug`, `debug_overlay_locked_on`, etc.) are switched off
when leaving debug mode, instead of staying active.

## Ideas for the future

Tracked in the tracker (area `devtools`), e.g. task #103 — hotkeys to cycle visual parameters.

## If you add a new debug key

1. Check that it is under `if (allow_debug_keys)` or after
   `if (!allow_debug_keys) return;` in process_controls.
2. Pick a key that doesn't clash with the gameplay layout
   (especially F5/F6/F7 = CAM1/2/3 in weapon mode).
3. Add a row to `s_rows[]` in
   [`debug_help.cpp`](../../new_game/src/engine/debug/debug_help/debug_help.cpp)
   with a human-readable description.
4. If the key does something non-obvious, put a short
   `// name of what it does` comment next to the handler.
