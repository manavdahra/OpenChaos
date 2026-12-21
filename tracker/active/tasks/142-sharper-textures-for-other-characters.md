# 142 — Sharper textures for characters other than Darci

- Status: 🟡 in progress
- Area: render
- Tags: feature
- Created: 2026-12-21
- Related: [log](../tasklog/142-sharper-textures-for-other-characters.md), [#138](../../closed/tasks/138-sharper-character-textures.md) (how Darci's were made), plan [#136](../../closed/tasks/136-plan-better-looking-characters.md)

## Description
Only Darci has sharper textures. Decide whether other characters get them too, and who comes first.

## Important notes
- The game side is ready: files in `enhanced/people/` and `enhanced/people2/` are used with `video.enhanced_characters` on.
- The textures are derived from the original game art (rights holder: My Little Planet Ltd, see `legal/`): do not commit them or put them in releases without permission.
- Police officer done as a test, awaiting the user's check; then decide about thugs and civilians.
- His set is not in git. Master copy: `original_game_resources/enhanced/people2/` (ignored by git). Second copy with scripts: `~/Pictures/OpenChaos-142-police-textures/` on the user's Mac.

## How to verify
No build needed. `video.enhanced_characters` = `true`, start the release build with `make run-release`.
1. Park at (65,-1,66), the two police officers next to the man in the beige coat.
2. From behind: "POLICE" is crisp, the right way round; handcuffs on the belt are clear.
3. From the front: badge, zip and collar are clear; the face is still the same grumpy officer.
