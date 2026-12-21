# 140 — Gaps at the elbows and pinched knees on some characters

- Status: ✅ closed 2026-12-21
- Area: render
- Tags: bug
- Created: 2026-12-21
- Related: [log](../tasklog/140-character-elbow-and-knee-gaps.md), plan [#136](../../active/tasks/136-plan-better-looking-characters.md); found while checking [#139](139-automatic-rounding-of-character-models.md); joints [#44](44-soft-skinning-seams-at-limb-rotations.md)

## Description
On some people (seen on a man in a beige coat, also on the thug models) you can see through a gap between upper arm and forearm, and the knees look pinched like a doll's. The pieces of the original models do not meet there; smooth joints (#44) and rounding (#139) neither cause nor close it.

Solution: with `video.enhanced_characters` on, matching points of the two end rings are moved together and get the same bone weights, once when the model is built.

## Important notes
- Many characters in the background are affected, not only main ones.
- The original look (setting off) must stay as it is.
- Clothes end on purpose at some joints (short sleeves, boot tops): do not stretch those into each other blindly.
- Pictures with and without rounding: `~/Pictures/OpenChaos-139-rounding/elbow-gaps-before-after.png` (outside git).
- Arms are rounded only around the bone, not along it (user feedback: "the elbows are too round"). Legs keep the soft curve.
- Done for all people models. The user closed it after checking the joints in the game; the remaining checks are in the final step of plan #136.

## How to verify
Release build, `video.enhanced_characters` = `true`.
1. Man in the beige coat in the park (65,-1,66), from behind: no gap at the elbows, straight trouser legs without a pinch at the knee.
2. Police officer: trousers whole at the knee; the short sleeves still end above the forearm.
3. Darci running, from behind and from the side: upper arm and forearm straight, a clear corner at the elbow, no gap; the boot tops still stand off from the trousers. Crouch, aim, run, climb: nothing twists or tears.
4. Shadows of the same people: whole.
