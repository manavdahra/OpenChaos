# Audio formats — Urban Chaos

**Location:** `original_game/fallen/Debug/data/sfx/`, `original_game/fallen/Debug/talk2/`
**Engine:** Miles Sound System (MSS32) — `mss32.dll` / `mss32.lib`
**Headers:** `fallen/Headers/Sound.h`, `fallen/Source/Sound.cpp`, `fallen/Source/music.cpp`

---

## Sound effects (SFX)

### File format
- **WAV** — standard format, PCM 16-bit, mono or stereo
- Sample rate: usually 22050 Hz or 44100 Hz

### Location
```
data/sfx/1622/
├── Ambience/      — background sounds (wind, birds, city noise)
├── Footsteps/     — footsteps on different surfaces
├── General/       — general SFX (shots, hits, explosions, etc.)
├── music01/       — music tracks, variant 1
├── music02/       — variant 2
│   ...
└── music08/       — variant 8
```

### Inside each music0N folder:
```
musik0N/
├── Crawl/         — quiet/stealth music
├── Driving1/      — driving (variant 1)
├── Driving2/      — driving (variant 2)
├── DrivingStart/  — engine start
├── Fight1/        — fight (variant 1)
├── Fight2/        — fight (variant 2)
├── Sprint1/       — sprint/chase (variant 1)
└── Sprint2/       — sprint/chase (variant 2)
```

---

## Dialogue

### Format
- **WAV** — PCM 16-bit, mono

### Location and naming
```
talk2/
├── {LevelName}.ucm{EventIndex}.wav    — a line from a mission event
│   Example: AWOL1.ucm12.wav
├── {CharacterType}{Index}.wav          — a character line
│   Example: POLICEM10.wav, DARCI5.wav
└── ...
```

---

## Music system (14 modes)

Music switches dynamically depending on the player's actions.

Key functions (`music.cpp`):
```c
MUSIC_set_mode(mode)    // set the mode (0–13)
MUSIC_update()          // called every tick, smooth transitions
```

---

## Miles Sound System (MSS32)

MSS32 — a proprietary library (RAD Game Tools).
- 3D positional sound (HRTF)
- Streaming music playback
- Mixing many channels

---

## Sound IDs (sound_id.h)

All sounds are addressed by numeric IDs:
```c
// sound_id.h — some examples
#define S_ZIPWIRE   113    // zipwire sliding sound
// ... (hundreds of other IDs)
```
