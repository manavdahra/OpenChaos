# Lighting file format — Urban Chaos (.lgt)

**Location:** `original_game/fallen/Debug/data/Lighting/*.lgt`
**Loading function:** `fallen/Source/night.cpp::NIGHT_load_ed_file()`
**ED_Light structure:** `fallen/Ledit/Headers/ed.h`

---

## Purpose

`.lgt` files = pre-placed dynamic light sources for a level.
Created in the lighting editor (Ledit). Loaded at the start of each mission.

---

## Binary format

```
[4 bytes] SLONG sizeof_ed_light  — size of struct ED_Light (compatibility check)
                                    High UWORD = version (0 = old, 1+ = new)
                                    Low UWORD = sizeof(ED_Light)
[4 bytes] SLONG ed_max_lights    — number of ED_Light records in the file
[4 bytes] SLONG sizeof_night_colour — size of struct NIGHT_Colour (check)

[ed_max_lights * sizeof(ED_Light)] ED_Light[]  — array of light sources

[4 bytes] SLONG ed_light_free    — number of unused slots (ignored on load)

── Global level lighting ──
[4 bytes] ULONG flag             — NIGHT_FLAG_* bit flags (day/night, etc.)
[4 bytes] ULONG amb_d3d_colour   — ambient color in D3D format (ARGB packed)
[4 bytes] ULONG amb_d3d_specular — specular in D3D format
[4 bytes] ULONG amb_red          — ambient red (0-100, scaled ×820>>8 = ×3.2)
[4 bytes] ULONG amb_green        — ambient green
[4 bytes] ULONG amb_blue         — ambient blue
[1 byte]  SBYTE lampost_red      — street lamp color (red)
[1 byte]  SBYTE lampost_green    — street lamp color (green)
[1 byte]  SBYTE lampost_blue     — street lamp color (blue)
[1 byte]  UBYTE padding          — alignment
[4 bytes] SLONG lampost_radius   — street lamp radius (world units)
[sizeof(NIGHT_Colour)] sky_colour — sky color (3 bytes: red, green, blue, range 0-63)
```

---

## ED_Light structure (20 bytes)

```c
// fallen/Ledit/Headers/ed.h
typedef struct
{
    UBYTE range;    // radius of influence of the source (world units / scale)
    SBYTE red;      // red component (signed, -128..127)
    SBYTE green;    // green
    SBYTE blue;     // blue
    UBYTE next;     // linked list: next light in the slot (editor)
    UBYTE used;     // 1 = active source, 0 = empty slot
    UBYTE flags;    // LIGHT_FLAGS_INSIDE (1) = only inside buildings
    UBYTE padding;  // (was a UWORD, changed to a UBYTE)
    SLONG x;        // position X in world units (offset 8, 4-byte aligned)
    SLONG y;        // position Y
    SLONG z;        // position Z
} ED_Light;
// sizeof = 8 (8 one-byte fields) + 12 (SLONG×3) = 20 bytes
```

**Important:** `sizeof(ED_Light)` = **20 bytes** (8 one-byte fields + 3×SLONG).
The file checks compatibility: if `sizeof_ed_light != sizeof(ED_Light)` → loading is aborted.

---

## NIGHT_Colour (PC platform = 3 bytes)

```c
// fallen/Headers/Night.h
typedef struct {
    UBYTE red;    // 0..63 (NIGHT_MAX_BRIGHT = 64)
    UBYTE green;  // 0..63
    UBYTE blue;   // 0..63
} NIGHT_Colour;   // sizeof = 3 bytes on PC
```

Range 0–63 (not 0–255).

---

## What is loaded from .lgt

After loading, NIGHT_load_ed_file() sets the globals:
- `NIGHT_flag` — determines the lighting mode (day/night, rain)
- `NIGHT_sky_colour` — sky color for rendering
- `NIGHT_lampost_radius` / `NIGHT_lampost_red/green/blue` — street lamp parameters
- NIGHT_ambient() — normalizes the ambient: `amb_red * 820 >> 8`
- NIGHT_slight_create() — creates the active static point lights

**Hard-coded lighting direction:**
`ambient_dir = (110, -148, -177)` — used everywhere in the code as a constant.
