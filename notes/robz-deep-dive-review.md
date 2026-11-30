# RobZ Realism: deep-dive review of the suggested new systems (armour first)

| item     | value                                                                                         |
|----------|-----------------------------------------------------------------------------------------------|
| date     | 2026-11-29                                                                                    |
| request  | owner, word for word: "Do a deep dives on the whole suggested new suggested systems in        |
|          | particular all the armor stuff. Suggest changes and find edge cases. 1 Use only expert real   |
|          | test information 2 historical analysis"                                                       |
| what     | one note combining twelve read-only reviews (E:\arsenal-tmp\wave2\*.md): blast-plate,          |
|          | fragments, spall, penetration, after-pen, crew-repair, subsystems, light-open, structures,    |
|          | heat, armour-data, redteam                                                                    |
| designs  | robz-blast-redesign-spec.md (D1-D13, v2 section 12), robz-safety-redesign-plan.md (S1-S10),   |
|          | robz-canister-study.md                                                                        |
| status   | writing only. No mod, tool or git file changed. Nothing run in the game. No new research.     |
| tags     | real world: [R] read in the review session, [K] known from a named document (not opened),     |
|          | [S] second-hand, [N] no expert source; "unsupported" = a number resting only on [K] low, [S]  |
|          | or [N]. Mod and engine: [V] read at path:line, [I] inferred, [T] needs a game run.            |
| paths    | engine paths are under C:\dev\as64\src\game\ ; mod paths under                                |
|          | E:\RobZ Realism\robz realism mod 1.31.0\resource\ (tank.inc = set\interaction_entity\tank.inc)|

Change IDs C1-C46 are this note's own (section 2). Review change numbers are written "blast-plate C1" etc.

----------------------------------------------------------------------------------------------------

## 0. One screen

The ten findings that would change play the most:

1. Today's mod kills tank crews far too easily. Any fg (HE) hit kills each crew seat at 0.7 x the row rate with no
   spall roll, no face and no volume test: about 2.3 of 5 crew die per 150-152 mm hit on a medium tank front, plus a
   17 % permanent knock-out, penetrating or not. Spall rows also fire on track, barrel and ricochet hits. Data fix.
2. After a pierce, every body hit by a round up to 75 mm kills the driver and every turret hit the gunner (1.00):
   about 1.6-1.9 dead per pierce, against about 1 killed or wounded per tank lost in the record ([K] low). Fire
   depends on where the ammunition is (does the pierce reach a loaded rack) and on the load, not on shell filler.
   2026-11-30 owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the ammunition
   is for the most part" - the storage-type factor is removed; the rule goes by rack position and load.
3. The armour data is not a list of plates. One area covers the whole hull, 173 defs have their per-plate (Godny)
   maps overwritten by the macro, 40 macro calls pass body2/body3 values that are silently dropped, roof = belly.
   Sampled plates are 20-65 % off the real figures ([K]). A per-slab generator cannot be built from macro arguments.
4. The planned fragment tail ring is not a chance in the engine: E 0.30 takes 60 HP from every AI soldier (13 HP
   from a player-controlled one) out to 1.15 r_k. Two or three bursts kill every AI man out to about 1.5 r_k.
5. Several planned script constructions cannot work: the spall wrapper `{delay 0.05 {if not "penetrated" ...}}`
   loses the bullet; `pierce` fires once per volume passed (skirt + hull = 2); a shell that holes and bursts in the
   plate gives no pierce event; a restartable delay debounce never closes under a flak stream; shell tags are
   invisible to blast handlers of gun-fired rounds.
