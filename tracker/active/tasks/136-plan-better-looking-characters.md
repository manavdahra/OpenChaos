# 136 — Plan: better-looking characters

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
2. ✅ [#137](../../closed/tasks/137-character-lighting-per-pixel.md) — better lighting; also adds the setting that steps 3-5 use
3. ✅ [#138](../../closed/tasks/138-sharper-character-textures.md) — sharper textures, Darci first
   > Darci done; decide about the other characters after step 5
4. ✅ [#44](../../closed/tasks/44-soft-skinning-seams-at-limb-rotations.md) — smooth joints
5. ✅ [#139](../../closed/tasks/139-automatic-rounding-of-character-models.md) — automatic rounding, all people
   > done for all people, not only Darci; look at the pale strip on the neck again
6. ✅ [#140](../../closed/tasks/140-character-elbow-and-knee-gaps.md) — close the gaps and ledges at elbows and knees
7. ⬜ Final check — crowd scene on weak hardware (Steam Deck or integrated graphics), decide the setting's default, update the public docs
   > left from #137: FPS with the setting on and off, Gun Hunt (night), crowd, daylight, burning and tinted characters, and that the setting switched off looks as before ([steps](../../closed/tasks/137-character-lighting-per-pixel.md#how-to-verify))
   > left from #138: Darci's trouser stripe from behind and shimmering at a distance ([steps](../../closed/tasks/138-sharper-character-textures.md#how-to-verify))
   > left from #44: movement and fights, long coats, police ([steps](../../closed/tasks/44-soft-skinning-seams-at-limb-rotations.md#how-to-verify))
   > left from #139: FPS on and off (park at 65,-1,66: 166 with the setting on), puddle reflections, climbing ([steps](../../closed/tasks/139-automatic-rounding-of-character-models.md#how-to-verify))
   > left from #140: Darci aiming and climbing, straight arms on other people, the thin spike behind the neck of the man in the beige coat ([steps](../../closed/tasks/140-character-elbow-and-knee-gaps.md#how-to-verify))

## Notes
- Each step is checked by the user in the game before the next one starts.
- New models (option 5 of the proposal) are not part of this plan.
- Measured 2026-12-21: Darci's 15 body parts are 411 triangles (head 60, each hand 18, each forearm 12); the other three models in her file are 272-295. Most character textures in the `mission2` clump are 32x32, the rest mostly 64x64.
