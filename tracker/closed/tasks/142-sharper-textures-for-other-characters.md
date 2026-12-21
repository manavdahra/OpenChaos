# 142 — Sharper textures for characters other than Darci

- Status: closed 2026-12-21 (police officer, thugs, civilians colour scheme 1, main characters)
- Area: render
- Tags: feature
- Created: 2026-12-21
- Related: [log](../tasklog/142-sharper-textures-for-other-characters.md), [#138](../../closed/tasks/138-sharper-character-textures.md) (how Darci's were made), plan [#136](../../closed/tasks/136-plan-better-looking-characters.md)

## Description
Only Darci has sharper textures. Decide whether other characters get them too, and who comes first.

## Important notes
- The game side is ready: files in `enhanced/people/` and `enhanced/people2/` are used with `video.enhanced_characters` on.
- The textures are derived from the original game art (rights holder: My Little Planet Ltd, see `legal/`): do not commit them or put them in releases without permission.
- Police officer: checked in the game by the user, clearly better.
- Thug file done (seven people besides the officer): checked in the game by the user, "much clearer now".
- Common civilians: colour scheme 1 only (16 pictures), checked in the game by the user. Schemes 2-4 (`people3/`) would need a
  game change; the user decided against it, the gain on plain clothes is small.
- Main characters (Roper in both looks, Bane in his suit, the combat trainer): 35 pictures; Roper checked in the game by the user.
  Roper's head uses a gentler mix that keeps more of the original, so his expression stays the same.
- Not done: civilian colour schemes 2-4 (see above), four main-character pictures with transparent parts or flat colour.
- The sets are not in git. Master copy: `original_game_resources/enhanced/people2/` (ignored by git). Backups on the user's Mac: `~/Pictures/OpenChaos-142-police-textures.zip`, `OpenChaos-142-thug-textures.zip`, `OpenChaos-142-civilian-textures.zip`, `OpenChaos-142-main-textures.zip`.

## Restore the textures on another computer
Branch `docs/police-textures`. The game code for this is already in `main`; this branch has notes and scripts only.
1. New computer: set the project up (`new_game/SETUP.md`), with the game's own files in `original_game_resources/`.
2. Get the textures: unzip the user's backups (`OpenChaos-142-police-textures.zip`, `OpenChaos-142-thug-textures.zip`,
   `OpenChaos-142-civilian-textures.zip`, `OpenChaos-142-main-textures.zip`)
   and copy their `enhanced/` into `original_game_resources/`, or make them again with
   [tools/character_textures](../../../tools/character_textures/README.md) (gives the same files).
   Darci's set is only in `OpenChaos-138-darci-textures.zip` (`enhanced/people/`).
3. Build, run `make copy-resources`, set `enhanced_characters` to `true` in the `video` section of the new config file.

## How to verify
`video.enhanced_characters` = `true`, start the release build with `make run-release`.
1. Park at (65,-1,66), the two police officers next to the man in the beige coat.
2. From behind: "POLICE" is crisp, the right way round; handcuffs on the belt are clear.
3. From the front: badge, zip and collar are clear; the face is still the same grumpy officer.
4. Thugs (any mission with gangs, e.g. the green and brown hoods): symbols on the backs are clear, no cracks or
   blotches on chests and faces, colours as before.
5. Civilians: men and women in plain clothes (scheme 1, e.g. the beige coat): tie, buttons and faces clearer.
6. Roper (any mission where he appears): face the same expression as before, no white
   squiggles on the red bag, the red knitted shirt without diagonal stripes.
