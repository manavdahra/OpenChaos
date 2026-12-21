# 44 — Soft skinning: seams at limb rotations (log)

Task: [../tasks/44-soft-skinning-seams-at-limb-rotations.md](../tasks/44-soft-skinning-seams-at-limb-rotations.md)

## 2026-12-21 — study of the joints, no code changed

Offline: the 17 people models of `DARCI1`, `roper`, `rthug`, `roper2`, `police1`, `newciv`, `newcivf`, posed with their
own keyframes (up to about 120 per file).

- The whole blending path exists already (body, shadows and reflections). Only the weights are missing.
- **Why earlier attempts failed:** the weights depended on the distance to the joint, with fixed values. Touching
  vertices of two pieces got different weights and still separated, and the joint sits elsewhere on each body type.
- **What works:** weight by the distance to the surface of the connected piece (50/50 where they touch, own bone only
  from 14 units away), limited to a ball around the joint (full inside 13 units, zero at 26). No per-model values.

Separation of touching vertices, median / 95th percentile, in units (a person is about 150 tall):

| | neck | shoulder | elbow | wrist | waist | hip | knee | ankle |
|---|---|---|---|---|---|---|---|---|
| now | 1.5/7.2 | 4.0/12.8 | 4.3/15.8 | 2.4/7.0 | 4.6/18.5 | 5.5/20.4 | 5.0/18.4 | 2.5/8.0 |
| new, 14 / 26 | 1.2/4.9 | 1.2/3.7 | 0.7/3.6 | 0.5/2.9 | 2.4/12.4 | 1.5/10.8 | 0.6/3.1 | 0.5/2.3 |

- Without the ball, waist and hips close better (95th percentile 5.0 and 5.3), but the legs drag skirts and long coats
  out of shape.
- With the ball, 0.45% of edges shrink below 60% of their length and 0.03% stretch above 150%.
- Not covered: files appended to another chunk (`newciv`, `newcivf`, `police1`) use that chunk's bind pose in the game,
  here their own; `trainer`, `banesuit`; blending between two animations; weapons in the hand.
- Pictures and scripts: `~/Pictures/OpenChaos-44-joints/` on the user's Mac.

## 2026-12-21 — implemented, not yet seen in the game

- Wrist strength chosen offline: 0.5 closes the gap to 0.4 but keeps only 72% of the thickness in the worst poses; 0.25
  is the compromise (0.2 gives 1.6 and 84%, 0.3 gives 1.1 and 78%; now 2.8 and 100%).
- `newciv`, `newcivf` and `police1` checked with the bind pose of the chunk they join: same improvement. One thing is not
  fixed: the skirt model (`newcivf`) keeps hip gaps of up to 40 units in some frames, with and without the change.
- The game function was compiled alone and compared with the offline version on all 17 models: equal within the 8-bit
  rounding, weights always add up to 255, up to 4 bones per vertex, at most 0.32 ms per model on the M4 (once per mesh).
- Most vertices (about 80-90%) now carry at least two bones, so the vertex shader does more work per character. Measure FPS.
- The per-bone boxes of the shadow now include the vertices blended to that bone, only with the setting on.
- Release build passes. Not tested: the game itself, weapons in the hand, `trainer`, `banesuit`.

## 2026-12-21 — checked in the game, closed

- The user's screenshots (standing, aiming, wide crouch from behind, woman in a skirt): joints connected, gun sits in the
  hand, skirt keeps its shape, visible shadows whole. FPS 254, 252 and 382, in views without a baseline.
- Still visible: small ledges at elbows, sleeves and knees, because the pieces are modelled with different widths. Moved to
  #139: edges must meet before rounding. A trace of the pale strip on the neck: look again after #139.
- Closed with the user's agreement. Long coats, police, FPS on/off in the same view: step 6 of plan
  [#136](../../active/tasks/136-plan-better-looking-characters.md).
