# 144 — Plan: modern combat for Darci and Roper

- Area: gameplay
- Tags: plan
- Kind: targeted
- Called: "the combat plan"
- Created: 2026-12-22
- Original: [original-prompts/144-plan-modern-combat-for-darci-and-roper.md](../original-prompts/144-plan-modern-combat-for-darci-and-roper.md)
- Related: #19 (row in [_index.md](_index.md)) (improved target locking), [#12](12-sometimes-a-specific-enemy-can-t-be.md) (enemy can't be targeted), [#136](../../closed/tasks/136-plan-better-looking-characters.md) (character plan, same "behind a setting" approach), [animation format](../../../docs/topics/resource_formats/animation_format.md)

## Goal
Melee combat for the player as Darci and Roper feels like a modern brawler: responsive input, targeting that hits who you mean, and better-looking moves. All of it is behind a "modern combat" setting, so the current combat stays available. Enemies keep their moves for now.

Order: first the input feel and targeting (existing animations, cheap, likely fixes most of the complaint). Then the Blender bridge, proven by a round trip that changes nothing, before any new move. Then new moves from a free animation library. Mocap from video only fills the gaps the library can't cover.

Done when all steps are ✅, the user has checked it in the game, and it runs well on weak hardware.

## Steps
1. ⬜ Baseline: a fixed fight scene (combat test mode, debug key `=`, a few bandits) with notes or a video of how it feels now
   > every later step is compared against the same scene
2. ⬜ The "modern combat" setting (off by default)
   > decide first what "off" means: the pure original, or today's combat including the OpenChaos anti-mash rolls and cooldowns
3. ⬜ Responsiveness: no random combo rolls in the modern mode (hits depend on timing, not luck), button presses buffered a little, block without a cooldown (if it needs a limit: a guard bar or a reward for well-timed blocks)
4. ⬜ #19 (row in [_index.md](_index.md)) — targeting: pick the enemy in the stick direction (camera direction as fallback), keep the current target unless the player clearly aims elsewhere, a lock-on button with target switching, a clear marker
   > includes [#12](12-sometimes-a-specific-enemy-can-t-be.md): the search sees only the 8 nearest people, civilians included
5. ⬜ Feel: a short window at the end of an attack to cancel into block or the next attack, a small lunge toward the target, a brief freeze on impact
6. ⬜ Blender bridge: load Darci and Roper (body parts, textures, animations) into Blender, save animations back in the game's format; proven by a round trip of one fight move that looks identical in the game
7. ⬜ Retarget script: fit a humanoid library skeleton onto the 15 body parts; hit zones marked in Blender and saved with the animation
8. ⬜ First new move: one Darci punch combo from Quaternius Universal Animation Library 2, in the game behind the setting
9. ⬜ The rest of Darci's moves, then Roper's
10. ⬜ Mocap from video for the gaps: try MediaPipe (one camera) first, FreeMoCap (2-3 cameras) if the quality isn't enough
11. ⬜ Final check: the user plays it; FPS with the setting on and off, check on weak hardware; README updated

## Notes
- **Why it feels stiff today**, found 2026-12-22:
  - partly OpenChaos additions after 1.0, not the original: random rolls on combo hits (`combat/combo_gate.cpp`, e.g. the 3rd punch lands 40%), a 2 s block cooldown and 5 s cooldowns on grapple, sweep and arrest (`combat/combat_cooldown.cpp`);
  - partly original: attacks can't be cancelled; the target is auto-picked in a narrow cone (about 52° from the body facing) and the stick barely matters. An OpenChaos camera cone (40°) was added on top, so the two can disagree.
- **Animations**, from the format doc: rigid body parts (15 for people), key poses with a rotation and offset per part, blended by the game. Attack poses carry the hit zones (`GameFightCol`). Combo order is the `fight_tree` table in code. Sets: `darci1.all` (Darci), `hero.all` + `police1.all` (Roper). The rigid parts map one bone per part onto a Blender skeleton.
- **Animation sources and licences** (checked 2026-12-22):
  - Quaternius Universal Animation Library 1 and 2: CC0, so they can be shipped and kept in git. Library 2 has 3-hit and 4-hit combos split into hits and recoveries. Free version is about 70% of the pack.
  - CMU mocap: may be used in products, but not redistributed as data. Take it from CMU directly; converted copies are often non-commercial.
  - Mixamo: not open; raw files in a public repo are a grey area. Keep out of git.
  - Avoid SMPL-based tools (GVHMR, WHAM, 4D-Humans), OpenPose and AMASS: non-commercial licences.
  - Mocap tools: MediaPipe (Apache 2.0, one video, jittery on fast moves), FreeMoCap (AGPL, multi-camera, Blender export), GEM-X (code Apache 2.0, weights under an NVIDIA licence, likely needs an NVIDIA GPU).
- Animation files that a licence doesn't let us redistribute stay out of git, like the sharper textures.
- Nothing gets installed (Python packages, Blender add-ons) without the user's explicit go-ahead. Blender is installed at `/Applications/Blender.app`, not on PATH.
- The Blender bridge also opens the way to remodelling the characters later. That's not part of this plan.
- Enemies' moves (their own animation set) are not part of this plan.
- Each step is checked by the user in the game before the next one starts.
