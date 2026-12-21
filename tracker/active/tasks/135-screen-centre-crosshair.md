# 135 — Screen-centre crosshair while a gun is out

- Status: 🟡 done, awaiting verification
- Area: ui
- Tags: feature
- Created: 2026-12-21
- Original: [original-prompts/135-screen-centre-crosshair.md](../original-prompts/135-screen-centre-crosshair.md)
- Related: [#58](58-mouse-aiming-shooting-3rd-person-action-style.md) (real mouse aiming, can reuse this crosshair)

## Description
A small semi-transparent crosshair in the screen centre while the player has a gun out. Visual only.

## Important notes
- Shots still go to the automatically chosen target, based on where the character faces. Aiming by the crosshair is #58.
- Hidden when paused, in cutscenes and scripted camera shots, while driving, and when dying or dead.

## How to verify
1. In any mission with a pistol, draw it. Expected: a small white crosshair in the exact screen centre.
2. Put the gun away. Expected: it disappears.
3. Draw again and pause. Expected: hidden while paused.
4. Aim at an enemy. Expected: the usual target marker still appears on them.
