# 140 — Gaps at the elbows and pinched knees on some characters

- Status: 🟡 in progress
- Area: render
- Tags: bug
- Created: 2026-12-21
- Related: plan [#136](136-plan-better-looking-characters.md); found while checking [#139](../../closed/tasks/139-automatic-rounding-of-character-models.md); joints [#44](../../closed/tasks/44-soft-skinning-seams-at-limb-rotations.md)

## Description
On some people (seen on a man in a beige coat, also on the thug models) you can see through a gap between upper arm and forearm, and the knees look pinched like a doll's. The pieces of the original models do not meet there; smooth joints (#44) and rounding (#139) neither cause nor close it.

Idea: with `video.enhanced_characters` on, stretch the ends of the two pieces until they touch, once when the model is built. This would also shrink the small steps at Darci's elbows and sleeves, where pieces of different width meet.

## Important notes
- Many characters in the background are affected, not only main ones.
- The original look (setting off) must stay as it is.
- Clothes end on purpose at some joints (short sleeves, boot tops): do not stretch those into each other blindly.
- Pictures with and without rounding: `~/Pictures/OpenChaos-139-rounding/elbow-gaps-before-after.png` (outside git).
