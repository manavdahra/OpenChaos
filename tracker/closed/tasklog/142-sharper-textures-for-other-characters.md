# 142 — Sharper textures for characters other than Darci (log)

Task: [../tasks/142-sharper-textures-for-other-characters.md](../tasks/142-sharper-textures-for-other-characters.md)

## 2026-12-21 — police officer, not yet seen in the game

- Model 4 of `RTHUG.all` (`police1.all` holds the same body). Ten pictures in `people2/`: 058, 059 (face, head), 080 (boots),
  101 (belt), 102, 103 (legs), 104 (back), 105 (front), 106 (sleeves, cap), 107 (hands). The same in all 34 clumps.
- Also used by others: boots 080 by one thug (model 6) and the trainer; they get the sharper boots too.
- Same method as Darci's (#138): Real-ESRGAN 4x, colours corrected to the original. 32x32 became 128x128, 64x64 became
  256x256 (the maximum).
- `x4plus` for clothes; `animevideov3` for boots and hands, where `x4plus` invents cracks; face and head 65% `animevideov3`
  and 35% `x4plus`, which alone looks far angrier.
- "POLICE" on the back is redrawn by script in its original place and colour: both upscalers left blobby letters.
- Checked on the model outside the game only.

## 2026-12-21 — scripts in the repository, move to another computer

- Added `tools/character_textures/`. Run from scratch with the upscaler: all 10 files identical to the installed ones.
- To find the pages of another character: the rule is in the [log of #138](../../closed/tasklog/138-sharper-character-textures.md).
- Not in the repository: textures, pictures, the offline 3D preview.

## 2026-12-21 — police officer checked, thugs done

- The user's screenshots in the park: "POLICE", belt, badge, zip and sleeves clearly sharper; face the same. Gloves and
  boots change little (32x32 originals).
- Script generalised to `characters.py` (gives the officer's files byte for byte as before).
- Thug file `RTHUG.all`, models 0-3 and 5-7: 90 pictures in `people/` and `people2/`, all 32x32, the same in every mission.
  Left out: two flat-colour pictures and `people/tex076` (transparent parts; a 24-bit file would lose them).
- `x4plus` drew cracks across the biker's chest and an invented knit on the worker's shirt: those four chest pictures use
  `animevideov3`. Checked on the models outside the game only.

## 2026-12-21 — civilians

- `newciv.all` (man) and `newcivf.all` (woman): one body each. Each civilian gets one of four colour schemes
  (`pcom_colour`, `figure.cpp`): scheme 1 uses `people2/tex108`-`118`; schemes 2-4 use the 30 pictures of `people3/`
  (`crotch1.tga` ...), through `alt_texture[]`. Thug jackets also change picture by skill (`jacket_lookup`): all those
  pictures were already in the thug set.
- `people3/` is loaded by name in `TEXTURE_load_needed`, not through `TEXTURE_load_page`, so the enhanced folder is not
  looked at there yet.
- 46 pictures, none transparent, the same in every mission. Gains are smaller than on the thugs: plain clothes. Clearer:
  the man's tie, shirt, pocket and face; the woman's jacket seam, buttons, buckle and face.
- The user: "if the gain is not high, then there is no point doing this change". No game change; the 30 `people3`
  pictures were removed from the game folders and the script (still in the civilian backup zip). Scheme 1 stays.
- The user checked the thugs in the game: "they look much clearer now".

## 2026-12-21 — main characters

- `roper.all`, `roper2.all`, `banesuit.all`, `trainer.all`: 35 pictures in `people/` and `people2/`, the same in every
  clump where they exist. The trainer's and Bane's pictures are only in some clumps, so the script now reads all clumps.
  Left out: one flat-colour picture and three with transparent parts.
- First try, checked on the models outside the game: Bane and the trainer good. Roper's face looked angrier,
  `x4plus` drew a white squiggle on his red bag and turned the knitted shirt of his second look into diagonal stripes.
- Fix: six of Roper's pictures (bag, shirt, three plain cloth pictures) use `animevideov3`; his head uses a new
  "gentle face" mix, 60% `animevideov3` and 40% the original enlarged smoothly. One picture needed extra colour-fix
  rounds to keep its average colour.
- Installed in `original_game_resources/enhanced/` and the Release build; backup `OpenChaos-142-main-textures.zip`.

## 2026-12-21 — in-game check, closed
- The user checked in the game: a civilian in the brown suit (colour scheme 1) — tie, buttons, handkerchief and face
  clear; Roper from the front and the back — same expression, no white squiggle on the bag (the faint lighter curve on
  it is in the original too), the knitted shirt without stripes.
- Closed on the user's word.
