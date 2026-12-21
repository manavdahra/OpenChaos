# Sharper character textures

Scripts that make the optional textures for `video.enhanced_characters` from your own copy of the game (tasks
[#138](../../tracker/closed/tasks/138-sharper-character-textures.md) and
[#142](../../tracker/closed/tasks/142-sharper-textures-for-other-characters.md)). Done here: the police officer, the seven other people of the thug file, the common civilians and the main characters: Roper in both looks, Bane in his suit and the combat trainer (`characters.py` lists their pictures).

**Never commit the pictures or textures**, only the scripts: they are derived from the original game art.

Needs Python 3 with `numpy`, and the Real-ESRGAN v0.2.5.0 command-line build (`realesrgan-ncnn-vulkan`; SHA-256 of the
macOS zip: `e0ad05580abfeb25f8d8fb55aaf7bedf552c375b5b4d9bd3c8d59764d2cc333a`).

`GAME` is the folder with the game's `clumps/`, `WORK` a new folder outside the repository, `ESR` the unpacked upscaler.

```sh
python3 characters.py prepare police GAME WORK      # or: thugs, civilians, main
for m in realesrgan-x4plus realesr-animevideov3; do
  ESR/realesrgan-ncnn-vulkan -i WORK/in -o WORK/out/$m -n $m -s 4 -m ESR/models
done
python3 characters.py build police GAME WORK
```

Copy `WORK/people/` and `WORK/people2/` into `original_game_resources/enhanced/` and run `make copy-resources`.

**Civilians:** only colour scheme 1 of 4. Schemes 2-4 come from `people3/`, which the game loads by name and does not
replace; the user decided the gain is too small for a game change (task #142).

**A new character:** find its pictures (the rule is in the [log of #138](../../tracker/closed/tasklog/138-sharper-character-textures.md)),
add them to `CHARACTERS`, then look at the result on the model before using it: some pictures need the softer model.
Then set `enhanced_characters` to `true` in the `video` section of `OpenChaos.config.json` and restart the game.
