# Texture format — Urban Chaos

**Location:** `original_game/fallen/Debug/Textures/`, `original_game/fallen/Debug/clumps/`
**Loading functions:** `fallen/DDEngine/Source/texture.cpp`, `fallen/DDLibrary/D3DTexture.cpp`
**Headers:** `fallen/DDEngine/Headers/texture.h`

---

## .TGA — the main texture format

**Standard:** Targa Image Format (TGA)

### Characteristics
| Parameter | Value |
|----------|---------|
| Color | 32-bit RGBA or 24-bit RGB |
| Sizes | 512×512, 256×256, 128×128, 64×64, 32×32 pixels (powers of two) |
| Mipmapping | Computed on load, **not stored** in the file |
| Compression | None (uncompressed TGA) |

### Location
```
Debug/Textures/
├── *.tga       — global textures (characters, objects, UI)
└── ...
```

---

## .TXC — level texture archives (FileClump)

**Location:** `Debug/clumps/`
**Naming:** `<level_name>.txc` (e.g. `level1.txc` from the name `level1.iam`)
**Implementation:** `DDLibrary/Source/FileClump.cpp`, `DDLibrary/Source/Tga.cpp`

A binary archive of a level's textures — pre-baked from TGA files for fast loading. Created on the first run (if `TEXTURE_create_clump=1`), then used read-only.

### FileClump binary layout (.txc)

```
[4 bytes]  ULONG MaxID — number of slots (= TEXTURE_MAX_TEXTURES + 64*8 ≈ ~600+)
[MaxID * sizeof(size_t)] Offsets[] — offset of each entry in the file (0 = empty)
[MaxID * sizeof(size_t)] Lengths[] — length in bytes of each entry (0 = empty)
[data blob] compressed texture data at the corresponding offsets
```

⚠️ **PROBLEM:** `sizeof(size_t)` depends on the platform (4 bytes on 32-bit, 8 bytes on 64-bit). Files created on 32-bit are not portable for 64-bit parsing.

### Binary layout of each entry (before/after WriteSquished)

**Uncompressed:** a plain UWORD array:
```
[2 bytes] UWORD contains_alpha (0 or 1)
[2 bytes] UWORD width
[2 bytes] UWORD height
[width * height * 2 bytes] pixels:
  - contains_alpha=1: RGBA 4:4:4:4 in a UWORD (bits 3..0=B, 7..4=G, 11..8=R, 15..12=A)
  - contains_alpha=0: RGB 5:6:5 in a UWORD (bits 4..0=B, 10..5=G, 15..11=R)
```

**Compressed (WriteSquished):** palette + bit encoding:
```
[2 bytes] 0xFFFF — compressed format marker
[2 bytes] contains_alpha
[2 bytes] width
[2 bytes] height
[2 bytes] UWORD total — number of unique pixels in the palette
[total * 2 bytes] palette[] — unique UWORD pixel values
[bit-stream] palette indices (bits=ceil(log2(total)) bits per pixel, MSB first)
```

Compression is applied only if it reduces the size.

### Loading in the game

- `TEXTURE_initialise_clumping()` → `OpenTGAClump(filename, maxid, readonly=true)`
- `TGA_load(file, ..., id)` → if the clump is open: `TGA_read_compressed(id)` → `ReadSquished(id)` → decoding → returns RGBA pixels
- `IndividualTextures=false` → read from the clump; `true` → read individual TGA files (editor/debug mode)


---

## .TMA — tile texture tables (style.tma / instyle.tma)

**Location:** `Debug/Textures/world*/`
**Loading functions:** `fallen/Source/io.cpp` — `load_texture_styles()`, `load_texture_instyles()`

Not .txc! This is a separate format — a style→texture mapping table for building and city tiles.

### style.tma — city tile table

200 tile styles × 5 slots = UV/Page data for building surfaces.

