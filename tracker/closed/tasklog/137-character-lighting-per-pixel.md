# 137 — Better character lighting (log)

Task: [../tasks/137-character-lighting-per-pixel.md](../tasks/137-character-lighting-per-pixel.md)

## 2026-12-21 — implemented, not yet seen in the game

- Characters get their own variant of the shared shaders (same files, compiled with `ENHANCED_CHARACTER`). With the
  define absent, the preprocessed shaders are identical to the previous version.
- Seam matching at mesh build: each normal is blended with those of the connected body pieces within 8 units, only
  if they are less than 90 degrees apart.
  - Measured offline on `DARCI1.all` and `rthug.all` (bind pose): nearest vertices of connected pieces are mostly
    1-7 units apart. Typical angle between their normals went from about 60 to 25-35 degrees at elbows, wrists,
    waist and knees. Head/neck improves little (Darci 57 to 46, thugs 92 to 91): left for #44.
  - Tried a stricter limit (75 degrees): hips and feet stopped improving.
- Checked by rendering Darci's bind-pose mesh off-screen with both shader variants (flat grey-brown texture, warm and
  night light): both compile and link; highlight on the lit side, thin edge; mean brightness 92 -> 104 and 55 -> 62.
- Release build passes. Not tested: the game itself, FPS, burning and tinted characters, daylight.
- A copy of the build before this change: `~/Pictures/OpenChaos-136-baseline/OpenChaos-baseline-build`.

## 2026-12-21 — first look in the game

- The user sees the smooth lighting in the game. Still open from "How to verify": FPS on/off, Gun Hunt (night), crowd,
  daylight, and that the setting switched off looks as before.

## 2026-12-21 — closed

- Closed with the user's agreement. The checks still open (listed above, plus burning and tinted characters) moved to
  step 6 of plan [#136](../../active/tasks/136-plan-better-looking-characters.md).
