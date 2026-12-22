# Level map format — Urban Chaos (.iam)

**Extensions:** `.iam` (PC), `.pi`/`.pp` (PSX alternatives)
**Loading function:** `fallen/Source/io.cpp::load_game_map()`
**Headers:** `fallen/Headers/pap.h`, `fallen/Headers/io.h`
**Location:** `original_game/fallen/Debug/data/*.iam`

**Important:** map files = `.iam`, mission files = `.ucm` (levels/). These are different formats!

---

## Format versions (save_type)

| save_type | Meaning |
|-----------|----------|
| < 18 | PSX format — a different object layout (MapThingPSX) |
| >= 18 | PC format — LoadGameThing struct |
| > 23 | Before PAP_Hi: [4 bytes] ob_size (size of the OB struct); OB data is in the SuperMap, not here |
| >= 20 | After the SuperMap: [4 bytes] SLONG texture_set |
| >= 25 | psx_textures_xy data (PSX only — don't port) |
| >= 26 | Roof textures 128×128 × 2 bytes (PSX only — don't port) |

---

## Binary format (PC, save_type >= 18)

```
[4 bytes]  SLONG save_type              — file version (18..28 occur)

[if save_type > 23]:
  [4 bytes] SLONG ob_size              — size of the OB_Ob struct (compatibility check)

══ PAP_Hi: high resolution (128 × 128 cells) ══
struct PAP_Hi {         // 6 bytes per cell
    UWORD Texture;      // tile texture index
    UWORD Flags;        // bit flags (PAP_FLAG_*)
    SBYTE Alt;          // height: real height = Alt * 8
    SBYTE Height;       // not used in the final game
};
// Total: 128 × 128 × 6 = 98,304 bytes

[if PSX and save_type >= 26]:
  [4 bytes] ULONG check                 — must == sizeof(UWORD)*128*128
  [32768 bytes] UWORD WARE_roof_tex[128][128] — PSX roof textures (SKIP)
  [4 bytes] ULONG check2                — must == 666

══ Animated Prims ══
[2 bytes]  UWORD anim_prim_count        — number of animated prims in the level
[anim_prim_count * sizeof(LoadGameThing)] LoadGameThing[]
  — only records with TYPE=MAP_THING_TYPE_ANIM_PRIM
  — on read: load_anim_prim_object(IndexOther) + create_anim_prim()

══ OB (environment objects: lamps, tanks, etc.) ══
[if save_type < 23]:
  [4 bytes] SLONG OB_ob_upto            — number of OB objects
  [OB_ob_upto * sizeof(OB_Ob)] OB_ob[]  — object array
  [OB_SIZE*OB_SIZE * sizeof(OB_Mapwho)] OB_mapwho[]  — spatial hash
[if save_type >= 23]: OB data is at the end of the SuperMap section (see below)

══ SuperMap ══
// load_super_map(handle, save_type) — buildings, facets, interiors, walkables, OB
// Contents are described in the SuperMap section below

[if save_type >= 20]:
  [4 bytes] SLONG texture_set           — texture set (0–21)

[if save_type >= 25 and PSX]:
  [2*200*5 bytes] psx_textures_xy        — UV table for PSX (SKIP)
```

---

## LoadGameThing structure (PC, save_type >= 18)

```c
struct LoadGameThing {
    UWORD Type;          // MAP_THING_TYPE_* (object type)
    UWORD SubStype;      // subtype
    SLONG X, Y, Z;       // position in world units (fixed-point)
    ULONG Flags;         // object flags
    UWORD IndexOther;    // index of the linked resource (anim prim number)
    UWORD AngleX;        // rotation angle X
    UWORD AngleY;        // rotation angle Y
    UWORD AngleZ;        // rotation angle Z
    ULONG Dummy[4];      // reserved (16 bytes)
};
// sizeof = 2+2+4+4+4+4+2+2+2+2+16 = 44 bytes
```

---

## SuperMap binary format

Loaded by `load_super_map(handle, save_type)` in `supermap.cpp`.

```
[2 bytes] UWORD next_dbuilding         — number of buildings
[2 bytes] UWORD next_dfacet            — number of facets (outer walls)
[2 bytes] UWORD next_dstyle            — number of finishing styles

[if save_type >= 17]:
  [2 bytes] UWORD next_paint_mem       — bytes of custom textures
  [2 bytes] UWORD next_dstorey         — number of storeys (DStorey)

[next_dbuilding * sizeof(DBuilding)]   — array of buildings
[next_dfacet    * sizeof(DFacet)]      — array of facets (outer faces of buildings)
[next_dstyle    * sizeof(UWORD)]       — style table

[if save_type >= 17]:
  [next_paint_mem * sizeof(UBYTE)]     — custom texture data
  [next_dstorey   * sizeof(DStorey)]   — building storey data

[if save_type >= 21]:
  [sizeof(next_inside_storey)] UWORD   — number of interior storeys
  [sizeof(next_inside_stair)]  UWORD   — number of staircases
  [sizeof(next_inside_block)]  SLONG   — bytes of room maps
  [next_inside_storey * sizeof(InsideStorey)]  — building interiors
  [next_inside_stair  * sizeof(Staircase)]     — staircase links
  [next_inside_block  * sizeof(UBYTE)]         — room-id maps per mapsquare

[walkables data] — load_walkables(handle, save_type)

[if save_type >= 23]:
  [sizeof(OB_ob_upto)] SLONG           — number of OB objects
  [OB_ob_upto * sizeof(OB_Ob)]         — OB objects (lamps, tanks, bins)
  [OB_SIZE*OB_SIZE * sizeof(OB_Mapwho)] — spatial hash of OB objects
```

---

## PAP_Lo — low resolution map (32 × 32)

PAP_Lo is **not saved** to the file. It is built on load:
- `MapWho` — zeroed, filled in when Things are created
- `Walkable` — taken from PAP_Hi → supermap walkables
- `ColVectHead` — built from dfacets in load_super_map
- `water`, `Flag` — from PAP_Hi.Flags

---

## PAP_Hi flags

```c
#define PAP_FLAG_SHADOW_1      (1<<0)   // baked shadow, direction 1
#define PAP_FLAG_SHADOW_2      (1<<1)   // baked shadow, direction 2
#define PAP_FLAG_SHADOW_3      (1<<2)   // baked shadow, direction 3
#define PAP_FLAG_REFLECTIVE    (1<<3)   // reflective surface (puddles)
#define PAP_FLAG_HIDDEN        (1<<4)   // cell hidden from rendering
```

Shadows are baked on load in `shadow.cpp::SHADOW_do()`.
Shadow source direction: SHADOW_DIR_X=+147, Y=-148, Z=-147.

---

## Texture sets (texture_set 0–21)

Define the visual style of a level (city, snow, forest, port, etc.).
`TEXTURE_choose_set(texture_set)` in `texture.cpp` loads the right set.
