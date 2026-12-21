# 44 — Soft skinning: seams at limb rotations

- Status: closed 2026-12-21
- Area: render
- Tags: feature
- Created: 2026-10-27
- Related: [tasklog](../tasklog/44-soft-skinning-seams-at-limb-rotations.md), plan [#136](../../active/tasks/136-plan-better-looking-characters.md) (step 4); migrated from the old list `archive/known_issues_and_bugs/known_issues_and_bugs.md`

## Description
Phase 2 skeletal skinning. Currently only minor blending is enabled at the neck↔head joint (HEAD parent: band=20, w_max=1.0) — slightly smooths the kink on most models. **Universally fixing all joints doesn't work** because: (1) different PersonTypes have different mesh layouts — for some the neck is in the TORSO piece, for others in the HEAD piece; the same band/w_max parameters break one group when fixing another. The same applies to wrists and ankles. (2) The skeleton has **no intermediate upper-body / neck bone** — the HEAD bone sits at the base of the neck, the TORSO bone at the pelvis, between them is one long bone. One could **synthesize a virtual upper-body bone** between TORSO and HEAD (slightly below the HEAD joint) — then there would be a natural pivot for the upper part of the torso and the blending would be anatomically correct. But this requires reworking the FK chain / pose composer / bind palette — a large separate task. Current state: the 5-pair bidirectional blend algorithm is written, 3 groups (HEAD/HANDS/FEET) × parent/child × (band, w_max), the values are hardcoded in `bind_palette.cpp`. Only HEAD parent is filled; the rest are zeros = hard binding. To finish — add the virtual upper-body bone, tune constants for all groups / models.

Old-list status: *Post-1.0*.

## Important notes
- Solved without a new bone or per-model constants (the description above is the state before): with
  `video.enhanced_characters` on, `figure_blend_joints` weighs each vertex by its distance to the surface of the
  connected piece, near the joint only. All people, all joints. With the setting off nothing changes.
- Wrists get half the strength: they twist, and a full blend pinches them.
- Waist and hips improve least: a wider blend drags skirts and long coats along.
- Shadows and reflections use the same weights.

## How to verify
The user checked standing, aiming, a wide crouch and the skirt. The rest moved to step 6 of the plan.

1. Game closed, `"enhanced_characters": true` in `OpenChaos.config.json`. Run `make run-release` (already built).
2. RTA: walk, run, crouch, jump, roll, punch and kick with Darci, camera close. Expected: knees, elbows and shoulders
   bend without steps or gaps; wrists and waist look natural; the collar does not wobble.
3. Turn her to the camera (tap S): is the pale strip on the neck still there?
4. Draw a gun and aim: the gun sits in the hand as before.
5. Look at people in the street, best a woman in a skirt and a man in a long coat: clothes keep their shape.
6. Look at Darci's shadow under a lamp: whole, not cut off.
7. Note the FPS (front view before: 241-251).
