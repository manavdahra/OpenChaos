# 140 — Gaps at the elbows and pinched knees on some characters (log)

Task: [../tasks/140-character-elbow-and-knee-gaps.md](../tasks/140-character-elbow-and-knee-gaps.md)

## 2026-12-21 — study, no code changed

Offline, 22 models of 12 people files. Pictures and scripts: `~/Pictures/OpenChaos-140-joints/` (outside git).

- Elbows of six men (`rthug` 0, 1, 2, 6, 7, `civvy`) overlap by less than 3 units or not at all and end flat: a gap
  you can see through. Knees always overlap; the pinch comes from tapered ends.
- Stretching the ends along the bone: closes the gap, but the corners of the sleeves stick out. Rejected.
- **Joining the end rings works.** At elbows and knees both pieces mostly have the same number of ring points (3-5)
  at matching angles. Each pair moves to its middle. Rule: points within 9 units of the joint along the bone, without
  the tip of the cap; at least 3 pairs; ring sizes differ by at most one; no pair more than 3.2 units apart sideways;
  left and right only together.
- Stays separate by that rule, as it should: Darci's boot tops, short or rolled sleeves (`police1`, `rthug` 3 and 4);
  also the knees of `DARCI1` 1 and 2 and the elbows of `banesuit`.
- Points move by up to 3.4 units. Average gap between paired points over the animations: 1-4 units before, under 1 after.
- In extreme poses up to 6 units stay open on some models, because the two points of a pair get different bone
  weights. Giving both the same position and weights after rounding and joint blending closes the gap completely.

## 2026-12-21 — code added, waiting for the check in the game

- Approved by the user for all people, behind `video.enhanced_characters`. New files `figure_joining.cpp/.h`, shared
  vector helpers `figure_vec.h`. Order per model build: join, round (keeps joined points together, also the middles
  of the edges between them), blend joints, same weights for joined points.
- Compiled alone, 22 models: gap between joined points exactly 0 in about 30 poses per file; other body parts
  unchanged; without the joining step the result equals the previous version.
- Same joints as in the study, plus the elbows of `banesuit` (duplicate points are counted once now).
- `make build-release`: exit 0, linked. Not measured: speed in the game (no extra triangles).

## 2026-12-21 — elbows too round, fixed in the rounding

- User, on a screenshot of Darci running: "the elbows are too round ?". Cause: the rounding (#139), not the joining.
  It put points halfway along the arm; they bulge out and do not follow the elbow bend, so the arm curves like a bow.
- Only removing the bulge along the bone was not enough: the arm still had a kink halfway. Now arm edges along the
  bone (under 45 degrees to it) get no middle point at all. Same for all limbs also tried; legs left as they were.
- 22 models: joined elbows and knees still closed (gap 0), no new open edges, everything except the arms unchanged,
  4-9% fewer triangles per model. The game code equals the study exactly. `make build-release`: exit 0, linked.
- Darci's forearms stay a little slimmer than the original (volume 262 against 324 left, 264 against 388 right).
- Pictures: `elbow-variants-darci.png` (rows: original, before, **chosen**, two other variants) and
  `elbow-variants-others.png` in `~/Pictures/OpenChaos-140-joints/`.

## 2026-12-21 — closed

- Closed by the user. Not confirmed separately: climbing and aiming with the joined elbows, and the thin spike behind the
  neck of the man in the beige coat (probably his raised collar seen edge-on). Both moved to the final step of plan #136.
