# Resource formats — Urban Chaos

Resources: `original_game/fallen/Debug/` (Steam version, working).
Loading: `fallen/Source/io.cpp`, `fallen/Source/Level.cpp`, `fallen/Headers/io.h`

## Resource folder structure

```
Debug/
├── levels/        — mission scripts (.ucm — EWAY Mission Data, NOT MuckyBasic!)
├── data/          — level maps (.iam), animations (.all), lighting (Lighting/*.lgt)
├── data/Lighting/ — lighting files (.lgt) — point lights + level ambient
├── Meshes/        — 3D models (.SEX sources, .IMP/.MOJ compiled)
├── Textures/      — textures (.TGA, 32-bit RGBA)
├── clumps/        — level texture archives (.TXC)
├── server/prims/  — static world prims (.prm — lamps, tanks, bins, ~265 types)
├── data/sfx/      — WAV sounds: Ambience/, Footsteps/, General/, music01-08/
├── talk2/         — dialogue (WAV)
├── text/          — UI strings (TXT)
├── bink/          — Bink video (.bik)
├── stars/         — sky textures
└── config.ini     — game config
```

## Detailed format documentation

| Format | File |
|--------|------|
| Level maps (.iam) | [map_format.md](map_format.md) |
| 3D models (.IMP, .MOJ, .SEX, .TXC) + prims (.prm) | [model_format.md](model_format.md) |
| Animations (.all, embedded in models) | [animation_format.md](animation_format.md) |
| Textures (.TGA, .TXC) | [texture_format.md](texture_format.md) |
| Sound (.WAV, music modes) | [audio_format.md](audio_format.md) |
| Lighting (.lgt) | [lighting_format.md](lighting_format.md) |
| Mission scripts (.ucm — EventPoint format) | format described in the original code (`original_game/fallen/Source/eway.cpp`); KB removed |
| Mission Script (.sty — list of missions and districts) | [mission_script_format.md](mission_script_format.md) |
| Config (config.ini) | see `original_game/` code; KB removed |

## Loader priority in the new version

| Priority | Format | Difficulty |
|-----------|--------|-----------|
| 1 | Textures (.TGA) | Low — standard format |
| 2 | Text strings | Low |
| 3 | Config (config.ini) | Low |
| 4 | Level maps (.iam) | High — PAP_Hi + SuperMap |
| 5 | 3D models (.IMP, .MOJ, .prm) | Medium |
| 6 | Animations (.all) | Medium — pointer fixup |
| 7 | Sound (.WAV) | Low |
| 8 | Lighting (.lgt) | Low |
| 9 | Mission scripts (.ucm) | High — EventPoint → EWAY translation |
