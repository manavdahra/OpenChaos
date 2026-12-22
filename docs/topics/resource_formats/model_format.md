# 3D model formats — Urban Chaos

**Location:** `original_game/fallen/Debug/Meshes/`
**Key loading files:** `fallen/Source/io.cpp`, `fallen/DDEngine/Source/mesh.cpp`

---

## .SEX — source text format

ASCII text, exported from 3DS MAX. Used in the editor, not in the game directly.

```
# comment
Version: 3.14

Triangle mesh: {MeshName}
    Pivot: (x, y, z)
    Matrix: (m00, m01, m02, m10, m11, m12, m20, m21, m22)   — 3×3 matrix
    Material: DiffuseRGB (r,g,b), shininess 0.25, ...
    Vertex: (x, y, z)
    Texture Vertex: (u, v)
    Face: v1, v2, v3 [, v4]   — triangle or quad
```

Not used in the game — only a source for the model compiler.

---

## .IMP — compiled binary format

**Loading function:** `io.cpp` (the exact function is still to be found)

```
[4 bytes]  SLONG version = 1
[4 bytes]  SLONG mesh_count            — number of meshes

For each mesh:
  [C string]  name                     — mesh name (null-terminated)

  For each material:
    [2 bytes]  UWORD vertex_count
    [2 bytes]  UWORD face_count
    [6 bytes]  UWORD index_start, index_end, index3   — index ranges
    [float×6]  AABB bounding box (min/max over X,Y,Z)
    [float×3]  Diffuse RGB (values 0.0–0.5)
    [float]    shininess
    [float]    shinstr                  — specular strength
    [1 byte]   UBYTE flags             — single-sided, filtered alpha, etc.
    [64 bytes] char diffuse_texture[]  — path to the diffuse texture
    [64 bytes] char bump_map[]         — path to the bump map

  Vertices:
    struct Vertex { float x, y, z; float u, v; };

  Faces:
    UWORD indices[]                    — indexed triangles
```

---

## .MOJ — compiled hierarchical objects (multi-prim)

**Loading function:** `io.cpp::load_a_multi_prim()`

The engine's main working format. Contains hierarchical objects — cars, characters, environment elements. Prim = a separate primitive (a mesh with a material).

### Key structures

```c
struct PrimPoint {         // vertex — 6 bytes (SWORD, not SLONG!)
    SWORD X, Y, Z;         // 2 bytes each — local coordinates
};
// IMPORTANT: SWORD (int16), not SLONG (int32)!

struct PrimFace3 {         // triangle polygon
    UWORD Points[3];       // vertex indices
    UWORD material;        // material/texture index
};

struct PrimFace4 {         // quad polygon
    UWORD Points[4];       // vertex indices
    UWORD texture;         // texture index
    UWORD flags;           // double-sided, transparent, etc.
};
```

### Object hierarchy

A .MOJ file contains a tree of primitives with transforms (offset/rotation matrices).
Used for:
- Cars (body + wheels — separate prims linked hierarchically)
- Characters (body segments for vertex morphing animation)
- Environment elements (composite objects)

---

## .TXC — level texture archives

**Location:** `original_game/fallen/Debug/clumps/`

A binary archive of textures specific to a particular level (not global ones).
TGA → internal format when packed.
Header: starts with a 4-byte value (probably the texture count or the size).

The full structure needs further analysis.

---

## .PRM — static world prims

**Location:** `server/prims/nprim###.prm` (new format) or `server/prims/prim###.prm` (old)
**Loading function:** `io.cpp::load_prim_object(prim)`
**Number of types:** 1–265 (indices into prim_objects[])

A prim = a static 3D world object: lamp, bin, sign, barrel, fence, tree, etc.

### .PRM binary format (new, nprim###.prm)

