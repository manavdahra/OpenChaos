# 139 — Automatic rounding of character models

- Status: ✅ closed 2026-12-21
- Area: render
- Tags: feature
- Created: 2026-12-21
- Original: [original-prompts/136-plan-better-looking-characters.md](../../active/original-prompts/136-plan-better-looking-characters.md) (shared with the plan)
- Related: plan [#136](../../active/tasks/136-plan-better-looking-characters.md); needs [#44](44-soft-skinning-seams-at-limb-rotations.md) and the matched normals from [#137](137-character-lighting-per-pixel.md); log [tasklog](../tasklog/139-automatic-rounding-of-character-models.md)

## Description
Split each triangle of a character model into four and move the new points onto a smooth curve, so heads, arms and shoulders look round. Darci first, then decide on the others.

## Important notes
- Do it once when the model is built, not every frame.
- One level only: Darci goes from 411 to about 1,640 triangles. Shadows and reflections draw the same model, so they pay for it too; measure the crowd scene.
- Neighbouring pieces must have the same normals where they meet, otherwise cracks open.
- Hands and faces can turn puffy, and hard edges (badge, belt, soles) can go soft. Allow turning rounding off or down per body part.
- Consider using the original model for distant characters.
- Study done (2026-12-21): plain rounding makes bodies swell; the rule that keeps the girth is in the log. Code added for all people models; checked by the user in the game (two rounds of screenshots).
- Not checked, left for the final step of the plan: FPS with the setting on and off, puddle reflections, long coats, climbing and fights, weak hardware.
- Seen steeply from above, Darci's hair shows a V-shaped step at the parting: it is in the original model.

## How to verify
Release build, `video.enhanced_characters` = `true`, any mission with Darci and people around.
1. Stand still, look at Darci from the front, the side and behind: hair and shoulders are round, arms and legs slim, no holes.
2. Aim, crouch, run, climb: nothing tears at the joints, the gun sits in the hand.
3. Walk up to civilians, thugs and a police officer: rounder heads and shoulders, no holes or stray triangles.
4. Look at the shadow and a puddle reflection: whole, same shape as the body.
5. FPS in a crowd, with the setting on and off (restart between), from the same place.
