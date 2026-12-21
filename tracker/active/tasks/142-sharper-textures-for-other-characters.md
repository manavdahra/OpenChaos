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

## Resume here (written 2026-12-21, before moving to another computer)
Branch `docs/police-textures`. The game code for this is already in `main`; this branch has notes and scripts only.
1. New computer: set the project up (`new_game/SETUP.md`), with the game's own files in `original_game_resources/`.
2. Get the officer's textures: unzip the user's backup (`OpenChaos-142-police-textures.zip`) and copy its
   `enhanced/people2/` into `original_game_resources/enhanced/`, or make them again with
   [tools/character_textures](../../../tools/character_textures/README.md) (gives the same files).
   Darci's set is only in `OpenChaos-138-darci-textures.zip` (`enhanced/people/`).
3. Build, run `make copy-resources`, set `enhanced_characters` to `true` in the `video` section of the new config file.
4. Next step: the user looks at the officer in the game (below) and decides about thugs and civilians.

## How to verify
`video.enhanced_characters` = `true`, start the release build with `make run-release`.
1. Park at (65,-1,66), the two police officers next to the man in the beige coat.
2. From behind: "POLICE" is crisp, the right way round; handcuffs on the belt are clear.
3. From the front: badge, zip and collar are clear; the face is still the same grumpy officer.
