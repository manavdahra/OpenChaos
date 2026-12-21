# 134 — Mission starts with the camera behind the character

- Status: 🟡 done, awaiting verification
- Area: camera
- Tags: feature
- Created: 2026-12-21
- Original: [original-prompts/134-mission-start-camera-behind-character.md](../original-prompts/134-mission-start-camera-behind-character.md)
- Related: —

## Description
The original starts in front of the character and swings round behind. With the mouse there is no automatic swing, so the player was left facing the character. The camera now starts behind, on both mouse and gamepad.

## Important notes
- Only mission start changed. Warehouse exits and scripted player switches keep the original front start.
- Trade-off accepted by the user: the opening swing is gone on the gamepad too.

## How to verify
1. Start any mission with mouse and keyboard, without touching the mouse. Expected: the camera is behind the character, looking the way they face.
2. Repeat with a gamepad. Expected: the same, with no swing.
3. Start a mission that opens with a cutscene. Expected: the cutscene is unchanged and play begins behind the character.
