# Animation format — Urban Chaos

**There are no separate animation files.** Animations are embedded in the `.IMP`/`.MOJ` model files.
**Key files:** `fallen/Editor/Headers/Anim.h`, `fallen/Source/Anim.cpp`, `fallen/Source/animtmap.cpp`, `fallen/Source/morph.cpp`

---

## Animation system: Vertex Morphing

The original uses **vertex morphing** (not skeletal animation):
- No bones and no skins
- A character = a set of separate body-segment meshes
- Animation = interpolation of vertex positions between keyframes
- `DrawTween` — the intermediate state for rendering

---

## Data structures

### GameKeyFrameElement — a bone element in a frame

```c
// Editor/Headers/Anim.h
struct GameKeyFrameElement {
    struct CMatrix33 CMatrix;         // compressed 3×3 rotation matrix
    SWORD OffsetX, OffsetY, OffsetZ;  // offset from the parent element
    UWORD Next;                        // next element in the chain
    UWORD Parent;                      // parent element (hierarchy)
};
```

### GameKeyFrame — a keyframe

```c
struct GameKeyFrame {
    UBYTE XYZIndex;                    // index for fast lookup
    UBYTE TweenStep;                   // tween speed to the next frame
    SWORD Flags;                       // frame flags
    GameKeyFrameElement *FirstElement; // chain of elements (bones)
    GameKeyFrame *PrevFrame;           // previous frame in the animation
    GameKeyFrame *NextFrame;           // next frame in the animation
    GameFightCol *Fight;               // combat hitboxes (only on hit frames)
};
```

### DrawTween — full structure (drawtype.h)

```c
typedef struct {
    UBYTE TweakSpeed;        // playback speed (multiplier)
    SBYTE Locked;            // -1=unlocked, 0+=locked to a sub-object
    UBYTE FrameIndex;        // current frame in the sequence
    UBYTE QueuedFrameIndex;  // index of the queued frame

    SWORD Angle, AngleTo;    // current and target rotation angle
    SWORD Roll, DRoll;       // roll and delta-roll
    SWORD Tilt, TiltTo;      // tilt and target tilt

    SLONG CurrentAnim;       // ID of the current animation (ANIM_*)
    SLONG AnimTween;         // interpolation progress: 0→255 between frames
    SLONG TweenStage;        // legacy field (not used at runtime)

    GameKeyFrame *CurrentFrame;   // current pose
    GameKeyFrame *NextFrame;      // next frame (we interpolate toward it)
    GameKeyFrame *InterruptFrame; // not used at runtime
    GameKeyFrame *QueuedFrame;    // secondary queue for chaining animations

    GameKeyFrameChunk *TheChunk;  // the character's animation bank

    UBYTE Flags;    // DT_FLAG_* (rarely used)
    UBYTE Drawn;    // GAME_TURN of the last render
    UBYTE MeshID;   // mesh variant
    UBYTE PersonID; // texture/face variant (0-10)
} DrawTween;
```

**TweenStage** — legacy, obsolete; initialized to 0 and never updated.
**AnimTween** — the working field: 0→255+ over one transition between frames.

---

## Runtime: controlling animations

### tween_to_anim() vs set_anim() — the key difference

```c
// tween_to_anim() — smooth transition (doesn't interrupt the current one)
void tween_to_anim(Thing *p_person, SLONG anim) {
    // Sets NextFrame → smooth transition AFTER the current frame
    // AnimTween is NOT reset → continues from the current point
    p_person->Draw.Tweened->NextFrame = global_anim_array[AnimType][anim];
    p_person->Draw.Tweened->QueuedFrame = 0;
    p_person->Draw.Tweened->CurrentAnim = anim;
}

// set_anim() — immediate switch (interrupts the current one)
void set_anim(Thing *p_person, SLONG anim) {
    p_person->Draw.Tweened->AnimTween = 0;          // RESET progress
    p_person->Draw.Tweened->CurrentFrame = global_anim_array[AnimType][anim];
    p_person->Draw.Tweened->NextFrame = ...->NextFrame;
    p_person->Draw.Tweened->Locked = 0;             // REMOVE the lock
    p_person->Draw.Tweened->CurrentAnim = anim;
}
```

| Aspect | tween_to_anim() | set_anim() |
|--------|-----------------|------------|
| Switching | Smooth (queues it) | **Instant** |
| AnimTween | Not reset | **Reset to 0** |
| Locked | Respects it | **Removes it** |
| Used for | Walk→run, stance→hit | Getting hit, death, KO |

### Uninterruptible animations (FLAG_PERSON_LOCK_ANIM_CHANGE)

When the flag is set, `tween_to_anim()` defers the change via `locked_anim_change()`.
Animations that lock changes: ladder climbing, grappling, some combat ones.
`set_anim()` always removes the lock (`Locked = 0`).

### Animation update loop (every frame)

```
tween_step = (CurrentFrame->TweenStep << 1) * TICK_RATIO / (1 << TICK_SHIFT)
AnimTween += tween_step

while AnimTween >= 256:
    AnimTween -= 256
    // Rescale for the next frame:
    AnimTween = AnimTween * NextFrame->TweenStep / CurrentFrame->TweenStep
    CurrentFrame = NextFrame
    if QueuedFrame:               // Animation chain
        NextFrame = QueuedFrame
        QueuedFrame = 0
        return "anim_chained"
    elif NextFrame->NextFrame:
        NextFrame = NextFrame->NextFrame
    else:
        return "anim_ended"       // Animation finished, hold the last frame
```

