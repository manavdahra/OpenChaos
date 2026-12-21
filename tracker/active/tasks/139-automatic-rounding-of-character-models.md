# 139 — Automatic rounding of character models

- Status: 🔵 open
- Area: render
- Tags: feature
- Created: 2026-12-21
- Original: [original-prompts/136-plan-better-looking-characters.md](../original-prompts/136-plan-better-looking-characters.md) (shared with the plan)
- Related: plan [#136](136-plan-better-looking-characters.md); needs [#44](../../closed/tasks/44-soft-skinning-seams-at-limb-rotations.md) and the matched normals from [#137](../../closed/tasks/137-character-lighting-per-pixel.md)

## Description
Split each triangle of a character model into four and move the new points onto a smooth curve, so heads, arms and shoulders look round. Darci first, then decide on the others.

## Important notes
- Do it once when the model is built, not every frame.
- One level only: Darci goes from 411 to about 1,640 triangles. Shadows and reflections draw the same model, so they pay for it too; measure the crowd scene.
- Neighbouring pieces must have the same normals where they meet, otherwise cracks open.
- Hands and faces can turn puffy, and hard edges (badge, belt, soles) can go soft. Allow turning rounding off or down per body part.
- Consider using the original model for distant characters.
