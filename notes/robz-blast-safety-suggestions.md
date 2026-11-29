# RobZ Realism 1.31.0: the blast safety system (non-repairable armour fatigue) - study and suggestions

Date        2026-11-29 (wave 1, part `safety`)
Status      read-only study. No mod file changed. Not run in the game.
Files       mod resource/set/interaction_entity/tank/safeties/ (blast_safety.inc, damage_counter_blast_add1..10.inc,
            combat_capable_check_blast.inc, contact_safety.inc), tank.inc, tank/tank_*.inc, fortify.inc
Engine      C:\dev\as64\src\game (damage/edamageblastwave.cpp, interaction/eIA_If.cpp)
Scripts     E:\arsenal-tmp\wave1\safety\
              blocks.js   splits blast_safety.inc into its 15 area x side blocks, prints each step table  -> blocks.txt
              sim.js      runs the real script files on a model vehicle, 14 scenarios, two hit_side modes -> sim.txt
              steps.js    which step each real shell reaches, by distance                             -> steps.txt
              scale.js    owner's Mk 82 miss-distance table scaled by filler, against the step distances -> scale.txt
              classes.js  which vehicle defs enter the system and with which class                    -> classes.tsv
Tags        [V] read in a file or the engine code   [I] inferred   [T] needs a game run

Owner's words: "The non repairable safety degredation system I made was to handle explosive edge cases better.
Suggest how to handle it better. I know you said the side non front and rear had issues." Later: "the safety system
I set up in scripts describes it best. Armor generally requires direct hits. See image. ... sub system damage is
often under represented especially from fragmentation."


## Summary (one screen)

The system is a good idea and the right reference for near misses on armour: a per-area fatigue counter that the
engine's per-layer armour test cannot provide, kept across repairs, ending in a non-repairable knock-out. As written
it does much less than intended, for six reasons, all found by reading and confirmed by running the scripts:

1. Side and roof handlers never run. In a blast the command has no bullet, so `hit_side` only tells front from back by
   the burst position; left, right and top are always false (eIA_If.cpp:922-940). 9 of 15 blocks are dead [V].
   A side hit uses the front or the back table by which half of the hull the burst is on; a roof hit likewise.
2. One weak blast locks an area for the rest of the game. The lock tag `blasted_<area>` is set before the energy
   test and only removed by the final check, which runs only when points were added. Any blast below the lowest
   step (every ring of every HE shell out to 9-16 m, any mortar, a 75 mm burst more than 0.2 m away) sets the lock
   and nothing removes it [V, sim scenarios E, H].
3. The steps sit one tier above the energies shells deliver: 75 mm never passes ">5", 105 mm never ">7.5", no
   150 mm passes ">14", 203 mm passes ">24" only at contact [V, steps.txt].
4. Counter arithmetic bugs: every first hit on a clean area shows "ERROR 3: Report"; add1.inc:9 and add8.inc:23
   carry typos that lose or leak points; a weak blast moves an area's stored value into the shared register, where
   the next hit on another area adds it (one 75 mm near miss turns a later 122 mm rear hit into a KO) [V, sim I, J, N].
5. Two blasts within 0.2 s on different areas are booked to the first area in a fixed list [V, sim K]. Each HE
   layer is its own blast, so which layer the ladder sees depends on processing order [I][T].
6. Classes: towed guns, mortars, MG tripods and soft vehicles never enter (they have their own simpler handlers);
   armoured cars and light tanks enter but their class handlers destroy them outright at E > 5 / E > 9 first;
   open-top vehicles (36 defs) get the closed-vehicle tables; contact_safety.inc is empty [V].

Recommendation: keep the system and its intent, rebuild it smaller (design B+, section 5): one blast-stress ladder
per vehicle half (front, back) plus a roof bit, fed by delivered energy over a floor with named constants, a
debounce window that keeps the strongest layer of one shell, permanent effects at thresholds (part destroyed =
not repairable, crew bail, KO), plus a subsystem ring at about twice the kill distance for tracks, wheels, optics,
gun, radiators and external fuel. Open-top vehicles get their own constants (lower floor, crew effects). Judged
against the owner's Mk 82 table scaled by the cube root of the filler, the present steps for 75-152 mm are close to
"direct hit only"; for 203 mm and the large rockets they reach 8-15 m, ten times the scaled M-kill distance.