6. The interaction flag table is at 127 of 128 names. One more flag name and the game does not start. All new
   state (canister, open-top, direct-hit, spall) must be entity tags.
   Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128 (check: ialint <mod> --game <AS2 install>; it warns
   at 126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6 able names.
7. Welds, bolts, the bow MG ball, hatches, cupolas and the turret ring failed in trials at a blast ratio of about
   0.25-0.5, where the design says "nothing structural". A 122 mm HE on a Tiger II front burst a seam and the MG
   ball and started a fire [S].
8. The plate constant 28 mm/kg^(1/3) sits at the low edge. Soviet direct-fire HE trials [S] put the defeat line
   at 30-36 (32 as the middle). 28 was fitted to the owner's bomb miss table, which has no source [N] and measures
   whole-vehicle kills, not plate breach.
9. Bail rules give tanks away. A bailed tank is empty, so the first enemy crewman to board owns it and any side may
   repair it. Player tanks (every tank in multiplayer) almost never bail. A two-man re-crew re-triggers the bail.
10. Structures break too easily: from 57 mm up, one contact hit breaks every wall rung below bunker, and the v2
   "3 ft concrete" bunker dies to two 75 mm hits. FM 3-06.11 [R]: about 5 direct 155 mm rounds breach 1 m of
   concrete. Fitting a fixed-thickness bunker by cube-root scaling from bomb rows is not valid.

Evidence strength, honestly. Across the ten reviews that grade real-world claims there are about 192 claim rows:
about 28 [R], 79 [K], 60 [S] and 19 [N] (counted by a script from the evidence tables; armour-data adds about 26
plate figures, all [K]; redteam makes no real-world claim). Of the 28 [R], 18 are one review (structures: US
manuals FM 3-06.11, FM 5-103, FM 90-10); 2 are a 2023 laboratory paper on contact charges; 3 are a French INERIS
report quoting THOR, so [R] of [S]; the rest are a 1943 Intelligence Bulletin, Tactical and Technical Trends No. 40
and one archive catalogue entry. No WWII firing-trial report was read first hand: every trial figure (Kubinka,
CAMD RF, the 1942 Soviet HE report, the 1988 155 mm test, ORS 2 brew-up rates) came through blogs, forums or
search summaries. DTIC refused every PDF tried (HTTP 403: THOR, ORS 2 compilation ADA951850, Watertown reports,
mine tests), as did the Report No. 12 PDF, the TNA catalogue page, generalstaff.org and globalsecurity; the Dupuy
Institute site timed out. What this means: the directions of most findings are well backed; nearly every number
outside the structures rungs is unsupported and should be tuned on the blast range, not trusted. The engine and
mod facts ([V] with path:line) are the firmest part of the whole wave.

----------------------------------------------------------------------------------------------------

## 1. Evidence ledger

Claim rows per review (script count of the evidence tables, rows classed by their first tag; approximate):

| review      | rows | [R] | [K] | [S] | [N] | note                                                              |
|-------------|------|-----|-----|-----|-----|-------------------------------------------------------------------|
| blast-plate | 16   | 2   | 3   | 9   | 2   | [R] = He et al. 2023 lab tests; trials all via tankarchives [S]   |
| fragments   | 21   | 4   | 11  | 2   | 2   | 3 of the [R] are [R] of [S] (INERIS quoting THOR); 2 rows [I]     |
| spall       | 22   | 0   | 5   | 13  | 2   | Kubinka transcription read, still [S]; DTIC refused               |
| penetration | 16   | 0   | 16  | 0   | 0   | no primary document opened; all from memory of named books        |
| after-pen   | 18   | 0   | 9   | 7   | 1   | one row (GoH filler masses) marked not evidence                   |
| crew-repair | 17   | 1   | 4   | 9   | 3   | [R] = US Intelligence Bulletin, Apr 1943                          |
| subsystems  | 21   | 1   | 5   | 13  | 2   | [R] = a UEA archive catalogue entry only, findings not read       |
| light-open  | 17   | 0   | 11  | 2   | 3   | TM 5-855-1 row is [S], [K high]                                   |
| structures  | 24   | 18  | 5   | 1   | 0   | FM 3-06.11 (2002), FM 5-103 (1985), FM 90-10 (1979) read          |
| heat        | 20   | 2   | 10  | 4   | 4   | [R] = Tactical and Technical Trends No. 40 (1943)                 |
| armour-data | ~26  | 0   | ~26 | 0   | 0   | plate figures from named books, none opened; SU-100 unsupported   |
| redteam     | 0    | -   | -   | -   | -   | engine and mod only: about 20 findings, all [V]                   |
| total       | ~192 | 28  | 79  | 60  | 19  | plus about 26 [K] plate figures                                   |

Documents that carry the most weight, and documents that would settle the open points:

| review      | carries the weight                                 | would settle it                                    |
|-------------|----------------------------------------------------|----------------------------------------------------|
| blast-plate | He et al., Materials 16(8):2966, 2023 [R]; CAMD RF | NDRC Div. 2 "Effects of Impact and Explosion"      |
|             | 38-11355-832 and Kubinka Tiger II via              | (1946); Rinehart and Pearson (1954); full CAMD     |
|             | tankarchives [S]; UFC 3-340-02 [K] high            | file; the owner's miss-table source (D10)          |
| fragments   | INERIS 207067-2736898 quoting THOR [R] of [S];     | Project THOR Report 47 (DTIC AD0322781); BRL       |
|             | Mott 1947, Gurney BRL 405 [K] high; TC 3-23.30     | lethal-area reports or JMEM/SS for 105 M1, 155     |
|             | [K] high                                           | M107; Ministry of Supply AC reports                |
| spall       | Kubinka Tiger II trial via tankarchives [S];       | NIIBT Kubinka report (TsAMO, Feb 1945); Watertown  |
|             | Aberdeen T-34/KV excerpt [S]; ARL/BRL ballistic-   | WAL 710/715, 710/749; 2 ORS Report No. 12;         |
|             | limit definitions [S]                              | ORO-T-117                                          |
| penetration | Bird and Livingston (2001) [K] medium; MIL-STD-662 | Bird and Livingston obliquity charts; MIL-STD-662  |
|             | [K]; TM 9-1907 [K]; Jentz (1997) [K] medium        | sect. 3; NII-48 preface; Isigny trial (Aug 1944)   |
| after-pen   | ORS 2 Report No. 12 via CMH 7(1) [S]               | DTIC ADA951850 Table VIII; ORO-T-117; TM 9-1904;   |
|             |                                                    | British 3.7-inch ammunition tables                 |
| crew-repair | Intelligence Bulletin Apr 1943 [R]; Dupuy on the   | ORS 2 Report No. 12; ORO-T-117; Wound Ballistics   |
|             | Kursk Data Base [S]; Dupuy, Attrition (1990) [S]   | in WWII (DTIC ADA291697); First Army ordnance      |
| subsystems  | unnamed 1988 155 mm test via StrategyPage [S];     | the 1988 primary report; TNA WO 291/399 (MORU Memo |
|             | Gooderson via warhistory.org [S]; TM-E 30-451,     | 45); UEA SZ/OEMU/46/8/15 and /46/10/3; DTIC        |
|             | FM 5-31 [K] medium                                 | AD0316554, AD0735350                               |
| light-open  | TM 5-855-1 [S] / [K high]; Kinney and Graham [K    | ORO/BRL open-emplacement casualty study; T113 105  |
|             | high]; Bowen DASA-2113 [K medium]; Gabel, LP 12    | mm fragment test (DTIC); TM 5-855-1 clean text     |
|             | [K high]                                           |                                                    |
| structures  | FM 3-06.11 [R]; FM 5-103 [R]; FM 90-10 [R]; FM     | FM 31-50 (1944); AORG reports on HE vs buildings;  |
|             | 5-250 breaching formula [K] high                   | FM 3-34.214 ch 3; Kaufmann and Jurga (Baustaerke)  |
| heat        | TTT No. 40 [R]; Jentz and Doyle via secondary      | Bundesarchiv RH 8 Schuerzen firing reports;        |
|             | sites [S]; Dupuy, Attrition [S]; TM-E 30-451 [K]   | Kennedy 1983 (DTIC ADA220095); ORO-T-117           |
| armour-data | Panzer Tracts, Osprey New Vanguard (Zaloga,        | the same books opened; TM 9-710 / 731 / 735; STT   |
|             | Fletcher), Hunnicutt [K] high to low               | Tiger and Panther reports; Kubinka reports         |
| redteam     | engine source [V]                                  | game runs on the blast range [T]                   |

----------------------------------------------------------------------------------------------------

## 2. Ranked changes (by effect on play)

kind: data = mod data or scripts; tool = a generator / blastscale change; AS64 = needs an AS64 engine change;
both = data now plus an AS64 part. dec = design decision touched ("-" = none).

| ID  | system      | before -> after                               | evidence         | kind | review           | dec   |
|-----|-------------|-----------------------------------------------|------------------|------|------------------|-------|
| C1  | crew (HE)   | today any fg hit kills each seat at 0.7 x the | [I] double count | data | spall C8         | S7    |
|     |             | row rate, no spall roll, no face test         |                  |      |                  |       |
|     |             | (tank.inc:1041-1047) -> delete; HE crew harm  |                  |      |                  |       |
|     |             | comes only from the blast energy bands        |                  |      |                  |       |
| C2  | spall gate  | spall and crew rows fire on track, barrel and | [S] WO 205/1165  | data | spall C9         | S7    |
|     |             | ricochet hits (tank.inc:1039-1049) -> only    |                  |      |                  |       |
|     |             | body / turret / mantlet volumes, no ricochet  |                  |      |                  |       |
| C3  | armour data | macro overwrites Godny maps (173 defs), drops | [V] census; real | data | armour-data 2-8  | S1    |
|     |             | body2/3 (40 calls), roof = belly -> macro     | plates [K]       |      |                  |       |
|     |             | sides 0 where a Godny block exists, _advanced |                  |      |                  |       |
|     |             | macro for the 40 splits, own roof and belly,  |                  |      |                  |       |
|     |             | per-variant tuples, open_top tag with top 0   |                  |      |                  |       |
| C4  | generator   | per-slab rungs from macro args -> per-face    | [V] tool         | tool | armour-data 1    | S1    |
|     |             | plates traced from the model (armorsim: volume|                  |      |                  |       |
|     |             | side byte, angle, mm); report shared includes |                  |      |                  |       |
| C5  | crew (AP)   | body pierce <= 75 mm kills the driver 1.00,   | [K] low;         | data | after-pen C4;    | -     |
|     |             | turret pierce the gunner 1.00 -> 0.5-0.6, by  | unsupported      |      | heat C8          |       |
|     |             | volume hit; HEAT and rocket rows equal to or  |                  |      |                  |       |
|     |             | above AP, never below (section 3, K8)         |                  |      |                  |       |
| C6  | tail ring   | E 0.30 costs each AI man 60 HP (player 13) to | [I], [K]; [T]    | data | fragments 2      | D4    |
|     |             | 1.15 r_k -> tiny coded energy read by the     |                  |      |                  |       |
|     |             | human.inc dispatcher before the stuff branch: |                  |      |                  |       |
|     |             | chance 0.5 at r_k falling to 0 at 3 r_k       |                  |      |                  |       |
| C7  | state       | new flags (canister, open_top, in_blast) ->   | [V]              | data | redteam R1       | all   |
|     |             | entity tags only; ialint flag-count gate in   |                  |      |                  |       |
|     |             | the generator test (127 of 128 today)         |                  |      |                  |       |
| C8  | spall build | {delay 0.05 {if not penetrated}} loses the    | [V] engine       | data | spall C1;        | S7    |
|     |             | bullet -> tag capture in bullet_hit (sp_pend, |                  |      | redteam 1.2      |       |
|     |             | class, face, volume); pierce clears sp_pend;  |                  |      |                  |       |
|     |             | {delay 0} rolls from the tags, clears sp_*    |                  |      |                  |       |
| C9  | once/shot   | pierce fires per volume (skirt + hull, body + | [V]              | data | heat C4; redteam | S7    |
|     |             | engine): rows and counter run 2-3 x -> one-   |                  |      | R7; spall        |       |
|     |             | tick tag on the first pierce; class rows skip |                  |      |                  |       |
|     |             | shield / track unless it is the last plate    |                  |      |                  |       |
| C10 | lodged shot | shell that holes and bursts in the plate gets | [V]              | data | spall; redteam   | S7    |
|     |             | no pierce event, so it spalls AND wounds ->   |                  |      | R6               |       |
|     |             | hit tag + break_armor from "pierce" = its own |                  |      |                  |       |
|     |             | state: heavy band once (section 3, K7)        |                  |      |                  |       |
| C11 | bail/board  | bailed tank is empty: any side boards or      | [V]; denial [S]  | data | crew-repair C1   | S8    |
|     |             | repairs it -> tag "abandoned" 30 s on a bail, |                  |      |                  |       |
|     |             | for good on KO or fire                        |                  |      |                  |       |
| C12 | bail rule   | player bails only on fire / pool 10 / one man;| [S] Dupuy; [V]   | data | crew-repair C3,  | S9    |
|     |             | casualties = empty seats (re-crew loop) ->    |                  |      | C9; redteam R9,  |       |
|     |             | one rule for both sides (player line at most  |                  |      | R13              |       |
|     |             | 10 against AI 6); casualties as event tags;   |                  |      |                  |       |
|     |             | points cleared on re-board                    |                  |      |                  |       |
| C13 | pool KO     | tag destroyed + select 0: AI keeps firing 3+  | [V]; [T]         | data | redteam R12      | S2    |
|     |             | s, hull may be re-boarded -> engine kill path |                  |      |                  |       |
|     |             | (components "body" destroy) [T]               |                  |      |                  |       |
| C14 | fittings    | nothing structural below r 0.5 -> fittings    | [S]; numbers     | data | blast-plate C1;  | S3    |
|     |             | rung: HE r >= 0.25, AP r >= 0.45, riveted     | unsupported      |      | spall C3, C6     |       |
|     |             | 0.05 lower; out: hatch / MG port / vision     |                  |      |                  |       |
|     |             | module, one seat wound; ring jam r >= 0.4     |                  |      |                  |       |
| C15 | plate rule  | c 28 for every plate, fitted to bomb K-kills  | [S] E3-E5;       | data | blast-plate C2,  | S4    |
|     |             | -> c 32 for direct-fire HE on welded rolled   | factors          |      | C3               | D10   |
|     |             | plate; cast 1.1, face-hardened 1.15, riveted  | unsupported      |      |                  |       |
|     |             | 1.2; tank K-kill stays its own rung (E 24)    |                  |      |                  |       |
| C16 | ammo fire   | no rack input (filled/solid step 0.77) ->     | [S] 60-80 % of   | data | after-pen C1     | -     |
|     |             | fire only when the pierce reaches a loaded    | pierces burned;  |      |                  |       |
|     |             | rack zone (hit position); load fills zones    | zone share [I]   |      |                  |       |
| C17 | walls       | wood 5/10, sandbag 10.5/25, brick 10.5/15,    | [R] FM 3-06.11,  | data | structures S1-3, | D8    |
|     |             | concrete 8/25 (all one hit from 57 mm) ->     | FM 5-103         |      | S6               |       |
|     |             | wood 5/20, sandbag 10.5/45, brick 12/45,      |                  |      |                  |       |
|     |             | concrete 12/60                                |                  |      |                  |       |
| C18 | bunkers     | one rung 16/60 (two 75 mm hits kill "3 ft     | [R] FM 3-06.11;  | data | structures S4    | D10   |
|     |             | concrete") -> field bunker 16/60, concrete    | Baustaerke [K]   |      |                  |       |
|     |             | pillbox 35/300 (5 x 155 mm), embrasure volume |                  |      |                  |       |
|     |             | 10.5/30 [T]                                   |                  |      |                  |       |
| C19 | frag radius | metal^0.441, C 3.188 -> metal^0.35, C about   | [S] 0.36,        | data | fragments 1, 6,  | D11   |
|     |             | 4.24; autocannon Q 2.82 -> <= 2.0; grenades   | [I] 0.29; [K]    |      | 7                | D12   |
|     |             | split by body (cast iron x 0.7, sheet x 0.8); |                  |      |                  |       |
|     |             | rockets: explicit warhead metal               |                  |      |                  |       |
| C20 | debounce    | restartable 0.2 s delay: a flak stream keeps  | [V]              | data | redteam R2       | S1    |
|     |             | it open, a barrage counts once -> latch opened|                  |      |                  |       |
|     |             | only above the lowest floor, 0.1-0.15 s       |                  |      |                  |       |
| C21 | allied hits | blast handlers run for allies at full E       | [V]              | AS64 | redteam R5       | S6    |
|     |             | (pool, stun, open-top kill, bail) -> AS64:    |                  |      |                  |       |
|     |             | skip calls.blast when !CanHarm; AS2: document |                  |      |                  |       |
| C22 | track wear  | only the core breaks a track (155 mm 0.46 m)  | [S] 1988 test;   | data | subsystems 1     | D2    |
|     |             | -> wear counter on track blasts E 0.75-3.6:   | unsupported      |      |                  |       |
|     |             | chance 0.15 x E/0.75 (cap 0.6), 3 = break [T] |                  |      |                  |       |
| C23 | open top    | crew rolls on blast E ("overpressure"),       | [K] medium;      | data | light-open C1-3, | D6    |
|     |             | certain kill at E > 4 -> fragment exposure:   | values           |      | C6               |       |
|     |             | chance bands out to r_k and the tail, burst   | unsupported      |      |                  |       |
|     |             | in the bay 80 %; bay box 0.6-0.8 m over rim   |                  |      |                  |       |
| C24 | open list   | about 40 units -> add troop half-tracks,      | [K] medium       | data | light-open C4;   | D6    |
|     |             | carriers, open armoured cars; check Bishop,   |                  |      | armour-data 6    |       |
|     |             | early SU-76; top area 0 for open vehicles     |                  |      |                  |       |
| C25 | slope       | slope = 1/cos for every shell -> per-ammo     | [K] medium;      | AS64 | penetration C1,  | S6    |
|     |             | SlopeFactor (APCBC 45:1.65 60:2.7, APCR       | unsupported      |      | C2, C10, C11     |       |
|     |             | 60:3.3), OvermatchMax > 1; residual-cost fix; |                  |      |                  |       |
|     |             | synced +-3 % pass spread                      |                  |      |                  |       |
| C26 | sub-calibre | APCR / HVAP / APDS ramp on gun calibre -> own | [K] low-medium   | data | penetration C3   | -     |
|     |             | OvermatchDamping x (gun / core) 2.0-2.5       |                  |      |                  |       |
| C27 | uncapped AP | uncapped AP above APCBC at short range in 4   | [K] medium-      | data | penetration C5   | -     |
|     |             | guns -> never above capped, or damping x 1.5  | high             |      |                  |       |
| C28 | HEAT LOS    | HEAT gets the overmatch ramp (75 HEAT on 30   | [K] medium       | data | penetration C4   | -     |
|     |             | mm at 60 deg: 47 mm, not 60) -> damping 10    |                  |      |                  |       |
| C29 | mines       | Teller cuts a track only by E 23 vs 22.5;     | [K] TM-E 30-451, | data | subsystems 5, 6; | -     |
|     |             | belly read as front/back with roof mm -> mine | FM 5-31          |      | redteam R17      |       |
|     |             | tag forces a track break; belly mine: driver  |                  |      |                  |       |
|     |             | wound, slowed, no KO [T]                      |                  |      |                  |       |
| C30 | direct hit  | flag per vehicle from any fg hit (autocannon  | [V]              | data | redteam R4       | -     |
|     |             | + artillery = contact wear) -> shell_big and  |                  |      |                  |       |
|     |             | up, one tick, slab floor still applies        |                  |      |                  |       |
| C31 | big blasts  | anchor blocks (Sturmtiger, rockets, Karl) and | [V]              | data | redteam R10;     | D13   |
|     |             | scripted waves (generic.inc, barrels, cook-   |                  |      | blast-plate      |       |
|     |             | off) off the v2 profile -> v2 core, ring cap  |                  |      |                  |       |
|     |             | 3.5, every {blastwave} through blastscale     |                  |      |                  |       |
| C32 | HEAT blast  | heat_dmg ring 6.8 m (75) / 18.4 m (150);      | unsupported;     | data | heat C5-C7, C9   | D1    |
|     |             | rockets keep the old ring; jets on No.73 and  | jets [K] medium  |      |                  |       |
|     |             | RPG-40 -> ring 0.8 x the gun's HE; rocket     |                  |      |                  |       |
|     |             | fillers by type; W_eff 0.3 for wear; jets 0   |                  |      |                  |       |
| C33 | skirts      | 10 mm, costs only its thickness -> 5 hull / 8 | [R] TTT 40;      | both | heat C1-C3;      | -     |
|     |             | turret; pierce-hook stop chance AT rifle 0.8, | chances [N]      |      | armour-data      |       |
|     |             | jet 0.3 (unsupported); AS64 stand-off loss    |                  |      |                  |       |
| C34 | spall out   | kill_crew at the row rate, no plate quality ->| [N] / [S];       | data | spall C4, C5,    | S7    |
|     |             | one seat per event: 60 % stun, 25 % wound,    | unsupported      |      | C7, C10          |       |
|     |             | 15 % kill; d/t weight; plate_brittle x 1.4 /  |                  |      |                  |       |
|     |             | plate_tough x 0.8; +0.1 per pool step         |                  |      |                  |       |
| C35 | bleeding    | 10 % bleed roll per layer (human.inc:755);    | [I]              | data | fragments 3      | -     |
|     |             | v2 layers give 27-41 % per burst -> once per  |                  |      |                  |       |
|     |             | burst, on the strongest band [T]              |                  |      |                  |       |
| C36 | posture     | blast_crawl 1.25, cover 1.5 -> 1.5 / 2.0 [T]  | [K] low-medium   | data | fragments 9      | -     |
| C37 | perforation | plate law 8 mm at 10 g / 1000 m/s, one large  | [R] of [S] THOR; | tool | fragments 4, 5,  | D7    |
|     |             | fragment -> THOR (13.8 mm) and a Mott count;  | [S] TM 5-855-1   |      | 10; light-open   |       |
|     |             | soft-skin 3 mm rung T 1.9 -> 1.0; perf through|                  |      | C7               |       |
|     |             | a hull -> one crew wound roll, not a kill     |                  |      |                  |       |
| C38 | occupants   | garrison safe until a wall part breaks -> a   | [R] FM 3-06.11;  | data | structures S5    | -     |
|     |             | felt hit spawns an inner wave E 0.3 to 3 m    | [T]              |      |                  |       |
|     |             | (stun / bleed only)                           |                  |      |                  |       |
| C39 | barrel      | T 6.25 / D 12: two 155 mm bursts at 3 m break | [N]              | data | subsystems 4     | -     |
|     |             | the gun -> T 10.5 / D 30, dent chance 0.05    |                  |      |                  |       |
| C40 | subsystems  | 12.5 rungs need volumes no model has -> one   | [V]; [S] 1988;   | data | subsystems 2, 3  | -     |
|     |             | {on blast_hit min_energy X} per virtual part  | unsupported      |      |                  |       |
|     |             | with a chance; fittings floor 0.38 -> 0.25 in |                  |      |                  |       |
|     |             | the tail at chance 0.2                        |                  |      |                  |       |
| C41 | modules     | fire = bail now; all sight damage permanent;  | [K]; [S];        | data | crew-repair C5-7 | S5    |
|     |             | flat repair -> ammo fire KO, engine fire 50 % | [R] Int. Bull.   |      |                  |       |
|     |             | out in 10 s; periscope heads field repair;    | 1943             |      |                  |       |
|     |             | repair time by job (track 1, wheel 1.5, idler |                  |      |                  |       |
|     |             | 3 x the base track time)                      |                  |      |                  |       |
| C42 | bail score  | pool 7-8 = 2, pool 9 = 4 -> pool 9 = 2; +2 per| [S] lead;        | data | crew-repair C4   | S2    |
|     |             | non-pen heavy hit in the last 20 s (max 4)    | unsupported      |      |                  |       |
| C43 | no-filler   | no-filler fuel leak x 0.71 (cars 0.22), body  | [K] low          | data | after-pen C2, C3 | D9    |
|     |             | destroy x 0.50 -> fuel x 1.0, destroy x 0.90  |                  |      |                  |       |
| C44 | near limit  | tool band 0.7-1.0 vs engine band about 0.8-   | [V]; [I]         | both | spall C2;        | S6    |
|     |             | 0.91 -> one number; AS64 event armor_stop     |                  |      | penetration C12  | S7    |
|     |             | with energy / effective armour as its value   |                  |      |                  |       |
| C45 | cost        | 5 layers, each an N^2 trace pass; tail to 2   | [V]              | both | redteam 4, R20   | -     |
|     |             | r_k; rand per layer (1 in 4.3e9 crash) ->     |                  |      |                  |       |
|     |             | merge kill + tail, r1 <= 30 m, pool sums in   |                  |      |                  |       |
|     |             | the closing handler, one roll per event       |                  |      |                  |       |
| C46 | towed guns  | nothing until the pool (S10) -> tyre, sight,  | [K] low; [N]     | data | light-open C8,   | S10   |
|     |             | recuperator rungs; front-arc shield volume    |                  |      | C9               |       |

Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128 (check: ialint <mod> --game <AS2 install>; it warns at
126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6 able names.

----------------------------------------------------------------------------------------------------

## 3. Conflicts

K1. Plate constant: design 28 against review 30-36.
- Design (safety plan 2.2, decision S4): t = 28 mm x W^(1/3). It reproduces the owner's Mk 82 and Mk 84 tank K-kill
  miss distances on an 80 mm side plate (0.70 / 1.71 m against 0.7 / 1.7 m), and one 152 mm Panther breach fits
  any c >= 24.4.
- blast-plate: Soviet direct-fire trials [S] bracket c at 30-36 for cased shells: a 76 mm HE breached a 30 mm Pz
  III side (r 0.83 at c 28, 1.01 at 34), a 75 mm only dented a 30 mm StuG cover. The bomb K-kill at 0.7 m is a
  whole-vehicle event (roof 30 mm, belly 20 mm, running gear, shock) [I], so one constant ties two facts together;
  that both bombs fit only tests the cube-root core, as the plan itself says. The table's source is [N] (D10) and
  no source states the cube-root exponent for breach [N].
- Favoured: the review. Its evidence is [S] but about plates; the design's anchor is [N] and about whole vehicles.
  The form itself survives: the one [R] lab series (bare TNT on 17 mm) lands in the right band with K 3.
- Recommendation: decouple. Plate rule c 32 for direct-fire HE on welded rolled plate (rests on [S]; plate-kind
  factors unsupported). Keep the tank K-kill rung (E 24 at the hull) fitted to the miss table, labelled [N] until
  D10 is answered. Do not also raise K to 1.3 for direct fire (blast-plate C4, [I]): that is the same step again.
  Re-run the safety table afterwards, since every E_def and the 0.5 floor move.

K2. Fragment exponent: design 0.441, the spec's "real 0.24", review about 0.35.
- Design (spec 12.2, D11 recommend keep 0.44): B = 0.441 is a free fit to today's roster ("a fit, not physics").
- Spec 12.2: M67 5 m, 105 mm M1 12.6 m, 155 mm M107 18 m give metal^0.24.
- fragments: 0.24 mixes the M67 lethal-radius rule with JMEM lethal areas of shells and should not be used. The
  two shell anchors alone give 0.36 [S]; a density + 80 J model gives 0.29 [I]. Proposes 0.35, C about 4.24.
- Favoured: 0.35. Its anchors compare like with like; 0.24 does not; 0.441 is a roster fit. All anchors are [S] or
  [I], so 0.35 is still unsupported in the strict sense.
- Recommendation: 0.35 for gun shells, mortars keep their Q; grenades and 20 mm get their own radius or exponent.
  Reason: it ends the 20 mm / 37 mm inversion (3.26 against 2.53 m) and the heavy-end over-reach (Karl 89 -> 60 m)
  while artillery stays near today (105 mm 10.1 -> 10.6 m).
  Corrected 2026-11-29, owner: "the amount of metal should make the chance of damage/kill rings larger. The overall kill
  range was supposed to stay about the same as when filler was just being factored in". The metal figure is the reach of
  the chance rings, not the kill radius; the blast rework waits for the owner's choice of option (robz-open-items.md
  N-42).

K3. Fragment tail ring: chance or fixed health loss. The reviews disagree here.
- Design (spec 12.8): E 0.30 from 1.15 to 2.0 r_k "with the human.inc chance gate".
- fragments: human.inc blast_hit_main always runs health_damage_blast (human.inc:786-793 [V]), which costs AI
  soldiers 200 x E HP (eIA_Actor.cpp:692-704, edamage.cpp:38-60 [V]): 60 HP at E 0.30. A player-controlled man
  takes 125 x PF(0.3), about 13 HP. Real hit chance beyond R50 falls about as (R50/R)^2 [I].
- redteam (section 4, cost): "human.inc gates the chance on E < 0.59" and proposes merging kill and tail layers.
- Favoured: fragments, which cites the lines; the redteam remark is a side note without a line. Both may be true at
  once (a chance on the kill step while the HP loss always applies) [I]. Settle on the range (section 7).
- Recommendation: build the tail as a tiny coded energy read before the `stuff ""` branch, as canister_ring is
  (human.inc:716-746). A merged kill + tail layer for cost is fine only if it is a coded chance too.

K4. Bunker thresholds: cube-root fit against a fixed wall thickness.
- Design (spec 12.3): bunker rung 16/60 fitted with Z = R / filler^(1/3) to the "3 ft concrete" rows (Mk 82
  1.8-2.7 m, Mk 84 4.8 m); one-hit core to 0.27 s_b.
- structures: Hopkinson scaling holds only when the target scales too. A 0.9 m wall against 155 mm (W^(1/3) 1.9) is
  like a 2.1 m wall against a Mk 82: no breach. FM 3-06.11 [R]: about 5 direct 155 mm rounds for a breach in 1 m;
  a 60 mm direct hit will not collapse a properly built bunker; 120 mm crushes field works.
- Favoured: structures (scaling law plus [R] manuals; the bomb table is [N]). The plate rule t = c W^(1/3) is not
  hit by this flaw, because there the thickness scales with W^(1/3).
- Recommendation: split the rung (C18) and drop the bomb table as a fit target for concrete. If the owner wants
  bombs to kill pillboxes: a contact Mk 82 in 2 hits, a Mk 84 in 1.

K5. Fittings rung threshold: blast-plate 0.3 against spall 0.25 / 0.45.
- blast-plate C1: joint rung at r >= 0.3, riveted 0.25, turret-ring jam 0.4. spall C3 / C6: HE >= 105 mm in contact
  r >= 0.25, AP r >= 0.45, riveted 0.3. Design: nothing below 0.5.
- The main case (122 mm HE on the Tiger II upper front) sits at r 0.29 with c 28: a 0.3 rung misses it.
- Recommendation: one table for blast and spall: HE 0.25, AP 0.45, riveted 0.05 lower, ring jam 0.4. All numbers
  unsupported; the direction rests on [S] trials in both reviews.

K6. Spall "only when not penetrated": design wrapper against the engine.
- Plan 7.4: `{delay 0.05 {if not "penetrated" ...}}`. spall and redteam [V]: a plain delay runs with a fresh, empty
  command (eInteractionEntity.cpp:166-168), so stuff, hit_side and volume never match inside it. spall offers
  `delay_ex` as a fallback [T]; redteam [V eIA_Generic.cpp:103-127]: delay_ex keeps only the LAST call's command.
- Recommendation: tag capture (C8). Reason: it works on AS2 and AS64 and does not depend on which call came last.

K7. Shell that holes the plate and bursts in it (no pierce event).
- spall: treat it as the heavy band (a lodged APHE gives a heavy scab, real behind-armour risk).
- redteam R6: it is read as non-penetrating and spalls on top of the engine wound: count it as penetrated.
- Recommendation: a third state, "burst in plate": heavy band once, the engine wound stays, no second internal
  roll [I]. Reason: keeps the real effect spall names without the double count redteam names.

K8. Crew kill after a pierce: lower AP or raise rockets.
- after-pen C4: body kill_driver and turret kill_gunner_main 1.00 -> 0.5-0.6 (about 1 casualty per tank lost,
  [K] low). heat C8: rocket rows driver 0.50 -> 1.00 "as AP" (infantry rockets 13 % of US losses, 21 % of crew
  casualties, [S]). The Dupuy figure is per tank lost, not per pierce.
- Recommendation: AP 0.5-0.6 and HEAT / rocket rows at the same level or a little above, never below. Unsupported.

K9. Per-slab generator from macro arguments (plan 0.5, 3.3) against the data. armour-data [V]: one area per hull
  (tank_unarmed.ext:638-654), a nonzero macro value beats the volume's own thickness (eGameEntityArmor.cpp:134),
  top = bottom (:131-133), 40 split args dropped. The engine facts decide it: the generator must read traced faces
  from the model (C4) after the data fixes (C3). Hand work estimate [I]: about 230 of 285 armoured defs.

K10. Running gear and near misses: owner D2 against subsystems. D2 (answered): direct hits only; 155 mm reaches a
  T-54 track at 0.46 m. subsystems: an unnamed 1988 155 mm test [S] says bursts within about 30 m usually
  immobilised tanks; a JMEM "effective miss distance" is an equivalent-area figure, so partial damage beyond it is
  expected [I]. Recommendation: keep the one-hit M-kill at the miss distance (the owner's call); offer the
  chance-based wear counter (C22) as an option, numbers unsupported, fitted on the range.

K11. Open-top mechanism: owner's "more vulnerable to indirect overpressure" against light-open. Lethal overpressure
  reaches only 2-3 m for 105 mm, 3-5 m for 155 mm (Kinney-Graham [K high], Bowen [K medium]); fragments over the rim,
  air and tree bursts and grenades drove the losses [K medium / high]. Recommendation: re-key to fragments (C23).

K12. Bail for player vehicles: S9 (only fire, pool full, one man) against crew-repair C3 (player bails at score 10,
  AI 6) and redteam R13 (one rule; in multiplayer every tank is a player tank). Recommendation: one rule; a higher
  player line (10) only if the owner wants players to keep control. Reason: S9 switches bail off in multiplayer.

K13. KO lock: crew-repair C2 (tag "abandoned" + able select 0) and redteam R12 (engine kill path). Not exclusive:
  engine kill for a pool-full KO (AI, minimap and stats see it), "abandoned" for a temporary bail (C11).

K14. Near-limit band: plan 7.2 wants a tool band 0.7-1.0. The engine already has a pierced-not-passed band from
  projectileDamageThreshold: penetration gives 0.77-0.91 (thresholds 1.10-1.30, the howitzer preset included),
  spall gives 0.80-0.91 (1.10-1.25). The two figures differ only by that preset; neither review is wrong. Pick one
  number (C44); on AS64 pass the real ratio.

K15. Spec 5.3 against 12.5 (subsystems): 5.3 says barrels and road wheels take ring and core only, 12.5 gives them a
  rung the perf layer reaches. 12.5 is the v2 intent, but subsystems then proposes moving the barrel back above the
  perf cap (C39). Mark 5.3 superseded and adopt C39.

K16. "One part per structure per blast" (suggestions note, design C) is wrong for tanks: every reached vehicle part
  gets its own hit per layer (edamageblastwave.cpp:148-195 [V]). For buildings the lock is script-made and lasts
  0-1 s of clock phase, not one blast (eEntityStructureRoot.cpp:115-120, :235-255 [V]).

K17. Plate quality factors point the same way but differ in form: blast-plate cast 1.1 / face-hardened 1.15 (more
  blast damage), spall plate_brittle x 1.4 / plate_tough x 0.8, penetration cast thickness x 0.92, armour-data
  cast 0.9-0.95. All unsupported. Recommendation: one `cast` / `plate_brittle` tag per volume, read by all three.

K18. Failed HEAT and spall: spall says HEAT only in an r >= 0.9 band; heat says a non-perforating jet leaves a
  crater with little or no scab [K medium]. Recommendation: heat's rule, no spall from a jet that stops.

----------------------------------------------------------------------------------------------------

## 4. Edge cases

kind: data / AS64 / tool / "-" (test or accept). T = only a game run can tell.

| scenario                 | today or design            | really / should          | fix                    | kind | T   |
|--------------------------|----------------------------|--------------------------|------------------------|------|-----|
| EXPLOITS                 |                            |                          |                        |      |     |
| own 20 mm flak sprays    | restartable debounce stays | each shell counts        | latch (C20)            | data |     |
| near own tank under fire | open, barrage counts once  |                          |                        |      |     |
| autocannon fg hit, then  | direct-hit flag makes ring | near miss = ring only    | flag shell_big+, one   | data |     |
| artillery 2-4 m away     | and perf contact wear      |                          | tick (C30)             |      |     |
| uncapped AP point blank  | best round in the rack     | shatters on hard or FH   | C27                    | data |     |
|                          |                            | plate [K] medium-high    |                        |      |     |
| aim at a Godny "right"   | Tiger II lower glacis 80,  | 100 mm / 140 mm cast     | C3                     | data |     |
| slot face                | Jumbo nose 76: false weak  | [K] high                 |                        |      |     |
| capture after a bail     | first enemy boarder owns   | crews denied tanks [S]   | abandoned 30 s (C11)   | data | T   |
|                          | it; any side repairs       |                          |                        |      |     |
| shoot near an AI tank to | bail, then walk in         | no instant capture       | C11                    | data |     |
| bail and take it         |                            |                          |                        |      |     |
| player tank as pillbox   | player crews almost never  | crews left under fire    | one bail rule (C12)    | data |     |
|                          | bail; in MP all players    | [S]                      |                        |      |     |
| take direct control of a | tail costs 13 HP, not 60   | same odds for AI and     | coded chance (C6)      | data | T   |
| squad under a barrage    |                            | player                   |                        |      |     |
| 20 mm spam on KV-1 front | 7 % spall per round, ~76 % | scoops, no spall         | r band + d/t (C34)     | data |     |
|                          | over 20 rounds (today)     |                          |                        |      |     |
| open top parked in woods | safe if trees do not burst | forest was the worst     | test tree bursts       | -    | T   |
|                          | shells                     | place [K] medium         |                        |      |     |
| virtual optics repair    | crew fixes in seconds      | spare heads, minutes     | repair 30-60 s (C41)   | data |     |
| own barrage danger-close | pool, stun, open-top kill  | no harm with FF off      | C21                    | AS64 |     |
|                          | apply with FF off          |                          |                        |      |     |
| PLATE AND BLAST          |                            |                          |                        |      |     |
| 122-152 mm HE on a Tiger | r 0.29-0.35: nothing       | welds and MG ball fail,  | fittings rung (C14)    | data |     |
| or Tiger II front        |                            | crew hurt, fire [S]      |                        |      |     |
| 75 mm HE spam on a 50 mm | never any wear (r 0.49)    | plate holds, welds crack | fittings counted per   | data |     |
| StuG front               |                            | [S]                      | half                   |      |     |
| riveted tank (Pz 38(t),  | treated as welded          | bolts and rivets fly at  | riveted rung (C14)     | data |     |
| M3 Lee, Chi-Ha)          |                            | low r [S] / [K] low      |                        |      |     |
| blast above 50 kg        | t_def grows as W^(2/9)     | plate law stays W^(1/3)  | c W^(1/3) for plates,  | data |     |
|                          |                            | [I]                      | switch only for radii  |      |     |
| ground burst 0.3 m from  | core at full value         | track break, no hull     | core only with the     | data |     |
| a track                  |                            | breach [I]               | direct-hit flag        |      |     |
| HE on an open hatch or   | read as the deck plate     | blast enters [I]         | open-top rule          | data | T   |
| grille                   |                            |                          |                        |      |     |
| sloped plate (Panther    | r on which thickness?      | no test read [N]         | LOS mm until tested    | data |     |
| glacis 80 at 55 deg)     |                            |                          | [I]                    |      |     |
| FRAGMENTS AND INFANTRY   |                            |                          |                        |      |     |
| barrage on AI men at     | 35-50 HP each round; 2-3   | about 20-30 % per round  | C6                     | data | T   |
| 1.3-1.5 r_k              | rounds kill all            |                          |                        |      |     |
| 20 mm against 37 mm HE   | 20 mm kills farther (3.26  | 37 mm about 3 x the 20   | C19                    | data |     |
|                          | against 2.53 m)            | mm [I]                   |                        |      |     |
| rocket "metal"           | mass - filler counts motor | warhead case only        | explicit metal (C19)   | data |     |
|                          | and propellant             |                          |                        |      |     |
| Karl / 305 mm, metal     | r_k 89 m (+212 % on 305)   | about 60 m at 0.35       | C19 + filled masses    | data |     |
| guessed 400 kg           |                            |                          |                        |      |     |
| tree or air burst over   | prone factor still shrinks | prone helps little       | note it; range test    | -    | T   |
| prone men                | the distance               | [K] medium               |                        |      |     |
| Goliath or steel-cased   | Q 0: no fragments          | the case fragments       | Q of a shell case for  | data |     |
| charge                   |                            |                          | cased charges [I]      |      |     |
| grenade at a half-track  | M24 holes 5-8 mm at 1-2 m  | grenade fragments hole   | cap grenades at 3 mm   | data |     |
|                          |                            | sheet only               |                        |      |     |
| SPALL AND NON-PEN        |                            |                          |                        |      |     |
| MG burst or two guns in  | shared "penetrated" flag;  | each shell judged alone  | one roll per tick,     | data |     |
| 0.2 s                    | second delay replaces the  |                          | clear sp_* each roll   |      |     |
|                          | first timer [V]            |                          |                        |      |     |
| shot shatters            | "penetrated" not set: it   | little spall             | skip when the          | data |     |
| (bullet_detonate)        | spalls (tank.inc:126-137)  |                          | shell_shattered tag    |      |     |
| shell class with no      | every hit counts as non-   | -                        | lint: every class has  | tool |     |
| pierce row               | pen [I]                    |                          | a pierce row           |      |     |
| HE in contact            | bullet_hit kills + spall + | one effect               | C1                     | data |     |
|                          | blast bands                |                          |                        |      |     |
| PENETRATION              |                            |                          |                        |      |     |
| energy = eff - 0.1 mm    | always fails; wound band   | 50 % zone, bulge, spall  | +-3 % spread (C25)     | AS64 |     |
|                          | only                       | [K] medium               |                        |      |     |
| 128 mm shot, 20 mm plate | eff 115 mm: passes         | ricochet [K] low-medium  | pre-pen ricochet by    | AS64 |     |
| at 80 deg                |                            |                          | obliquity and t/d      |      |     |
| skirt + side + inner wall| second plate costs double  | residual about pen - LOS | residual fix (C25)     | AS64 |     |
|                          | at m_energy < 1            |                          |                        |      |     |
| 76 mm HVAP on Panther    | passes to about 230 game m | sub-calibre weak on 55   | C25 + C26              | both |     |
| glacis                   |                            | deg [K] low-medium       |                        |      |     |
| 0-deg table, 30-deg      | 162 x cos 30 = 140 mm for  | German 30-deg test 120   | source column per row  | data |     |
| target                   | KwK 36                     | at 100 m [K] medium      | (penetration C6)       |      |     |
| AFTER A PIERCE           |                            |                          |                        |      |     |
| rack over 200 %, solid   | 0.70 chance of a blow-up   | steep but plausible with | rack zones first (C16) | data |     |
| shot                     |                            | a full rack [K]          |                        |      |     |
| `cumulative` tested      | big HEAT may get 6 points, | -                        | move cumulative_big up | data | T   |
| before `cumulative_big`  | not 8                      |                          |                        |      |     |
| shell_big_no_filler      | bullet_detonate on a round | fragments, no burst      | inert detonate effect  | data | T   |
| shatter (0.025)          | with no filler             |                          |                        |      |     |
| CREW, BAIL AND REPAIR    |                            |                          |                        |      |     |
| bot crew after a bail    | bot Lua cannot order a     | crew may stand by forever| bots: stun 20 s, emit  | data | T   |
|                          | re-board (AI-13)           |                          | only on fire / KO      |      |     |
| crew re-boards a burning | re-enable after 20 s       | never                    | abandoned while any    | data |     |
| tank                     |                            |                          | fire tag is set        |      |     |
| seat refilled after a    | casualty point may undo    | count once               | one-way tag per death  | data | T   |
| death                    |                            |                          |                        |      |     |
| MG fire on an immobile   | "hit in 10 s" counts any   | crews ignore MG on armour| gate on shell classes  | data |     |
| tank                     | bullet                     |                          |                        |      |     |
| repair truck at a pool-  | able repaired 0            | must not loop            | test the AI order      | -    | T   |
| full tank                |                            |                          |                        |      |     |
| SUBSYSTEMS AND MINES     |                            |                          |                        |      |     |
| Teller under a track,    | E 21.4 < 22.5: track only  | broken every time [K]    | mine tag rule (C29)    | data | T   |
| 0.15 m ray distance      | 95 % worn                  |                          |                        |      |     |
| mine under the belly     | belly judged with the roof | floor deforms, crew hurt | belly rule (C29)       | data | T   |
| centre                   | mm, booked front/back      | [K] / [S]                |                        |      |     |
| 16-rocket salvo in 0.2 s | de-dup counts one burst    | each burst counts        | rocket window 0.05 s   | data |     |
| bomb on the engine deck  | unbroken body volume       | grille, radiator, fire   | virtual cooling on any | data |     |
|                          | shields the engine         | [S]                      | top first hit          |      |     |
| side burst on a skirted  | skirt absorbs all its rays | skirts stop fragments;   | count shield blasts on | data |     |
| tank                     | unless it breaks           | hull contact still counts| the hull half, lower   |      |     |
| OPEN TOP AND LIGHT       |                            |                          |                        |      |     |
| closed light tank vs open| both safe beyond 3.9 m     | SPG crew at risk out to  | C23                    | data |     |
| SPG, 105 mm at 5 m       |                            | r_k                      |                        |      |     |
| grenade into the bay     | 30 % wound (M24) or none   | whole crew at risk       | bay burst 80 % (C23)   | data | T   |
| truck-bed passengers,    | depends on the engine      | exposed like standing men| test; bed volume if    | data | T   |
| tank riders              | reaching seated men        |                          | needed                 |      |     |
| SdKfz 222 mesh roof      | not in the group           | mesh stops grenades, not | in group, no grenade   | data |     |
|                          |                            | fragments                | rule                   |      |     |
| STRUCTURES               |                            |                          |                        |      |     |
| delay fuze on walls      | every HE bursts on the face| delay bursts inside (FM  | thin walls: high       | data | T   |
|                          |                            | 5-103 [R])               | detonationThickness    |      |     |
| 2 kg dynamite on a       | one hit kills the v2       | 3 ft RC needs 100+ lb    | pillbox 35/300 (C18)   | data |     |
| pillbox                  | bunker                     | [K]                      |                        |      |     |
| near miss on a brick     | ring alone breaks a wall   | indirect fire weak       | brick D 45 (C17)       | data |     |
| house                    | part to 0.74 s_b           | against walls [R]        |                        |      |     |
| fragments on concrete    | perf chips walls, bridges, | 4-6 in concrete stops    | concrete T 12 (C17)    | data |     |
| (v2)                     | rails 10-23 m out          | 82-152 mm at 50 ft [R]   |                        |      |     |
| tail on props            | windows 1.43 r_k, dynamite | windows: right order [K] | dynamite needs E > 0.5 | data |     |
|                          | 1.29 r_k, barrels 1.62 r_k |                          |                        |      |     |
| Mk 84 or Karl on houses  | houses break only to 2.3-  | wrecked tens of metres   | accept, or a block for | data |     |
|                          | 5.6 m                      | out [K] low              | > 50 kg                |      |     |
| HEAT AND SKIRTS          |                            |                          |                        |      |     |
| PTRD on a skirted Pz IV  | 10 mm lost, side holed     | bullet yawed or broken   | stop chance (C33)      | data | T   |
| side                     |                            | [S]                      |                        |      |     |
| hollow charge on a skirt | pierce runs twice; counts  | jet weakened, amount [N] | C9 + C33               | data |     |
|                          | as penetrated              |                          |                        |      |     |
| resting hollow charge on | may fire sideways, miss    | jet normal to the plate  | use the surface normal | AS64 | T   |
| a deck                   |                            |                          |                        |      |     |
| HEAT at a grazing angle  | never ricochets            | fuze failures [K] low    | graze stop > 70 deg    | data | T   |
| ENGINE, COST, SAVES      |                            |                          |                        |      |     |
| rear-turret vehicle      | burst in front booked as   | -                        | one turret pool        | data |     |
| (Hummel, Wespe, SU-76)   | "turret back"              |                          |                        |      |     |
| save during a long tail  | freed memory read; part    | -                        | r1 <= 30 m; AS64 soft  | both | T   |
| ring                     | hit twice after load       |                          | links                  |      |     |
| save across mod versions | delays saved by action     | -                        | state in tags; note in | data |     |
|                          | index                      |                          | CHANGES.md             |      |     |
| canister at men in a line| first man shields the rest | front rank only          | accept, or 2 layers    | data | T   |
| canister ring friendly   | carrier's player undefined | -                        | test both sides        | -    | T   |
| fire                     |                            |                          |                        |      |     |
| events per entity info   | at most 255, about 150 used| event 255+ never called  | generated handlers <60 | tool |     |

----------------------------------------------------------------------------------------------------

## 5. Defects in today's mod (found along the way; not design issues)

Ranked by effect on play. Paths are as the reviews give them.

| #  | defect (review)                                    | where                        | state / fix              |
|----|----------------------------------------------------|------------------------------|--------------------------|
| 1  | fg shells kill each crew seat at 0.7 x the row rate| tank.inc:1041-1047; KO at    | delete (C1); drop the    |
|    | with no spall roll and no face test: ~2.3 of 5 dead| tank.inc:1110-1129           | spall KO (S7)            |
|    | per 150-152 mm hit on a medium front, 17 %         |                              |                          |
|    | permanent KO (able repaired 0) (spall)             |                              |                          |
| 2  | spall and crew rows fire on track, barrel and      | tank.inc:1039-1049           | volume gate (C2)         |
|    | ricochet hits; gates are stuff + hit_side only;    |                              |                          |
|    | AP rows ignore the plate (highvel_small 0.07 on a  |                              |                          |
|    | Pz II and a KV-1 front alike) (spall)              |                              |                          |
| 3  | every body pierce <= 75 mm kills the driver, every | tank_medium.inc:419, 424,    | C5                       |
|    | turret pierce the gunner (1.00) (after-pen)        | 602, 607                     |                          |
| 4  | pierce runs per volume with no guard: a skirt pass | tank.inc:122-190; eBullet    | C9                       |
|    | rolls track_hit / gun_hit and sets "penetrated",   | .cpp:888-890; penetration_   |                          |
|    | hiding spall; the counter steps 2-3 x per shot     | safety.inc:1-30              |                          |
|    | (heat, redteam)                                    |                              |                          |
| 5  | Godny plate maps overwritten in 173 defs: the      | defs; precedence eGameEntity | C3                       |
|    | "right" slot (glacis, nose, lower glacis) takes the| Armor.cpp:134                |                          |
|    | side value (Tiger II lower glacis 80 vs 100 [K],   |                              |                          |
|    | Jumbo nose 76 vs 140, M4A3E8 nose 38); internal    |                              |                          |
|    | 0.1 mm walls get full armour, plates stack (t34_1, |                              |                          |
|    | pz4h, pz6e) (armour-data)                          |                              |                          |
| 6  | macro arguments silently dropped: 40 calls pass    | tank_unarmed.ext:638-654     | C3                       |
|    | body2 / body3 to one-area macros (M4A1, Churchill  |                              |                          |
|    | VII body3 140, Pershing body2 76) (armour-data)    |                              |                          |
| 7  | roof = belly in one area (74 hull tuples use 22);  | eGameEntityArmor.cpp:131-133,| C3                       |
|    | 1- and 2-value forms fill the roof with front or   | 434-447                      |                          |
|    | side (pz1 turret 8 6, m8, nimrod, grille, bt7a);   |                              |                          |
|    | open tops get roofs (M10 19, carrier 8)            |                              |                          |
| 8  | sampled plates far off [K]: Cromwell 102 on every  | def lines, armorsim traces   | C3, per unit             |
|    | body face (glacis x 3.4); Matilda I side 30 vs 60, |                              |                          |
|    | roof 60 vs 10; Tiger driver plate 62 vs 100; Chi-Ha|                              |                          |
|    | rear 7 vs 20; Hetzer side 15 vs 20; is2 / is2_44   |                              |                          |
|    | and kv1 / kv1_42 share tuples; pz5a roof 17, pz5g  |                              |                          |
|    | 30 (real 16)                                       |                              |                          |
| 9  | interaction flag table at 127 of 128: the next new | eTaggedFlags.h:31-37; ialint | tags only (C7)           |
|    | flag name stops the game loading (redteam)         |                              |                          |
| 10 | canister rings (E 0.0001) set blasted_* locks      | tank\safeties\blast_safety   | being fixed by another   |
|    | before the energy test, so real HE fire then does  | .inc:35-36                   | job now                  |
|    | not count (redteam)                                |                              |                          |
| 11 | blast handlers run for allied vehicles at full E   | edamageblastwave.cpp:327-338 | C21                      |
|    | with friendly fire off (redteam)                   |                              |                          |
| 12 | safety KO is a tag: AI keeps firing at the "dead"  | tank.inc:41-58               | C13 [T]                  |
|    | tank 3+ s, the empty hull may be re-boarded        |                              |                          |
|    | (redteam, crew-repair)                             |                              |                          |
| 13 | every AP hit on metal spawns a blastwave at the    | generic.inc:96-121           | C31                      |
|    | target's origin (c4 1, r0 3-6, r1 5-9), off any    |                              |                          |
|    | profile (redteam)                                  |                              |                          |
| 14 | uncapped AP above capped at short range: 57mm_oqf  | gun files :12-17             | C27                      |
|    | 135 vs 115, 75mm_m3 109 vs 88, 2-pdr 82 vs 73, 76  |                              |                          |
|    | M79 155 vs M62 122 (penetration)                   |                              |                          |
| 15 | HEAT ring far too wide (75 mm HEAT 6.8 m, 150 mm   | shell\.presets:253-264       | C32                      |
|    | 18.4 m); some values re-fitted from GoH fillers    |                              |                          |
|    | (heat)                                             |                              |                          |
| 16 | HEAT shares the AP overmatch ramp (one table for   | gun\gun.pattern:107-114      | C28                      |
|    | all guns) (penetration)                            |                              |                          |
| 17 | blast grenades carry jets: No.73 51, RPG-40 25     | grenade\02 grenade_at\       | jets 0 (C32)             |
|    | (heat)                                             | *.grenade                    |                          |
| 18 | skirts 10 mm (real 5 hull, 8 turret [K] medium)    | properties\vehicle.ext:166;  | C33                      |
|    | (heat, armour-data)                                | pz4h.def:94                  |                          |
| 19 | `cumulative` tested before `cumulative_big`: big   | penetration_safety.inc:590,  | reorder [T]              |
|    | HEAT may score 6, not 8 (after-pen)                | :618                         |                          |
| 20 | no-filler steps with no basis: fuel leak x 0.71    | the no-filler blocks of the  | C43                      |
|    | (armoured cars 0.22), body destroy x 0.50          | four tank files              |                          |
|    | (after-pen)                                        |                              |                          |
| 21 | bleed roll 10 % per blast layer (fragments)        | human.inc:755                | C35                      |
| 22 | 50 mm PaK 38 and 40 mm 36M HEAT 180 mm: no source  | gun files, damage_heat       | remove or source it      |
|    | [N] (heat)                                         |                              |                          |
| 23 | first range cell is real 10 m; stale comment       | gun\.presets:84-91           | fix the comment          |
|    | 0/62.5/125/187.5/250 (penetration)                 |                              | (penetration C7)         |
| 24 | rand crashes every machine at once when the seed   | eIA_If.cpp:347-363           | AS64: remove the         |
|    | hits 0xab8e3a58 (about 1 in 4.3e9 per roll)        |                              | debugbreak (C45)         |
|    | (redteam)                                          |                              |                          |
| 25 | building "one part per blast" lock lasts 0-1 s;    | eEntityStructureRoot.cpp:    | spec note; F5 test 15    |
|    | parts.inc:49 test 350 never fires (redteam,        | 115-120, 235-255             |                          |
|    | structures)                                        |                              |                          |
| 26 | repair removes wear only from the volume named as  | eActorComponent.cpp:178-186  | generator warns (R18)    |
|    | the part's first tag (redteam)                     |                              |                          |
| 27 | saves do not carry across mod versions (pending    | eInteractionEntity.cpp:      | note in CHANGES.md       |
|    | delays saved by action index) (redteam)            | 290-320                      |                          |

Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128 (check: ialint <mod> --game <AS2 install>; it warns at
126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6 able names.

----------------------------------------------------------------------------------------------------

## 6. What the findings mean for the open decisions

| dec  | decision in plain words        | what the reviews say                     | recommendation                     |
|------|--------------------------------|------------------------------------------|------------------------------------|
| D10  | where the owner's Mk 82 / Mk 84| no review found it [N]; it carries c 28, | owner names it; until then use it  |
|      | miss table comes from          | the hard-target rungs and the bunker fit | only for whole-vehicle K / M-kill, |
|      |                                |                                          | not plates or concrete             |
| D11  | keep exponent 0.44, or the     | 0.24 compares unlike measures; shell     | 0.35; own laws for grenades and    |
|      | "real 0.24"                    | anchors 0.36 [S], model 0.29 [I]         | 20 mm (recommendation, K2)         |
| D12  | fill 40 projectile masses,     | GoH is not evidence; rocket metal counts | yes, from firing tables, TM 9-1904,|
|      | GoH masses where they exist    | the motor; catalogue masses may include  | German D 436 sheets, with a source |
|      |                                | charges and cases                        | column; no GoH figures             |
| D13  | move the part `values` anchor  | anchors reach roofs 10-20 x the miss     | yes, before the pool lands, and    |
|      | blocks to the v2 core and cap  | data; scripted blastwaves are off-profile| all {blastwave} lines too (C31)    |
| S1   | pools per component per half   | front half = min(front, side) is wrong   | yes, on traced faces (C4); one     |
|      | (4); per face on AS64          | (Tiger 82); rear turrets invert; belly   | turret pool on rear-turret units;  |
|      |                                | booked front/back; debounce must latch   | latch (C20); mines skip it on AS2  |
| S2   | hidden pool, visible module    | bots cannot read tags; a tag KO is not a | yes, but KO through the engine kill|
|      | and bail messages              | dead tank to the AI                      | (C13); pool weight cut (C42)       |
| S3   | floor r 0.5 for small rounds   | joints fail at 0.25-0.5 [S]; lab plates  | keep 0.5 for plate wear; fittings  |
|      |                                | bulge every time at 0.65 [R]             | rung below (C14); sure light wear  |
|      |                                |                                          | from 0.6 (blast-plate C5)          |
| S4   | c = 28 from the miss table     | shell trials 30-36 [S]; table [N]        | c 32 for plates; the table only for|
|      |                                |                                          | the whole-vehicle rung (K1)        |
| S5   | permanent modules list         | workshop jobs 4-24 h [R], so permanent in| yes, but periscope heads and visors|
|      |                                | a match is right; periscopes were crew   | field-repairable; ammo fire KO,    |
|      |                                | spares [S]                               | engine fire a chance (C41)         |
| S6   | engine: real face (E1) yes,    | reviews add small AS64 items: allied     | E1 + allied skip + rand fix first  |
|      | E2 / E3 not now                | skip, armor_stop ratio, slope table,     | (safety, cheap); then the ratio    |
|      |                                | residual cost, HEAT stand-off, soft links| event; then the pass-test items    |
| S7   | spall only on non-pen hits,    | evidence agrees; the wrapper cannot work;| yes, built by tag capture with the |
|      | drop the spall KO              | needs once-per-shot and a lodged state   | volume gate (C2, C8-C10, C34)      |
| S8   | bail is temporary unless the   | empty tank captured and repaired; bots   | yes, with abandoned 30 s, bots     |
|      | pool is full                   | cannot re-board; re-crew loop            | stunned not emitted, event counts  |
| S9   | player tanks bail only on fire,| multiplayer: bail is then off; crews left| no: one rule; at most a higher     |
|      | pool full or one man left      | under fire [S]                           | player line (10) (K12)             |
| S10  | towed guns and mortars in the  | gun bodies rarely died [K low]; crews are| keep the pool for later; add tyre, |
|      | pool later                     | soldiers; shield all-or-nothing [T]      | sight, recuperator rungs (C46)     |

----------------------------------------------------------------------------------------------------

## 7. What documents cannot settle here, and what would

Range tests are on `E:\RobZ Realism\robz blast test range\`; they show what the game does, not real evidence.

| open question                                      | settle by (document, or range test [T])                        |
|----------------------------------------------------|----------------------------------------------------------------|
| plate constant c for cased shells, static burst    | NDRC Div. 2 Summary Technical Report vol. 1 (1946); BRL HE-vs- |
|                                                    | armour reports; full CAMD RF 38-11355-832                      |
| cube-root exponent for breach, 0.1-100 kg          | Rinehart and Pearson, Behavior of Metals under Impulsive Loads |
| fittings / joint thresholds                        | Kubinka Tiger II report and CAMD file (archive copies)         |
| the owner's miss table                             | the owner names it (D10); likely a JMEM / AFATL document       |
| THOR constants (only a reproduction read)          | Project THOR Report 47 (1961), DTIC AD0322781                  |
| shell lethal areas standing / prone / foxhole      | BRL lethal-area reports or JMEM/SS tables for 105 M1, 155 M107 |
| tail and kill rings in the engine (K3)             | [T] 20 AI men in rings at 0.8 / 1.2 / 1.5 / 2.0 r_k, 10 rounds |
|                                                    | 105 mm, count dead and HP (dbg_health); repeat under control   |
| perf through a hull to passengers                  | [T] M3 / 251 with 10 men, 155 mm at 8 m, count dead            |
| prone factor                                       | [T] 105 mm at 0.9 r_k: 20 standing, 20 prone, 20 in a trench   |
| crew casualties from non-pen hits; bail rates      | 2 ORS Report No. 12 (WO 291); WO 205/1165; ORO-T-117           |
| brew-up rates per pierce, by rack position         | DTIC ADA951850 Table VIII; ORO-T-117                           |
| crew casualties per pierce, AP vs hollow charge    | ORO-T-117 crew tables; 2 ORS tank casualty reports             |
| obliquity multipliers by t/d and shell type        | Bird and Livingston (2001) charts and their BRL/Navy sources   |
| criterion and angle of each mod penetration table  | the mod author's sources; a source audit of the gun files      |
| cast and plate-quality factors                     | Watertown WAL 710/715, 710/749; Aberdeen T-34 / KV report      |
| near-miss damage to running gear, fittings         | the primary 1988 155 mm test report; WO 291/399 (MORU Memo 45);|
|                                                    | Ordnance Board Churchill trials (UEA SZ/OEMU/46/8/15, /46/10/3)|
| track wear counter                                 | [T] 155 mm at 0.3 / 0.46 / 1 / 3 / 10 m, 10 rounds each        |
| mine charge vs track and hull damage               | DTIC AD0316554, AD0735350; [T] Teller at 0 / 0.1 / 0.2 m offset|
|                                                    | and under a Pz IV and a Sherman hull centre, dbg_blast 1       |
| open-top exposure factor, ground vs air burst      | Korea-era ORO open-emplacement study; VT-fuze evaluations      |
| do kill and tail layers reach the open-top bay;    | [T] range tests (a)-(e) of light-open: tree contact, bay,      |
| do trees burst shells; seated passengers           | seated men, shield arc, grenade in the bay                     |
| WWII HE against brick houses                       | FM 31-50 (1944); British AORG reports on HE against buildings  |
| German bunker thickness against calibre            | OKH Regelbau tables in Kaufmann and Jurga, or Rolf             |
| field-bunker roofs against 82-152 mm               | FM 5-103 ch 4 contact-burst roof tables                        |
| skirt stand-off loss for WWII charges              | Bundesarchiv RH 8 Schuerzen reports; Kennedy 1983 in full; [T] |
|                                                    | Panzerschreck on a skirted Pz IV, count pierce calls per shot  |
| delay keeps the bullet's stuff (delay_ex)          | [T] spall range test 6                                         |
| pool-KO hull boardable or targetable; AI re-board  | [T] KO by pool, walk own and enemy infantry to it, watch 60 s  |
| do pool tags survive capture and repair            | [T] plan test 6 plus an owner change                           |
| cost of tail rings in a village; save crash        | [T] 12 x 155 mm on the village block with and without the tail;|
|                                                    | autosave during a tail ring whose victims fade                 |

----------------------------------------------------------------------------------------------------

## 8. Suggested order of work

Now, in data (today's mod, each a small fix with [V] behind it):
1. Crew kills: C1 (delete the fg seat kills), C2 (volume gate), C5 (driver / gunner 1.00 -> 0.5-0.6), C9 (once per
   shot guard). These change play the most and need no new system.
2. Armour data: C3 on the sampled units first (Godny maps, dropped splits, roof / belly, open tops), then the rest.
3. Guard rails: C7 (no new flags, ialint gate); canister lock (being fixed); C27, C28, C26, C33 thickness, C32 jets,
   C43, cumulative order, the stale comment.
4. Structures: C17 and C18 rungs (the best-sourced numbers in the whole wave).

Design next (on paper, then the blast range):
5. Spall by tag capture with the lodged state and one fittings table (C8, C10, C14, C34).
6. Plate rule decoupled from the bomb table (C15); fragment exponent and masses (C19, D12); tail as a coded chance
   (C6, after the K3 range test); bleeding once per burst (C35).
7. Bail and capture (C11-C13, C42), latch debounce (C20), direct-hit flag (C30), D13 and scripted blasts (C31).
8. Open-top re-key and list (C23, C24); subsystems as virtual parts, mines, track wear option (C40, C29, C22);
   generator on traced faces (C4); cost rules (C45).

Waits for an AS64 engine change:
9. Allied-blast skip and the rand debugbreak removal first (C21, C45; cheap, safety); real face E1; the armor_stop
   ratio event (C44); slope table, OvermatchMax, residual cost and pass spread (C25); HEAT stand-off behind skirts
   (C33); surface-normal jets; soft links for blast entities. Keep AS2 on the data-only path for all of them.