### TweenStep — interpolation speed

- `TweenStep = 0`: instant transition (no tween)
- `TweenStep = 1-10`: fast (combat hits)
- `TweenStep = 20-50`: normal (walking, running)
- The higher it is, the slower the transition

### Chaining via QueuedFrame

`QueuedFrame` lets animations be linked: when the current one ends → `QueuedFrame` becomes `NextFrame`. Used for punch combo chains.

---

## .ALL file — binary format

Full documentation from `io.cpp::load_anim_system()` + `load_insert_game_chunk()`:

```
[4 bytes] SLONG save_type              — file version (2, 3, 4 or 5)

── Mesh section (.moj blocks) ──
[if save_type > 2]:
  [4 bytes] SLONG count                — number of .moj blocks (skin variants)
  [count × embedded .moj block]
[if save_type == 2]:
  [1 × embedded .moj block]

── Keyframe chunk section ──
[4 bytes] SLONG chunk_save_type        — chunk version (must be > 1)
[4 bytes] SLONG ElementCount          — number of body parts (15 for people)
[2 bytes] SWORD MaxPeopleTypes         — number of skin variants
[2 bytes] SWORD MaxAnimFrames          — total named animation slots
[4 bytes] SLONG MaxElements            — total GameKeyFrameElement records
[2 bytes] SWORD MaxKeyFrames           — total GameKeyFrame records
[2 bytes] SWORD MaxFightCols           — number of combat hitboxes
[MaxPeopleTypes * sizeof(BodyDef)] PeopleTypes[] — skin→body mapping
[2 bytes] UWORD check                  — must == 666

[4 bytes] ULONG addr1                  — runtime address of AnimKeyFrames (for pointer fixup)
[MaxKeyFrames * sizeof(GameKeyFrame)] AnimKeyFrames[]
[2 bytes] UWORD check                  — must == 666

[4 bytes] ULONG addr2                  — runtime address of Elements
[MaxElements * sizeof(GameKeyFrameElement)] TheElements[]
  — each: CMatrix33 (compressed 3×3 matrix) + SWORD OffsetX/Y/Z (6 bytes)
[2 bytes] UWORD check                  — must == 666

[MaxAnimFrames * sizeof(GameKeyFrame*)] AnimList[]
  — pointers (ULONG in the file), rebased via a_off on load
[2 bytes] UWORD check                  — must == 666

[4 bytes] ULONG addr3                  — runtime address of FightCols
[MaxFightCols * sizeof(GameFightCol)] FightCols[]
[2 bytes] UWORD check                  — must == 666
```

### Pointer fixup mechanism

GameKeyFrame::NextFrame/PrevFrame/FirstElement/Fight/AnimList in the file = the original runtime addresses
at save time. On load, offsets are computed and all pointers are rebased:
```
a_off  = new_AnimKeyFrames_ptr - addr1
ae_off = new_TheElements_ptr   - addr2
af_off = new_FightCols_ptr     - addr3
```
`save_type > 4`: `convert_keyframe_to_pointer()` does this more cleanly.

### Embedded .moj block in an .all file

Identical to a standalone .moj, but read from an already open handle:
```
[4 bytes] SLONG save_type
[2 bytes] UWORD so  (start prim_object index)
[2 bytes] UWORD eo  (end prim_object index = so + count)
[(eo-so) × read_a_prim()] — each prim = PrimObject header + PrimPoints + PrimFaces
```

### Use of the type parameter

- `type=0` → load all skin variants (creatures, world objects)
- `type=1` → person.all: Darci always, the others only if not in the `DONT_load` bitmask
- `type=2` → thug.all: selectively by character class (cop, rasta, MIB, mechanic, tramp)

---

## Loading animations

```c
// Anim.cpp
load_anim_system(GameKeyFrameChunk *chunk, CBYTE *name)
append_anim_system(chunk, name, start_index, flags)  // add extra animations
```

**global_anim_array[4][450]** — the main index:
- `[AnimType]` = 0 (DARCI), 1 (ROPER/hero), 2 (ROPER2), 3 (CIV)
- `[AnimID]` = index of the ANIM_* constant

Source files:
- `data\darci1.all` → ANIM_TYPE_DARCI
- `data\hero.all` → ANIM_TYPE_ROPER
- `data\bossprtg.all` → ANIM_TYPE_CIV
- Additions: `police1.all` (+ index 200 for ROPER), `newciv.all` (CIV_M_START for CIV)

---

## Animation constants (animate.h)

Named constants for each animation:

```c
// animate.h, lines 688–740+
#define ANIM_IDLE               0
#define ANIM_WALK               1
#define ANIM_RUN                2
// ... (52+ ACTION_* + 250+ ANIM_* constants)

// Zipwire-specific:
#define ANIM_WIRE_SLIDE_PULLUP  246
#define ANIM_WIRE_SLIDE_HANG    247
#define ANIM_HAND_OVER_HAND     37
#define ANIM_DEATH_SLIDE        68

// Grappling hook (never shipped):
#define ANIM_GRAPPLING_HOOK_PICKUP  140
#define ANIM_GRAPPLING_HOOK_WINDUP  137
#define ANIM_GRAPPLING_HOOK_RELEASE 138
```

---

## Storage in files

Animations are physically stored inside PrimObject structures in `.IMP`/`.MOJ` files. When a model is loaded, the animations are extracted and stored in the AnimBank system for the specific character.
