# Sharper character textures

Scripts that make the optional textures for `video.enhanced_characters` from your own copy of the game (tasks
[#138](../../tracker/closed/tasks/138-sharper-character-textures.md) and
[#142](../../tracker/active/tasks/142-sharper-textures-for-other-characters.md)). Done here: the police officer.

**Never commit the pictures or textures**, only the scripts: they are derived from the original game art.

Needs Python 3 with `numpy`, and the Real-ESRGAN v0.2.5.0 command-line build (`realesrgan-ncnn-vulkan`; SHA-256 of the
macOS zip: `e0ad05580abfeb25f8d8fb55aaf7bedf552c375b5b4d9bd3c8d59764d2cc333a`).

`GAME` is the folder with the game's `clumps/`, `WORK` a new folder outside the repository, `ESR` the unpacked upscaler.

```sh
python3 police.py prepare GAME WORK
for m in realesrgan-x4plus realesr-animevideov3; do
  ESR/realesrgan-ncnn-vulkan -i WORK/in -o WORK/out/$m -n $m -s 4 -m ESR/models
done
python3 police.py build GAME WORK
```

Copy `WORK/people2/*.tga` to `original_game_resources/enhanced/people2/` and run `make copy-resources`.
Then set `enhanced_characters` to `true` in the `video` section of `OpenChaos.config.json` and restart the game.
