# 137 — Better character lighting

- Status: closed 2026-12-21
- Area: render
- Tags: feature
- Created: 2026-12-21
- Original: [original-prompts/136-plan-better-looking-characters.md](../../active/original-prompts/136-plan-better-looking-characters.md) (shared with the plan)
- Related: [tasklog](../tasklog/137-character-lighting-per-pixel.md), plan [#136](../../active/tasks/136-plan-better-looking-characters.md), #121 (head/neck seam)

## Description
Character light is computed only at the model corners, in 64 steps, from one combined light direction, with no highlights. Compute it per pixel instead, and add a soft highlight and a faint light edge that separates characters from dark streets.

Also adds the "enhanced characters" setting used by the rest of the plan. With it off, characters must look exactly as they do now.

## Important notes
- Shading normals are computed separately for each body piece, so light breaks at the seams between pieces. Matching the normals where pieces meet, once when the model is built, fixes that. #44 and #139 need it too.
- The pixel shader is shared with the rest of the scene. Give characters their own variant, so the world does not pay for it.
- Keep the overall brightness close to the original: burning, tinted and night-mission characters depend on it.
- Keep the light edge subtle; it must not look like an outline.
- Setting: `video.enhanced_characters` in `OpenChaos.config.json`, off by default, read at startup.
- Also applies to creatures (Bane, bats, ...), without the seam matching. Puddle reflections keep the old light.
- Direction trap: model normals point INTO the body and the game's light direction points AWAY from the light. The
  original formula hides this; anything that uses the camera direction must flip both.
- Average brightness is about 13% higher than the original (highlight and light edge). If that is too much, lower the
  two strengths in `common_frag.glsl`.

## How to verify
The user confirmed the look (part of point 2). The rest moved to the final step of the plan.

1. Game closed. In the `video` section of `OpenChaos.config.json` add `"enhanced_characters": true` (keep
   `vsync: false`, `fps_cap: 0`). Run `make run-release`.
2. RTA: start, turn Darci to the camera (tap S). Expected: smooth light on legs and torso, a soft shine on the lit
   side, a faint light edge on the outline; no glow, no dark or bright patches at the joints. Run around her with the
   camera: the shine moves, nothing flickers.
3. Gun Hunt, same view: she stands out from the street a little more and still looks like a night scene.
4. RTA with `=` pressed ten times: enemies look right; note the FPS.
5. A mission in daylight: same check as 2.
6. Set `"enhanced_characters": false`, restart, repeat the same views: everything looks as before.

Compare FPS on/off in the same view, in the same session. Baseline numbers: [plan log](../../active/tasklog/136-plan-better-looking-characters.md).
