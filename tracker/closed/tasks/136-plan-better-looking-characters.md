# 136 — Plan: better-looking characters

- Status: ✅ closed 2026-12-21
- Area: render
- Tags: plan
- Kind: targeted
- Called: "the character plan"
- Created: 2026-12-21
- Original: [original-prompts/136-plan-better-looking-characters.md](../original-prompts/136-plan-better-looking-characters.md)
- Related: #46 (visual improvements umbrella), #110 (renderer performance), #121 (skinning leftovers)

## Goal
Characters look like a polished version of the original models instead of primitive ones, using the existing models and no new art. All of it is behind a setting, so the original look stays available. Done when all steps are ✅ and the result runs well on weak hardware.

Order: lighting first (improves every character, cheapest), textures second (independent of the rest), joints before rounding (rounding needs pieces that already meet cleanly, otherwise it opens cracks between them).

## Steps
1. ✅ Baseline — pick 2-3 fixed scenes (Darci by day, Darci at night, a crowd); save "before" screenshots and frame times
   > every later step is compared against the same scenes
   > RTA turned out not to be daylight: add a daylight scene in step 7
   > scenes, settings and results: [tasklog](../tasklog/136-plan-better-looking-characters.md)
2. ✅ [#137](137-character-lighting-per-pixel.md) — better lighting; also adds the setting that steps 3-5 use
3. ✅ [#138](138-sharper-character-textures.md) — sharper textures, Darci first
   > Darci done; decide about the other characters after step 5
4. ✅ [#44](44-soft-skinning-seams-at-limb-rotations.md) — smooth joints
5. ✅ [#139](139-automatic-rounding-of-character-models.md) — automatic rounding, all people
   > done for all people, not only Darci; look at the pale strip on the neck again
6. ✅ [#140](140-character-elbow-and-knee-gaps.md) — close the gaps and ledges at elbows and knees
7. ✅ Final check — the user checked the result in the game and it looks good; README updated
   > no FPS comparison with the setting on and off, and no test on weak hardware: moved to [#141](../../active/tasks/141-enhanced-characters-speed-and-default.md), together with the setting's default (stays off until then)
   > sharper textures for other characters than Darci: moved to [#142](../../active/tasks/142-sharper-textures-for-other-characters.md)

## Notes
- Each step is checked by the user in the game before the next one starts.
- New models (option 5 of the proposal) are not part of this plan.
- Measured 2026-12-21: Darci's 15 body parts are 411 triangles (head 60, each hand 18, each forearm 12); the other three models in her file are 272-295. Most character textures in the `mission2` clump are 32x32, the rest mostly 64x64.
