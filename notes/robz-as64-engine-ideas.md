# RobZ Realism: AS64 engine changes: ideas, described broadly, none built

| item    | value                                                                                      |
|---------|--------------------------------------------------------------------------------------------|
| date    | 2026-11-29 (late)                                                                          |
| status  | IDEAS ONLY. No AS64 engine code is written for RobZ for now. Nothing here was run in game. |
| source  | robz-safety-redesign-plan.md (Part 1 E1-E3, Part 2 A1-A9), robz-deep-dive-review.md,       |
|         | robz-canister-study.md, robz-blast-safety-suggestions.md, wave 1 `captured` records        |
| engine  | pointers are relative to C:\dev\as64\src (game\ or gem\)                                   |

Owner (2026-11-29): "Also drop the as64 engine changes. Only describe them broadly for jow" (for now).
Owner again (2026-11-29, after a design job found that the turned-out man's view cannot be switched in data):
"Add to notes no writing engine work for now."
Rule: no engine work is written for RobZ for now. That means no engine code, no patch, no engine build. A wish
that needs the engine gets one broad entry below and its data-only fallback; the mod keeps what the data can do.

So the mod keeps one data set that runs on the original game and on AS64. Every design note works on its data-only
path. The only engine change that had been written (canister ring owner) was taken out of the engine tree again;
its diff is kept at E:\arsenal-tmp\wave3\canister-engine\ring-owner.patch.

Each entry: what it would give in play, what the mod does without it, rough size, the design question it touches.

## Ideas

1. Canister ring owner and kill credit.
   Gives: canister rings follow the lobby friendly-fire rule and their kills count for the gun crew.
   Without: rings are sourceless: they harm every side and credit nobody (on AS2 and AS64 alike).
   Size: small. Touches: plan A4, Q4 (far ring); canister study. Where: gem/render/eParticleGeneratorEntity.cpp:105.
2. Guns and bots pick canister by themselves.
   Gives: a gun crew switches to canister when infantry is close, without the player loading it.
   Without: canister is fired only when it is loaded by hand.
   Size: medium (a per-ammunition range test in the vehicle brain). Touches: canister study (targeting).
3. Per-face armour table.
   Gives: own values for roof, belly, lower glacis and the other faces of one armour area.
   Without: top = bottom per area; split model volumes unit by unit, or leave roof = belly (plan A3, Q5).
   Size: medium in the engine, large in data. Touches: A3 steps 7-8, A5 band tags. Where: game\entity\
   eGameEntityArmor.cpp:117.
4. Vision cost for buttoning up.
   Gives: a commander who closes his hatch sees less, so the open hatch (and its exposure, A9) is a real trade.
   Without: buttoning up costs only the commander MG; no data lever for vision is known (plan A9.6, Q7).
   Size: small. Touches: A9, Q7.
5. Real hit side in blast_hit (Part 1 E1).
   Gives: left, right and top work in blast scripts, so wear and spall can be per face for near bursts.
   Without: front or back by the burst position, per half (Part 1 D1 + D2); 9 of 15 side blocks stay dead.
   Size: small. Touches: S1, S6; blast safety suggestions F1. Where: game\damage\edamageblastwave.cpp:314.
6. Remove or add one inventory item by chance.
   Gives: the owner's "50 percent chance of one rare round" on captured units.
   Without: the one-round limit only; the chance is not in.
   Size: small (one script action). Touches: wave 1 part `captured`.
7. Skip blast handlers for allies when friendly fire is off (C21, R5).
   Gives: own barrage danger-close no longer wears, stuns or bails own vehicles.
   Without: handlers run for allies at full energy; keep open-top odds low and document it.
   Size: small. Touches: S6, A9 (open tops near own fire).
8. Remove the rand debug break (C45, defect 24).
   Gives: no shared crash when the random seed hits one value.
   Without: about 1 in 4.3e9 per roll, accepted. Size: small. Where: game\interaction\eIA_If.cpp:347.
9. An `armor_stop` ratio event (C44).
   Gives: scripts know how close a stopped shot came to going through, for spall and wear.
   Without: the engine's near-limit band 0.77-0.91 is used as a guess (A6). Size: small. Touches: A6, S7.
10. Penetration details: slope per ammunition, overmatch, residual after a plate, pass spread, HEAT stand-off behind
   skirts, jets along the surface normal (C25, C33).
   Gives: closer real penetration on sloped, thin and spaced armour.
   Without: today's engine rules. Size: large. Touches: S6.
11. Soft links for blast entities (save during a long tail, R16).
   Gives: big rings can reach farther without a save risk.
   Without: ring radius capped at 30 m (A4, A2.6). Size: medium.
12. Numeric fatigue per armour area and a `blast_ratio` condition (Part 1 E2, E3).
   Gives: wear kept by the engine, ratio computed in the engine.
   Without: the tag pool and generated band tags (Part 1, A5). Size: medium. Touches: S1, S6.
13. A per-seat fitness scale for accuracy and reload (A1 option I-c).
   Gives: a wounded gunner aims worse, not only slower.
   Without: wounds act through reload delays, movement limits and com_mode (A1). Size: small to medium. Touches: Q2.
14. Count boarded men's kit in the explosive total (A2.7).
   Gives: grenades, mines and satchels of passengers go up with the vehicle.
   Without: not counted. Size: small. Touches: A2 (explosion size).
15. Switch one seat view by script (owner 2026-11-29: the turned-out man's view should go when he goes down).
   Gives: the top MG man's 90 degree view only while he is up; buttoned-up tanks see less.
   Without: the view is on whenever the seat is filled, hatch up or down. Size: small.
16. A time fuze on a shell, and per-ammo range limits in the vehicle brain (shrapnel build 2026-11-29).
   Gives: a shrapnel round bursts on its own flight after a fuze time, either one fixed per ammo or set from the
   aim range when the gun fires; the brain also takes a minimum and maximum range per ammo, so the AI loads
   shrapnel only when the target sits inside its zone. Howitzer shrapnel becomes possible, because the burst
   follows the aim on any arc and at any range.
   Without: a ring carrier flies the shell's arc and lays fixed-time rings (data only, scripts in dummy.inc);
   one fixed fuze per round bursts at 89 m game; howitzers get no shrapnel (stage 2 not built); the AI keeps
   the round only after a man loads it by hand.
   Replaces: the ring carrier, its rings and the fixed fuze time.
   Size: medium. Touches: shrapnel design sections 9 and 10, S2 (one fixed fuze), S4 (howitzers), canister.

Not run in the game.
