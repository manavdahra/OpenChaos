# 138 — Sharper character textures

- Status: 🔵 open
- Area: render
- Tags: feature
- Created: 2026-12-21
- Original: [original-prompts/136-plan-better-looking-characters.md](../original-prompts/136-plan-better-looking-characters.md) (shared with the plan)
- Related: plan [#136](136-plan-better-looking-characters.md)

## Description
Let the game load larger replacement textures for characters from an optional folder, and make a set for Darci as the first test. Without the folder, or with the setting off, the original textures are used.

## Important notes
- Loading already works (found 2026-12-21, from the code, not tried in the game): a loose `.tga` in the game folder overrides the packed level texture (`textures.tga_overrides_clump_for_levels`, on by default, see `CONFIG_REFERENCE.md`). Character files are `server/<texture set>/shared/people/texNNN.tga` and `people2/`; the suffixes `to` and `hi` are tried first.
- Maximum size is 256x256 (`game_tga_load` in `game.cpp`), so 4x fits both 32 and 64 originals.
- What is left: the replacement textures themselves, and switching them with the "enhanced characters" setting instead of only by the files being there.
- The textures are derived from original game art (rights holder: My Little Planet Ltd, see `legal/`). Do not commit them or put them in releases without permission.
- Textures must be square with a power-of-two size (loader requirement).
- Start at 4x (32 to 128, 64 to 256): character pages are few, so the memory cost is small.
- Upscaled faces can look wrong; check them by eye and fix by hand where needed.
- Upscaling needs a tool. Agree on it with the user before installing anything.
