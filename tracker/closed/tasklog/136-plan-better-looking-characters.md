# 136 — Plan: better-looking characters (log)

Task: [../tasks/136-plan-better-looking-characters.md](../tasks/136-plan-better-looking-characters.md)

## 2026-12-21 — baseline: scenes and method

Every later step repeats these scenes and is compared with the numbers and pictures taken here.
Status: **captured, except a daylight scene (see Results).**

**Settings for every capture** (`video` section of `OpenChaos.config.json`):
- `vsync: false`, `fps_cap: 0`: otherwise the limit hides any change in cost. Restore the old values afterwards.
- everything else unchanged; note the display resolution with the results.
- Release build, `OC_DEBUG_PERF` off (the panel forces the GPU to finish after each stage and lowers FPS).

**Debug mode:** F9, type `bangunsnotgames`, Enter. Shift+F12 shows FPS at the top.

| Scene | Mission | What to do |
|-------|---------|------------|
| A, street lamps | RTA | Start the mission, touch nothing, wait 5 s |
| B, night | Gun Hunt | Start the mission, touch nothing, wait 5 s |
| C, crowd | RTA | Start the mission, press F12 once (9999 health), then `=` ten times (ten unarmed enemies), wait 5 s |

For each scene: one screenshot and the FPS. For A and B also one close picture of Darci from the front.
Enemies in C appear at random places around Darci and attack, so its FPS is approximate: take three readings.

**Results** (taken by the user 2026-12-21)

Apple M4, 2940x1912 fullscreen, render scale 1.0, antialiasing on, Release build of 2026-12-21 12:41, vsync and
FPS limit off (confirmed in the config and `stderr.log`).

| Scene | FPS before | Screenshots |
|-------|------------|-------------|
| A, start | 281, 281 | `A-start-1`, `A-start-2` |
| A, Darci from the front | 241, 251 | `A-front-1`, `A-front-2` (`A-front-2`: arm covers the face) |
| B, start | 234 | `B-start` |
| B, Darci from the front | 151 | `B-front` |
| C, crowd | 216, 269 | `C-crowd-1`, `C-crowd-2` |

The pictures are `.png` files in `~/Pictures/OpenChaos-136-baseline/` on the user's Mac. They are not in the repo.

- FPS depends strongly on where the camera looks (B: 234 against 151), so compare only the same view.
- C has two readings instead of three, from different camera angles: use it only as a rough guide.
- **RTA (A) is not daylight:** black sky and street lamps. There is no real daylight picture yet. Take one, with the
  setting off and on, during the check of step 2.
- The M4 is fast: these numbers do not show the cost on weak hardware (step 6).

If a step costs FPS, the per-stage panel (`OC_DEBUG_PERF`) shows where. Its CSV file log, mentioned in the panel
guide and in `perf_diag.h`, is not in the current code: numbers can only be read from the screen.

## 2026-12-21 — plan closed

- The user: "close the plan. i checked it looks good". The look is confirmed.
- Not done: FPS with the setting on and off, weak hardware (-> #141); textures for other characters (-> #142).
