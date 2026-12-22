# Dev launch: start a mission from the command line

Developer options for testing a scene quickly: skip the intro videos and the menus, load a mission straight away,
and set it up with a script of console commands. Added in task #143; not part of the original game. With no
options the game starts exactly as before.

## Options

| Option | What it does |
|---|---|
| `--mission <name>` | Skip the intro videos and the menus, start this mission. The name is the `.ucm` file as in the mission script (`FTutor1`, `police1.ucm`, …), case-insensitive, `.ucm` optional. A map that isn't in the script but exists in `levels/` starts with default settings (like a custom map). Unknown name → the normal menu opens and `stderr.log` says so. |
| `--script <file>` | Run each line of this text file as a debug-console command (the F9 console) in the first mission, **once its opening cutscene is over** (see below). Empty lines and lines starting with `#` are skipped. Runs once per launch, not again on a mission restart. |
| `--debug` | Switch debug mode (`bangunsnotgames`) on at mission start. Most console commands only work in debug mode, so a script almost always wants this. Don't also put `bangunsnotgames` in the script: it's a toggle and would switch it off again. |

With make, pass them through `ARGS` (the game runs from the build folder, so give the script an **absolute** path):

```sh
make r ARGS="--mission FTutor1 --debug --script $PWD/scene.txt"
```

Directly started missions use a fresh game's Darci stats (no save is loaded). After the mission ends you are in the
normal menu.

## When the script runs

Not at load: many missions open with a cutscene, and a script run then would act during it (e.g. `slowmo` makes
the cutscene play at 1/8 speed; thugs spawn before the camera is on the player). Instead:

- if a cutscene starts within the first second of game time, the script runs as soon as it ends;
- otherwise it runs one second in.

Game time stops while the game is paused — including a tutorial help box (the combat tutorial opens with one): the
script runs a second after you close it. `stderr.log` shows `[devlaunch] waiting for the cutscene to end` while it
waits, then each command as it runs. A cutscene that starts later than the first second (after some event) isn't
waited for.

## Script example

```text
# scene.txt — police officer with the skeleton overlay at waypoint 12, two thugs, slow motion
telw 12
model cop
skeleton
thug 2
slowmo
echo scene ready
```

## Useful console commands for scripts

Debug mode needed unless noted. The full list is `cmd_list[]` in `new_game/src/game/game_tick_globals.cpp`,
handled in `parse_console()` (`game_tick.cpp`).

| Command | Effect |
|---|---|
| `telw <n>` | Teleport the player to mission waypoint `n` |
| `tels` / `telr` | Store the player's position / teleport back to it |
| `model <type> [variant]` | Switch the player's model — same list as the F1+N cycler. Type: `DARCI ROPER COP CIV THUG_RASTA THUG_GREY THUG_RED SLAG_TART SLAG_FATUGLY HOSTAGE MECHANIC TRAMP MIB1 MIB2 MIB3` (or its number 0-14); variant 0-based (CIV 0-5, THUG_RASTA 0-2, others 0) |
| `skeleton` | Toggle the debug skeleton overlay (same as F1+B) |
| `thug [count]` | Spawn `count` fight-test thugs (default 1, at most 10) spread evenly on a ring 3-5 m around the player; they attack straight away and each one is tougher than the last. Same thugs as F1+Shift+A, but that key keeps the original placement: a random spot up to ~7.5 map squares away, mostly to one side |
| `slowmo` | Toggle slow motion (same as F1+;) |
| `roper` / `darci` | Switch the player to Roper / Darci |
| `ambient <r> <g> <b>` | Set the ambient light colour |
| `crinkles` | Toggle crinkles (detail bump) |
| `echo <text>` | Show text on screen |
| `win` / `lose` / `restart` | End or restart the mission |
| `bloodofkings`, `shieldofsteel`, `weneedguns`, `losttrack` | Player cheats (no debug mode needed): immortal, full health, weapons, ammo |

Other debug keys (single step, spawn vehicle, …) aren't scriptable — see [debug_keys.md](debug_keys.md).
