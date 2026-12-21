# 138 — Sharper character textures

- Status: closed 2026-12-21 (Darci; other characters: see the plan)
- Area: render
- Tags: feature
- Created: 2026-12-21
- Original: [original-prompts/136-plan-better-looking-characters.md](../../active/original-prompts/136-plan-better-looking-characters.md) (shared with the plan)
- Related: [tasklog](../tasklog/138-sharper-character-textures.md), plan [#136](../../active/tasks/136-plan-better-looking-characters.md)

## Description
Let the game load larger replacement textures for characters from an optional folder, and make a set for Darci as the first test. Without the folder, or with the setting off, the original textures are used.

## Important notes
- Replacements live in `enhanced/people/` and `enhanced/people2/` in the game folder, read only when
  `video.enhanced_characters` is on (rules: `CONFIG_REFERENCE.md`). A missing file means the original texture.
- Maximum size is 256x256 (`game_tga_load` in `game.cpp`), so 4x fits both 32 and 64 originals.
- The textures are derived from original game art (rights holder: My Little Planet Ltd, see `legal/`). Do not commit them or put them in releases without permission.
- Textures must be square with a power-of-two size (loader requirement).
- Start at 4x (32 to 128, 64 to 256): character pages are few, so the memory cost is small.
- Upscaled faces can look wrong; check them by eye and fix by hand where needed.
- Upscaler: Real-ESRGAN (BSD-3; its runner is MIT), agreed with the user, used from a temporary folder, not installed.
- Darci's body is 16 textures, all 32x32: `people/tex061`-`070` and `tex077`-`082` (face: `078`). Weapons are separate
  and not done.
- Her face is repainted by script, not only upscaled. Direction from the user: feminine but strong.
- Her set is not in git. Master copy: `original_game_resources/enhanced/` (ignored by git; `make copy-resources` puts it
  into every build). Second copy, with the scripts and the raw upscaler output:
  `~/Pictures/OpenChaos-138-darci-textures/` on the user's Mac. Update both when a texture changes.

## How to verify
The user checked point 2. Points 3-5 moved to the final step of the plan.

1. Game closed. In the `video` section of `OpenChaos.config.json` set `"enhanced_characters": true`. Run
   `make r` (the lighting changed, so it must be built).
2. RTA: start, turn Darci to the camera (tap S). Expected: sharper belt, jacket, badge and boots; the face is
   calm and confident, clearly Darci; no pale strip on her neck; no blotches, wrong colours or white pieces.
3. Look at her back: the lettering and the trouser stripe are clean.
4. Run away from the camera: nothing shimmers at a distance.
5. Set it to `false`, restart, same view: the original textures are back.
