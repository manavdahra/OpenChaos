# 138 — Sharper character textures (log)

Task: [../tasks/138-sharper-character-textures.md](../tasks/138-sharper-character-textures.md)

## 2026-12-21 — game change and Darci's set, not yet seen in the game

- **Finding a character's textures:** the page number is not in the model file as such. The loader works it out from
  the position on a 256x256 sheet: `U/32 + V/32*8 + TexturePage*64` (averages, `texture.cpp`). Reading the raw bytes
  gives wrong pages.
- Darci (model 0 of `DARCI1.all`): pages 637-646 and 653-658. Identical in the five clumps compared.
- Tried Lanczos plus sharpening first: jagged and blotchy, rejected.
- Real-ESRGAN v0.2.5.0 macOS build (SHA-256 of the zip
  `e0ad05580abfeb25f8d8fb55aaf7bedf552c375b5b4d9bd3c8d59764d2cc333a`), 4x, each texture padded by 16 mirrored pixels
  and cropped afterwards. Compared three models:
  - `realesrgan-x4plus`: sharpest on clothes and metal; blotches on skin, ragged eyes, garbles the lettering.
  - `realesrgan-x4plus-anime`: cartoon outlines, not used.
  - `realesr-animevideov3`: softest, invents the least.
  - Used: `x4plus`, except `animevideov3` for skin (063, 066), lettering (067), hair (077) and face (078).
- The models change the average colour (`x4plus` by up to 12 of 255 darker). Corrected by adding the smoothed
  difference to the original (11x11 box at 32x32, two passes). A 5x5 box left a blue tint around the gold buckles.
- Saved as 128x128, 24-bit, bottom-up `.tga`. About 1.4 MB of video memory for all 16, with mipmaps.
- Release build passes. Not tested: the game itself.

## 2026-12-21 — textures backed up

- At the user's request the set was copied out of the build folder to the two places listed in the task file; both
  copies compared identical. The scripts have paths of the temporary folder in them: adjust before running again.

## 2026-12-21 — first look in the game, face repainted

- The user's screenshots show the textures loading correctly: clothes, belt and shoes are crisper. Two problems: the
  upscaled face looked angry (black mouth, heavy brows and eye rims), and the light edge left a pale strip on the neck.
- Face (`tex078`): shading is 55% original and 45% upscaled; eyes, brows and lips are drawn by `recipe/face.py` in their
  original positions; the outer border fades to the original so it matches the neighbouring pictures. A first try with
  wide eyes and thin brows looked startled, rejected. The earlier face is kept as `tex078-before-repaint.tga` in
  `upscaler-output/`.
- `EDGE_STRENGTH` (light edge, all characters) 0.30 -> 0.20. Not built or seen in the game yet.

## 2026-12-21 — closed

- The user built the game and sent a screenshot: the new face looks calm and determined, clothes are crisp, the light
  edge is softer. The pale strip on the neck is weaker but still there: left for #44 (head/neck joint).
- Closed with the user's agreement. Her back, distance, FPS and the setting switched off moved to step 6 of plan
  [#136](../../active/tasks/136-plan-better-looking-characters.md).