## 1. The system as written

### 1.1 Where it lives and what feeds it

| What                                        | Where                                                         | Tag |
|---------------------------------------------|---------------------------------------------------------------|-----|
| included in block {"tank"} only              | tank.inc:70 `(include "tank/safeties/blast_safety.inc")`      | [V] |
| event: `{on blast_hit}`                      | blast_safety.inc:1                                            | [V] |
| engine: blast_hit fires once per entity per blast, for the first volume the wave reaches; value = that volume's energy E | edamageblastwave.cpp:304-329 | [V] |
| engine: each `damage blastwave` layer of a shell is a separate blast | robz-blast-structure.md "one layer"   | [V] |
| class test: tag `armored_car` (tank.inc:1788-1790), else FLAG `light_tank` / `medium_tank` / `heavy_tank` set on spawn (tank.inc:1868, 2024, 2191); a bare string in `{if}` is a flag (eIA_If.cpp:1163-1192) | blast_safety.inc:38-59 | [V] |
| the helper `("delay_tag" a(X))` sets tag X, calls `{on "delay_tag"}`, removes X | tank.inc:9-17, dispatcher 19-60       | [V] |
| `{delay}` restarts per action object, never stacks | modweb/interaction/machine.md:16                         | [V] |

### 1.2 State per vehicle

| State                         | Meaning                                                                        | Set / cleared                              |
|-------------------------------|--------------------------------------------------------------------------------|--------------------------------------------|
| `N_dam_b_<vol>_<side>`         | stored fatigue level N (1-10) of one of 15 areas (body, turret, engine x front, back, left, right, top) | stored by combat_capable_check_blast.inc:1-630; loaded back at the start of every blast_hit on that area (blast_safety.inc:4-33 etc.) |
| `N_dam_b`, `N_dam_b_2`         | working register (shared by all areas) during one blast                        | blast_safety.inc, add-N files               |
| `blasted_<vol>_<side>`         | per-area lock for one blast                                                    | set blast_safety.inc:35-36 etc.; removed 0.2 s after the check, combat_capable_check_blast.inc:684-686 |
| `destroyed`, able repaired 0   | the knock-out                                                                  | tank.inc:44-49                              |

### 1.3 The steps of one blast_hit

| # | Step                                                                                         | Where                                   |
|---|----------------------------------------------------------------------------------------------|-----------------------------------------|
| 1 | volume tag body / turret / engine, then hit_side front / back / left / right / top            | blast_safety.inc:2-3, 214, 410, 621, 832; turret 1029; engine 2056 |
| 2 | load the area's stored level into the register (`N_dam_b_body_front` -> `N_dam_b`)              | blast_safety.inc:4-33                   |
| 3 | if the area is not locked: lock it, then pick the step by energy (strict >) and class         | blast_safety.inc:35-209                 |
| 4 | add `N_dam_b` (or `N_dam_b_2` if the register already holds N); after 0.01 s run add-N         | e.g. :51-58                             |
| 5 | add-N sums register + N into one tag (ladder of `else tagged` branches)                       | damage_counter_blast_add1..10.inc       |
| 6 | after 0.01 s the check: report "<Area> N0% Degraded", store the level back to the locked area; at 10 "Severe Total Damage - Early Bailing" + crew_emit x4; at 11-22 the KO after 0.1 s | combat_capable_check_blast.inc:1-680 |
| 7 | 0.2 s later remove every lock                                                                 | combat_capable_check_blast.inc:684-686  |
| 8 | KO "Knocked Out From Armor Fatigue": no select, `{able repaired 0}`, tag destroyed, crew out   | tank.inc:43-59                          |

"Non repairable" means two things [V]: the stored levels are tags that no repair touches ({on repair} tank.inc:1447-1471
does not mention them), so fatigue is permanent; and the KO sets `{able repaired 0}`. The percentages in the reports
have no mechanical effect: `_dam_b` appears in no other file of set/ [V]. The only effects are level 10 (crew bail)
and level 11+ (KO).

### 1.4 The step tables (body; turret and engine are copies, blocks.txt) [V]

Points per hit; KO = straight to the knock-out; "-" = nothing. Strict ">" on the energy.

