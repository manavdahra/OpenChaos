# 143 — Dev launch: start a mission from the command line + startup script

- Status: closed 2026-12-22 — checked in the game by the user
- Area: devtools
- Tags: feature
- Created: 2026-12-22
- Original: [original-prompts/143-dev-launch-mission-and-startup-script.md](../original-prompts/143-dev-launch-mission-and-startup-script.md)
- Related: #87 (cheat: load a mission by number, in-game variant of the same need); #131 / #20 (in-mission
  saves, the heavier way to come back to an exact moment); #88 (testing infrastructure)

## Description
Testing a visual or gameplay change means: build, run, sit through the intros and menus, load the mission, walk to
the spot, set up debug things by hand. Cut everything after the build:

1. **`--mission <name>`** — skip the intro videos and the menus, load that mission straight away (same setup as
   picking it on the map screen). Name as in the mission script (`FTutor1`, `police1.ucm`, …), case-insensitive;
   a custom map not in the script loads from `levels/` with default settings.
2. **`--script <file>`** — a text file of debug-console commands (the same ones as F9), run once in the first
   mission after its opening cutscene (teleport, model, skeleton, lighting, …). `--debug` turns debug mode on at mission start, so
   the script's debug commands work.
3. New console commands so a script can set up a scene: `model <type> [variant]` (the same list as the F1+N
   cycler), `skeleton` (F1+B), `thug [count]` (F1+Shift+A's thug, at most 10 at once, on a 3-5 m ring around Darci) and `slowmo` (F1+;). Each shares
   its code with the key.

With make: `make r ARGS="--mission FTutor1 --debug --script /abs/path/scene.txt"`.

## Important notes
- Dev-only, not part of the original. Nothing changes when no options are given.
- The game is still built as usual; this only skips the steps after the build.
- A directly launched mission starts with a fresh game's Darci stats (no save is loaded), so late missions play
  with the starting stats.
- The script runs once per game launch (not again on mission restart) — `bangunsnotgames` in a script is a toggle,
  rerunning it would switch debug mode off.
- `thug` spawns on a 3-5 m ring around Darci, spread evenly: the original placement (kept for the F1+Shift+A key)
  is a random spot up to ~7.5 map squares away, mostly to one side — too far to see in a test.
- The script waits for the opening cutscene: run at load, `slowmo` stretched police1's ~35 s intro 8× and the thugs
  spawned before the camera was on Darci (the user saw only the intro). Now: a cutscene starting within 1 s of game
  time is waited out, otherwise the script runs 1 s in. A paused game (tutorial help box) stops that clock. Checked:
  police1, bball2, wstores1 wait for the intro; Gangorder1 (no intro) runs at once; FTutor1 waits for its help box.

## How to verify
1. `make r ARGS="--mission FTutor1"` — no intro videos, no menu: the loading screen and then the combat tutorial
   start right away.
2. Make a file, e.g. `/tmp/scene.txt`, with the lines `model cop`, `skeleton` and `echo scene ready`. Run
   `make r ARGS="--mission police1 --debug --script /tmp/scene.txt"` — the debug legend pops up, Darci is the police
   officer with the skeleton overlay, and "scene ready" shows on screen.
   police1 opens with a ~35 s cutscene: the script waits for it, so the change shows only once you're playing.
   Add the lines `thug 2` and `slowmo` and run it again — the intro plays at normal speed, then two thugs appear a few
   metres from Darci, on opposite sides, attack, and the game runs in slow motion.
3. `make r ARGS="--mission nosuchmission"` — the normal main menu opens; `stderr.log` explains the mission wasn't
   found.
4. `make r` with no options — the game starts exactly as before (intros, menu).