```
[2 bytes]  UWORD save_type             — version (PRIM_START_SAVE_TYPE=5793 + offset)
[32 bytes] char  name[]                — object name (null-padded)
[sizeof(PrimObject)] PrimObject        — header: index ranges

[num_points * sizeof(PrimPoint)] PrimPoint[]    — vertices
[num_faces3 * sizeof(PrimFace3)] PrimFace3[]    — triangle polygons
[num_faces4 * sizeof(PrimFace4)] PrimFace4[]    — quad polygons
```

### PrimObject structure (16 bytes)

```c
// fallen/Editor/Headers/Prim.h
struct PrimObject {
    UWORD StartPoint;   // first index into prim_points[] (file-relative)
    UWORD EndPoint;     // last+1 → num_points = EndPoint - StartPoint
    UWORD StartFace4;   // range of quads in prim_faces4[]
    UWORD EndFace4;
    SWORD StartFace3;   // range of tris in prim_faces3[]
    SWORD EndFace3;
    UBYTE coltype;      // collision type
    UBYTE damage;       // how it reacts to being hit
    UBYTE shadowtype;   // shadow type
    UBYTE flag;         // extra flags
};
// sizeof = UWORD×4(8b) + SWORD×2(4b) + UBYTE×4(4b) = 16 bytes
// Note: SWORD StartFace3/EndFace3 (signed — negative = no triangles)
```

After loading: the Points[j] indices in the face structures are shifted from file-relative
to the global-array offset: `Points[j] += next_prim_point - po->StartPoint`.

### PrimPoint structure (6 bytes)

```c
struct PrimPoint {
    SWORD X, Y, Z;   // SWORD (int16)! NOT SLONG (int32)!
};
// Old format (OldPrimPoint): SLONG X,Y,Z = 12 bytes — determined by save_type
```

**Critical:** with save_type == PRIM_START_SAVE_TYPE+1 → SWORD (6 bytes),
otherwise → OldPrimPoint (SLONG, 12 bytes). All Steam resources use the new format.

### PrimFace3 structure (PC, 28 bytes)

```c
struct PrimFace3 {
    UBYTE TexturePage;  // texture page index
    UBYTE DrawFlags;    // render flags
    UWORD Points[3];    // vertex indices (global, after fixup)
    UBYTE UV[3][2];     // UV coordinates (each 0-255)
    SWORD Bright[3];    // vertex brightness (used for people)
    SWORD ThingIndex;   // Thing index for walkable faces
    UWORD Col2;         // (WALKABLE alias) walkable face index
    UWORD FaceFlags;    // FACE_FLAG_* (WALKABLE, ROOF, SHADOW, ENVMAP...)
    UBYTE Type;         // surface type
    SBYTE ID;
};
// sizeof = 1+1+6+6+6+2+2+2+1+1 = 28 bytes
```

### PrimFace4 structure (PC, 34 bytes)

```c
struct PrimFace4 {
    UBYTE TexturePage;
    UBYTE DrawFlags;
    UWORD Points[4];    // 4 vertex indices
    UBYTE UV[4][2];
    union {
        SWORD Bright[4];          // for people
        struct { UBYTE red, green, blue; } col;  // for buildings
    };
    SWORD ThingIndex;
    SWORD Col2;
    UWORD FaceFlags;    // FACE_FLAG_WALKABLE (1<<6) = walkable surface!
    UBYTE Type;
    SBYTE ID;
};
// sizeof = 1+1+8+8+8(union: max(SWORD×4=8, struct col=3)=8)+2+2+2+1+1 = 34 bytes
```

**FACE_FLAG_WALKABLE (1<<6)** — the key flag: exactly these PrimFace4 form the surfaces for
navigation, collisions and `find_face_for_this_pos()`.

### Known PRIM_OBJ_* constants

```c
#define PRIM_OBJ_LAMPPOST        1
#define PRIM_OBJ_TRAFFIC_LIGHT   2
#define PRIM_OBJ_PETROL_PUMP     4
#define PRIM_OBJ_BILLBOARD       7
// ...~265 types in total
```
