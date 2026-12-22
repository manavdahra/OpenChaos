# 143 — Dev launch: start a mission from the command line + startup script (the user's original requests)

Task: [../tasks/143-dev-launch-mission-and-startup-script.md](../tasks/143-dev-launch-mission-and-startup-script.md)

## Initial request (2026-12-21)
> right now, the testing is hard. I have to rebuild and run the game everytime. how can we test the rendering of character and how it plays for a specific scene, sequence and location without running all the steps ?

## Refinement (2026-12-22, after the options were listed: 1 = start a mission from the command line, 2 = a startup script of console commands, 3 = in-mission saves (#131), 4 = texture reload key; and a follow-up about an offline "photo mode")
> is it not possible to just render the character, scene and its posture with new changes in visuals without running the game ?

> no, lets do 1 and 2 first

## Refinement (2026-12-22, after 1 and 2 were done; keys like spawning a thug weren't scriptable yet)
> add script commands for spawning a thug and slow motion

## Refinement (2026-12-22, after testing `thug 3` + `slowmo` on police1: only cops near the park were seen, in slow motion)
> i could only see 3 cops standing near the park and scene moving in slow motion

> i think the problem is slomo causes the scene to run long enough that I couldn't see thugs and darci

> yes, make the script wait for the cutscene

## Refinement (2026-12-22, after the script was made to wait for the cutscene)
> make the thug command spawn in a ring around Darci
