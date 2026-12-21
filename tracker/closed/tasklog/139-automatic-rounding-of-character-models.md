# 139 — Automatic rounding of character models (log)

Task: [../tasks/139-automatic-rounding-of-character-models.md](../tasks/139-automatic-rounding-of-character-models.md)

## 2026-12-21 — study, no code changed

Offline, on the original model files, drawn with the real character shaders. Pictures and scripts:
`~/Pictures/OpenChaos-139-rounding/` (outside git: made from original game art).

- **Plain rounding is not usable.** Each triangle into four, new points on the curve given by the corner normals:
  hair and head get much better, but the body swells (Darci: upper arm +58%, forearm +62%, shin +54%, hand +38%,
  head +19% volume), fists become balls, soles break. Cause: the hidden end caps of the limbs tilt the normals.
- **Rule that works:**
  - limbs are rounded only around the axis of the bone;
  - the original corners are pulled inwards by 0.8 of the average bulge of their edges, so the girth stays;
  - feet are split but not rounded; hands get 0.35 of the bulge;
  - an edge sharper than 70° stays straight, on the head 100° (with 70° the hair gets a notch at the top);
  - a bulge is at most 0.2 of the edge length.
- Volume with it (measured with 70° on the head too): Darci thigh +5%, shin -8%, torso +2%, upper arm +8%,
  forearm +11%, hand +6%, head +5%.
- Twelve people files checked by numbers (`DARCI1`, `roper`, `roper2`, `rthug`, `police1`, `newciv`, `newcivf`,
  `mib`, `civvy`, `bane`, `trainer`, `banesuit`; first model of each): no broken points. `newciv` head +47% and
  `civvy` shins +21/27% come from open meshes, where volume means little; their outer size changes by up to 1.4 units.
- Pictures of eight characters: heads, shoulders, torsos, skirt and coat are rounder, nothing breaks.
- Triangles x4: Darci 411 -> 1,644, `roper2` (largest) 564 -> 2,256, `police1` 285 -> 1,140. Points about 560-1,180.
- Still visible: small ledges at elbows and sleeves (pieces of different width; not solved here), outlines slightly
  angular close up, the peak of the police cap stays sharp.
- Not measured: speed in the game, movement, shadows and reflections of rounded models.

## 2026-12-21 — code added, waiting for the check in the game

- Approved by the user for all people models, behind `video.enhanced_characters`. New files
  `figure_rounding.cpp/.h`; called once per model build, before the joint blending.
- Differences from the study: points at the same place of one body part are joined first (vertices are split per
  material, this avoids cracks); feet are not split at all, which saves triangles (Darci 1,500 instead of 1,644).
- Compiled alone and compared with the study on 22 models of 12 files: same shapes (up to 1.6 units apart on five
  models that have duplicate points, which are now joined), no broken points, no new open edges.
- Triangles now: Darci 1,500, `roper2` 2,088 (largest), `police1` 984. Vertices up to 1,667.
- The joint blending became slow with four times the triangles (Darci 0.3 -> 3 ms). It now skips triangles that are
  too far from the joint: same result bit for bit, about 40% faster. Whole model build on the M4: up to about 4.5 ms,
  once per model when it first appears. Not measured on weak hardware.
- `make build-release`: exit 0, linked.

## 2026-12-21 — first check in the game (8 screenshots by the user)

- Fine: Darci from the front, crouching, jumping, aiming; civilians, police; visible shadows whole.
- **Caused by rounding:** a notch at the top of Darci's hair, seen from behind and slightly above. The hair has a step
  at the parting; rounding the hair on both sides uncovers it. The sharp-edge limit and the size correction do not
  help. Works offline: points of the head on a deep inward fold (over 70°) are not moved and their edges stay
  straight. 8 of 32 head points for Darci, 0-5 on the others. Not in the code yet.
- **Not caused by rounding** (same without it): gaps at the elbows and pinched knees on some men, their pieces do
  not meet in the original models. The pale oval on the arrested mugger is the print on the back of his jacket.
- FPS with the setting on: street 201-335, park with six people nearby 166. No numbers with the setting off.

## 2026-12-21 — hair fix in the code

- Points of the head on an inward fold deeper than 70° stay where they are. Whether a fold goes inwards is decided
  from the shape of the head, not from the direction of the normals: the first version assumed that direction,
  picked the outward folds and barely rounded the hair.
- Compiled alone: equal to the study on all 22 models again (same five exceptions, joined duplicate points); same
  result with the triangles and normals flipped. `make build-release`: exit 0, linked.
- Elbow and knee gaps split off: [#140](../../active/tasks/140-character-elbow-and-knee-gaps.md).
- Found by the flip test: triangles without area (left by joined points) and faces that cancel out gave a random
  direction from float noise, moving a few points by up to 0.7 units on three models. They are ignored now.

## 2026-12-21 — closed

Second check by the user (4 screenshots): notch gone from behind, hair round from the front and the side. FPS 226-291
with the setting on, no numbers with it off. Closed by the user.