| Area / side      | class | E>24 | E>14 | E>8.5 | E>7.5 | E>5 | E>4 |
|------------------|-------|------|------|-------|-------|-----|-----|
| front            | ac    | KO   | KO   | KO    | KO    | +6  | +3  |
|                  | light | KO   | KO   | KO    | +9    | +4  | +1  |
|                  | med   | KO   | +6   | +5    | +4    | +2  | -   |
|                  | heavy | +6   | +4   | +3    | +1    | +1  | -   |
| back = top       | ac    | KO   | KO   | KO    | KO    | +10 | +5  |
|                  | light | KO   | KO   | KO    | KO    | +8  | +2  |
|                  | med   | KO   | KO   | +8    | +6    | +4  | -   |
|                  | heavy | KO   | +6   | +4    | +2    | +1  | -   |
| left = right     | ac    | KO   | KO   | KO    | KO    | +10 | +4  |
|                  | light | KO   | KO   | KO    | +10   | +5  | +1  |
|                  | med   | KO   | +10  | +5    | +3    | +2  | -   |
|                  | heavy | +10  | +5   | +4    | +2    | +1  | -   |

Intent read from the tables: front strongest, side between, back and roof weakest; 11 points = KO, 10 = crew bails.
(The units note's table row "Body sides" listed only the top two steps; the side tables have all six.)

### 1.5 The edge cases it was plainly built for [I from the code and comments]

| Edge case                                             | How the script answers it                                     |
|-------------------------------------------------------|---------------------------------------------------------------|
| a very large shell near a tank that the armour shrugs off (heavy side 80 mm takes no blast wound up to 203 mm, robz-blast-units.md section 6) | the "155 / 203 direct hit" steps give points or KO from energy alone |
| repeated near misses                                  | the per-area counter, kept across repairs                     |
| a part the one-part-per-blast lock saves              | the KO acts on the whole vehicle, not on a part               |
| contact charges                                       | contact_safety.inc was planned, it is empty (0 lines) [V]     |
| one shell's several layers counted once               | the 0.2 s lock, copied from the trench system (fortify.inc:4-69, where the lock is removed unconditionally at :68-70) |


## 2. Faults

| #  | Fault | Where | Worked example | Tag |
|----|-------|-------|----------------|-----|
| F1 | left / right / top never true in a blast: no bullet in the command, so hit_side = front if the burst's local x > 0, back otherwise; 9 of 15 blocks are dead code | eIA_If.cpp:922-940; edamageblastwave.cpp:314-316; blast_safety.inc:410-1028, 1437-2055, 2464-3085 | Tiger, 203 mm E 24.5 on the right side, burst behind the centre: written intent +10 (crew bails); engine uses the back table: KO (sim D). Panzer II left side E 7.6 ahead of centre: intent +10, gets the front +9 "Body Front 90%" (sim C). T-34 roof, 150 mm E 17 ahead of centre: intent KO, gets front +6 (sim F) | [V] code, axis sign [I] |
| F2 | an area is locked for good by any blast below its lowest step: lock set before the energy test (:35-36), the empty `else` (:207-209) never reaches the check that removes it | blast_safety.inc:35-209 (x15); combat_capable_check_blast.inc:684-686 | T-34: one 81 mm mortar at E 3 on the front, then a 150 mm E 17 on the front: nothing (sim H). Ten 75 mm bursts E 4.03 on a T-34 front: the first locks it, nothing ever counts (sim E). Every HE shell has rings of E 0.1-3.6 out to 9-16 m (steps.txt), so in a game most front and back areas lock in the first barrage | [V] sim, frequency [T] |
| F3 | steps one tier above the delivered energies (labels: 4 "50mm", 5 "75", 7.5 "85", 8.5 "122", 14 "155", 24 "203") | blast_safety.inc:37-187 (x15) | 75 mm core 4.03 only inside 0.2 m, passes ">4" only; 88 mm 6.33 and 105 mm 7.475 pass ">5"; 122 mm 8.05 passes ">7.5"; 150/152 mm (12/14) pass ">8.5" only; 203 mm 24.1 passes ">24" only at 0 m (steps.txt; robz-blast-structure.md :148-155) | [V] |
| F4 | "ERROR 3: Report" on every first hit of a clean area: add-N has no branch for an empty register | damage_counter_blast_add1..10.inc:35-36 | first 122 mm on a T-34 front prints "ERROR 3: Report" then "Body Front 50%" (sim B) | [V] sim, shown to the player [I] |
| F5 | typo add1.inc:9 removes `3_dam_b_b`: a stray `3_dam_b` stays in the register | damage_counter_blast_add1.inc:9 | Tiger front: 122 mm (+3), then 85 mm E 6 (+1): stored 4 plus a loose 3; the next hit adds the loose 3 to whatever area it hits (sim J) | [V] |
| F6 | typo add8.inc:23 tests `8_2_dam_b`; the script adds `8_dam_b_2` (12 places): 8 + 8 is lost | damage_counter_blast_add8.inc:23 | three 128 mm E 8.6 on a T-34 back: 8, 8, 8 instead of 8 then KO (sim N) | [V] |
| F7 | a locked area still loads its stored level into the shared register and never stores it back: points leak to the next area hit | blast_safety.inc:4-33 before :35 | T-34: 122 mm front (5), 75 mm E 4.03 front (locks, 5 moves to the register), 122 mm back (+8): 13 = KO (sim I) | [V] |
| F8 | two blasts within 0.2 s on two areas: the check stores to the first locked area in a fixed list (body front first); a second same-area shell inside 0.2 s is ignored | combat_capable_check_blast.inc:2-58 (order) | T-34: 122 mm body front, 0.1 s later 122 mm turret front: turret points vanish into "Body Front 50%" (sim K); rocket salvo: second rocket ignored (sim G) | [V] |
| F9 | each HE layer is its own blast_hit; the first one processed takes the lock. If a ring (E 3.6 / 1.5 / 0.1) comes first, the core is skipped and F2 locks the area | edamageblastwave.cpp:304-329; effect order not read | 122 mm at 0.5 m: core 8.05 (+4 on a T-34 front) or ring 3.6 (lock, nothing) depending on order | [I][T] |
| F10 | first-reached volume decides: a burst nearest a track, wheel, gun or mantlet volume skips the system | edamageblastwave.cpp:320-329; blast_safety.inc:2, 1029, 2056 | 150 mm E 17 next to a T-34 track: nothing (sim M) | [V] |
| F11 | class handlers act first: armoured car destroyed at E > 5 (50 % at E > 4), light tank at E > 9 (50 % at E > 6), so most ac / light steps are moot | tank.inc:1792-1817, 1919-1946 | Puma at E 5.2 (85 mm core): ladder +6, but the vehicle is already exploded | [V] |
| F12 | classes outside: towed guns 138, mortars 17, MG tripods 22, soft cars/trucks 65 (mod defs) have no `tank` prop; airdrop/off-map spawners have `tank` but no class flag; the maus block clears `heavy_tank` (new/tank_sounds.inc:1155-1158, unit not in the roster) | classes.tsv; tank.inc:1866-2191 | an M8 howitzer or a PaK 40 never gathers fatigue | [V] mod defs only |
| F13 | open-top vehicles (36 defs: Marder, Wespe, SU-76, Archer, Universal Carrier, ...) use the closed tables; {"opened tank"} only overloads explosive_broken | tank.inc:1527-1531; classes.tsv | Wespe roof hit = front/back table of a medium tank | [V] |
| F14 | the levels only matter at 10 and 11; "N0% Degraded" changes no armour; nine 9s on nine areas survive (135 points) | combat_capable_check_blast.inc; no other `_dam_b` use | a T-34 with every area at 9 drives on | [V] |
| F15 | no check of the destroyed state; a KO'd tank keeps receiving blast_hit if the engine still counts it active | blast_safety.inc (no `destroyed` test); edamageblastwave.cpp:219 IsInactive | harmless reports on a wreck | [I][T] |
| F16 | crew stun is a separate per-volume `{on blast}` ladder (E > 4 / 6 / 8, same for all classes); the safety's level-10 bail does not shorten or follow it | tank/tank_medium.inc:1569-1586 and light / heavy | crew stunned 6 s and emitted in the same blast | [V] read, effect [T] |
| F17 | multiplayer: no `rand`, only tags and timers: deterministic, safe | all files | - | [V] |

Fault the owner named ("side non front and rear"): F1. The side and roof tables exist and look sensible, but the engine
never selects them in a blast; the burst position picks front or back.


## 3. The owner's miss-distance table against the steps

Scaling used: Hopkinson cube-root scaling of the Mk 82 distances by filler mass, R = R(Mk 82) x (W / 87 kg)^(1/3).
Mk 82: T-54 K-kill 0.7 m, M-kill 1.3 m, APC 1.1 m, truck 2.8 m. Fillers from the filler audits (GoH references;
30 cm rocket 45 kg [I]). Right side: farthest burst distance at which each step still fires today (scale.txt) [I].

| shell          | filler kg | K-kill | M-kill | APC  | truck | E>4   | E>5   | E>7.5 | E>8.5 | E>14  | E>24  |
|----------------|-----------|--------|--------|------|-------|-------|-------|-------|-------|-------|-------|
| 75 mm          | 0.68      | 0.14   | 0.26   | 0.22 | 0.56  | 0.10  | -     | -     | -     | -     | -     |
| 88 mm          | 0.825     | 0.15   | 0.28   | 0.23 | 0.59  | 0.40  | 0.40  | -     | -     | -     | -     |
| 105 mm         | 2.09      | 0.20   | 0.38   | 0.32 | 0.81  | 0.85  | 0.85  | -     | -     | -     | -     |
| 122 mm         | 4.048     | 0.25   | 0.47   | 0.40 | 1.01  | 0.90  | 0.85  | 0.80  | -     | -     | -     |
| 152 mm         | 6.25      | 0.29   | 0.54   | 0.46 | 1.16  | 1.40  | 1.25  | 0.90  | 0.75  | -     | -     |
| 203 mm         | 15.36     | 0.39   | 0.73   | 0.62 | 1.57  | 10.25 | 9.80  | 8.70  | 8.25  | 1.00  | 0.00  |
| 120 mm mortar  | 2.789     | 0.22   | 0.41   | 0.35 | 0.89  | 0.45  | 0.40  | 0.40  | 0.40  | -     | -     |
| 30 cm rocket   | 45        | 0.56   | 1.04   | 0.88 | 2.25  | 15.40 | 15.05 | 14.05 | 13.65 | 11.55 | 3.20  |
| Sturmtiger     | 125       | 0.79   | 1.47   | 1.24 | 3.16  | 23.05 | 22.60 | 21.40 | 20.95 | 18.30 | 10.05 |

Reading:
- 75-152 mm: the steps fire inside 0.1-1.4 m, about one to three times the scaled M-kill distance. This agrees with the
  owner's "armour generally requires direct hits": for field guns the ladder is a direct-hit / touching-burst rule.
- 203 mm and up: a second large ring (203: 10.85 at 7.2-12 m; rockets and the Sturmtiger more) reaches the ">8.5" step
  at 8-21 m, ten to fifteen times the scaled M-kill. The step thresholds should therefore not be plain energies:
  energy at distance rises with charge faster than the real lethal distance does. Part `values` is moving large hand-set
  blocks to the cube root, which shrinks this; the ladder should still key on distance-equivalent energy (section 5).
- M-kill is about twice K-kill in the table: subsystems (tracks, wheels, optics, gun, radiators, external fuel) are hit
  at about twice the distance at which the hull fails. The present system has no subsystem output at all (F14).


## 4. What the engine lets a script know about a blast [V]

| Known in blast_hit                                   | Not known                                           |
|------------------------------------------------------|-----------------------------------------------------|
| energy of the first-reached volume (`min_energy`)    | the side (the engine has it, target.hit.side, edamageblastwave.cpp:187, but does not pass it) |
| that volume's tags (`volume "body"`)                 | which layer of the shell this is                     |
| front or back half by burst position (`hit_side`)    | distance, charge, filler                             |
| the source stuff tags (`stuff "x"`)                  | any number other than E (no arithmetic, only "greater than") |
| entity tags and flags, timers                        | roof hits as such                                    |

Also usable: `{delay}` restart semantics as a debounce (the timer restarts on every layer, so it fires once, 0.2 s
after the last layer of a shell); `{components "x" destroy}` puts a part in DAMAGE_DESTROYED, which the engine does not
count as repairable broken (eVehiclePart.h:99-101, eGC_PanelVehicle.cpp:36-39) [V code, I effect]; `{on break}` runs
inside the blast's HitTarget after blast_hit (edamageblastwave.cpp:327-350), so a short tag set in blast_hit marks a
part broken by blast [V order, T effect].


## 5. Designs, smallest to largest

### Design A: keep the system, repair it

Changes in the files:
- named step constants in one include (`tank/safeties/blast_steps.inc`, `(define ...)` values), set to delivered
  energies: 4.0, 5.1, 7.4, 8.2, 13.9, 24 (robz-blast-structure.md F6), or better distance-equivalent values (section 3);
- move `{tags add "blasted_<area>"}` and a `{delay 0.25 {tags remove ...}}` to the top of each area block, so the lock
  clears whether or not points were added (F2, F7);
- add the empty-register branch to add1..10 (F4), fix add1.inc:9 and add8.inc:23 (F5, F6);
- store back to the area being hit, not the first in a list: pass the area as a tag set beside the register (F8);
- sides: map left / right onto front / back is what the engine does; either delete the dead blocks or select the side
  tables by volume tag (needs `side` tags on side-plate volumes in every def: large data change) or by an as64-only
  engine change that passes target.hit.side to blast_hit (breaks MoW:AS2 classic) (F1);
- give open-top vehicles their own column: a flag set by {"opened tank"} on spawn (F13); guns and mortars a small
  table in {"cannon"} (F12).
Player sees: the same messages without "ERROR 3"; fatigue that accumulates as designed.
Cost per blast: as today (about 20-100 condition tests and three 0.01 s timers).
Multiplayer: safe (no rand).
Keeps F3 tables by class and side, F9 (layer order), F10, F11, F14 unsolved. 15 x 4 x 6 = 360 cells to keep in step.

### Design B: one blast-stress ladder per vehicle half, fed by energy over a floor (recommended, as "B+")

Changes in the files:
- one new include `tank/safeties/blast_stress.inc` replacing blast_safety.inc and the 11 add / check files;
- state: unary tag ladders `bsF_1..bsF_30` (front half), `bsB_1..bsB_30` (back half), one roof bit is not available
  (section 4), so roof = back table weight for open-top only;
- per blast_hit: within a 0.2 s window keep only the strongest layer: `{if min_energy STEP6 {tags add "bsw6"} else
  ...}` then `{delay 0.2 {call "bs_commit"}}` (restarts on each layer, fires once) (F2, F8, F9);
- commit: add k units for the strongest step seen (k from named constants per class, e.g. medium 1 / 2 / 4 / 6 / 9 / 15),
  by calling `bs_up` k times (each call walks the ladder one step), then clear the window tags;
- thresholds with permanent effects (constants per class): T1 subsystem (destroy one of tracks, optics, gun drive,
  radiator / engine cooling, external fuel: `{components "x" destroy}` = not repairable), T2 crew bail, T3 KO;
- a subsystem ring: a lower floor (about half the hull step, matching the Mk 82 M-kill = 2 x K-kill) that only rolls
  subsystem damage and never adds to the hull ladder (owner: subsystems under-represented);
- class handlers: armoured car / light tank destruction moved into the same constants (F11).
Player sees: "Front half fatigue 40 %" style reports, then a named subsystem destroyed (cannot be repaired), then bail,
then KO. Repeated near misses count; one shell counts once.
Cost per blast: a step chain (6 tests) per layer, one commit per shell with up to 15 ladder walks of 30 tests:
at most about 500 tests per shell near a tank, nothing for shells far away (floor test first).
Multiplayer: deterministic; any subsystem pick uses a fixed order or a seeded `rand` that MoW already syncs [I].
Faults solved: F2, F3, F4-F8, F9 (max layer), F11, F14 (subsystems give a real effect); F1 honestly front/back only;
F10 partly (add `volume "track"` and `"wheel"` as subsystem-only inputs); F12 by including the file in {"cannon"}.

### Design C: move the edge cases into the armour data

Changes in the files:
- per area and class: blast threshold and durability in properties/*armor*.ext chosen so that the engine's wound sum
  (5E / durability, adding across layers, one part per structure per blast) breaks body, engine, turret parts at the
  scaled miss distances of section 3; sides come for free (the engine uses the real hit side for thickness);
- the script only marks blast damage as not repairable: blast_hit sets `in_blast` for 0.1 s; `{on break}` with
  `in_blast` counts per part and on the second blast break puts the part to `destroy`.
Player sees: parts going red from near misses like from shots, some of them staying destroyed.
Cost per blast: lowest (engine work only, one tag per blast).
Multiplayer: safe.
Limits: the engine tests each layer against the threshold on its own and locks parts (robz-blast-structure.md), so
repeated near misses below the threshold never add up; the heavy side (80 mm) stays immune to every shell unless its
threshold drops, which also changes AP behaviour (the same area serves shots) [I]. F1 solved, F2-F9 gone (no ladder),
F14 solved, the "repeated near misses" intent lost.

### Better idea the code suggests: B+ with C for subsystems

Use B's per-half ladder for the hull fatigue (the owner's design, repaired and simplified) and C's engine path for
subsystems: lower blast thresholds of tracks, wheels, optics, gun and engine-deck volumes (and the planned fragment
perforation of thin plates from part `redesign`) so near misses break them by the engine, with the `in_blast` +
`{on break}` hook making a second blast break of the same part permanent. Each part of the job goes where the engine is
good at it: per-volume, per-side tests for subsystems; accumulation and permanence in the script.


## 6. Recommendation

B+ with C for subsystems. It keeps the owner's intent (fatigue from blasts the armour table ignores, kept across
repair, ending in bail and a non-repairable KO, one shell counted once), turns 3,700 lines of tag arithmetic into one
include of about 200 lines driven by named constants, removes every arithmetic fault, and adds the subsystem damage the
owner finds missing. It gives up the side and roof distinction the engine cannot see; that is honest about F1 instead
of keeping 9 dead blocks. If the owner wants sides back, the as64 engine change (pass target.hit.side to blast_hit) is
one line in edamageblastwave.cpp but only for as64.

To test on the blast test range (E:\RobZ Realism\robz blast test range\), each with a tag dump (dbg) after every shot:
1. hit_side in a blast: shells on the left, right and roof of a parked tank; does any side block fire (expected no) [T F1].
2. lock: one 81 mm mortar at 5 m, then a 150 mm at 0.5 m on the same face; are points added (today expected no) [T F2].
3. layer order: one 122 mm at 0.5 m, 20 shots; does the core or a ring take the lock [T F9].
4. per class, per step: the distance at which each step fires against section 3's scaled distances.
5. repair: does a part put to `destroy` show as not repairable and stay so through a repair truck [T].
6. crew: bail at T2 with the stun ladder running; do the crew re-board a bailed tank [T].
7. open-top: Wespe and Marder against the same shells as a closed StuG.
8. multiplayer: two clients, a barrage on four tanks, compare tags after (no desync expected).


## 7. Open-top self-propelled weapons as their own group (owner's request)

| Design | How open-top is carried |
|--------|-------------------------|
| A      | a flag `open_top` set on spawn in {"opened tank"} (tank.inc:1527); a fourth column in every step table with the back/top values one step lower and one extra step at E > 2.5; crew stun at lower energies. 15 blocks x 7 steps more to keep |
| B / B+ | its own constants: a lower floor (indirect overpressure into the open compartment), larger k per step, an extra crew effect at T1 (one crew member killed or stunned long) and the roof weight on both halves; one row of constants |
| C      | an `armor_spa_open` class: thin or zero top on the fighting compartment volumes, low blast threshold on gun, optics and crew-compartment volumes; the crew as separate blast targets if the engine treats visible seats so [T, robz-blast-units.md section 10] |

The units note found the open SPGs split today: Wespe, Marder `armor_spa_light`; Nashorn, Hummel, M7, M12
`armor_spa_heavy` (robz-blast-units.md section 5). One open-top group should cover all of them by the `opened` prop
(36 mod defs, classes.tsv), whatever their armour class.


## 8. Questions for the owner

1. Sides: accept front / back only (the engine cannot tell sides in a blast), or keep sides through an as64-only engine change?
2. Should a weak blast ever count, or is the floor (no points below the lowest step) right, with subsystems as the only effect below it?
3. Fatigue per vehicle half (2 ladders) or per area as now (15 ladders, front/back only real)?
4. Should one shell's layers count once (strongest layer), and a rocket salvo within 0.2 s as one blast or several?
5. Which subsystems may be made non-repairable by near misses: tracks, optics, gun, radiators, external fuel, all of them?
6. Is crew bail at level 10 meant to be permanent (no re-boarding) or a temporary bail?
7. Should towed guns and mortars join the system (small table), or stay on their simple handlers?