**Binary layout (save_type >= 5 — the current format):**
```
[4 bytes] SLONG save_type
// if save_type 2..3: TXextrainfo block — skipped with a seek
[2 bytes] UWORD = 200  (number of styles)
[2 bytes] UWORD = 5    (slots per style)
[200 * 5 * 4 bytes] textures_xy[200][5] — TXTY:
  struct TXTY { UBYTE Page; UBYTE Tx; UBYTE Ty; UBYTE Flip; }
  Page = texture atlas (page) index
  Tx/Ty = tile coordinates within the page
  Flip = texture rotation/mirror flags
[2 bytes] UWORD = 200
[2 bytes] UWORD = 21   (style name length in characters)
[200 * 21 bytes] texture_style_names[200][21] — names (editor only; skipped with a seek in the game)
[2 bytes] UWORD = 200
[2 bytes] UWORD = 5    (slots per style)
[200 * 5 * 1 byte] textures_flags[200][5] — polygon type:
  POLY_GT = Gouraud+Textured, POLY_FT = Flat+Textured
```

**Slots (5 per style):**
Correspond to the 5 surfaces of a city tile (roof, walls on 4 sides, or similar).

### instyle.tma — interior texture table

```
[4 bytes] SLONG save_type
[2 bytes] UWORD count_x
[2 bytes] UWORD count_y
[count_x * count_y * 1 byte] inside_tex[count_x][count_y] — interior style indices
[2 bytes] UWORD name_x
[2 bytes] UWORD name_y
[name_x * name_y bytes] inside_names[][] — text names (editor only)
```

### How they are used

Both .tma files must be parsed to display city tiles correctly.
TXTY stores **tile indices** (Page, Tx, Ty, Flip — all UBYTE), not UV coordinates. The final UVs are computed at runtime from the tile indices and the page size.
DXTXTY (the DirectX version) stores only Page (UWORD) and Flip (UWORD) — without Tx/Ty.

---

## Texture page structure (page layout)

**`TEXTURE_MAX_TEXTURES = 22*64 + 160 = 1568`** — total page slots.

| Range | Count | Purpose |
|----------|--------|-----------|
| 0..255 (4×64) | 256 | World textures (world0..world3) |
| 256..511 (4×64) | 256 | Shared textures |
| 512..575 (1×64) | 64 | Interior textures |
| 576..703 (2×64) | 128 | People textures |
| 704..1151 (7×64) | 448 | Prims/static mesh textures |
| 1152..1407 (4×64) | 256 | People2 textures |
| 1408..1567 (160) | 160 | Special effects (snow, explosions, faces, fog) |
| 1568..1759 (+192) | 192 | Crinkle/normal-map data for world pages |

**Texture directories:**
```
textures/world0/    — tex000.tga, tex000hi.tga, tex000to.tga, sex000hi.sex (crinkle)
textures/shared/
textures/inside/
textures/people/
textures/prims/
textures/people2/
clumps/             — level1.txc, level2.txc, ...
```

**Resolution** — 3 variants (the engine tries them in decreasing quality):
1. `tex%03dto.tga` — 128×128 (super-res)
2. `tex%03dhi.tga` — 64×64 (hi-res, preferred on PC)
3. `tex%03d.tga` — 32×32 (low)

**Crinkle data** (`TEXTURE_crinkle[page]`):
- Stored separately at ID = `TEXTURE_MAX_TEXTURES + page`
- Loaded via `CRINKLE_load()` from `.sex` files
- Normal-map effect (bump textures for city tiles)

**2-pass pages** (`POLY_PAGE_FLAG_2PASS`):
- Page N is drawn in 2 passes
- Pass 1: page N (color)
- Pass 2: page N+1 (illumination/glow mask)

---

## Texture sets (texture_set)

```c
// texture.cpp
TEXTURE_choose_set(SLONG texture_set)   // picks a set by ID (0–21)
```

- 22 sets (0–21), each defines the visual style of a level
- Different sets: city asphalt, snow, forest, industrial zone, port, etc.
- `texture_set` is loaded from the map file (field present when save_type >= 20)

---

## Loading in D3D (original)

```c
// D3DTexture.cpp — loading and managing textures in DirectX
// TEX_EMBED flag (active in Release and Debug) — embedding textures
```

- Textures are created as D3D Texture objects
- Mipmapping is generated on the CPU at load time
- `TEX_EMBED` — textures are embedded in memory (not reloaded from disk)
