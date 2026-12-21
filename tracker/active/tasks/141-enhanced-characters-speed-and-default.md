# 141 — Enhanced characters: speed on weak hardware, on or off by default

- Status: 🔵 open
- Area: render
- Tags: feature
- Created: 2026-12-21
- Related: plan [#136](../../closed/tasks/136-plan-better-looking-characters.md) and its [log](../../closed/tasklog/136-plan-better-looking-characters.md) (baseline FPS); #110 (renderer performance)

## Description
The enhanced characters (`video.enhanced_characters`) have up to four times the triangles and per-pixel light. The look was checked, the cost was not: measure it, then decide whether the setting is on by default. It is off until then.

## Important notes
- Known numbers, Apple M4, setting on: street 201-335 FPS, park (65,-1,66) 166, station 226-291. None with the setting off in the same view.
- The M4 is fast and says little about a Steam Deck or integrated graphics.

## How to verify
`vsync` off, `fps_cap` above 300 or off, release build.
1. Park at (65,-1,66): note the FPS with the setting `true`; set it to `false`, restart, same spot and same view, note it again.
2. The same in a crowd.
3. The same on weak hardware, if there is any.
