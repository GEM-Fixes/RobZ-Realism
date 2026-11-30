# RobZ Realism: open items (running list)

Owner, 2026-11-29: "Keep a running list of question or things not implemented or edge cases in a file for your to
bring up later. Keep it updsted"

What this file is: the one place for everything that is still open in the RobZ work, so nothing is lost between
sessions. Claude updates it in the same turn in which an item appears, changes or closes.

How to read it
- Section 1  Questions waiting on the owner (by question set and number, as used in chat)
- Section 2  Decided, not built yet
- Section 3  Built, not run in the game (test list)
- Section 4  Edge cases and known risks
- Section 5  Left out on purpose (say so to change it)
- Section 6  Housekeeping
- Section 7  Closed (last items only; the full history is in BALANCE.md and CHANGES.md)

Marks: [V] read in data or code, [I] inferred, [T] needs a game run. "rec" = Claude's recommendation.
Last updated: 2026-11-30 (midday).

----------------------------------------------------------------------------------------------------------------

## 1. Questions waiting on the owner

### 1.0 Batch 1, as asked on 2026-11-29 (owner: "Batch ask me the still open questions")

The owner answers by set number and question number (for example "3.2 yes"). Map onto the ids below:
  Set 1 Rockets            1.1 = Q-01   1.2 = Q-02
  Set 2 Damage rules       2.1 = Q-03   2.2 = Q-05   2.3 = Q-04   2.4 = Q-07   2.5 = Q-30   2.6 = Q-31
  Set 3 Mantlets           3.1 = Q-06   3.2 = Q-19   3.3 = Q-37, 9    3.4 = Q-37, 4
  Set 4 Cast armour        4.1 = Q-16   4.2 = Q-17   4.3 = Q-37, 11   4.4 = Q-37, 5
  Set 5 Armour plates      5.1 = Q-32   5.2 = Q-33   5.3 = Q-37, 1    5.4 = Q-37, 2    5.5 = Q-37, 3
                           5.6 = Q-37, 6    5.7 = Q-37, 7    5.8 = Q-37, 8    5.9 = Q-37, 10   5.10 = Q-37, 12
  Set 6 Shrapnel, canister 6.1 .. 6.8 = Q-34 S1 .. S8   6.9 = Q-20   6.10 = Q-21
  Set 7 Unit cards         7.1 .. 7.7 = Q-35 C1 .. C7
  Set 8 Fragment inputs    8.1 .. 8.3 = Q-38, 1 .. 3
Not in batch 1: Q-26 (needs the engine, dropped for now).
ANSWERED 2026-11-29: sets 1 to 5 (their Q entries are removed; words and readings in section 7; the builds
are item N-22). Set 7 and 6.1 to 6.8 except 6.3 were answered earlier the same day (a queued message
that reached Claude late; words in section 7, builds in N-23). Still waiting: 6.3 (Q-34), 6.9, 6.10,
set 8 and batch 2 (sets 9 to 15).

Batch 2, asked the same day: the pointers Q-22 to Q-25 and Q-27 to Q-29 written out as concrete questions.
Full text with sources: E:/arsenal-tmp/wave6/older-questions.md (145 lines; copy into the notes if kept).
  Set 9  3.7-inch gun (Q-22)       9.1 keep the 3 shot / 2 SAP load   9.2 keep the ratio-based SAP row
  Set 10 Soviet 76 mm (Q-23)       10.1 KT-28 speed: 370 (no source) or 262 / 311 with gravity scaled
  Set 11 Prices (Q-24)             11.1 Littlejohn Daimler +10   11.2 1944 hero copies -1.0 SP
  Set 12 20 mm KwK 30 (Q-25)       12.1 muzzle velocity 780 -> 800
  Set 13 Launchers (Q-27)          13.1 Nebelwerfer 41 mass 800 -> 1130   13.2 its crew 2 / reload 250 kept
                                   13.3 Ha-To mass 24000 -> 14300   13.4 Raketenwerfer 43 own round
                                   13.5 Japanese HE rifle grenade
  Set 14 Deep-dive (Q-28)          14.1 once-per-shot pierce tag   14.2 burst-inside-the-plate state
                                   14.3 flag table check in the tools   14.4 wall values   14.5 bunker split
  Set 15 Safety plan (Q-29)        15.1 pools per vehicle   15.2 pool knock-out = engine kill
                                   15.3 damage report lines   15.4 parts that stay broken   15.5 bail rule
                                   15.6 towed guns in the pool   15.7 Mk 82 / 84 miss table source
                                   15.8 fragment exponent   15.9 big blasts onto the new curve
Settled without asking (the job's reading): BT-7A shrapnel = 6.6; BR-350A follows the Gates of Hell by-year
rule (not issued to the T-28); Wurfrahmen 40 / nebel / swg41 range 250 -> 230 follows the max-range rule (a
build item now); deep-dive findings 5, 7, 8 and plan points S3, S4, S6, S7, S8, D12 are covered by later
answers. Not found anywhere: "buy group d3" (Q-24); the owner is asked what was meant (11.3).

Batch 3, as passed on 2026-11-29 (owner: "pass me the current question list"). Sets 9 to 15 of batch 2
keep their numbers. New set numbers:
  Set 16 Armour sheets     16.1 = is the form of the sample sheet right (T-29, gate N-22 l)
  Set 17 Small plates      17.1 .. 17.3 = Q-41, 1 .. 3
  Set 18 Tracks            18.1 = Q-42
  Set 19 Blast counter     19.1, 19.2 = Q-44, 1 and 2
  Set 20 Shrapnel, canister 20.1 = Q-34 (S3)   20.2 = Q-20   20.3 = Q-21
  Set 21 Fragment inputs   21.1 .. 21.3 = Q-38, 1 .. 3
  Set 22 Mantlets B        22.1 .. 22.3 = Q-39, 1 .. 3
  Set 23 Shrapnel build    23.1 .. 23.3 = Q-45, 1 .. 3   (added after the build came back)
  Set 24 Card data         24.1 .. 24.8 = Q-46, 1 .. 8   (from the card data faults job)
  Set 25 3.7-inch rows     25.1 = Q-47
  Set 26 Rifle grenade     26.1 = Q-48   (from the Japanese HE rifle grenade job)
  Set 27 Paratroopers      27.1 = Q-46 item 4 (24.4 back with the real organisation)
  Set 28 Shell shatter     28.1 = Q-49   (17.1 back: what counts as a thick plate)
  Set 29 Paratroopers 43-44 29.1 = Q-50
  Set 30 Shrapnel, canister 30.1 .. 30.4 = Q-51, 1 .. 4   (from the shrapnel follow-up job)
  Set 31 Safety rework     31.1 .. 31.7 = Q-52, 1 .. 7   (build sheet O2, O5, O6, O7, O10; 6, 7 from
                                                          the blast plan preview; answered: N-34)
  Set 32 Canister, research 32.1 .. 32.4 = Q-53, 1 .. 4   (answered: N-35)
  Set 33 Multiplayer audit  33.1 .. 33.4 = Q-54, 1 .. 4   (answered: N-36)
  Set 34 Blast, autocannon  34.1 = Q-55, 1               (answered: N-40)
  Set 35 Blast, small HE    35.1 .. 35.2 = Q-56, 1 .. 2   (answered: N-40)
  Set 36 Name standard      36.1 .. 36.3 = Q-57, 1 .. 3   (answered: N-40)
  Set 37 Mortar factor      37.1 = Q-58, 1   (reframed: ring reach only)
  Set 38 Raw name texts     38.1 = Q-59, 1   (answered yes: N-45)
  Set 39 Blast rework       39.1 .. 39.4 = Q-60, 1 .. 4
  Set 40 Armour sheets      40.1 = Q-61, 1   (approved: N-52)
  Set 41 Safety W3 + W4     41.1, 41.2 = Q-62, 1, 2   (answered: N-47)
  Set 42 Canister C or D    42.1 = Q-63, 1
  Set 43 Blast curve from the real ranges (open: Q-64)
  Set 44 Accuracy while moving, out-of-line list (open: Q-65)
  Set 45 Resupply gaps and crowded caps (open: Q-66)
  Set 46 IS-2 nose plate, 117.4 or 94.7 (open: Q-67)
  Set 47 Accuracy while moving: Staghound, the not-done rows (answered, closed)
  Set 48 Left-over accuracy cases: written, 12 files; two guns held (closed, see Set 55)
  Set 55 37 mm Bofors / Solothurn stay; four 20 mm vehicles on the AA block, written (closed)
  Set 49 Resupply after the fix: 49.2 and 49.4 written, 49.3 could not be done by tag (closed)
  Set 50 Resupply rows: 50.3 written; rename list for 50.1 / 50.2 ready, not written; 50.4 held
  Set 51 Blast: light cover against the chance layer: 51.1 a (closed)
  Set 52 Long Tom APHE resupply line outside the special box: 52.1 a, written (closed)
  Set 53 Ammo rename list: written, 37 files; 39 main guns, nebel41, pak44 held (closed)
  Set 54 Shells: written to 11 files, 54.4 as pierce only, not run in the game (Q-75)
  Set 56 Odd damage models: written to 9 defs, not run in the game (Q-77)
  Set 57 Damage model left-overs: written to 7 files, not run in the game (Q-78)
  Set 58 Shell left-overs: closed (58.1 a; 58.2 Skoda back on its rule, 349 m/s) (Q-79)
  Set 59 Rifle-calibre bullets against vehicles: answered, built, not run in the game (Q-80, T-50)
  Set 60 Fire and open tops as built: answered, built, not run in the game (Q-81, T-51)
  Set 61 Fire rule follow-ups: 3 questions (open: Q-82)
  Set 62 Small arms against soft vehicles and shields: 10 questions (open: Q-83)
  Set 63 Wear from small-arms fire, the plan: 5 questions (open: Q-84)

### 1.1 Asked, no answer yet

Q-58  Set 37, the mortar factor, reframed 2026-11-29 after the owner's correction (N-42): the
      factor no longer touches the kill radius (mortars keep today's: 81 mm 5.8, level with the
      75 mm shell at 6.0). It now only sets how far the chance rings of a mortar bomb reach
      (W8, not built). Blocks nothing.
      1  Mortar factor for the ring reach:
           a  1.29: 81 mm rings out to about 24 m (75 mm shell 23 to 24 m); the real casualty
              ring of 81 / 82 mm bombs is 18 to 25 m (notes/robz-small-he-research.md).  rec: a
           b  1.0: 81 mm rings out to about 18 m, shorter than a 75 mm shell.
Q-60  Set 39, the blast rework (N-42). Options page sent 2026-11-29: scratch copy
      E:/arsenal-tmp/wave10/blastoptions/blast-options.html (make.js rebuilds it). Nine example
      rounds, five options, against real figures (most are estimates, marked) and today's game.
      1  Which option for the sure-kill circle:
           a  option 2: circle as today, chance rings from the metal (owner's words).   rec: a
           b  option 4: circle shrunk to the real near-certain size, rings carry the rest.
           c  option 5: smooth filler curve (20 mm 0.1 -> 1.6, F-1 6.1 -> 2.9, 105 mm 10.3 -> 8.4).
           d  option 1: leave everything as it is today, no rings.
      2  A ring hit: a  a kill roll (owner: "chance of damage/kill rings")   b  a wound only
         (the old fragment plan A4.1).   rec: a for the first ring, wound for the outer two
      3  Small rounds (0.5 to 2 kg of metal: F-1, 37 mm, 50 mm mortar) have one ring, ending at
         1.6 x the metal figure (F-1 8.2 m), not 3 x:  a  keep one ring   b  give them all three
         (F-1 out to 15 m, the real casualty ring is about 14 m).   rec: b
      4  20 mm: 0.1 kg of metal is under the floor, so it gets no ring and stays at 0.1 m:
         a  keep   b  one small ring out to about 3 m.   rec: b
      Set 37.1 (mortar ring factor 1.29 or 1.0) belongs with this set.
      Owner 2026-11-29: "for the blast rework you are aware that the energy fades correct? So it
      should be assumed the kill chance and health damage based on say a german grenadier
      health pool". The first page showed one kill circle per round (the distance where the
      fading energy crosses 0.59) and hid the wound zone outside it. Being redone: health lost
      and kill chance against distance for a German grenadier, AI and player-controlled, after
      the damage model is settled from the code (script part: flat 200 / 250 / 300 HP above
      0.59 / 0.79 / 0.99; engine part health_damage_blast, quoted as 200 x energy for AI men).
      Second page sent 2026-11-29 (same scratch path): health lost and chance of death by
      distance for a German rifle grenadier, 150 health, AI and player-controlled.
      Damage rules as the job read them in code [not checked by Claude]: layers add up (each
      damage entry is its own blast); per layer the script takes a flat 200 / 250 / 300 above
      0.59 / 0.79 / 0.99 and the engine takes 200 x strength from an AI man, or 125 x a table
      x 7 from a player's man (the 7 is translate_damage in difficulty_generic.inc:2, labelled
      landmines). So a player's man loses more than an AI man from a weak blast (strength 0.3:
      90 against 60) and dies a little farther out (75 mm: 6.5 m against 6.0 m). No roll on
      the damage today; chance enters only with rings. The three figures quoted before (max 20,
      200 x energy, about 60) are settled by this. Two choices added by the page:
      5  Today's weak outer layer:  a  keep it beside the rings   b  the rings replace it
         (the fragment plan).
      6  The factor 7 for player-controlled men:  a  keep   b  bring it nearer the AI figure.
      Owner 2026-11-29, a new direction (leans to 1 b, not decided): "get more and better
      sources about for sure killing, 50% kill and wounding (what exactly that means) ranges.
      So that we can think about drawing the curve closer to it and interpreting the rest. Its
      likely we want the supposed real size as the for sure kill range, with rings and then
      those rings also doing the fall off damage chance. It may also be worth doing dummy shots
      with the expanding skeletons to simulate this without having interruptions". Source
      hunts and Claude's view on the dummy shots: N-50. Answers to 1 to 6 wait for the table.
      Found by the page job: the rings were described two ways in the notes (3 x for all in
      N-42 c; one ring to 1.6 x for small rounds in the plan); what a man gets outside the kill
      circle today is quoted three ways (max 20 HP, 200 x energy, about 60 HP) [T].

Q-63  Set 42, canister: design C (in the mod: one carrier, chance discs) against design D (the
      owner's grid of cells; built in the test range only, 37 mm, N-49). On paper D follows the
      real pattern better in the open near the gun and stops behind cover (a house or a hull in
      the lane: C still kills at 0.23 to 0.32 behind it, D at 0), but D kills too few on the
      open side next to cover and costs about twice the blasts and 5 bodies per shot.
      1  a  run both in the test range first, then choose   rec: a
         b  move the mod to D now (three calibres, not run)   c  stay with C.

### 1.2 Older questions, never decided

Q-26  Captured units: the 50 percent roll for one rare round. Needs an engine action that is dropped for now;
      no data-only way found yet.
Q-64  Set 43, blast curve (asked 2026-11-29, reworded the same day after the proposal, N-50 j):
      43.1  Which shape?
            a  B, one curve: sure kill to about 0.4 x the real 50 % radius, half the men dead
               at 0.7 x, wounds out to 2 to 3 x (Claude's pick and the job's pick);
            b  A, the real radius is the sure-kill ring, chance rings beyond: 4 to 13 x
               today's kills;
            c  C, today's kill disc kept, chance rings outside it.
      43.2  With shape B, which size per round?
            a  the real radius per round: mortars kill about 2.3 x as much as today, 75 mm
               about 1.4 x, 105 mm the same, 152 mm about half; hand grenades keep today's
               size (Claude's pick; it also settles the mortar factor of Q-58);
            b  today's kill size per round (radius / 0.83): the kills per round stay as
               today, only the hard edge goes.
      Final figures wait for the modern file (N-50 i).
      Owner 2026-11-29 gave a shape of their own (N-50 k, option E: the real out-of-action
      chance as the kill chance, a damage curve beyond it; overpressure and thin-armour
      perforation kept). 43.1 and 43.2 stay open until the owner has seen the E charts.
      Asked 2026-11-30 with the E charts (N-50 m); 43.1 / 43.2 fall away if E is taken:
      43.3  Build option E on the blast test range, and with which tail? a  bell plus thin
            tail to the 1 % ring (most real; 81 mm about 3.2 x today's kills, 75 mm 2.6 x,
            105 mm 1.7 x, 152 mm 0.9 x; reach 2.5 to 18 x today's blast area); b  bell only,
            cut near 2.2 R (kills = the lethal area: 2.6 / 2.1 / 1.35 / 0.7 x; cheaper;
            Claude's pick for the first build); c  not this shape.
      43.4  Thin plate: lower the blast thresholds of the thin vehicle classes to a quarter
            so the plate layer keeps today's 6 mm ring (a, Claude's pick, to prove on the
            range), or let thin plate be hurt only inside the core (b)?
      43.5  Out of action = dead kills about 8 x what the war records show killed, and
            mortars and 75 mm kill 2 to 3 x today's. Accept as real (a), or scale all rings
            by one factor so a reference round keeps today's kills (b)?
Q-65  Set 44, accuracy while moving (asked 2026-11-29, list N-51 b):
      44.1  Fix the clear faults now? a  yes: guns with no block get the block of their
            class, KV-1 main guns go to medium, same gun = same rung (the lower one unless
            the unit is a veteran copy), guard / veteran copies step up one rung (Claude's
            pick, each change listed for the owner before it is written); b  list only.
      44.2  Big guns on cars and half-tracks (abm_low_v2, 0.70): bring down to the tank
            rungs, or is the steadier car on purpose?
      44.3  One set of numbers per macro name (abm_zenite, abm_mgun, abm_howitzer differ by
            file): which file is right?
      Answered 2026-11-30: 44.1 "block of class" (taken as a), 44.2 "down to tank settings".
      Still open, 44.3 asked again in full on 2026-11-30 (figures in N-51 b):
            a  leave the three as they are: per class, as the base game has them, differences
               small except abm_zenite (Claude's pick);
            b  as a, but towed anti-aircraft guns lose more accuracy while they traverse or
               are pushed (0.90 down toward the vehicle 0.53);
            c  one set of numbers per name everywhere (the tank numbers).
      Answered 2026-11-30: "44.3 b". Sent to the running fix job: abm_zenite in
      properties/cannon.ext takes the vehicle numbers (15 km/h / 0.3, settle 1.4 s; was
      10 km/h / 0.9, settle 1 s), old numbers kept in a comment; abm_mgun and abm_howitzer
      stay. Claude chose "equal to the vehicle copy" for "toward the vehicle figure".
      Set 44 is answered in full; closed when the job's list has been checked.
Q-66  Set 45, resupply (asked 2026-11-29, list N-51 a):
      45.1  Types with no line: a  add a line to the side's own trucks and boxes for every
            type its own units start with, lend-lease and allied-built included, with the
            amount, max and value of the nation that has it (Claude's pick); b  the same but
            captured vehicles (German T-34s) stay without; c  list only.
      45.2  Crowding: the engine counts the loaded magazine and look-alike types against a
            line's max (no engine work now). a  raise each affected max so the start load
            can be reached again (Claude's pick); b  leave.
      45.3  The 29 axis minor lines that match nothing and the 21 that land on another
            stuff: correct their words so they hit the type meant? (Claude: yes.)
      Answered 2026-11-30 (words in N-51 a): 45.1 a with captured and lend-lease at 10 x the
      value; 45.2 raise, or lower the other line where relevant; 45.3 yes. Being applied.
      Open for the owner after the job: the list of types Claude classed as own / unsure.
Q-67  Set 46, IS-2 nose (asked 2026-11-30, N-52 follow-up):
      46.1  The straight nose plate of the IS-2 (6 defs) reads 117.4 (cast 120). Gates of
            Hell gives it 100 cast (94.7). a  94.7, by the owner rule "Assume goh is right"
            (Claude's pick); b  keep 117.4.
      Answered 2026-11-30: "46.1 a". Being applied by the follow-up job to the 6 IS-2 defs
      (nose plate 117.4 -> 94.7, cast 100); closed when Claude has seen an after sheet.
      Applied 2026-11-30 (not run in the game; Claude saw the after sheet of is2 and sent it
      as split-is2.png): body1 right 117.4 -> 94.7 in the 6 defs, records in section 4 of
      wave11/splits/follow.records.md, originals in wave11/splits/follow/orig46. Two small
      corner faces at the top edge of the nose share the slot and read 94.7 too. Seen by
      Claude on the sheet, not asked and not changed: the band above the nose (body2 front
      and sides) still reads 117.4 (cast 120); whether Gates of Hell has it at 100 cast as
      well was not checked. To test in the game: 75 mm L/70 and 88 mm L/56 on the nose.
Q-68  Set 47, accuracy while moving, after the fix (asked 2026-11-30, N-51 b):
      47.1  Staghound 37 mm (2 defs): a  abm_medium, as now planned and as the M8 (0.35 at
            10 km/h); b  abm_stabilized as the Stuarts with the same gun (0.79). Claude
            recalls the real Staghound had a gyro stabiliser and the M8 had none [I, not
            looked up]; Claude's pick b for the Staghound, a for the M8.
      47.2  The 24 not-done rows (fix/not-done.tsv): leave, or go through them one by one?
      Answered 2026-11-30: "47.1 A" (Staghound stays on medium, as written; nothing to do),
      "47.2 bring them" (laid out as Set 48, Q-69). Q-68 closed.
Q-69  Set 48, the accuracy cases the fix job left (asked 2026-11-30; fix/not-done.tsv; rungs at
      10 km/h: low_v4 0.30, medium 0.35, high 0.40, veteran 0.40 settling faster, ace the same
      and steadier in a turn, zenite 0.53, field gun 0.20, howitzer 0.90). Claude's picks:
      48.1  tacam_t60 76 mm ZiS-3: medium; su76 and tacam_r2 low_v4.            pick: low_v4
      48.2  Cromwell IV / VII 75 mm: high; Churchill VII, same gun, medium.     pick: medium
      48.3  Hungarian Tiger: veteran; German Tiger medium.                      pick: medium
      48.4  Hungarian Panther: ace; German Panther G high, veteran copy veteran. pick: high
      48.5  toldi1, csaba39m, l335c 20 mm: zenite 0.53; Pz II L now low_v4.     pick: low_v4
      48.6  Humber 15 mm Besa: zenite.               pick: the heavy machine-gun block
      48.7  sdkfz250_11 28 mm: abm_low_v2 0.70 (under the 37 mm line of 44.2).  pick: low_v4
      48.8  203 mm B-4 and 280 mm Br-5, second gun place: medium, a tank block; their first
            place and every other heavy towed piece: howitzer.                pick: howitzer
      48.9  Towed AA on the field-gun block 0.20 (Bofors 40, Bofors 37, 61-K, Solothurn,
            88 mm Flak 18 / 36) while the other towed AA is now zenite 0.53.
            pick: the light ones to zenite, the 88s stay
      48.10 Tetrarch (mk7) 2-pdr low_v4, cruisers with that gun medium.          pick: leave
      48.11 M18 76 mm low_v4, stabilised Shermans 0.79, M36 high.                pick: leave
      48.12 pdr25, pdr25_vet, t91_105m: gun places that fire indirect on the field-gun
            block, not the howitzer block.                                     pick: leave
      48.13 Unused definitions abm_low_v3 (spawner.ext), abm_medium_v2 (np_t19.def).
            pick: leave
      No call needed, right as they are: Matilda I 12.7 mm (heavy machine-gun block);
      Firefly tulip (a _vet gun, already a rung up); Jumbo 76 vet (nothing above
      stabilized); veteran / guard indirect places (nothing above howitzer); 90/53 indirect
      place; carrier PTRS; machine guns on cars and half-tracks; tulip rockets; _ger2 / _ss
      copies; mortars, rockets, flamethrowers and towed machine guns without a block.
      Answered 2026-11-30: "As suggested except / 48.5 the pz 2 should probably be as no? /
      48.6 the number was given worse abm on purpose / 48.13 fix the t19 to gun equivalent".
      - 48.1 to 48.4, 48.7 to 48.12: Claude's picks as listed.
      - 48.5, Claude's reading (recorded as such; "as" read as AA): the 20 mm cars and
        light tanks belong on the AA block. toldi1, csaba39m, l335c stay on zenite; the
        Pz II L, which the 44.1 job moved from zenite to low_v4, goes back to zenite. Other
        20 mm vehicles (T-60, 38(t) Aufklaerer) are listed by the job, not changed.
      - 48.6, Claude's reading ("the number" read as the Humber): its looser block is on
        purpose; left as it is.
      - 48.13: np_t19.def leaves abm_medium_v2 and takes the block its gun has on
        comparable units; abm_low_v3 in spawner.ext is left.
      Job started 2026-11-30 (scratch E:/arsenal-tmp/wave11/abm/fix48). Not run in the game.
      Job back 2026-11-30 (12 def files under resource/entity/-vehicle; not run in the
      game, not committed; Claude checked pz2l, bofors, pz6e_hungarian, np_t19 and line
      ends; list fix48/changes48.tsv, originals fix48/orig, records file has a Set 48
      section; rescan: the 48.x findings are gone, 2234 rows before and after):
      - 48.1 tacam_t60 low_v4. 48.2 Cromwell IV and VII medium. 48.3 pz6e_hungarian
        medium (pz6e_hun_vet stays veteran: a veteran copy with the veteran gun).
        48.4 panther5g_hungarian high. 48.5 pz2l back on zenite (the only Pz II that
        Set 44 had moved). 48.7 sdkfz250_11 low_v4. 48.8 B-4 and Br-5 second place
        howitzer. 48.9 bofors (40 mm) and 61-K zenite.
      - 48.9 HELD: 37mm_bofors and solothurn_hun are anti-tank guns (no flak prop, AP
        rounds; the Solothurn is the S-18/100 with a lying gunner), not AA guns. Left on
        field gun; asked as 55.1.
      - 48.13: Set 44 had already moved the T19's direct-fire place to low_v4. It is now
        abm_direct_how, as the M7 with the same 105 mm and every other self-propelled
        howitzer (indirect place stays howitzer). In play: still 0.30 at speed, but the
        loss starts at 3 km/h (was 7) and the gun settles in 5 s (was 2 s). The block is
        defined inside np_t19.def under its existing name, as Set 44 did for
        abm_howitzer [I that the def's own definition wins]. abm_medium_v2 stays defined
        there, used by nothing.
      - 20 mm vehicles, for 48.5: on zenite: crusaderaa2, welberwind, pz1, pz1_ger2,
        pz2f, pz2l, toldi1, ab41, csaba39m, l335c, m15_contraereo, sdkfz222 and three np
        half-tracks / cars. On low_v4: pzkpfw38t_aufk (same gun as the Pz II L), t60,
        sdkfz234_1 and np_sdkfz234_1 (Set 44 moved the last two there). fiataa35 on
        abm_low, isuzutx40_aa on abm_zenite_v2. Asked as 55.2.
Q-76  Set 55, left over from Set 48 (asked 2026-11-30):
      55.1  37 mm Bofors and Solothurn S-18/100 turned out to be anti-tank guns, not AA:
            a  keep them on the field-gun block (Claude's pick); b  AA block as first
            suggested.
      55.2  20 mm vehicles still on the low tank block while the Pz II L is on the AA
            block: 38(t) Aufklaerer (same gun), T-60, Sd.Kfz. 234/1 and its np copy:
            a  all four to the AA block (Claude's pick); b  only the 38(t) Aufklaerer;
            c  leave.
      Answered 2026-11-30 (quote under Q-74): 55.1 a, the two anti-tank guns stay on the
      field-gun block, nothing to do; 55.2 a, pzkpfw38t_aufk, t60, sdkfz234_1 and
      np_sdkfz234_1 go to the AA block. Job started 2026-11-30.
      Job back 2026-11-30 (4 def files, not run in the game, not committed; Claude
      checked t60 and np_sdkfz234_1 and line ends): the 20 mm gun place of all four is
      abm_zenite, machine-gun places untouched. In play: 0.30 -> 0.53 at 10 km/h, 0.40 ->
      0.80 while turning, settles in 1.4 s instead of 2.0 s. Every 20 mm gun on tanks and
      armoured cars is now on the AA block; the trucks fiataa35 (abm_low) and
      isuzutx40_aa (abm_zenite_v2) keep theirs. Q-76 closed.
Q-70  Set 49, resupply after the fix (asked 2026-11-30, N-51 a):
      49.1  Axis minors refilling German-pattern ammunition they use as their own (Walther
            magazines, MG belts, mortar flares; 7 lines): a  normal value, as written
            (Claude's pick); b  10 x as captured.
      49.2  Captured and lend-lease lines: a  keep the home side's maximum, simple but some
            units can fill far above their start load (Kosaken DP-27 1504 against 235);
            b  cap each at the start load of the units that carry it (Claude's pick).
      49.3  Sniper and anti-tank-rifle special rounds (11 units get none): a  give those
            rounds a tag of their own in the stuff files and a line for it (Claude's pick;
            touches stuff files); b  leave them without resupply.
      49.4  The 76 crowded rows that need unit file changes (main guns one magazine short,
            mixed tags on rocket and AA rounds, Grant 37 mm taking AA rounds): a  go
            through them in a next job (Claude's pick); b  leave.
      Answered 2026-11-30: "49.1 normal" (as written, nothing to do); "49.2 cap to load"
      (captured and lend-lease maximums capped at the start load of the units that carry
      the round); "49.3" left blank by the owner, still open, nothing done; "49.4 a" (go
      through the crowded rows). Job for 49.2 and 49.4 started 2026-11-30.
      Answered 2026-11-30: "49.3 a" (the sniper and anti-tank-rifle special rounds get a
      tag of their own in the stuff files and a resupply line for it). Added to the
      running job. Q-70 closed once the job is back and checked.
      Job back 2026-11-30 (simulator only, not run in the game, not committed; Claude
      checked CRLF, ASCII, comment counts and sample lines of resupply_generic.inc; still
      3015 lines; original in wave11/resupply/fix/orig49; list
      fix/resupply-fix49-changes.tsv; records file has a 49.x section):
      - 49.1: no edit. 49.2: 60 lines set to the largest start load of the units that
        carry the round, 6 already there. The limit moved both ways: down (Kosaken DP-27
        1504 -> 235, Soviet Grant 37 mm 100 -> 31 / 28, captured T-34 76 mm 50 / 64 -> 42 /
        46, 85 mm 50 -> 20 / 37) and up where the home number was under the start load
        (German DT on captured tanks 1560 -> 2460, Springfield belts 1500 -> 2650,
        Romanian Panhard 25 mm 30 / 25 -> 401 / 101). A line shared by units with unequal
        loads lets the smaller one fill above its start (pzkpfw756 DT 2400 against 1200).
      - 49.4: 7 lines raised to the start load (Italian 20 mm AA 200 -> 1720, Hungarian
        200 -> 1354, US 37 mm AP 10 -> 79 and HE 10 -> 55, Chi-Ri 75 mm 10 -> 48); 73 rows
        held (fix/held49.tsv): 39 main guns one loaded magazine short (the engine counts
        the loaded magazine; a raise moved nothing in trials); 16 rows where one ammo
        file's name words sit inside another's (Italian / Hungarian AA, nebel41, 8 cm
        Wurfgranate; needs an ammo file rename); 12 second-entry rows (HEAT, WP, Long Tom
        APHE; a raise puts 2 to 8 other units above start); 4 Grant 37 mm rows (a tag fix
        reaches the M15A1); 2 pak44 box-space rows (estimate).
      - The simulator flag now marks a row only when the unit ends below its start load:
        crowded rows 90 -> 73, dshk and m18 clear. Missing 12, dead 16 unchanged.
      - 49.3 a NOT written: a line serves a weapon when the name words of the ammo file
        hold the weapon's filling words (eSupplyZoneExtender.cpp:328 / 391 [W]); a tag
        does not change that, and sniper and plain rifles share the filling. Trial as
        asked: 1836 rifle rows end below start. Trial with the plain maximum raised too:
        nobody below start, every rifleman also takes special rounds, 1507 rows above
        start. Choices: Q-71 (Set 50).
      - Unsure [I]: the read order of lines; that only file-name words count; the m4a2
        ending at 51 against 45 hints the first-stack model is loose.
      Q-70 closed; the held rows go on as Q-71.
Q-71  Set 50, resupply rows that need more than a resupply line (asked 2026-11-30):
      50.1  Sniper and anti-tank-rifle special rounds: a  their own ammo class (sniper
            rifle filling words, ammo file rename, the 11 kits; more than tags; Claude's
            pick, change list first); b  every rifleman may draw them too; c  leave.
      50.2  16 rows with nested ammo file names (Italian / Hungarian AA, nebel41, 8 cm
            Wurfgranate): a  rename the ammo files and update every user (Claude's pick,
            with 50.1 in one job); b  leave.
      50.3  12 second-entry rows (HEAT, WP, Long Tom APHE): a  raise, 2 to 8 other units
            then fill above start (Claude's pick); b  leave.
      50.4  Left as they are unless the owner says otherwise: 39 main guns one loaded
            magazine short; 4 Grant 37 mm rows; 2 pak44 rows (needs a game test).
      Answered 2026-11-30: "50.1 a", "50.2 a", "50.3 I don't follow", "50.4 fix".
      - 50.1 / 50.2: job started; LIST FIRST (Claude promised the change list before any
        write): fix/plan50-renames.tsv and a ready patch script, simulator run on a copy.
        Nothing is written to the game until the owner has seen the list.
      - 50.4: the job fixes what has a clear route that leaves start contents alone;
        the rest goes to fix/held50.tsv with choices. pak44 needs a game test.
      - 50.3: explained again in plain words with examples; still open.
      Answered 2026-11-30: "50.3 is special ammo not handled by the special ammo box, if
      that is what it is referring to then yes raise the limit".
      - Claude checked held49.tsv: the HEAT, WP and Chi-Ri APHE rows are lines of the
        special ammo boxes (box_ammo_ger / jap / rus / us _special), so they are raised
        (job told; limit = largest start load of the units that carry the round).
      - The two Long Tom APHE rows sit in the US artillery box and the GMC artillery
        truck, not in a special box: NOT changed, the condition does not cover them.
        Asked as 52.1 (Q-73).
Q-72  Set 51, blast rework, light cover (asked 2026-11-30):
      51.1  A hedge, bush or sandbag that the blast breaks still stops the chance layer of
            the same burst (N-50 u). a  the handler also rolls from the strong blast when
            the cover broke, so light cover saves nobody it does not save today (W2,
            Claude's pick); b  accept: light cover gives full protection from fragments
            unless the man is hit by the blast itself (W1); c  other (W3 to W5).
            The test range build carries a as a switch, so both can be tried.
      Answered 2026-11-30: "51.1 a". The fallback roll stays in, default on. Closed.
Q-73  Set 52 (asked 2026-11-30):
      52.1  Long Tom APHE: its resupply line is in the US artillery box and the artillery
            truck (limit 3; some units end below start). a  raise it there as well
            (Claude's pick); b  move the round to the US special ammo box; c  leave.
      Answered 2026-11-30: "52.1 a". The resupply job raises the line in the US artillery
      box and the GMC artillery truck (limit = largest start load), unless the simulator
      shows the raise moves nothing. Closed once the job is back and checked.
      Job back 2026-11-30 (simulator only, not run in the game, not committed; Claude
      checked the 6 lines, CRLF, ASCII, 3015 lines; original in fix/orig50; list
      fix/resupply-fix50-changes.tsv; records file has 50.x sections):
      - 50.3 + 52.1 written, 6 lines of resupply_generic.inc, limit = largest start load
        plus one loaded magazine (the engine counts the rounds in the gun): German 15 cm
        HEAT 3 -> 9 (line 263), Soviet 76 mm WP 10 -> 12 (2095), US 75 mm WP 10 -> 16
        (1077, 1079), Long Tom APHE 3 -> 6 in the artillery truck and box (1038, 1165).
        All 14 rows clear (crowded 73 -> 59). Now above start: Grille and sdkfz138_1 +5,
        m4a1, m4sherman, m8_howitzer +4, m12gmc +3, Long Tom +2.
        Example: the sIG 33 starts with 6 HEAT, got 2 back, now gets 6; the Grille
        (start 3) can now carry 8. Q-73 closed.
      - 50.1 a / 50.2 a NOT written (list first): fix/plan50-renames.tsv (77 rows),
        fix/patch50.js. 7 ammo files renamed (2 sniper clips, the special anti-tank
        rifle round, Italian 20 mm AA, Hungarian 20 and 40 mm AA, 8 cm Wurfgranate), 1
        weapon filling (type_97_antitank), 13 breed kits, 3 price words (price unchanged),
        6 single-player mission lines, 14 text lines, 10 lines inside the renamed files,
        19 new resupply lines. On a patched copy: the 8 German, Soviet and axis-minor
        sniper breeds get their special round back (0 -> 20, elite mosin 120); the 8
        nested AA and rocket rows end at start; no rifleman ends below start; missing
        12 -> 1 (goliath), crowded 59 -> 51.
        FAULT in the script: the Japanese anti-tank-rifle lines do not land (anchor
        "{max 20}}" against "{max 20}" with no space); only 5 of 19 new lines would be
        written. Job resumed to fix and re-run on the copy. Nothing goes to the game
        before that and before the owner's go.
        Follow-up back 2026-11-30 (copy only, nothing written to the game): the fault
        was a false alarm, all 19 new lines landed in the first version. The script now
        aborts before any write when an anchor matches 0 or 2+ times (tested by breaking
        one). Three switches, defaults = Claude's picks of Set 53:
        --hun40 ap|hold, --t97 word|zenite, --grant on|off. With defaults: 37 files, 9
        renames, 19 new resupply lines; plan50-renames.tsv 103 rows. Type 97 word: ptr20
        (used nowhere in the mod or the base game; filling "ammo ptr20"). Grant fix
        word: us_aa.
        Simulator against the tree with 50.3 (crowded 59): defaults 47 (11 sniper and
        anti-tank-rifle breeds, 2 Japanese assistants, 7 AA rows and one rocket carrier
        reach start; nobody below start); hun40 hold 48 (Nimrod ends at 60 of 80); t97
        zenite same count; grant off 51. With the Grant fix the Grant, Stuart and M3
        37 mm guns can no longer load picked-up US AA rounds. Comments in gun.inc and a
        base game file still name the old files. rerun50.txt not updated.
      - Side effects of the rename: the Hungarian 40 mm AA round gains the tag ap (AP
        button, AI ammo choice, target tables may see it); the Type 97 anti-tank rifle
        filling becomes "ammo small zenite pierce" (it could load AA rounds it picks
        up); the G41 and the other anti-tank rifles can no longer load the special
        rounds; old saves lose stacks under the old names [I].
      - 50.4 NOT written, 53 rows held (fix/held50.tsv): 39 main guns one magazine short
        (the limit is the first box stack of the def and the count adds the rounds in the
        gun, eSupplyZoneExtender.cpp:396-399, 435-473, 478, 501-503 [W]; only a bigger
        start stack or a filling above the magazine changes it); 4 Grant 37 mm rows (need
        the US 37 mm AA round renamed and the M15A1 filling changed); 2 pak44 rows (space
        estimate [I], game test: empty the pak44 beside blitz3_6art and count); 8 nebel41
        rows (a base game file, not renamed).
Q-74  Set 53, the ammo rename list and the rows still held (asked 2026-11-30):
      53.1  Write the rename job (50.1 / 50.2) once the Japanese lines are fixed?
            a  yes (Claude's pick); b  not yet.
      53.2  Hungarian 40 mm AA round gains the tag ap: a  accept (Claude's pick; it is the
            only existing word that keeps the Nimrod's start round); b  hold that file.
      53.3  Type 97 anti-tank rifle: a  filling with the AA word, it can load picked-up AA
            rounds; b  a word of its own (a new tag word; Claude's pick).
      53.4  39 main guns one magazine short after a refill: a  leave (Claude's pick);
            b  let the gun also refill in place; c  bigger start stack (changes the start).
      53.5  Grant 37 mm (4 rows): a  rename the US 37 mm AA round and change the M15A1
            filling in the same job (Claude's pick); b  leave.
      Answered 2026-11-30, one message for four sets:
      "Set 53 sefault / 54.1 default / 54.2 drop this question / 54.3 as suggested /
      54.4 b / 55.1 a / 55.2 a / 56.1 sure / 56.2 a / 56.3 a".
      Set 53 = Claude's picks: the rename job is written with the script's defaults (40 mm
      Hungarian round gains ap, Type 97 word ptr20, Grant fix on); the 39 main guns stay.
      Job started 2026-11-30.
      Job back 2026-11-30: WRITTEN to the mod, 37 files, 9 renames by git mv (so the
      renames are staged in the index; no commit). Not run in the game. Claude checked
      git status (9 renames, nothing left under the old names) and ptr_fg.ammo.
      Originals in wave11/resupply/fix/orig53; lists plan50-renames.tsv (103 rows) and
      resupply-fix50-changes.tsv; records file 50.x section marked written.
      - Renamed: the two sniper clips (sniper_clip.mauser_fg, sniper_clip.mosin_fg),
        ptr.fg -> ptr_fg, bullet20_ita / bullet20_hun / bullet40_hun .zenite -> .zenite.ap,
        8cm_wurfgranate -> .fg, bullet37.us.zenite.ap / .fg -> bullet37.us_aa.zenite.*.
      - Simulator on the live tree: crowded 59 -> 47, missing 12 -> 1 (goliath), dead 16;
        11 sniper and anti-tank-rifle breeds, 2 Japanese assistants, 7 AA rows, the
        zgkw303f rocket and the 4 Grant rows reach start; nobody ends below start.
      - Still held: 39 main guns (owner: stay), nebel41 8 rows (base game file), pak44 2
        rows (game test). Game tests owed [T]: the ap tag on the Hungarian 40 mm round
        (AP button, AI ammo pick); snipers drawing their special round from a box; the
        Grant refill. Known effects: Grant, Stuart and M3 37 mm guns no longer load US AA
        rounds; G41 and the other anti-tank rifles no longer load the special rounds;
        old saves lose stacks of the renamed rounds [I]. Comment notes in rifle.inc,
        usa/gun.inc and desc/vanilla still name the old files.
      - The blast test range sub-mod holds 3 of the renamed files under the old names
        (ptr.fg, 8cm_wurfgranate, bullet37.us.zenite.fg): rebuild owed.
      - Seen in git status, not from this job: resource/set/stuff/shell/
        bullet37.canister.ammo shows as deleted (bullet37.us.canister.ammo exists); to
        look at before the next commit.
Q-75  Set 54, shells that burst several times or fly fast (asked 2026-11-30, N-53):
      54.1  The 3 rounds that bounce and bang before they burst (Soviet 120 mm mortar
            HE-frag and incendiary, Nebelwerfer incendiary): a  fix the tags (Claude's
            pick); b  leave.
      54.2  What the owner saw on the mountain gun: a  the six shells per indirect order
            (keep, by design; Claude's pick); b  cut indirect orders to fewer shells;
            c  the doubled explosion effect: put the 1.30.10 effect back.
      54.3  Shell speed: a  fix only the outliers (25 rows above 1.2 x real down to 1.0 x,
            Skoda mountain gun indirect mode back to the slow arc; Claude's pick);
            b  also slow direct HE of infantry and mountain guns to 0.5 x with gravity
            refit; c  keep all.
      54.4  AP rounds that blast on every hit on steel, also before a ricochet: a  leave
            until the blast rework ran on the range (Claude's pick); b  only on the first
            hit or a penetration.
      Answered 2026-11-30 (quote under Q-74): 54.1 fix the three bouncing rounds; 54.2
      dropped by the owner, nothing changes (six shells per order and the explosion effect
      stay); 54.3 a, only the speed outliers and the Skoda indirect mode, gravity refitted
      so no range changes; 54.4 b, the steel-hit blast of AP rounds only on the first hit
      or a penetration. 54.4 b is the owner's choice against Claude's "wait for the
      range"; it changes generic.inc in the main mod and gets a named alert.
      Job started 2026-11-30.
      Job back 2026-11-30: WRITTEN to the mod, 23 places in 11 files; NOT run in the game,
      not committed. Records: E:/arsenal-tmp/wave12/shells/shells.records.md,
      changes54.tsv, held54.tsv, patch54.js; note section 6 in
      notes/robz-shell-burst-audit.md. Claude read the generic.inc diff and the leIG 18
      speed line, and ran the rangescale check on the changed guns (0 findings).
      - 54.1: mortar120.rus.hefg gains fg; mortar120.rus.inc and nebel.incendiary gain
        no_ricochet. Side effect for hefg [T look]: on steel it gets the small HE hit
        effect and no extra 6-9 m spall blast; it bursts on water and on a man.
      - 54.3: HE (and WP) speed to 1 x real, gravity refitted, 45 deg range unchanged:
        47mm_m47_32 AP 900 -> 630; kwk37, kwk37_2, stuk37 HE 570 -> 420; leig18 HE
        380 -> 221; qf45 HE 370 -> 308. Other rounds of those guns pinned to their old
        values. skoda_75mm_gebirgskanone_2: 349 -> speed_lowarc 115.17, gravity
        49.6 -> 5.40, range 250 kept, direct aim kept [T: does direct aim take the 45 deg
        arc]. Its sibling 75mm_leig18_2 flies at 210 (group rule 1 x MV), so the Skoda
        is now slower than the gun it was copied from: asked as 58.2. Claude put a note
        on its exception line in properties/robz/range_scale.rules.inc (tool write).
      - 54.4 b, CHANGE against the answer: "first hit" can not be told in script (no
        condition reads the ricochet count; a ricochet is a new bullet). Written:
        the spall blast only when the round goes through a plate ({on pierce}); the 8
        blast lines in {on bullet_hit} are commented out. A hit that breaks a plate by
        damage without passing gives no spall blast now [T]. Alert
        robz_ap_steel_blast_smoke_round (row in notes/robz-script-alerts.md). Asked as
        58.1. [I]: the generic pierce handler runs beside the tank level handlers.
      - Held: APCR rows (own or unknown real speed), curved-group mortars (5cm_grw36,
        60mm_m2, 8cm_sgrw34, brixia45), 47/32 HE and qf45 HEAT (real speed not in notes).
Q-77  Set 56, odd damage models (asked 2026-11-30, N-54):
      56.1  Run the ready text patch on the 5 units (GAZ-AA invisible volume off and rear
            wheels fixed; wheel fixes on Panhard, Dodge WC-55, BA-11, np Sd.Kfz. 250/7)?
            a  yes (Claude's pick); b  not yet.
      56.2  GAZ-AA gun pedestal at 0 mm: a  give it the truck's thin plate value so a hit
            there no longer counts as a pierce of nothing (Claude's pick); b  leave.
            The missing fuel tank volume needs model work and stays listed.
      56.3  The other severity 3-4 units (about 120 rows, mostly units the mod added):
            a  next job: text-side fixes where one clear fix exists, the rest listed for
            model work (Claude's pick); b  only the ten worst; c  leave.
      Answered 2026-11-30 (quote under Q-74): 56.1 "sure", the patch for the five units
      is run on the mod; 56.2 a, the GAZ-AA gun pedestal gets the truck's thin plate
      value; 56.3 a, the other severity 3-4 units: text fixes where one clear fix exists,
      the rest listed for model work. Job started 2026-11-30.
      To do after the rename and shell jobs: rebuild the blast test range sub-mod (its
      174 ammo copies carry the old file names and tags) and run its static check.
      Job back 2026-11-30: WRITTEN to the mod, 9 defs, 22 volume lines added, no line
      changed or removed; NOT run in the game, not committed. Records:
      E:/arsenal-tmp/wave12/dmgmodels/dmg.records.md, changes56.tsv, held56.tsv (89 rows);
      note sections 6 to 10 in notes/robz-damage-model-audit.md. Claude read the GAZ-AA
      diff and the engine lines (eGameEntityVolume.cpp copy constructor, eVolume.h IsAble,
      eBitsetIO.h "clear").
      - {disabled} does NOT work: a spawned unit is a copy and the copy keeps only the
        "centered" flag [V]. Used instead: {able clear}, which empties the volume's
        groups; those are copied and bullets and blasts check them [V code, T game].
      - 56.1: gazaaa4m (shield volume off; rear wheels 3 joined to the wheel 2 parts),
        panhard_rom, dodgewc55, ba11, np_sdkfz250_7 (wheel volumes joined to parts).
      - 56.2: GAZ-AA body_gun 8 mm, part body. The cabine -> cabin rename is HELD: it
        would make cab hits break the body part and lose the cab crew logic.
      - 56.3: pzkpfw756 engine2 -> engine; type93scout engine2 / engine3 -> engine;
        bredasafat77_stan hidden 0 mm mgun volume off; np_sdkfz251_16 flame shields 15 mm.
      - Sweep after: severity 4: 12 -> 4, 3: 110 -> 81, 2: 239 -> 238; no new row.
      - Note: panhard_rom.def has the Windows hidden attribute; a plain write was refused
        by Windows, the job wrote in place and kept the attribute. Told to the owner.
      - Held for model work: missing engine / wheel / fuel volumes (fiat35 family,
        isuzutx40 family, mk2daimler family, guzzi-sa500, sdkfz303, GAZ fuel), meshes with
        no volume (np_sdkfz234_3 / 4, sdkfz234, blitz3_6, 17cm_kanone, morser18, np_52k,
        stug4g, brummbar_early, kv85, land_mattress, np_bm31), volumes past the mesh
        (m115, bl72, jagdpanzer_iv_l48, pz3j, t34_42, ss-d, ss-ki), m149 / m149_vet.
      - For the owner: Set 57 (Q-78). Listed only: np_sdkfz251_16 has a second def in the
        car folder that the engine does not load [I]; dead GAZ blocks turret1, turret2,
        gun_rot, cabine.
Q-78  Set 57, left-overs of the damage model job (asked 2026-11-30):
      57.1  as423: volume body4 sits on the engine bone, so a hit there breaks the engine.
            a  leave, it reads as the engine deck plate (Claude's pick); b  point it at
            the body.
      57.2  Sherman mine-roller family (m4a3m): the roller drums have no part, hits on
            them do nothing. a  leave until model work (Claude's pick); b  count roller
            hits as body hits.
      57.3  dshk_stank: the barrel volume is 0 mm and the unit has no plated gun volume to
            copy. a  give it the value the mod's other heavy machine gun stands use
            (Claude's pick); b  leave.
Q-79  Set 58, left-overs of the shell job (asked 2026-11-30):
      58.1  AP spall blast on steel: written as "only when the round goes through",
            because the first hit can not be told apart in script. a  keep that (Claude's
            pick); b  back to a blast on every steel hit until engine work is allowed.
      58.2  Skoda mountain gun barrage mode now flies at 115 m/s; the leIG 18 barrage mode
            it was copied from flies at 210 m/s. a  keep 115 (Claude's pick, the report
            was shells too fast); b  same as the leIG 18 (210, gravity refitted, same
            range).
      Answered 2026-11-30, one message for Sets 57 and 58:
      "57.1 adjust it properly either direction / 57.2 add realistic shears and thicknesses
      to that and the t34m / 57.3 a / 58.1 a / 58.2 why was the barrage speed changed /
      Commit and push all".
      57.1: find out what as423 body4 really covers and set it up correctly whichever way.
      57.2: Claude's reading, recorded as such: "shears" = the roller gear can break off
      realistically (a part that breaks), plus real steel thicknesses, on the Sherman
      mine-roller family and the T-34 with mine rollers. Told to the owner as a reading.
      57.3 a: dshk_stank barrel gets the value of the mod's other heavy MG stands.
      Job for 57.1 to 57.3 started 2026-11-30 (writes to the mod).
      Job back 2026-11-30: WRITTEN, 7 game files, not run in the game. Claude read the
      as423, dshk_stank and tank.inc diffs. Records: E:/arsenal-tmp/wave13/set57/
      set57.records.md; BALANCE topic 0zzo; note section 11 in robz-damage-model-audit.md.
      - 57.1: body4 is the engine deck plate -> part body (was engine), 15 mm kept. Real
        deck thickness not settled (3 / 8.5 / 17 mm in sources) [I]; goes to N-55.
      - 57.2: m4a3m, m4a3m_eng, m4a3m_eng_single drums 76 mm, t34m / t34m_single roller
        30 mm, new part "roller"; breaks on a hit that goes through or by blast wear
        (energy 2 or more, 1 in 10 [I][T]); drums vanish, repair puts them back. Three
        alerts robz_roller_*. HELD: a broken roller still sets mines off at once (engine
        reads fixed props; engine work); push arms; broken look (model work).
      - 57.3: barrel 7 mm, part gun (all MG stands with a gun volume use 7 mm).
      - Checker: 2447 -> 2443 rows; 3 new WHEEL_NO_TAG rows on the drums are false
        positives.
      - Defaults Claude kept without asking again: deck 15 mm, wear 1 in 10, broken roller
        and mines held. The owner can change any of them.
      58.1 a: the AP blast on steel stays "only when the round goes through". Closed.
      58.2: the owner asks why. Answer given 2026-11-30: it was Claude's suggestion in
      54.3 (the shell audit listed the Skoda barrage mode as an outlier and the owner
      answered "as suggested"). On re-reading the range rules, 349 m/s was the group rule
      of 2026-11-28 (infantry guns in barrage mode: speed 1 x real muzzle velocity,
      gravity fitted); the suggestion took the gun off that rule. Claude's pick is now:
      back to 349 with gravity 49.6134. OPEN until the owner answers (keep 115 / back to
      349 / 210 as the leIG 18).
      Answered 2026-11-30: "Whatever the skoda should actually be". Written the same day,
      not run in the game: arty mode back to speed 349, gravity 49.6134 (the group rule);
      direct mode HE 380 -> 349 with gravity fg 10 -> 8.434972, wp 4 -> 3.373988 (same
      range). The direct mode part is Claude's reading of "the skoda" as the whole gun.
      Rule file exception text updated; BALANCE 0zzl and CHANGES carry the note. CLOSED.
Q-80  Set 59, asked 2026-11-30: rifle-calibre bullets against vehicles (from the audit, N-55).
      Note: notes/robz-small-arms-vs-armour.md section 9. Claude's pick first in each line.
      59.1  Which way: b  real plates on soft parts + a bullet branch in the scripts + rifle
            calibre no longer wears truck bodies; a  script branch only, plates stay;
            c  plates only (trucks would die in seconds, not advised).
      59.2  Rifle hits on truck bodies: a  no wear at all (only 12 mm calibre and up wears
            the body); b  keep the wear, but a worn-out body no longer loses the truck.
      59.3  A bullet that goes through a truck engine stops it: a  5 times in 100;
            b  10 in 100; c  never by chance, only by wear. (Today 30 in 100, with fire.)
      59.4  MG 42 AP goes through 8 mm at every range past 150 m: a  let it fall to 4 mm
            at 400 m; b  keep.
      59.5  Tracks, raised from 6 mm to 15 / 20 / 30 mm in 1.31.0 (about 410 rows):
            a  keep (close to real track steel); b  back to 6 mm.
      59.6  MG tripod and DShK stand bodies, 10 mm: a  3 mm; b  keep.
      59.7  Gun shields: a  the real value per gun (the Pak 40 shield is 4 mm, the real
            one two spaced 4 mm plates); b  one value per preset as today.
      59.8  Values of Sets 56 / 57 that followed the raised plates (GAZ-AA pedestal 8 mm,
            Sd.Kfz. 251/16 flame shields 15 mm, DShK barrel 7 mm, AS.42 deck 15 mm):
            a  redo them with 59.1; b  keep.
      Answered 2026-11-30:
      "59.1 b / 59.2 plan a new wear system on top of the rng / 59.3 b /
      59.4 a, also do all small arms bullet penetrations /
      59.5 leave it dynamic now, add to notes / 59.6 a / 59.7 a / 59.8 a".
      Readings by Claude, recorded as such:
      - 59.2: a PLAN, not a build: a wear system for small-arms fire on soft vehicles
        that sits on top of the chance rolls. Until it exists the interim is the calibre
        gate of option B (rifle calibre adds no engine wear to truck bodies).
      - 59.4: every small-arms penetration table (pistol to AT rifle) is set from real
        figures, by the mod's own distance convention; no table or range gets longer.
      - 59.5: tracks stay at 15 / 20 / 30 mm as they are now; noted here, no change.
      Two jobs started 2026-11-30 (both write to the mod):
      - scripts and bullets: bullet branch in car.inc / moto.inc / cannon.inc (engine
        stop 10 in 100), all small-arms penetration tables, the wear plan as a new
        section of notes/robz-small-arms-vs-armour.md.
        Work files E:/arsenal-tmp/wave15/smallarms-scripts/.
      - plates: real values on soft vehicles by part class, calibre gate, gun shields per
        gun, MG tripods and stands 3 mm, the Set 56 / 57 values again.
        Work files E:/arsenal-tmp/wave15/smallarms-plates/.
      Both jobs back 2026-11-30 and reviewed by Claude: see T-50. What they left for the owner
      is Set 62 (Q-83); the wear plan's questions are Set 63 (Q-84).
Q-81  Set 60, asked 2026-11-30: fire and open tops as built (N-56). Claude's pick first.
      60.1  Ammunition fire when a shell goes through hull or turret at a normal load is
            now 68 in 100 and the vehicle is lost (old: 0 to 50 in 100 by shell size,
            mostly 5 to 30). The figure is the plan's (real tanks burned 60 to
            80 times in 100 when penetrated). a  keep; b  half of it until it has been
            played; c  back to the old chances by shell size.
      60.2  Small rounds (AT rifle, 20 mm, small APCR; old chance 1 to 5 in 100) use the
            same 68 in 100 now. a  one quarter for them (17 in 100); b  the same as every
            shell; c  their old chances.
      60.3  Engine fire: every round through the engine has 25 in 100 (petrol), bullets
            too; half of the fires spread and the vehicle is lost. a  bullets, AT rifles
            and 20 mm get 10 in 100 (the figure of the old, never active table); b  the
            same for all.
      60.4  Nine open-top units have no "opened" marker and get no open-top rule (M10, M36,
            M18, Achilles, Grille, M12 GMC, Bishop, ZSU-37, Crusader AA). a  add the marker
            to their defs after checking what else it switches; b  wait for the unit tags
            (W13); c  a name list in the script.
      60.5  Stand-in for a badly hurt crew man: the whole vehicle is stunned 3 s.
            a  report line only until crew injuries are built; b  keep the stun.
      60.6  Pressure stun for a turned-out commander (30 in 100) or a man in the door
            (50 in 100): the whole tank stops 2 to 3 s. a  stun only open-topped vehicles;
            b  keep.
      Answered 2026-11-30:
      "60.1 is it realistic not to factor shell size/type/hit location? Should half it
      for now / 60.2 c for now, note it / 60.3 a / 60.4 a / 60.5 b / 60.6 a".
      - 60.1: answer given to the owner: hit location is in the rule (rack zones by hull
        or turret face), coarse until the unit tags (W13) exist; shell size and type are
        not in it, which is not realistic. Halved now (base 0.85 -> 0.425, 34 in 100 at a
        normal load). A proposal for a size / type factor is being written (design only).
      - 60.2: AT rifle, 20 mm and small APCR keep their old ammunition fire chances for
        now. NOTED: to be looked at again with the size / type factor.
      - 60.3 a: bullets, AT rifles and 20 mm: engine fire 10 in 100.
      - 60.4 a: the "opened" marker goes onto the nine units after a check of what else
        it switches.
      - 60.5 b: the 3 s stun stand-in for a badly hurt man stays.
      - 60.6 a: the pressure stun only on open-topped vehicles.
      Job started 2026-11-30 (writes to the mod: tank.inc, tank/ folder, nine defs); it
      also takes the tank-family part of the small-arms pilot (AI-only crew loss on a
      worn plate, off for bullets). Work files E:/arsenal-tmp/wave15/set60/.
      Job back 2026-11-30 and reviewed by Claude: see T-51. Follow-up questions: Set 61 (Q-82).
Q-82  Set 61, asked 2026-11-30: fire rule follow-ups (from T-51). Claude's pick first.
      61.1  Shell size and type in the ammunition fire chance. Today every shell that reaches
            a loaded rack has the same chance (34 in 100 at a normal load). Proposal, not
            built: multiply by a factor from the round, taken from the old table's own
            weights, about: small shell 0.4, medium 0.5, big 0.7, the biggest and big HEAT
            1.0; APCR half of the HE shell of its size, solid shot 0.8 of it.
            a  build it with those weights; b  keep one chance for every shell;
            c  build it, the owner gives the weights.
      61.2  A burst inside an empty open vehicle sets the ammunition off 5 in 100; that roll
            was not halved with the rest. a  halve it too (2.5 in 100); b  keep 5.
      61.3  Bishop and ZSU-37 did not get the open-top marker: their unit files exist only in
            the base game, so it needs a copy of each in the mod.
            a  copy the two files into the mod with the marker; b  leave them closed.
      Told, no question: a bullet through an armoured car keeps the old 5 in 100 fire chance
      (review fix by Claude, same reading as 60.2 c; the job had left it at 34 in 100).
Q-83  Set 62, asked 2026-11-30: small arms against soft vehicles and shields (from T-50).
      Claude's pick first.
      62.1  Distance scale of the small-arms penetration tables. Built on the gun scale the
            mod uses for every cannon and already used for the .50 and DShK: real 500 m is
            62.5 m in the game, real 1000 m is 125 m. MG 42 AP is now 13.5 mm close, 8 mm at
            62 m, 4 mm at 125 m; rifle ball 6 mm close, 3 mm at 62 m. The owner's "4 mm at
            400 m" (59.4 a) lies past the table's end at 150 m, and no table may get longer.
            a  keep as built; b  squeeze the tables onto the small-arms range line (real
            400 m = 112 m in the game), which makes bullets stronger at range than now.
      62.2  MG 34 family, BESA, ZB 53 and MG 13 load an AP belt but have no AP table, so their
            AP flies with ball values. a  give them the 7.92 AP table; b  leave.
      62.3  One ball table per weapon class (rifle, MG, SMG, pistol), not per calibre:
            a  keep until sourced figures per calibre exist; b  split by calibre now [I].
      62.4  The DShK "ball" belt carries the incendiary tag: a  treat it as the standard
            armour-piercing incendiary round, keep the tag; b  make it plain ball.
      62.5  zgkw303f (truck class) kept its 20 mm body and engine: a  keep until the owner
            says whether it is an armoured version; b  make it soft like the other trucks.
      62.6  Sd.Kfz. 7 and Sd.Kfz. 8 tractors share their armour file with the armoured cars,
            so they kept armoured values: a  give them their own soft values; b  leave.
      62.7  Gun shields with no source found keep the old shared value (4 mm): a  keep;
            b  4 to 6 mm by gun class [I].
      62.8  Field-gun wheels and carriage bodies are 10 to 14 mm (real 3 to 5 mm):
            a  set about 4 mm with a wear value so one hit does not break them; b  leave.
      62.9  A motorcycle wheel breaks on the first round that passes it: a  let it take a few
            hits; b  leave.
      62.10 Jeep MG shields (5 mm) sit under their part's wear limit of 7 mm, so they wear
            oddly: a  lower that limit to 3 mm; b  leave.
      Held with the job's own choice, no question unless the owner wants one: MG mount takes
      three 12.7 mm passes (not two); the main Sd.Kfz. 251/16 shield stays 15 mm; Steyr RSO,
      Fiat 35 engineer truck, K50 tractor, guns and turrets on gun trucks, Maxson: untouched.
Q-84  Set 63, asked 2026-11-30: wear from small-arms fire on soft vehicles, the plan
      (notes/robz-small-arms-vs-armour.md section 12; plan only, owner "59.2 plan a new wear
      system on top of the rng"). Claude's pick first.
      63.1  Bullet passes that stop an engine for sure, on top of the 10 in 100 chance:
            a  by calibre (rifle 5 passes, heavy MG 2); b  3 for all; c  5 for all.
      63.2  Radiator as its own part (hit, then the engine overheats and stops after 60 s):
            a  yes; b  no, part of the engine.
      63.3  A riddled body: a  looks only; b  the vehicle gets slower at the last step.
      63.4  Crew in the cab: a  bullets hit the seats as they do now; b  an extra chance per
            pass.
      63.5  Which vehicles first: a  trucks; b  trucks, cars and motorcycles together.
----------------------------------------------------------------------------------------------------------------

## 2. Decided, not built yet

All of these are planned in notes/robz-safety-redesign-plan.md Part 2 unless another note is named.

N-01  Crew injuries: ten levels in six bands, wound kept on the seat, ends only when the man is replaced (A1).
N-02  Plate rule for HE: t_def = c x W^(1/3), c = 32 (decided 2026-11-29) (A5).
N-03  Fragment system: dummy entity only, for all HE, driven by round mass minus filler (A4, reworked).
      Rule: metal = round mass - filler; kill radius r_k = 3.188 x metal^0.441 m; three rings out to 3 r_k, cut
      at 30 m; same chance per ring for every round (0.26 / 0.14 / 0.07) [I].
      Decided 2026-11-29: no fragment entity below 0.5 kg of metal, one ring for 0.5 to 2 kg, three above;
      the mass is the projectile alone; bombs and off-map artillery are in, with the 30 m cap.
      With the floor: 8 rounds get no fragment entity (hand grenades), 21 get one ring, 100 get three.
      Inputs still to find before a build, 49 rounds: 37 and 40 mm AA (9), 11 gun shells (Japanese 57 to 120 mm,
      Italian 90, bullet120.fg, 305, 600), 12 mortars, 2 rockets, 4 rifle grenades, 11 bombs and stand-ins.
      Full list: plan A4.2. Cost with the floor: about 40 to 100 extra blasts per second, worst case [I/T].
      Being looked up since 2026-11-29 (owner: "Find the unknown projectile masses in goh or it's mods, then
      historical files, and if not approximate but document"). Result: notes/robz-fragment-inputs.md. Running.
N-15  Shrapnel shells: design started 2026-11-29 (owner: "start designing the shrapnel shells based on the
      canister rounds and figure out which ones we are missing"). Note: notes/robz-shrapnel-design.md. Running.
N-04  Armour split: per-slot values first, model edits where one slot holds two plates.
      BEING BUILT since 2026-11-29 (owner: "Also begin implementing the armor rework Parallel"): four parallel
      jobs on the 8 SURE models: Tiger I E and H; Panther G, Jagdpanther, Tiger II; Panzer IV H, Hetzer;
      T-34/76 1942. Brief: E:arsenal-tmpwave5BRIEF.md. The 22 NOT SURE models wait (Q-08).
      Owner 2026-11-29: "You can use the gates of hell models and mod models for how to build their armor plates".
      The outlines are being redone against those models (reference for the layout; no files copied). Running.
      Rules for the build (owner 2026-11-29): Gates of Hell plate figures win; spaced plates are their own
      volumes; cast parts are entered as nominal x 0.8063 with a comment.
N-05  Open-top exposure scale E0 to E4 with pressure and falling fragments.
N-06  Fire by hit location (where the ammunition is) and load, engine and electrical; explosion size from the
      live explosive total. 2026-11-30 owner: no storage-type factor ("drop the whole dry vs wet stowage notion").
N-07  Air bursts by chance in trees, no fuze model (A9.3).
N-08  Re-boarding: anyone can re-board a tank that is not dead. Already what the game does; nothing to build.
N-09  The no-roll HE seat kills and the after-penetration crew rows: wait for the injury system (N-01).
N-10  Safety rework (blastscale tool, safetygen tool, pools, injuries, blast curve, walls), started
      2026-11-29 on the owner's word ("Start the safety rework as well"). Shared rules and the owner's
      answers that bind it: E:/arsenal-tmp/wave9/RULES.md.
      Stage 1 (touches no file another job has open; nothing is written into the mod): done
      2026-11-29. Both tools are in the tool index; neither has its MCP module yet.
        a  blastscale tool (tools repo): check and plan on the real tree, write mode on a fixture only;
           fragment exponent 0.35 as a rules value.
        b  safetygen tool (tools repo): rung table and unit tags for one pool per half, as a preview.
        c  Plan notes brought up to the batch 2 answers (safety plan Part 3, blast spec section 13) and
           a build sheet for stage 2 (safety plan Part 4): work packages by file set, order, the
           questions that need the owner, faults found in today's scripts.
      Stage 1 a, back 2026-11-29 (tools/blastscale, tools repo, not committed; its test run by
      Claude: 37 pass): one blast profile per HE file; core and ring from the cube root of the
      filler; kill, perforation and tail layers from the metal at exponent 0.35, constant 4.24;
      grenades, autocannon and mortars keep today's kill radius by rule; the 25 fixed points of the
      blast spec are checked rows; write and undo keep bytes and line ends (fixture only so far).
      Preview on the mod: 201 files would change (80 shells, 27 HEAT, 15 grenades, 11 mortars, 10
      rockets, 8 charges, 4 mines and others). Files: E:/arsenal-tmp/wave9/blastscale
      (plan-robz.tsv, check-robz.txt); the owner's table: kill radius today and new, by kind.
        Shell kill radii rise about 13 percent on average at constant 4.24 (3.74 would hold today's
        mean); small shells rise most (Q-52, 7). Charges fall, mines rise (Q-52, 6).
        58 rows of the seed rules differ from the mod's present values (listed in check-robz.txt as
        BS_SEED_NOW; among them the Goliath, kept at the mod's 63.5 / 28.6 as an exception row,
        and n73at, kasapanos, breda35, oto, two HEAT rounds): to read row by row before W10 writes.
        4 files named by the rules do not exist: bullet94.eng.apcbc, bullet20.zenite.fg,
        bullet37.zenite.fg, bullet40.zenite.fg. 10 HE files have no rule.
        The job's own choices [I]: the profile include sits beside the rules file; the lunge mine
        gets no core and a ring capped at 1.9; rows with no metal keep today's radius; the tail
        layer is on. Not built: the set and doc commands, the MCP module.
      Stage 1 b, back 2026-11-29 (tools/safetygen, tools repo, not committed; its test run by
      Claude: 26 pass; preview files looked at): each armoured def gets one line of two tags, front
      rung and rear rung (sgf_<mm> sgr_<mm>), and one shared table safety_rungs.inc turns a rung
      plus a blast energy or a shell class into a wear band (7 bands, 22 rungs; tags only, no flag
      name). Plate constant 32, the owner's figure (Claude's brief said 28 by mistake; the tool
      followed the plan). Preview on the mod: 387 armoured defs, all get a rung, 76 rung pairs;
      sdkfz7 and sdkfz7_2 fall below the ladder (3 mm body). Files: E:/arsenal-tmp/wave9/safetygen.
        Front rung = the thinner of hull front and turret front; rear rung = the thinner of hull
        rear and turret rear; side plates are not read [I].
        Settled by Claude: every hit and blast that is not from the front wears the rear pool
        (sides, roof, rear), as the table's blast line already does. So a side hit is measured
        against the rear plate figure. Say so if sides should have their own figure.
        For stage 2: AP rounds carry the same size tags as HE, so the pool script must test for HE
        first. Faces read oddly while the armour split runs (0.1 and 10 mm faces; Tiger turret
        left 82, right 40): run the preview again after the armour work, before W13.
        Not built: the MCP module. Towed guns and mortars are out (15.6).
      Stage 1 c, back 2026-11-29 (notes ASCII, headings looked at by Claude): safety plan Part 3
      (answers) and Part 4 (build sheet), blast spec section 13 (exponent, calibre table, walls and
      bunkers, 38 script blasts). Faults found in today's scripts: plan P4.5.
      Stage 2, not started: the mod data and scripts, by the build sheet, after the jobs now writing
      vehicle defs and ammo files are back, the two tools, and the answers to Set 31 (Q-52).
      Includes N-27 k, l (walls, bunkers) and m to v. Packages (plan P4.1):
        W1 old blast counters off   W2 pool include and rung table, knock-out = dead
        W3 module rules, reports    W4 burst inside the plate   W5 spall only without penetration
        W6 crew injuries   W7 fire  W8 far fragment ring at 0.35   W9 open tops and hatches
        W10 blast profile (blastscale --write)   W11 walls and bunkers   W12 script blasts
        W13 unit tags (safetygen --write)
      Waves: A = W10 first run, W5; B = W1 + W2; C = W3, W4, W8; D = W6, W11, W12; E = W7, W9, W13.
      tank.inc takes one job at a time.
      Build sheet questions settled by Claude, not by the owner (say so if any is wrong):
        O1  "one pool per half" = two pools for the whole vehicle, front and rear; hull and turret
            share.
        O3  the old blast counter goes off in the same step as the new pool arrives.
        O4  knocked out by wear: the crew bails as today, the vehicle is dead (15.2, 15.5).
        O9  the Goliath uses its ammo file figure (15.9).
        O11 answered already: rule R1 (28.1).
        O8  the bunker class list goes to the owner when W11 is built.
N-11  Static check robz_static_spall_no_gated_volume: named in notes/robz-script-alerts.md, not written.
N-12  Alerts for systems not built: 7 planned (alerts note), 8 named robz_split_* (outlines note 5.3).
N-13  Tools the split needs and does not have: cut a volume by a plane; split one triangle across two plates;
      a check that a zeroed macro area has an own value on every slot.
N-14  AS64 engine ideas: 14, described only in notes/robz-as64-engine-ideas.md. No engine code for now (owner).
      Ask again once the data-side damage system is built.
N-16  Unit card buy descriptions: plan started 2026-11-29 (owner: "plan out a comprehensive unit card buy
      description system that lists all the relevant effective stuff in a localized way"). Generated from the
      data, glossary per language. Note: notes/robz-card-description-plan.md (674 lines).
      Plan done, nothing built: Q-35.
N-17  Shrapnel shells: design done (notes/robz-shrapnel-design.md, 466 lines). Fixed-fuze line carrier on the
      canister parts, no new flag or collider. 14 gun families to add, 15 not historical, 16 unsure. Nothing
      built: Q-34.
N-18  Armour split, state: all 30 tanks of the outlines note are built (T-11..T-26), none run in the game.
      Running: the layered mantlet job (N-21). Not built: tanks beyond the 30 (Q-37, 6), pzkpfw38t_aufk,
      jagdpanzer_iv_l48, pz3_m_flamer, pz3j (kwk38), pz3_l, is1 / is122, isu152, pz6e_hun / pz6e_hun_vet.
      Left for moved triangles or new boxes (one later pass): pz6h lower nose plate (reads 102, Gates of Hell
      82), T-34 hull MG port and rear belly, Luchs 20 mm front shield, Tetrarch track guards, Valentine lower
      rear plate, Cromwell side arrays / add-on plates / MG mount, Panzer III belly edge, pz3_m glacis and
      the pz3n spaced mantlet plate, Brummbar front cheeks 60 / lower nose 60 / rear deck, cast parts with
      no RobZ volume (cupolas, MG ports, visors, IS-2 rear MG turret).
N-19  Data defect, not fixed: volksgrenadier_sturm_platoon_hero(ger) names breeds mp/ger/volksgren_at and
      volksgren_at2; neither file exists (units/ger/vehicles_44.set:159). Found by the card plan job.
N-21  Layered mantlets (owner 2026-11-29, see Closed): being built. (1) Jagdpanther 250 and Tiger II 161.3 go
      back to the base figure (120; 110 x 0.8063 = 88.7) because a plate sits behind them. (2) Mantlets with a
      plate behind them move to the gun group in the damage scripts and leave the spalling: Tiger I E / H,
      Panther G, Tiger II, Jagdpanther, Jagdpanzer IV, Luchs, Stuart, Tetrarch so far; the other tanks follow
      as their builds report. This changes the earlier rule "the mantlet is always the turret" (BALANCE.md
      topic 0zq) for these tanks only.
N-20  Fragment inputs: all 49 rounds are in the rules seed (E:/arsenal-tmp/wave1/redesign/rules.tsv; the old
      copy is rules.pre-wave6.tsv), the seven wrong rows corrected with Gates of Hell as reference, rocket
      metal = warhead case, the three missing rounds approximated (notes/robz-fragment-inputs.md section 8).
      No mod file changed. Ring groups of the 197 HE rounds: 32 none, 33 one ring, 132 three rings.
      Not done: blast values that follow the changed fillers were not recomputed (120 mm and 150 mm Japanese
      shells, Soviet 120 mm mortar, 5 cm grenade, 37 mm Japanese); two {mass} comments now disagree with the
      seed (bullet120.jap, bullet150.jap); the seed's tier and status columns still say "gap". Close calls:
      37 mm Japanese metal 0.495 (floor 0.5), RS-82 2.1 (line at 2). Q-38.

N-22  Batch 1 answers, sets 1 to 5 (2026-11-29), to build. Readings are Claude's unless quoted in section 7.
      a  1.1  Calliope only: its rocket ranks below its 75 mm AP against tanks (set/target/ammo.set).
      b  2.1  The turned-out man's own 90 degree view goes away when he goes down. BLOCKED: ENGINE. A seat
              view is on whenever the seat is filled (eActorVisor.cpp:25-45); no script action switches a
              view, and the hatch script only plays animations and stops the MG (vehicle.inc:47-89). Nothing
              was written. Engine idea 15 in notes/robz-as64-engine-ideas.md; question Q-40.
      c  2.3  Quiet first-hit branch for the alert robz_damage_counter_no_row.
      d  2.5  Goliath goes into the damage class its charge fits.
      e  3.1  A mantlet with no plate behind it counts as turret everywhere: hit report and damage rows too,
              not only spall. (A mantlet with a plate behind it counts as gun: N-21.)
      f  3.2  turret_drive reads 0 on every tank (it was pinned at the old turret values by the builds).
      g  3.3  Brummbar mantlet "as the rules declared": the Gates of Hell figure 250 with the cast factor,
              layered. With the formula of 4.1 the factor is capped at 1, so 250. (The build had 88.7.)
      h  4.1  Cast factor = 0.7866 + 0.0016 x nominal mm, capped at 1 (the Gates of Hell formula at a 75 mm
              shell), on every cast value; one script over the "cast: nominal N mm x F" comments.
      i  5.1  Mud guards, fenders, spare tracks, MG and wheel shields: kept as plates where they can stop an
              HE shell or change penetration; a study names which, then they go into the new-volume pass.
      j  5.2  Tracks in the shared class macros: 6 -> the Gates of Hell figure per class.
      k  5.4  pzkpfw38t_aufk gets its own split.    5.5  T-60 hull rear 25 -> 15.
      l  5.6  GATE: more tanks are split only after screenshots of the armour view, all faces of the whole
              model, are approved by the owner. Claude's reading: a tool renders the six faces with the
              thickness each face reads; sheets for the built tanks come first.
      m  5.7  Panzer III N: spaced mantlet plate 20 as a new box.    5.8  identify and rename its three nose
              pieces (shieldl8, shieldr7, shieldr9).
      n  5.9  Hidden inner walls (Brummbar, Pz IV G): back to 0.1 where penetration from outside is the same.
      Recorded, nothing to build now: 2.2 the injury system can kill when it caps (level 10 = death; changes
      N-01); 1.2, 2.4, 2.6, 3.4, 4.2, 4.3, 4.4, 5.3, 5.10 keep what is built.
N-23  Shrapnel set and Card set answers (2026-11-29), to build. Readings are Claude's unless quoted in 7.
      Shrapnel f, g, i .. l: built 2026-11-29 (T-34). h (howitzers): not built, question Q-45 1.
      a  Card C1  layout B, labelled lines, no colours until a game shot.         [preview tool running]
      b  Card C2  present texts become flavour; fact sentences listed for the owner, then dropped.
      c  Card C3  "card split": year copies become their own cards, no "1942:" line. The preview lists
                  every card whose content differs by year; the split itself is a build after that list.
      d  Card C4  raw level numbers, no skill words; the number is the final level after veterancy
                  (breed level + what the start rank adds).
      e  Card C5  240-character rule lifted for generated keys.   C6  "37%" and "~N".   C7  English only.
      f  Shrapnel S1  rounds follow real history by year.
      g  Shrapnel S2  one fixed fuze distance per round for now; the historical fuze settings are
                      written into notes/robz-shrapnel-design.md.
      h  Shrapnel S4  howitzers are added (Claude's reading: after the direct-fire guns, since they need
                      the arc carrier).
      i  Shrapnel S5  a "shrapnel" group in the range scale rules.
      j  Shrapnel S6  BT-7A gets 10 shrapnel rounds (left to Claude: "whatever sounds right").
      k  Shrapnel S7  the two guns no unit carries are skipped.
      l  Shrapnel S8  pierce = the penetration built for the canister balls (not 0.77 x the gun's AP).
      m  Armour       a small part that has a hit box or armour is in the split (joins N-22 i).
      n  Mantlet      turret_drive 0 keeps its old value in the comment ("store otherwise"; joins N-22 f).
N-24  Small plates, from the study (notes/robz-small-plates-study.md; both owner sentences in its header).
      Rule found: HE, smoke and WP burst on a plate of 2 mm or more (fg.pattern:3); every Gates of Hell
      small plate is 4 mm or more, so each one passes the owner's test.
      a  List A, 40 rows that have a volume today: 13 carry a wrong figure (for example stug3g / stuh42
         detail7 reads 0, should be 10; baskets 6, should be 5). Data only. Waits for the pass over the
         split tanks (same files).
      b  List B, 64 new boxes in 9 ranks: cupolas first (pz6bh 120.9, is2 72.6, pz6e / pz6h 64.5, pz5g 80,
         Panzer III / IV 50), then nose and turret spare tracks 15, the pz2l front plate 20, wheel shields
         and spare wheels. The repo can add a box volume (op addVolume, tools/lib/model/edit/vol.js:419).
         Waits for the same pass, and for Q-41.
      c  Settled without asking, from "Assume goh is right": spare tracks count at half steel value
         (15 / 20 / 30 -> 7.5 / 10 / 15). Cromwell armor1 / armor2: check the Gates of Hell model at build
         time whether they are 25 mm hull plates or 10 mm track guards.
      d  [T] The 32-bit mowas_2.exe may ignore detonationThickness (plan/reports/exe-diff.md:98): one HE
         shot at a skirted Panzer IV H side on each exe.
N-25  Running since 2026-11-29 (second wave after the answers): mantlet with no plate behind it counts as
      turret (N-22 e); turret_drive 0 on the sides that still read the turret area (pz4g / pz4h, pz6e, pz6h,
      pz6bh), by a shared area if the engine read allows; quiet first-hit branch (N-22 c); small plates
      List A fixes on all split tanks; pilot for the new boxes on pz6e, pz6h, pz6bh, pz5g with a method note
      (E:/arsenal-tmp/wave7/boxes/METHOD.md) for the other tanks; shrapnel build; card preview; second
      records merge.
N-26  Mantlets that exist only in the model (194 volumes named "mantlet" with no macro block, plus m12gmc
      mantlet1 / mantlet3 and sturmtiger gun2) still take the gun path. Tag them per def (plate-behind
      test first: gun group or turret) once the entity files are free of other jobs.
N-27  Batch 2 answers, sets 9 to 15 (2026-11-29), owner's words in section 7. Readings are Claude's.
      a  9.1   3.7-inch: the 3 shot / 2 SAP load stays.
      b  9.2   3.7-inch SAP row: use the Gates of Hell figure (through its own scale: real, then RobZ).
      c  10.1  KT-28 (BT-7A) speed: use Gates of Hell (same conversion); gravity follows so range stays.
      d  11.1  Littlejohn Daimler: price = the Staghound I price in each list.     11.2 hero -1.0 SP stays.
      e  12.1  20 mm KwK 30: 780 -> 800.
      f  13.1  Nebelwerfer 41 mass 1130.   13.2 crew 2 / reload 250 stay.   13.3 Ha-To mass 14300.
      g  13.4  Raketenwerfer 43 keeps the shared rocket.
      h  13.5  Japanese HE rifle grenade: add it, with the MACE mod as the reference (reference only).
      i  14.1  No once-per-shot tag: a shot through two volumes keeps counting twice ("keep double
               damage").
      j  14.3  A tool check that fails before the flag table reaches 128 names. Built 2026-11-29 in
               tools/ialint (tools repo, not committed; its own test passes): with the base game
               given it prints "FLAG_TABLE n of 128", warns at 126 and 127, fails at 128 (E-01).
      k  14.4  Wall steps raised (wood 5/20, sandbag 10.5/45, brick 12/45, concrete 12/60).
      l  14.5  Bunkers split: field bunker 16/60, concrete pillbox 35/300, embrasure part 10.5/30 [T].
      m  15.1  Pools: one per half (front / rear).
      n  15.2  A pool knock-out counts as dead (engine kill of the body), so bots stop firing.
      o  15.3  Module breaks and bail-outs go into the damage report; the pool stays hidden.
      p  15.4  Parts that stay broken: the proposed list with the recommended exceptions (periscope heads
               and visors repairable, ammunition fire = knock-out, engine fire = a chance).
      q  15.5  Bail-out stays as RobZ does it today; no new bail rule.
      r  15.6  Towed guns and mortars are not in the pool system.
      s  15.7  The Mk 82 / Mk 84 miss table: owner names the source as US tests in the Cold War; no
               document is at hand, so it is used as the owner's figure and tagged so.
      t  15.9  Hand-written big blasts and script blast waves move onto the new curve, adjusted where
               needed.
      Running 2026-11-29: b, c, d (held: a card file is in another job), e, f, h, j.
      k, l: NOT built. The job found the "from" figures (wood 5/10 .. bunker 16/60) are not today's
      data: they are the planned material ladder of the blast redesign spec (4.1, 12.3, 12.4), fitted
      to the planned shell energies. Today (properties/construction_generic.inc): concrete walls
      2.5 / 15, houses 6 / 15, sandbag 4 / 15, wooden fence 5 / 8, concrete bunkers (armor_heavy)
      6 / 20, no bunker class. The decided figures and the bunker folders still to sort are in
      E:/arsenal-tmp/wave8/walls.records.md. On today's shells the new figures would give [I]:
      brick 12/45 never breaks to 57 mm, 3 hits of 75 mm, 1 of 150 mm; pillbox 35/300 only to
      150 mm, 5 hits. k and l go in with the ladder build (N-10).
      u  14.2  A shell that gets into the plate and bursts inside it gets its own state: one roll of
               the heavy band, not spall plus blast wounds (owner: "sure").
      v  15.8  Fragment kill radius grows with metal mass to the power 0.35, not 0.441 (owner: "go with
               0.35"). The review's figures: constant about 4.24; 105 mm 10.1 -> 10.6 m, Karl 89 -> 60 m.
               Claude's reading: 0.35 for gun shells and bombs; the review's "own law for grenades and
               20 mm" and "mortars keep their factor" are worked out in the build and shown first.
               This replaces the rule line in N-03 (3.188 x metal^0.441).
      m to v join the safety rework (N-10), which is not started.
N-28  Batch 3 answers, sets 16 to 23 (2026-11-29), owner's words in section 7. Readings are Claude's.
      a  16.1  "show the picture": the Panther sheet was sent again; the form answer is still open (T-29).
      b  17.1  The shell-shatter roll is only for uncapped shells (so it is today: tank.inc tests
               "capped") and only on thick plates: small plates never roll it. What counts as thick is
               to be read from how the chance is handed out today, then set.
      c  17.2  The Brummbar side shields and the Jagdpanzer IV shield are kept (built with the boxes).
      d  17.3  New cupola boxes count as turret.
      e  18.1  Units get their own Gates of Hell track figure where it differs from the class.
      f  19.1, 19.2  Both blast counter typos are fixed.
      g  20.1  Men lying down: shrapnel as canister (as built).
      h  20.2  76mm_m43 and 76mm_kt26 get canister data.
      i  20.3  Canister speed: use the speed of Horten's Frontline (Gates of Hell Workshop mod; through
               the Gates of Hell scale).
      j  21.1  Blast values recomputed after the corrected fillers.   21.2 Japanese 37 mm HE: one ring.
               21.3 The three fillers take the mod figures (105 mm 2.52, 90 mm mortar 1.5, 150 mm
               mortar 7.0).
      k  22.1  The four "mantled" volumes get their own figure and the gun tag.   22.2 Hungarian Tiger E
               mantlet follows the other Tiger E.   22.3 pz4j, pz5a, jagdpanzer_iv_l48 checked at their
               split.
      l  23.1  Howitzer shrapnel by a pseudo time fuze: trace back along the shell's flight vector from
               where it lands to a burst point, and burst from there.
      m  23.2  The direct-fire Japanese 105 mm gets the round.
      n  23.3  The pierce belongs to a new entity made at the burst point that follows the traced vector
               (the balls), not to the shell head.
      Running 2026-11-29: b, e (not the Panthers yet), f, h, i, j, k (22.2 held: the Tiger files are in
      the boxes pilot), l, m, n. c and d go with the box pass.
N-29  Card data answers, Set 24 (2026-11-29), owner's words in section 7. Readings are Claude's.
      a  24.1  German Volksgrenadier assault platoon: several Volksgrenadiers plus one Panzerschreck man
               (the two missing "at" members become that; exact files from what the mod has).
      b  24.2  Captured T-34-85: the four men are its tank crew, not riflemen.
      c  24.3  Wasp carrier: only its two tank crew; the engineer member goes.
      d  24.5  Japanese AT rifle grenade squad: riflemen, rifle grenadiers and rifle grenadier
               assistants; numbers from the real organisation where a source gives one, else [I] and
               shown to the owner.
      e  24.6  Soviet PTR detachment: one man with a PTRS, two with a PTRD, three assistants (a PTRS
               soldier file is made if none exists).
      f  24.7  Japanese imperial guard squad: no sixth member type ("probably note", read as "probably
               not"); stays as fixed.
      Built 2026-11-29: a to e (T-40). 24.4 is back as Set 27 (Q-46).
N-30  Box pass on the other tanks (N-24 b, with 17.2 shields and 17.3 cupolas), running 2026-11-29 in
      four jobs by family, shared brief E:/arsenal-tmp/wave8/boxes/BRIEF.md, records
      E:/arsenal-tmp/wave8/boxes/<family>.records.md:
        pz3   stug3g, stuh42, pz3n, pz3_m, pz3 (back: T-44)   pz4    pz4h, pz4g, brummbar (back: T-43)
        light pz1b / pz1, pz2f, pz2l, pz38t, jagdpanther (back: T-45)
        allied t34_2, t60, is2, cromwell vi / vii,
                                                                 mk3, mk7, mk2a
      After the mantlet and track job is back: hetzer, isu122, m5a1. Unsplit tanks wait for their split.
      Claude's rule, as the pilot: a plate is built only where the RobZ model shows the part.
N-31  Answers to sets 26 to 28 (2026-11-29), owner's words in section 7.
      a  26.1  The 1944-45 Japanese rifle squads keep their HEAT grenadier. Nothing to build.
      b  27.1  British paratrooper platoon card: the full platoon of 34 men (three sections of 10 and
               a headquarters of 4, the officer as a sergeant), and its price goes up by 1 (the card's
               own cost figure + 1). Built 2026-11-29 in the 1945 list (eng/vehicles_45.set:142, line
               looked at by Claude; job's recheck 65 pass): 4 sergeants, 3 seconds-in-command, 4 Bren
               gunners, 20 riflemen, 3 mortar men = 34 (27 spawned before), cost 6 -> 7. The HQ is a
               sergeant as the officer, 2 riflemen and a Bren man; the real HQ has a sergeant where
               the Bren man is [I]. Not changed: the 1943-44 list has the same card on other soldier
               files (30 men, 9 Brens, cost 7.0 already); the price note in
               notes/robz-hero-names.md:317 is stale. [T] not run in the game.
      c  28.1  Shell shatter: rule R1 for now: the roll runs only on hull, turret and mantlet volumes;
               engine, gun and inner volumes no longer roll. Built 2026-11-29 (tank.inc, lines looked
               at by Claude; lint STATS and findings unchanged; CRLF). "For now": the rule by plate
               thickness against the round's class (R2, a data job over all vehicles) is the later
               rule, not started.
               Chance per pierced volume, uncapped 75 mm AP: engine deck into the engine 7.5 -> 0
               percent; 37 mm into a gun barrel 15 -> 0; through a skirt into the hull side 14.4 ->
               7.5 (first pass). Thin hull sides, rears and roofs of the main volumes still roll.
               The alert robz_shatter_volume_no_rule of the first pass is withdrawn (a volume on
               neither list is now simply not a main plate). Every no-roll branch still sets the
               "penetrated" value as the old roll did on a miss, so only the shatter itself changed
               (the first pass had dropped it on small plates; restored).
               [T] uncapped AP at skirts, engine decks and gun barrels: no shatter report; hull
               fronts: at about the class chance.
N-32  Answers to sets 29 and 30 (2026-11-29), owner's words in section 7.
      a  29.1  The 1943-44 British paratrooper platoon card gets the same 34 men. Built 2026-11-29
               (eng/vehicles_43-44.set:168, line looked at by Claude; job's recheck 71 pass): 4
               sergeants, 3 seconds-in-command, 4 Bren gunners, 17 riflemen, 3 scoped rifle men, 3
               mortar men = 34 (30 before, 9 Brens). The scoped rifle men stay, so this card has six
               soldier lines where the 1945 card has five (Claude). Cost 7.0 unchanged. [T]
      b  30.1, 30.2  Canister speeds: research first ("do some more research online, general
               ballistics works"). Research back 2026-11-29, saved with its sources in
               notes/robz-canister-speed-research.md (not checked by a second reader). One real
               figure exists (US 37 mm: 762 m/s, 0.96 of its HE); no Soviet canister speed was
               found anywhere; the old 0.81 ratio has no source. Rule from general ballistics:
               canister speed = HE speed x (HE mass / canister mass)^0.25, so with near equal
               masses the canister leaves at the HE speed. Being applied where the rule is firm:
               long 76 mm (F-32, F-34, ZiS-5) 550 -> 680, L-11 550 -> 615; KT-28 stays 390; US
               37 mm stays 762. The rest waits for Set 32 (Q-53).
      c  30.3  A test set for the traced-back fuze and the pierce entity, for the owner to fire in
               the game: separate test rounds (prefix robz_test_), named alerts at every step, a
               visible burst marker, and a test sheet notes/robz-shrapnel-fuze-test.md. Being built.
      d  30.4  The regimental guns and the KT-28 tanks get 2 to 4 canister rounds taken from their
               HE. Being written.
N-33  Multiplayer set-up and name audit, asked 2026-11-29. Owner: "Batch also check that no entity is
      missing its file that sets it up for multiplayer cw and such and that they all have
      localizations. In older versions some breeds just listed their unlocalized breed names and
      were broken so just want to double check. List what ones do".
      A read-only job lists, for every soldier file, every card and every vehicle or gun the cards
      use: the multiplayer set-up entry (roster line) and the name text, with the mod and the base
      game both counted; leftovers listed apart. Nothing is fixed by it.
      Back 2026-11-29: notes/robz-mp-setup-audit.md (466 lines; sent to the owner; five name keys
      looked up by Claude and found missing as listed; the rest of the list is the job's). Nothing
      was changed. Not run in the game: every effect is from reading the engine code.
        1192 soldier files, 1148 used by a card; 1224 buyable cards, none without a name text.
        F1  147 soldier types on cards with no name line: 128 only in the 1941-43 lists (old
            1.28.6 names), 19 in 1944-45 or 1945 lists. Among the 19: the 1945 British paratrooper
            platoon (para_cpl, para_2ic, para2, para4, para_mortar; these had no name before
            today's card change either), the scoped rifle man of the 1943-44 platoon, two 1945 SS
            hero cards (8 types), three Japanese naval types.
        F3  12 soldier types with no set-up entry in a year a card has them; three of them only in
            1944-45, because their entry sits in years_soldiers.set, which that year list does not
            include (ger_ss vehicle_supporter is on 48 cards).
        F2  7 vehicles or guns with no name line.   F4  10 vehicles or guns with no set-up entry.
        F5  4 members written with capitals.        Fields missing or not a number: 0 lines.
        A missing set-up entry never crashes and never blocks buying [V code read]: the unit
        spawns, a kill gives no score, it adds 0 command points, and the log says "is not a
        mp_unit".
        The five names of the card tool's list (jap__type99_at, ost_rifle, para5, volksgren_at,
        volksgren_at2) are in no live card: only in comment lines. No fault.
        15 cards with a ")" glued before another vehicle (the two-vehicle cards): listed in the
        note's section 7 for the owner to read, not called broken (24.8).
        Leftovers, no fault for the player: 5 set-up entries with no soldier file, 395 name lines
        with nothing behind them; 590 buyable cards have no info text (no info button).
      Fixes: Set 33 (Q-54).
N-34  Answers to Set 31 (2026-11-29), owner's words in section 7. Also in E:/arsenal-tmp/wave9/RULES.md.
      a  31.1 keep   The penetration counter and its early bail stay beside the new wear pool.
      b  31.2 no     One shell counts once on a part when its direct hit and its own blast both reach
                     it. A blast or shot that reaches two volumes still counts on both.
      c  31.3 take   No refit: grenades, autocannon and mortars follow the 0.35 rule with today's
                     factors and take the longer reach (F1 about 8.3 m, 20 mm HE about 5.3 m, 81 mm
                     mortar about +22 percent). Claude's reading of "take": the question's second
                     choice. The blast tool's rules had these kinds held at today's radius: being
                     changed.
      d  31.4 drop   The old armour-hit ladder in tank.inc goes with the old spall rows (W5).
      e  31.5 kill   Injury level 10 can kill. Replaces the earlier "no death"; N-22 stands (W6).
      f  31.6 take these   Charges and mines take the rule's figures (satchel 12.1 -> 3.5 m,
                     anti-tank mine 4.2 -> 9.2 m and the others of the table).
      g  31.7 take   Every HE shell takes the rule's figure.
      Stage 2 started 2026-11-29: the blast rules are brought to these answers and the 58 rows that
      differ from the mod are read (preview only; the write waits until no other job writes ammo
      files); W5 in tank.inc (spall only without penetration, the old ladder dropped).
N-35  Answers to Set 32, canister (2026-11-29), owner's words in section 7. Written 2026-11-29: N-39.
      a  32.1  M1943 regimental gun: canister off again (block and loads; the rounds go back to HE).
               The KT-28 keeps its canister at 390 and its loads (30.4).
      b  32.2  ZiS-3 (both gun files): canister off, block and loads; the rounds go back to HE.
      c  32.3  45 mm: 20-K / 53-K 550 -> 640, M-42 550 -> 735 (rule worked from the AP round).
      d  32.4  Italian 37/40: canister block and loads off.
      With N-32 b: long 76 mm (F-32, F-34, ZiS-5) 550 -> 680, L-11 550 -> 615.
      Source note: notes/robz-canister-speed-research.md (its section 4 gets the state of each row).
N-36  Answers to Set 33 and the name standard (2026-11-29), owner's words in section 7.
      a  33.1 to 33.4 yes: name lines for the 147 soldier types (the 19 of 1944-45 and 1945 first),
         set-up entries for the 12 soldier types and 10 vehicles or guns from their nearest twin,
         the 4 members with capitals into small letters, names for the 4 vehicles on the field.
         Being written (scratch E:/arsenal-tmp/wave9/mpfix; records mpfix.records.md).
      b  Name standard, owner: "Make sure all entity and unit localizations are standardized by
         grouping. All should have capital letter at the start of every word".
         Claude's reading: scope = the name texts of soldiers, vehicles, guns and cards (not weapon,
         ammo, item or info texts). Every word starts with a capital letter; nothing is lowered.
         Exceptions by Claude [I]: words that start with a digit and all-capital abbreviations stay;
         a stand-alone measurement unit (mm, cm, kg) stays small. "By grouping" = the name lines sit
         in labelled groups (side, then class or role) in one order, and each group has one naming
         pattern. The capital letters and the grouping of the lines are applied by script; wording
         changes inside a group go to the owner as a proposal first.
         Stage 1 back 2026-11-29, read-only (E:/arsenal-tmp/wave9/names: survey.js, apply.js,
         case-changes.tsv, doubtful.md, groups.md, patterns.md). Not checked by Claude beyond the
         two lists sent to the owner.
           3126 name lines in scope (soldier 1317, vehicle 784, card 1025; 612 in base game parts).
           The capital rule changes 1142 lines (1454 words); 275 of them move from a base game
           part into the mod's part; 12 need 3 new part files. 103 files change.
           Test on a copy: 4734 keys before and after, none lost, added or doubled; 1130 texts
           changed, all as intended; undo gives the same bytes; layout lint findings unchanged.
           Kept small by the script: stand-alone units (mm cm kg km inch cwt pdr cal), gun codes
           with a deliberate small first letter (sFH, leFH, sIG, sGrW), version letters after a
           number (38(t), 747(r)). Words starting with a digit and all-capital words stay.
           Layout: buy-list parts keep their order (the in-game order); soldier parts get role
           groups; side blocks in one side order; unlisted parts get side groups.
           Claude's calls: base game unit names are in scope (they are shown in the game) and
           move into the mod's parts; the 3 new part files are made in the write; plain typos
           are fixed with it (ammuntion, d.Kfz., Gvardeehc, a [Veteran] glued to a word).
         The write waits for the audit fixes of a (same files) and uses Set 36 where answered;
         without an answer the link words are capitalised as the owner's rule says.
N-37  Blast rules preview after the Set 31 answers (W10 of N-10), back 2026-11-29. Nothing written to
      the mod. Tool test 37 pass (run by Claude); the table read by Claude for the small rounds only.
      Outputs: E:/arsenal-tmp/wave9/blastscale/v2 (table robz-blast-plan-kill-radius.txt, sent to
      the owner).
      a  Rules now: kill radius = factor x 4.24 x metal^0.35 for every kind (31.7); factors held
         for grenades 2.42, automatic cannon 2.82, mortars 1.29 (31.3); charges and mines take the
         rule's figures (31.6). Counts: ok 33, differs 185, keep 171, gap 37, no rule 0, no file 0.
      b  Plan: 218 files, 204 in the mod. 14 are base game files RobZ has no copy of; the tool
         refuses them (BS_GAME_FILE): bullet40.zenite, dynamite_clockwork, type3at_a,
         antipersonnel.mine, mine_antitank_jap, nebel41, bullet76 / 100 / 105 / 120 / 122 / 128 /
         152.fg, bullet305.
         Claude's call (follows 31.6 and 31.7, "take these", every HE shell): the ones a RobZ gun,
         unit or card really uses get a copy in the mod and take the rule; the others are left
         alone and listed. To do with the write.
      c  The build job's own decisions, not asked [I]: of 58 rows where the old seed and the mod
         disagreed the rule wins on 54; kept as the file has them: Goliath, artillery_explosion_240,
         bullet40_hun.zenite.ammo, nebel.incendiary. 37 and 40 mm automatic cannon at factor 1
         (3.4 to 4.0 m), not 2.82. Anti-tank mine filler 5.5 kg kept. bullet25_fra.fg keeps 2.8 m.
      d  Shown by the table: 20 mm AA HE 0.1 -> 5.4 m (7 files; Set 34). Hand grenades grow by a
         third to double (F1 6.1 -> 8.3, m24 3.4 -> 6.4, 5 cm 3.9 -> 8.9); mortars 60 mm 4.0 -> 5.8,
         81 mm 5.8 -> 8.1, 120 mm 11.1 -> 13.5; charges shrink (satchel 12.1 -> 3.5); bullet305
         14.5 -> 32.2. These follow 31.3, 31.6 and 31.7 as answered.
      e  (The shrapnel job came back 2026-11-29, N-39; the write is started, automatic cannon rows
         left out until Set 34, the far layer left off until W8.)
         Before the write into the mod: the shrapnel job must be back (it writes gun and ammo
         files); Set 34 answered (the automatic cannon rows can be left out of a first run); the
         far fragment layer has no chance gate in human.inc until W8, so the write and W8 go into
         the game together or the far layer stays off until W8 [I].
      f  Fixed points for walls and bunkers (brick 9, concrete 12, bunker 12, sandbag 9, pillbox 60,
         embrasure 6) are in the rules, their tags are not in the mod yet (W11).
N-38  W5 of N-10 built 2026-11-29: spall only from hits that do not go through; the old armour-hit
      ladder and its spall rows are gone (31.4). One file: set/interaction_entity/tank.inc (5093
      lines, CRLF). Not run in the game. Seen by Claude: the watch handler, the pierce-side
      removal, no live line with an old ladder name, flag table count.
      a  How: a hit marks the vehicle (tags sp_pend, sp_due and the captured volume, class, side);
         a penetration removes the mark in the same tick; the spall roll runs one tick later and
         only if the mark is still there. A shattered shell went through, so it gives no spall.
      b  Flag table: 127 -> 120 of 128 (7 old ladder names freed: armor_damage, armor_heavydamage,
         armor_spall, turretarmor_damage, turretarmor_heavydamage, turretarmor_spall, armor_hit).
         The warning near the limit is gone; E-01 has 8 names of room again. Tags only were added.
      c  For the player: a penetrating shell no longer rolls spall, the HE seat kills or the spall
         knock-out; its own pierce rows and the pierce counter stay (31.1). Before, the 2nd pool
         hit broke hull or turret and the 3rd killed seats and could destroy: gone.
      d  Claude's calls on the job's two questions [I]: the spall knock-out row stays until the
         crew injury package (W6) replaces it; a round that fits two class lines of one vehicle
         still rolls once per line, as before.
      e  Not built, did not fit the file: no skip for ricochets (a script cannot see one at the
         hit [I]; counts as a hit that did not go through, as today).
      f  Edge [I]: two shells on one vehicle in the same tick share the marks; one can lose its
         roll. Alerts: robz_spall_pend_stuck, robz_spall_after_pierce, robz_spall_wrong_volume
         (4 rows wait in the records for notes/robz-script-alerts.md).
      g  Game tests: 122 mm AP on a Tiger front near (through, no spall) and far (spall); 5 HE on
         a Panzer IV hull (no 2nd-hit break, no 3rd-hit knock-out); no sp_ tag left 2 s after a
         hit; the game loads.
      Records: E:/arsenal-tmp/wave9/w5.records.md (to merge; topic letter open). Original kept in
      E:/arsenal-tmp/wave9/w5/orig.
N-39  Canister, loads and the fuze test set, written 2026-11-29 (N-32, N-35). Not run in the game.
      Read by Claude: the speed lines of 45mm_20k, 45mm_m42, 76mm_f34, 76mm_l11, the removal lines
      of 76mm_zis3 and 37mm_l40, the ZiS-3 load lines. The rest is the job's (load check PASS,
      range scale check ok for every canister row).
      a  Speeds: F-32, F-34, F-34 vet, ZiS-5 vet 550 -> 680; L-11 550 -> 615; 45 mm 20-K 550 -> 640;
         45 mm M-42 550 -> 735 (the _at and _vet versions follow). Ranges unchanged.
      b  Canister off: M1943 regimental gun, ZiS-3 (both gun files), Italian 37/40. Loads back to
         HE, totals kept: m43 2 -> 0; zis3, zis3_41, zis3_42, zis3_guard, su76, su76_guard 3 -> 0.
         KT-28 (bt7a): 4 canister, HE 65 -> 61 (30.4).
      c  Supply and canister, checked 2026-11-29 [V code read]: the worry was wrong. A supply
         zone gives the first gun of a unit at most the unit's own stock of an item, and no
         ZiS-3 or M1943 unit stocks canister now, so none can get any. Nothing changed for them.
         Real fault found and fixed: the US 37 mm guns were never refilled with canister (the
         item's file name had no "us"). File renamed to bullet37.us.canister.ammo, text key
         "bullet37 us canister". Seen by Claude: the file, the key, no old reference left in the
         mod or the test range. Check of 47 units: every canister load reaches a gun with a
         canister block, none reaches a gun without one. Game test: a US 37 mm gun that fired
         its canister gets it back at a supply truck [T].
      d  Shrapnel ring raise fixed 2026-11-29: offsets are in engine units of 1/20 m, so the
         rings sat 5 cm and 2.5 cm up. Now 20 units (1 m) on five carriers and 10 units (0.5 m)
         on two (76 mm regimental, Japanese 105 mm); 266 ring lines in dummy.inc, two read by
         Claude. Canister carriers and the test range have no such offset. Not run in the game.
      e  Fuze and pierce test set (30.3), only in the sub-mod "RobZ blast test range": four test
         rounds on the 37 mm lane guns (dud, air burst at 30 m, trace, steep). Sheet with shot
         order, expected outcome and crash signs: notes/robz-shrapnel-fuze-test.md. Risk by code
         reading: the dud none; air burst low; trace and steep higher (a script-spawned pierce
         entity has no owner; impulse unit and pointer direction are guesses) [I, T].
         The 37 mm M3 reaches about 15 degrees, so "steep" is a 7 to 15 degree descent [T].
      Records: E:/arsenal-tmp/wave7/shrapnel.records.md (to merge). Undo copies: wave7/af/undo.
N-40  Answers to sets 34, 35 and 36 (2026-11-29), owner's words in section 7.
      a  Blast factors. Owner: "Okay resolve as stated for 35.1 a for all of those". Claude's
         reading [I]: the way of 35.1 a (refit the factor so the kind is back at about its old
         average, instead of holding the old factor) for every kind that was in question:
           hand and rifle grenades  factor 1.5 (35.1 a as stated): F1 5.1, Mk 2 5.7, M24 4.0
           automatic cannon         factor 1 (34.1 a as stated): 20 mm 1.9, 37 mm 3.4 to 3.8, 40 mm 4.0
           mortars                  factor refitted by the tool to the old average, about 1.0
                                    [I, the tool gives the figure]: 81 mm about 6.3 (today 5.8)
         The mortar line is the doubtful part of the reading: the recommendation had been to keep
         1.29 (81 mm 8.1). Told to the owner; one number to change if 1.29 was meant.
         This replaces the reading of 31.3 in N-34 for these three kinds. Being written (W10).
         The sourcing job is back 2026-11-29: notes/robz-small-he-research.md. Sources are thin
         (wartime manuals give casualty rings, hardly ever a kill radius). Its best fits agree
         with the factors taken: automatic cannon 1, grenades 1.5; for mortars 1.29, with 1.0
         also possible (Set 37). Claude's figures from memory were neither confirmed nor
         contradicted. Not checked by a second reader.
      b  Names. 36.1 a: every word gets its capital, link words too (W/, Di, Zu, Of, With).
         36.2 yes: one spelling per thing (PzKpfw, SdKfz on vehicles and cards, Ausf. X, 75mm and
         15cm without a space, 2x, mod. 1943, 'Name'); real names for the 7 raw ones go to the
         owner as a list before they are written. 36.3 a: units "X [Veteran]", cards "Veteran X",
         the 15 ger2 soldier names brought to the unit form.
         Being prepared on the copy; the write into the mod waits for the audit fixes (N-36 a).
N-41  Audit fixes of Set 33 written 2026-11-29 (N-36 a), 21 files. Not run in the game. Seen by
      Claude: two of the new name lines and one lowered member; the rest is the job's proof (its
      audit copy: F1 147 -> 0, F2 7 -> 3 off-map helpers, F3 12 -> 0, F4 10 -> 0, F5 4 -> 0; no
      year list lost or doubled an entry; CRLF; layout lint findings unchanged).
      a  147 soldier name lines added (7 side files), the 19 of 1944-45 and 1945 first; 4 vehicle
         names. Guessed names [I]: Comandant De Tanc [Veteran], Panzergrenadier MG Asst.,
         Panzergrenadier SL Asst. [Obergefreiter], Tekidanto-te Asst., Hohei Ammo, Semovente Da
         149/40 [Veteran].
      b  12 soldier types: 4 were misspelt set-up names, corrected (eng and jap elite, two
         axis_minor tank men); 6 entries added; ger flamer and ger_ss vehicle_supporter written
         into the 1944-45 list. Twin guessed [I]: usa elite_tankman and elite_tankman2.
      c  10 vehicles or guns got entries from their twin; twin guessed [I]: fiat35, guzzi-sa500,
         k50_tractor.
      d  Botond, Resita, axm_ita_tankCommander, ger_pzgren_mg42Assist lowered on the cards; those
         cards now count all members, so their command point total rises [V code read, T].
      e  Seen and left: eng_elite_tankcommander is a set-up name with no soldier file; a ger
         elite_vehicle_supporter entry carries side(jap); breed/mp/eng/filelist.txt still lists
         eng_elite_tankman.set.
      f  Game tests: unit panel names on an eng para card, a ger_ss gebirgs card, a jap rifle
         card, the rus marine card; 1944-45 flamers and pzgren_mech show the 1943 CP and score;
         the four cards of d show the higher total; the vehicles of c spawn, log has no
         "is not a mp_unit" line.
      Records: E:/arsenal-tmp/wave9/mpfix.records.md (to merge). Originals: wave9/mpfix/orig.
N-42  Blast rule corrected by the owner 2026-11-29: "the amount of metal should make the chance of
      damage/kill rings larger. The overall kill range was supposed to stay about the same as
      when filler was just being factored in". Claude had put the metal rule on the kill radius
      (N-10 stage 1 a, N-34, N-40 a): wrong.
      a  Now: the kill radius of every HE file = what the file had before the blast write (the
         filler lines of BALANCE 0zf, about 7 to 8 x cube root of the filler for shells, mortars
         and rockets; 75 mm 6.0, 81 mm mortar 5.8, 105 mm 10.3 to 10.8, 20 mm 0.1, F1 6.1).
         The metal rule (Q x 4.24 x metal^0.35) is the reach of the chance rings only (W8, not
         built): Q shell 1, automatic cannon 1, grenades 1.5, mortar open (Set 37).
      b  State of the mod: the blast write (W10) had written 179 files with the metal kill
         radius before the correction (two undo sets beside the mod: blastscale-20261129-run1
         and -run2). Owner, same day: "I need a better view of what options we can do for the
         blast rework, a few examples, and vs real life and vs current in game". So nothing is
         rewritten: the write is taken back (seen by Claude: no blast call line and no profile
         file left in the mod; three undo sets kept beside the mod folder, not for a commit)
         and an options page is being built: today, kill circle kept + metal rings, metal on
         the kill circle (withdrawn), real-size kill circle + rings, smooth filler curve; eight
         example rounds, each against the real figures and today's game. The blast rework waits
         for the owner's choice. The line "a" above is Claude's reading until then.
      c  Sets 34 and 35 no longer change any kill radius; their factors carry over to the ring
         reach. The research note fits this split: the manuals' figures are casualty rings,
         which 3 x the metal figure lands on (F1 15 m, 81 mm 24 m, 40 mm 12 m).
N-43  Canister as a grid of cells, owner's idea 2026-11-29: "a grid of dummy models that change
      shape to simulate the spread over distance and to then disable themselves if they hit
      something. Then the no contact carrier just keeps going". Being designed and built as a
      second variant ("design D") in the blast test range only, to fire beside design C: about
      7 cell carriers on fixed diverging lines, each firing its own small chance discs and
      deleting itself alone on an obstacle. What it should fix in C: one obstacle on the bore
      line ends the whole pattern, and a wall beside the line shadows nothing. Open: fixed
      directions from the tail effect [to verify], cost (blasts per shot). Running.
      Owner 2026-11-29: "For canister you can change the shapes with a skeleton set command".
      The web lists set_skeleton "suffix" [sync] and scale [from a] [to b] [time s]
      (modweb/interaction/act-flow.md:20); Claude had told the owner no such action was found:
      wrong, the lookup missed that file. Passed to the job: check what each changes (collision
      shape or picture only) and use a shape that grows along the flight if it works.
N-44  Safety stage 2, W1 + W2 back 2026-11-29 (not run in the game). The old blast counter
      (delay_tag chain, 12 files) is retired; new tank/safeties/safety_pool.inc (330 lines) and
      safety_rungs.inc (218 lines, tool output): two wear pools per vehicle, front and rear, ten
      steps, step 10 = crew out and vehicle dead after 7 s. Fed by direct HE hits (through a
      define called first in {on bullet_hit} of the four class files) and by blasts above E 3.5.
      Rung by class until W13 (armoured car 16, light 20, medium 50, heavy 90 mm front).
      armor1 / armor2 named on the no-shatter list. Flag table still 120 of 128; ialint findings
      15 -> 6. Seen by Claude: the pool file head, the include lines in tank.inc, the four call
      lines, CRLF. Alerts: robz_blast_counter_retired_call, robz_pierce_ko_twice,
      robz_pool_rung_tag_missing, robz_pool_half_unknown.
      Game tests [T]: a shell whose blast event comes before its hit event counts twice on its
      part; whether the game counts the vehicle dead after mp_destroy; units with no class block
      get no direct feed. Left: six more tag-only knock-outs in tank.inc (lines 376, 603, 890,
      1273, 2326, 2491) and the typo "shell_verybigfg" in bullet114_fin.fg.ammo (no fg tag).
      Records: E:/arsenal-tmp/wave9/w12.records.md (to merge). Originals: wave9/w12/orig.
N-45  Name standard written 2026-11-29 (N-40 b; not run in the game): 1170 lines to capitals,
      210 lines to the one spelling per thing (82 typos among them), 293 lines moved from
      vanilla parts into mod parts, 3 new part files, 107 + 41 files. Job's proof: 4885 keys
      before and after, none lost, added or doubled; 1276 texts changed, none unexpected; undo
      on a copy is byte-identical. Seen by Claude: four of the new lines. Claude's call: "Mod.
      1943" and "W/" keep their capital (36.1 a wins over the small forms named in 36.2).
      Raw names: Set 38 answered 2026-11-29 ("Yes do real names for set 38"): written the same
      day, 22 lines in 12 files, keys 4885 before and after (job's check; not run in the game).
      Also brought to the same spelling: weapon texts "ZB vz. 26" and "45mm Brixia Modello 35".
      Not done: the four pak38_bul / _rom / _hun / _fra lines exist only in _dropped (not
      loaded); pak38_ger2 "PaK 38 [Veteran]" was not on the list and is left (could become
      "50mm PaK 38 [Veteran]"). "M2 Half-Track" has a capital T (word after a hyphen).
      The list was (M7518 -> Semovente M40 Da 75/18, M1139 -> Carro Armato M11/39,
      Brixia45 -> 45mm Brixia Modello 35, Zgkw303f -> 8cm Raketen-Vielfachwerfer, Pak38 forms
      -> 50mm PaK 38, Panther "Ausf. Pz6" -> Ausf. G, M2 -> M2 Half-track, and the rest).
      Undo: E:/arsenal-tmp/wave9/names (raw, layout2, forms, case, in that order).
      Records: E:/arsenal-tmp/wave9/names.records.md (to merge).
N-46  Tool suites after today's tool changes: of the 10 that failed in the --changed run, 7 pass
      (the cause was the form of the temp paths in that run); mcp passes after the catalog was
      regenerated (run by Claude). Open: ide failed on time checks only and gui on one check
      (GT-07, map without map.net) while ten suites ran at once: rerun each alone. limmap
      marks INT_FLAG_OVERFLOW "silent" (should be "crash") and lacks the two new flag codes.
N-47  Safety rework W3 + W4 back 2026-11-29 (not run in the game; ialint exit 0, flag table
      still 120 of 128, the same 6 findings). Records: E:/arsenal-tmp/wave9/w34.records.md,
      originals E:/arsenal-tmp/wave9/w34/orig. Not yet in BALANCE / CHANGES / the alert list.
      a  W3, new tank/safeties/safety_modules.inc (162 lines): every wear event of the pool (a
         direct HE hit, or a blast past the guard) can also break a part, with a report line:
         fittings (plan chances, report only), turret ring jammed (repairs) or bent (stays),
         gun barrel, gearbox, engine (stay broken; a repair truck does not bring them back).
         Sight and torsion bars: tag and report only, no effect yet (add_view and
         movement_limit untested). Not built: cooling (waits on the blast choice), radio.
         All chances but the fittings are the job's picks [I]: Q-62, 2.
      b  W4: the engine gives a script no sign that a shell burst inside the plate
         (eBullet.cpp:879-886). Taken as: an HE hit in the heavy or worst band with no pierce
         after it. It gets no spall rows on top of its pool roll. A worst-band hit keeps its 3
         steps (the roll is made before the armour test).
      c  Fix to W2: one burst fires blast_hit once per layer and the first layer cleared the
         part mark, so the later layers of the shell's own burst counted. Now all are skipped.
      d  Old layers against the guard: 37 / 50 mm never pass, 75 mm only at contact (own burst,
         skipped), 105 mm core within 0.9 m, 150 mm within 1.35 m. The 3.6 ring passes: Q-62, 1.
      e  The six tag-only knock-outs in tank.inc stay: none is a wear knock-out (two pierce
         rows, the shield row, the spall row kept until W6, two contact rows).
      Seen by Claude: the file header, the include lines (tank.inc :49-51), the repair test
      (:1657-1662), CRLF, the one guard line (safety_pool.inc:306). New alerts:
      robz_module_volume_unknown, robz_module_destroyed_repaired, robz_hew_lodged_no_half.
      Six game tests are listed in the records.
      Set 41 answered 2026-11-29 ("41.1 raise it / 41.2 take them"): the blast guard is 3.6
      (safety_pool.inc:306, its header, the rung file comment, the job's generator and the
      safetygen comment line; safetygen test 26 passed). The module chances stand for the
      first game runs.
N-48  Armour sheets, the owner's three reports (2026-11-29), three jobs running, records under
      E:/arsenal-tmp/wave10/sheetfix (the 75 other changed tanks are drawn, 75 ok, in
      E:/arsenal-tmp/wave7/armourview/more; not sent, not looked at; some will need a redraw
      after the tool fix):
      a  Pz I fuel: pz1.mdl:480 is written {## Volume "fuel" (a switched-off block), a box 3 m
         tall. The drawing tool drew it as a live volume: a tool fault, the game most likely
         never loads it [the job confirms from the engine code]. Tool fix + sweep of the mod
         for other switched-off blocks + redraw.
      b  IS-122 (the IS-1 hull with the 122 mm gun; def tank_heavy/is1/is122.def): is122.mdl
         places the shared body1.vol and body2.vol with a half turn (upside down, back to
         front) and offsets made for other volume files; is1.mdl uses the same files unturned
         and looks right. As read: IS-122 front 60 mm, rear 120 mm, turret floating 0.34 m, a
         hull part under the floor. A fault in the mod files, there before this work [the job
         confirms against the published RobZ]. Fix the placement only; values stay until the
         split. Sweep for the same fault in other folders (list only).
      c  Hetzer tracks: each track volume is a plain box 4.5 x 0.4 x 1.0 m (Box 90 8 20), as
         tall as the skirts, hiding the whole lower hull side. Claude's reading of "look off".
         Resize on the track run of the mesh, both Hetzer models; list other tanks with slab
         tracks (no fix). Also to explain: hull reads 16.4 and 6.4 mm where 20 and 8 are meant.
      b back 2026-11-29 (not run in the game): cause confirmed. is122.mdl keeps the 2014
         skeleton (body bone mid-hull) while the shared volume files fit the 2008 skeleton of
         is1.mdl (bone at the floor); the fault was already in the published 1.30.10. The tool
         places volumes as the engine does (eGameEntityVolume.cpp:193-194). Fix: 5 transforms
         in is122.mdl (body1 / 2 / 3, turret, mantlet), nothing else; is122_guard.def uses the
         same model. New sheet seen by Claude: turret on the hull, lower nose 120, driver plate
         60, rear 60, sides 90, roof 30, like the IS-1. Sent to the owner as fixed-is122.png.
         Left, same on the IS-1: the upper glacis faces of body1.vol carry the side slot (read
         90, not 120); needs a new volume file, for the armour split. tools_box1 / 2 have no
         mesh on one side. Records: sheetfix/is.records.md (not in BALANCE / CHANGES yet).
         Sweep, sheetfix/shared-vol-sweep.tsv: 918 models, 47 volumes flagged wrong, 27 to
         look at (a box test against the mesh; it over-flags small meshes). Worst: turret1 of
         pz5d / pz5g / pz5g_veteran and copies 0.9 to 1.0 m out, morser18 body6, kv1_41_xx
         engine and tracks, t26 body1 / body2, turrets of m3 t48, m149, turan3, jpz4l48_xx
         body4 upside down, pzkpfw38t_aufk turret floating 0.98 m. None fixed, none checked.
         Owner 2026-11-29 on the new sheet: "gun barrel on the is122 is off the turret still",
         then "you arent lenthening it, just moving it to the right place". Measured by Claude
         (sheetfix/is/gunprobe2.js, 20 units = 1 m): the barrel volume began 0.22 m ahead of the
         mantlet volume. Claude first made it longer (68 -> 81.3); taken back on the owner's
         word. Now: length 68 as before, moved 6.5 back (is122.mdl, Volume "gun", 38 -> 31.5),
         so it starts at the rear end of the barrel mesh inside the mantlet. It ends 0.67 m
         short of the muzzle of the mesh (the mesh is 4.06 m, the volume 3.4 m): left so.
         New sheet seen by Claude and sent (fixed-is122-v2.png). Not run in the game.
         A list-only check of barrel volumes on the other tanks is running
         (sheetfix/barrel-sweep.tsv).
      d  Owner 2026-11-29: "the aufk is missing its gun. Its just from the 234/1 20mm puma".
         Found by Claude: the turret, gun_rot and gun bones of pzkpfw38t_aufk/pz38t.mdl are the
         same numbers as btr/sdkfz234_1; its barrel volume was a stub hidden inside the turret
         (Cylinder 1.05 20), so the 20 mm barrel could not be hit. Now the 234/1 barrel volume
         (Cylinder 0.658719 41.2458 at 17.7961). Script sheetfix/aufk/gunvol.js, original in
         sheetfix/aufk/orig. New sheet seen by Claude and sent (fixed-aufk.png): the barrel
         shows, 15 mm. Seen on it, for the split: the mantlet volume reads 0 on every face.
         Not run in the game. Records: sheetfix/aufk.records.md (not in BALANCE / CHANGES yet).
      e  Barrel sweep back 2026-11-29 (list only, sheetfix/barrel-sweep.tsv, 571 barrel volumes
         in 918 models): gap 43, off the axis 44, short 10, ok 176, could not be judged 295
         (187 have their mesh only in the base game). Worst gaps: np_sdkfz251_9 2.69 m, vickers
         gun 1.47, m19 1.18 / 1.15, land_mattress 1.08, t34_41 and its copy 0.65 (no mantlet
         volume), su122 0.55, t60 0.44, sdkfz234_3 0.40, sfh18 0.40, sdkfz234_1_xx 0.37. The
         Pz I is in it: 0.17 m. Worst off the axis: is2_xx 0.51 m and 9.9 degrees, morser18
         gun2 0.45, m149 0.31 to 0.43, nashorn_xx 0.26 and 6.9 degrees, jagdtiger_xx 0.21.
         None fixed, none looked at by Claude.
      a back 2026-11-29 (not run in the game): the game skips a {## block (eSDLParser.cpp:
         379-381, eSDLReader.cpp:285-290, read by the job), so the Pz I fuel box never loads.
         The shared model reader (tools/lib/model/mdl.js) now leaves such blocks out and lists
         them; the sheet prints them under "switched off in the model". Tests of the job:
         armorview 67 checks PASS, model reader PASS; the wider --changed run had not printed
         its last line when the job handed back. Three such blocks in the mod: pz1 fuel, m114
         cannon bone visor, blitz3_6 volume shield (sheetfix/disabled-blocks.tsv). New Pz I
         sheet seen by Claude and sent (fixed-pz1.png): the box is gone, span 3.6 x 1.9 x 2.1 m.
         Seen on it, not fixed: the gun volume sits about 0.18 m ahead of the turret, and the
         tracks are slab boxes like the Hetzer ones.
      c back 2026-11-29 (not run in the game): the job found the height right (the track loop
         of the mesh is 1.10 m tall, the skirts cover its upper run) and the shape wrong: a
         square block that filled air under the nose and behind the rear wheel and was 3 cm
         too wide. Both Hetzer models (hetzer/hetzer.mdl: hetzer, hetzer_ss, flammpz38;
         hetzer_ger2/hetzer.mdl) now use new outline files trackleft.vol / trackright.vol
         made from the mesh (15 and 13 points, 0.37 m wide), names and thickness unchanged.
         The Gates of Hell Hetzer was the reference for the form only; it also hollows the
         loop, which AS64 cannot, so the loop is solid 15 mm. x/hetzer_x is untouched.
         16.4 and 6.4 explained: 20 x 0.8186 and 8 x 0.7994, the cast factor the owner asked
         for (hetzer_body.inc:14, :35, :38); the 60 mm fronts are kept without it [I: Gates of
         Hell would lower them too]. New sheet seen by Claude and sent (fixed-hetzer.png): a
         rounded loop, hull side 16.4 visible above it. Other tanks with box tracks:
         sheetfix/track-slabs.tsv, 25 of 117 sheets; only mk3 and mk3_43 are much too tall
         (box 1.00 m, mesh 0.50 m), the rest have square corners only. None fixed.
         Records: sheetfix/hetzer.records.md (not in BALANCE / CHANGES yet). To test in the
         game: game.log for .vol load errors, a track break on each side.
N-49  Canister grid, design D, back 2026-11-29: built in the blast test range only (37 mm, test
      round "cgrid"), not run in the game, mod untouched by the job. Records:
      E:/arsenal-tmp/wave10/grid.records.md; generator E:/arsenal-tmp/wave10/grid/gridgen.js (run it
      after post.js, canister_test.js and fuze_test.js, which rebuild the mission file).
      a  Design: a level fan of 5 cells (centre, +-0.4 and +-0.8 of the cone half width), each
         on a fixed line (one particleview per cell with a fixed psi), 22 chance discs per
         cell through the unchanged dispatcher, each cell deleting itself alone on a wall,
         vehicle, gun, tree or the ground. A ring of 7 was tried and dropped.
      b  The owner's skeleton hint is right and is used: set_skeleton "<suffix>" loads the def
         <name><suffix> and rebuilds volumes and obstacle area (eIA_Skeleton.cpp:312-342,
         eEntityAPI.cpp:89-152); text-only defs work. Each cell's catch box grows at 15, 30 and
         50 m (0.79 / 1.40 / 2.24 m wide). It widens what cover stops; kills stay chance discs
         because men never touch such bodies. scale: collision effect unknown [I], not used.
      c  Cost per shot: D 5 bodies + 76 blasts + 15 skeleton swaps, C 1 body + 38 blasts.
      d  On paper (real / C / D, one standing man): 9.8 m at 0.8 of the width 0.98 / 0.64 / 0.95;
         19.6 m centre 0.95 / 0.84 / 0.83, at 0.8 width 0.63 / 0.84 / 0.30; 39.2 m centre
         0.53 / 0.46 / 0.32. Behind a house or hull: real 0, C 0.23 and 0.32, D 0. D dips
         (39 m centre, 78 m centre 0.05) and under-kills beside cover: tune after a game count.
      e  Open [T]: left / right sign of psi; trail fx may stop at the first swap; cells may
         start one tick downrange; a grazing ground touch slows a cell to 15 %; no rising
         ground lane. Three new alerts in the records, not yet in the alert list:
         robz_canister_cell_not_deleted, _contact_at_muzzle, _ground_at_muzzle.
      Seen by Claude: the fan def header and first two cells, one grown cell def, file list.
N-50  Blast rework, real ranges (owner 2026-11-29, words in Q-60). Nothing built, no game file
      touched.
      a  Two source hunts running: notes/robz-blast-real-ranges-west.md (US, British:
         definitions of lethal radius, casualty radius, lethal area; casualty criteria such
         as the 58 ft-lb rule and the later incapacitation rules; blast-only lethal radii by
         charge; per-round figures; fall-off curves; posture factors) and
         notes/robz-blast-real-ranges-east.md (Soviet zones of continuous and effective
         destruction with their shares, German fragment figures, Japanese, Italian, Finnish).
         Next: one table per round (sure kill, half killed, half casualties, wounding reach,
         each with its definition) and a curve proposal on a new options page.
      b  Claude's view on dummy shots with growing skeletons for shell bursts, from the notes
         (not run in the game): little to gain. A blast already draws a line from the burst to
         every man in reach, and walls, hills, hulls and gun shields on that line stop it
         (edamageblastwave.cpp:174-195, :290-300 [V in the notes]); the rings share the burst
         point, so cover works for them as it is. A flying body cannot touch men, so the
         killing would still be blasts; the bodies would add 8 or more bodies and their swaps
         per burst for no new effect. The grid pays for canister and shrapnel only because
         their cone starts far behind the men. Claude read "without interruptions" as a
         fall-off without steps or gaps [Claude's reading, to confirm with the owner].
      c  Claude's proposal for a fall-off without steps: one long fading layer per round and
         a ladder of chances read from the strength the man receives (the blast_hit event
         carries the strength at the man, edamageblastwave.cpp:314-330 [V in the notes]; the
         script already tests it at 0.59 / 0.79 / 0.99). Eight or ten rungs draw any curve the
         sources give, at one blast per round instead of one per ring, and stance and cover
         keep moving the man outward as today. [I], to prove in the test range first.
      d  Owner 2026-11-29: "what is the assumed real computational costs of these methods of
         blast work?" Claude's estimate, nothing measured: a blast layer costs one search of
         everything inside its outer radius, one line test per hit volume found, one script
         event per target. Today an HE round has 4 layers (.presets fg: anti-tank, 3.6 core,
         1.2 fade, 0.1 outer). Counted in man-checks for one 75 mm burst in a crowd: today
         about 1 x; today + 3 chance rings out to 22 m about 4 to 5 x (three more layers, each
         reaching 2.5 x the area); one long fading layer with a chance ladder about 1.5 to 2 x;
         8 flying bodies with 3 skeleton swaps each = the ladder's blasts plus 8 physics bodies
         for half a second and 24 volume rebuilds, the only method with a real risk in a
         barrage (12 shells = about 100 bodies). To measure: the test range, 8 guns for 60 s,
         frame time per method.
      e  West sources back 2026-11-29: notes/robz-blast-real-ranges-west.md (425 lines; not
         read by Claude yet). As the job reports: no US or British wartime source gives a
         sure-kill radius; every stated ring is a casualty ring ("incapacitation and not
         necessarily death", the 58 ft-lb = 79 J rule). FM 6-40 (1945) area covered
         effectively = at least 50 % chance a standing man becomes a casualty, ground burst:
         75 mm 10 x 30 yd, 105 mm 15 x 50, 155 mm 18 x 60, 8 inch 20 x 80 (equal-area radius
         8.7 / 12.6 / 15.0 / 18.3 m). Bougainville survey: 79 % of mortar deaths and 86 % of
         artillery deaths within 9 m, every grenade death within 2.7 m; killed among men hit:
         mortar 0.12, artillery 0.11, grenade 0.06. Blast alone kills half only inside 0.25 m
         (0.2 kg) to about 1.3 m (10 kg): fragments set every ring. Fragment density falls as
         distance to the power -2.4 (shells) to -4 (81 mm). The job's view, standing man, sure
         kill / half casualties / wounding likely / thin tail, m: grenade 1-2 / 3-5 / 10-15 /
         30; 81 mm 3-5 / 8-12 / 20-30 / 45; 75 mm 3-4 / 8-14 / 25-30 / 50; 105 mm 4-5 / 12-20 /
         35-45 / 50+; prone about 0.6 x [the prone factor is modelled, not from a source].
         Thin: British data, 20 / 40 / 57 / 76 mm, the 4.2 inch.
      f  East sources back 2026-11-29: notes/robz-blast-real-ranges-east.md (396 lines; Claude
         read only the tables of section 4.3 and 5.1). As the job reports: the Soviet lethal
         fragment is 10 kgm (98 J) and 4 to 5 g, defined by "out of action", not death
         (Tretyakov 1947, read page by page). Effective area = mean density 0.5 lethal hits
         per m2: 45 mm 15 x 2 m, 76 mm 30 x 5, 122 mm 40 x 8, 152 mm 50 x 10 (equal-area
         radius 3.1 / 6.9 / 10.1 / 12.6 m); mortars 50 mm 15-20 x 6-8, 82 mm 25-30 x 10-15,
         120 mm 50-60 x 20-25 (5-7 / 9-12 / 18-22 m). 1953 zones, secondary only: continuous
         = 90 % of standing figures hit, effective = 50 %; 76 mm 8 x 5 / 30 x 15, 152 mm
         20 x 10 / 70 x 30. Grenades (1945 textbook): F-1 20-25 m lethal action, RGD-33 5 m
         bare and 25 m with jacket, RG-42 5 m, German M24 and M39 5 m. The modern Soviet
         method is a sure zone, then straight-line steps through 50 % to 0. No killed share
         for any country; no posture factor; no German primary read (a fetch was refused and
         not worked around).
      g  Claude's view 2026-11-29 (arithmetic wave11/curve/onecurve1.js, checked against the
         west notes 5.2 table): the sure, 50 % and wounding figures are one curve read at
         three heights. Fragment hits on a standing man n = ln2 x (R50 / r)^2.4; chance of a
         hit = 1 - exp(-n): 99 % at 0.45 R50, 50 % at R50, 10 % at 2.2 R50, 1 % at 5.8 R50.
         So one number per round (R50) gives the whole fall-off. If one hit wounds a
         grenadier and two hits kill: kill 99 % at 0.39 R50, 50 % at 0.69, 10 % at 1.12, 1 %
         at 1.9, and the kills add up to a solid kill disc of 0.83 R50. Today's solid kill
         disc is about 0.8 R50 (75 mm 6.9 m against 8.7; 105 mm 10.1 against 12.6), so the
         total kills stay as the owner asked while the hard edge goes. [I], nothing built.
      h  Running: a notes-only job builds notes/robz-blast-curve-proposal.md (per-round table
         real against game, an R50 rule from filler and metal, three options as ladders) and
         charts in wave11/curve. Question to the owner: Q-64 (Set 43).
      i  Owner 2026-11-29: "you can extreapolate from modern studies and modern weapons".
         Rule for the blast sources from now on: where the wartime sources leave a gap (a
         sure-kill radius, the killed share by distance, prone and foxhole factors, small
         calibres, the far tail), modern open figures may fill it, each marked as modern and
         with the way it is carried back to the WW2 round. Several rounds are WW2 designs
         still in service (105 mm M1, 155 mm M107, 122 mm OF-462, 152 mm OF-540, F-1), so
         their modern figures apply directly. Running: a third hunt writes
         notes/robz-blast-real-ranges-modern.md (scratch wave11/modern); the proposal job (h)
         was told to mark the cells the modern file must confirm and gets the file after.
      j  Proposal back 2026-11-29: notes/robz-blast-curve-proposal.md (353 lines; Claude read
         sections 3 and 4 and saw the three charts, wave11/curve/chart-grenade.png,
         chart-75mm.png, chart-152mm.png, sent to the owner). Not run in the game.
         - Correction to g: the curve shape holds (two hits kill = a solid disc of 0.83 R50),
           but today's kill disc is NOT a steady 0.8 x R50. Computed from the layers it is
           0.5 to 0.6 x R50 for every mortar, 0.6 to 0.9 for 57 to 122 mm guns, about 1.0
           for hand grenades, 1.7 for the Italian grenades, 1.1 to 1.4 for 150 mm and up
           (75 mm kills to 6.0 m, not 6.9). So "total kills stay as today" is true only if
           each round's R50 is set to today's kill radius / 0.83.
         - R50 rule fitted to 18 stated rounds: R50 = 4.70 x filler^0.08 x metal^0.31 x K
           (K: shell 1, mortar 1.73, hand grenade 1.55), misfit 12 %. Real R50 is set by the
           metal; the filler hardly counts. The real mortar factor 1.73 is above the 1.29
           of Q-58.
         - Kills against today, equal-kill radius, F-1 / 75 mm / 152 mm (today 6.1 / 6.0 /
           17.9 m): A (real R50 = sure kill) 15.1 / 21.5 / 36.0, 4 to 13 x today's kills;
           B (one curve, two hits kill, real R50) 5.0 / 7.2 / 12.4: 75 mm +44 % by area,
           105 mm the same, 152 mm -52 %, 81 mm mortar 2.3 x; C (today's disc + chance
           rings) 6.5 / 7.6 / 18.5. The job picks B on the real R50 for guns and mortars,
           today's sizes for hand grenades (their sources are the weakest).
         - To prove in the test range first: a chance roll on one layer in a blast_hit
           handler without desync, the health lost from a long weak layer, stance factors
           on it, frame time, that E below 0.59 never trips the flat 200 HP step.
         - Seven cells wait for the modern file (M67 5 / 15 m, the 155 mm "50 / 100 m",
           small calibres, rockets, prone and trench factor, sure-kill radius, killed
           share). Not settled: grenade R50 (sources 3 to 14 m), the 90 % ring, 20 / 50 /
           88 mm and rockets; the 81 mm heavy and rocket presets were not read.
      k  Owner 2026-11-29, after the charts of j: "Try to match the real out of action ranges
         with blast waves and damage zones. So that would be the real chance of deaths and then
         what you would approximate a damager curve to and passed the out of action. Give me
         the new charts" and "Also remember that blasts still need to use for non contact over
         pressure and for shrapnel perforation of armored thins".
         Claude's reading (option E, not yet confirmed by the owner): the real out-of-action
         chance by distance is the chance of death of a standing 150 HP man in the open (the
         game has no state between fighting and dead); zones = rings where that chance crosses
         rungs, one roll per man with the chance read from the blast energy, so cover and
         stance lower it; the wave is the damage curve: a man the roll spares loses about
         150 HP x the chance, and the curve runs on past the out-of-action range; the wave
         alone kills in the innermost zone. Real sizes for every round, hand grenades too.
         The same layers must still carry the near-miss overpressure on vehicles and guns and
         the fragment perforation of thin armour; a long weak layer may do nothing to plate.
         Claude's quick figure, to be checked by the job: total kills about (2.0 x R50)^2
         against today's disc, several times today's for most rounds.
         Running: the curve job writes section 7 of notes/robz-blast-curve-proposal.md and
         draws chart-e-*.png (F-1, 81 mm mortar, 75, 105, 152 mm, overview) in
         E:/arsenal-tmp/wave11/curve. Nothing built, no game file touched.
      l  Modern file back 2026-11-30: notes/robz-blast-real-ranges-modern.md (495 lines;
         Claude checked the format, the section list and the arithmetic of the rocket curve,
         not the sources). Main finds as the job reports them:
         - Modern manuals keep the wartime split: small "kill" rings (M67 grenade 5 m) and
           casualty rings 3 to 26 times larger (M67 15 m); no source puts a chance on a
           kill ring, none gives a sure-kill ring or a killed share by distance.
         - The one published curve of share out of action by distance, the 122 mm 9M22
           rocket: 96 % at 3 m, 85 at 6, 64 at 10, 36 at 15, 17 at 20. It fits
           P = exp(-r^2 / R^2) with pi R^2 = the lethal area (700 m2, R 14.9 m).
         - Lethal areas: mortars 60 mm 150 m2, 81 / 82 mm 250, 120 mm 650; shells 105 mm
           495, 122 mm 500 to 550, 152 mm 605, 155 mm 665 to 800; rockets 107 mm 450,
           122 mm 700. TNT-filled wartime rounds about 0.85 to 0.9 of these.
         - Tail points from the US risk tables: 10 % and 0.1 % out of action (105 mm 85 to
           90 m and 175 to 275 m; prone man, delivery error included, so upper bounds).
         - Posture (AORG 179, 1944, through a hobby site): lying 1/3 of the area, open
           trench 1/15 to 1/50. One hit kills in 2.8 % of cases at 79 J, 37 % at 300 J.
         - Blast alone, 50 % dead: 0.2 m for 0.05 kg TNT, 1.0 m for 0.7 kg, 3.4 m for 7 kg
           (read off a chart, about 15 %; wider than the west note, to be checked).
         - Its wartime table, half out of action / 1 % tail in m: hand grenade 4.5 / 18,
           81 / 82 mm 7.5 / 30, 75 / 76 mm 8 / 40, 105 mm 10.5 / 57, 122 mm 11 / 59,
           152 / 155 mm 12.5 / 68. Thin: the grenade row, the 75 mm lethal area.
         Claude's reading [I], sent to the curve job to confirm: the FM 6-40 equal-area
         radii (75 mm 8.7, 105 mm 12.6, 155 mm 15.0) are lethal-area radii R, not 50 %
         radii (sqrt(495 / pi) = 12.6); R50 = 0.83 R. With "out of action = dead" the
         equal-kill disc is then R itself: about today's kills for 152 mm, about 1.35 x for
         105 mm, about 2 x for 75 mm and the 81 mm mortar. This replaces the "2.0 x R50"
         quick figure of k if the job confirms it.
      m  Option E back 2026-11-30: section 7 of notes/robz-blast-curve-proposal.md (608
         lines) and 7 charts in E:/arsenal-tmp/wave11/curve (chart-e-grenade, -81mm-mortar,
         -75mm, -105mm, -152mm, -overview, -check-9m22; Claude saw all 7 and sent them).
         Notes and charts only; nothing built, not run in the game.
         - Sizes: Claude's reading of l is confirmed by the job [W]. The FM 6-40 radii are
           lethal-area radii R; the raw Soviet figures are 50 % radii (0.79 to 0.84 of R).
           Every "real R50" in sections 3 and 4 of the proposal is really R; R50 = 0.833 R.
         - Law: bell exp(-(r/R)^2) to the 10 % ring (1.52 R), then a thin tail
           0.1 x (1.52 R / r)^2.5 to the 1 % ring (3.81 R). The bell hits the five rocket
           points to the percent; the old k 2.4 law reads 13 points high at 6 m.
         - Total kills by area against today, E law / bell alone: F-1 1.19 / 0.96; 81 / 82
           mm 3.18 / 2.57; 75 mm 2.62 / 2.12; 105 mm 1.68 / 1.35; 152 mm (R 15) 0.87 /
           0.70; 203 mm 0.63 / 0.50. A second burst on the same spot kills for sure inside
           the 50 % ring (survivors keep the lost health).
         - Out of action counted as dead kills about 8 x the men the war records show
           killed [W].
         - Layers by role, 4 as today (blast layers have no tag, the engine reads energy
           and area only, edamageblastwave.cpp:94-119): the anti-tank layer kept; a core at
           E 3.6 out to the larger of the 99 % ring and the blast-alone 50 % ring (sure
           kill and near-miss overpressure, a car body blows above E 2); a plate layer at
           E 0.3 out to today's 6 mm radius; a long ladder layer E 0.045 to 0.059 falling to
           0 at the 1 % ring, read by a 64-rung script ladder for the kill roll and the
           health loss (misfit 9 to 11 %; kill totals exact by construction).
         - Armour: today the 6 mm plate ring rides on the man-kill layers (5E >= 6). Under E
           the ladder layer does nothing to any vehicle; to keep the 6 mm role on the 0.3
           layer the blast thresholds of the thin classes must drop to a quarter [I][T],
           else thin plate is hurt only inside the core (0.2 to 4.5 m).
         - Reach grows to the 1 % ring: 2.5 to 18 x today's blast area; frame cost not
           measured [T].
         - Posture: lying = 1/3 of the area needs factor 1.73, today's crawl factor; the
           engine maximum 2.0 gives a trench man 1/4 of the risk, real 1/15 to 1/50.
         - Unknown: fragment perforation of plate by calibre and distance (placeholder =
           today's radius); overpressure that wrecks a vehicle (the man's blast-alone ring
           stands in); the grenade R is a judgement.
         Questions to the owner: Q-64, 43.3 to 43.5.
      n  Owner 2026-11-30 on the E charts: "I don't see the blue line for health lost under
         new. Why are mid calibers over performing so much."
         - The blue line was drawn exactly under the red one (same curve): a chart fault.
           Redraw running: a second panel in HP per chart, a dashed curve "same shape,
           today's kill total", and a new chart chart-e-why-sizes.png.
         - Claude's answer [I, the job checks the slopes]: the gain is in the sizes, not in
           the shape. Today's kill radius follows the filler alone and rises steeply with
           calibre (75 mm 6.0 m, 105 mm 10.8, 152 mm 17.9: 1 to 3.0); the real lethal-area
           radius is set by fragments and rises slowly (8.7, 12.6, 15.0: 1 to 1.7). Real
           sizes therefore lift small and mid rounds (75 mm x 1.45 in radius, 81 mm x 1.5)
           and pull the largest down (152 mm x 0.84). The thin tail adds about 24 % to every
           round. The mid figures are also the thinnest: 75 mm from equivalence factors,
           81 mm from a modern bomb (a wartime one about 0.85 to 0.9 of its area).
         - The way out if the owner wants today's totals: the same curve sized per round to
           today's kill radius (R = today's radius), as the owner said on 2026-11-29 ("The
           overall kill range was supposed to stay about the same as when filler was just
           being factored in"). This is 43.5 again, now per round instead of one factor.
      o  Redraw back 2026-11-30 (Claude saw all 6 redrawn charts and the new one, sent
         them): each round chart has a health panel in HP (blue = E as built, grey =
         today) and a dashed curve "same shape, today's kill total"; new chart
         chart-e-why-sizes.png; section 7.5 of the proposal (628 lines) has "Why mid
         calibres gain". Corrections to n, from the job [W]:
         - Slopes against filler, shells 37 to 203 mm: today's radius 0.38, real R 0.30
           (not a fourth root). Mortars: today 0.45, real 0.34.
         - The bigger cause is a level gap, not the slope: today's radius is 0.6 to 0.9 of
           the real one for 45 to 122 mm and the mortars; the lines cross near 150 mm.
         - R / today per round: 37 mm 1.01, 45 mm 1.24, 50 mm 1.31, 57 mm 1.63, 75 mm 1.45,
           76 mm 1.37, 88 mm 1.30, 105 mm 1.16, 122 mm 1.15, 152 mm 0.84, 203 mm 0.71;
           mortars 50 / 60 / 81 / 120 mm 1.68 / 1.74 / 1.60 / 1.29. Kills = that squared,
           times 1.24 for the tail (the same for every round).
         - How solid: 75 mm and 105 mm solid (FM 6-40 and British equivalence agree);
           122 mm fair; 76 mm one source; 45 / 57 mm adjusted Soviet figures; 50 / 88 mm
           by rule only. The 57 mm gain (3.3 x) has the least backing. 81 mm with a
           wartime bomb (0.85 to 0.9 of 250 m2): R 8.2 to 8.5 m, kills 2.7 to 2.9 x, not
           3.2 x.
         - Chart gaps left: the grenade's dashed curve sits under the red line (R 6.0 and
           6.1 m); chart titles still say "real R50"; the legend lists plate and
           overpressure marks on rounds that have neither.
      p  Owner 2026-11-30: "Okay so how would you fix the cruve to be closer to now, while
         remaining realistic. Also 1/2 of their current auto kill range should remain an
         auto kill for gameplay consistency" and "Also you can rework the macros if that's
         the issue". Claude's reading of the second: the blast macros (preset layers, the
         human blast_hit handler, vehicle class thresholds) may be redesigned; a build
         still goes on the test range first.
         Option F, Claude's design [I], charts and section 8 of the proposal being made:
         - T = today's sure-kill radius, R = real lethal-area radius, core c = T / 2.
         - Chance of death 1 inside c; beyond, exp(-(r^2 - c^2) / (K^2 - c^2)); cut at the
           1 % ring; no thin tail (answers 43.3 as b). Health lost by a spared man = 150 x
           chance.
         - K sets the kill total (pi K^2): K^2 = T^(2(1-w)) x R^(2w). w 0 = today's total,
           w 1 = the real total, w 0.5 (Claude's pick) = today x R / T: 75 mm 1.45, 81 mm
           1.5, 105 mm 1.17, 152 mm 0.84, 203 mm 0.71, F-1 0.98.
         - Rings at w 0.5, core / 50 / 10 / 1 %: F-1 3.0 / 5.3 / 8.5 / 11.6 m; 81 mm 2.8 /
           5.9 / 9.8 / 13.6; 75 mm 3.0 / 6.2 / 10.4 / 14.4; 105 mm 5.4 / 10.2 / 16.6 / 22.8;
           152 mm 8.9 / 14.5 / 22.7 / 30.8; 203 mm about 12.9 / 19.5 / 29.6 / 39.9.
         - Where it leaves the real figures: the core of big rounds is far wider than the
           real sure-kill ring (152 mm 8.9 m against about 1.5 m), by the owner's rule.
         Open: the value of w (asked with the F charts); 43.4 under F (the job checks if
         today's vehicle layers can stay with the man side done by the roll).
      q  Owner 2026-11-30: "For the blast rework, is fragmentation maybe getting under
         represented?" Claude's answer [I, hand figures, the job recomputes]: yes for
         small and mid rounds, in the far half. 75 mm at 10 m: real about 27 %, F half-way
         12 %, F at today's totals 3 %, today 0; at 15 m real about 5 %, F nothing (cut at
         14.4 m). 152 mm and up sit at or above the real rings (20 m: real 17 %, F 18 %).
         Causes: the core takes a quarter of today's kill area; the dial trims the rings of
         small and mid rounds; the far tail was dropped; shell metal counts only through
         the dial. Not carried by any curve: wounding beyond the health loss, fragments
         on thin plate and gun crews past today's plate ring, sideways spray of shells.
         Variant F-long asked of the chart job: same core and kill total, a longer, thinner
         skirt that ends at the real 1 % ring (75 mm about 5.2 / 11.1 / 18.7 m for 50 / 10 /
         1 %). Trade: less chance just outside the core, real reach far out.
      r  Owner 2026-11-30: "A" (the long skirt is the fall-off to build) and "Also the new
         for sure kill zones and the chance kill zones need to kill any infantry at any
         health".
         - Curve to build: core = half of today's sure-kill range, long skirt to the real
           1 % ring, kill total set by the dial w. The dial is not set by the owner (asked
           twice); Claude goes on with w 0.5 and says so. It is one number per round in the
           table, changed without touching the handler.
         - Kill rule: inside the core and on every roll that comes up the man dies whatever
           his health pool (heroes, veterans, any breed above 150 HP). The handler needs an
           outright kill, not a damage figure sized for 150 HP. The chart job reads how the
           mod kills a human in script and which guards stay (men in vehicles or
           buildings, mission units marked not killable, a man already dying) [T].
         - Claude's reading, recorded as such: the health loss of a spared man stays an
           absolute figure from the 150 HP grenadier (150 x chance), as the owner said on
           the health pool earlier; a man with more health keeps more, a hurt man can die
           from it.
         Next: when the macro plan is back, the build goes on the blast test range sub-mod
         only (owner: macros may be reworked). No RobZ blast game file until it ran there.
      s  Job back 2026-11-30 (first hand-back; resumed for r): section 8 of
         notes/robz-blast-curve-proposal.md (976 lines), charts chart-f-* in
         E:/arsenal-tmp/wave11/curve (Claude saw the 75 mm one). Notes and charts only.
         - Rings at w 0.5, plain bell, core / 50 / 10 / 1 % and kills x today: F-1 3.1 /
           5.3 / 8.5 / 11.7, 0.98; mortar 81 2.8 / 6.1 / 10.2 / 14.2, 1.60 (table R 8.9 m;
           1.5 with a wartime bomb); 75 mm 3.0 / 6.3 / 10.4 / 14.5, 1.45; 105 mm 5.4 /
           10.2 / 16.7 / 23.0, 1.16; 152 mm 9.0 / 14.6 / 22.8 / 30.9, 0.84; 203 mm 12.9 /
           19.5 / 29.6 / 39.9, 0.71. Full table of 19 rounds in section 8. 20 mm: T is
           0.13 m, the core means nothing there. OTO grenade 0.59 x.
         - Long skirt (chosen): 75 mm k 0.65, rings 5.2 / 11.2 / 18.7 m. Paid for in the
           middle: chance at T 54 % -> 41 % (real 62 %). 10 m: real 27 %, bell 12 %, long
           14 %; 15 m: real 5 %, bell 0, long 3 %. Only a higher w brings middle and tail
           both closer to real. OTO, 203 mm and 20 mm stay on the plain bell (k 1).
         - The core at T / 2 is wider than the real 99 % ring for every round but 20 mm
           (2.9 to 8.4 x); the real chance at the core edge is 83 to 92 % for mortars and
           45 to 122 mm, 70 % for 152 mm, 61 % for 203 mm. Kept: owner's rule.
         - Engine reading [V code read, T in game]: a man's blast health loss is the script
           action health_damage_blast called in human.inc on blast_hit
           (eIA_Actor.cpp:681-705, 1329); the flat steps are the mod's own calls. So the
           handler decides every point of health a man loses.
         - Plan: the core is the flat inner part of one new ladder layer that replaces
           today's flat 0.1 outer ring; the handler kills on that energy band and calls
           neither health_damage_blast nor the flat steps for higher energies. Vehicles
           keep today's layers; the thin-class thresholds need not drop (43.4 falls
           away). Catch: layers have no tag, so the outer edge of a stronger layer's ramp
           reads as a ladder rung in a ring 0.1 to 0.6 m wide [T].
         - 64 rungs give 4 to 6 % worst misfit; three rung tables picked by an ammo tag
           (blast_f_a / b / c, tags only). Alerts planned: robz_blast_f_band_gap,
           _two_ladder, _no_group, _core_alive, _player, plus a release check.
         - Reach area 0.16 to 0.36 x option E, but above today: mortars 2.7 to 2.9 x,
           37 to 122 mm 1.2 to 2.4 x (frame cost not measured [T]).
      t  Owner 2026-11-30: "How will the kill checks handle objects being in the way that
         would normally save a unit form said shrapnel kills? Blast handles this but
         doesn't do percent checks". Claude's answer, from the notes rows
         (robz-blast-structure.md:59-66, robz-blast-units.md:50-62 [V code read]):
         - The roll rides on the blast: it runs only when blast_hit reaches the man, and
           the chance is read from the energy that arrives. The engine's ray and shielding
           decide first; a man behind a wall that holds gets no event and no roll, in the
           core as well.
         - Shielding is all or nothing per object: an unbroken able-blast volume blocks
           everything behind it, a broken one passes a share. A man takes his best ray.
           Stance and cover factors multiply the distance (1.15 to 2.0), so a man in cover
           reads a rung further out.
         - Catch [I][T]: the chance layer is weak and breaks nothing, so light cover that
           today's strong layers break (fence, bush) may give full protection from the
           roll, more than today and more than real fragments allow. Depends on the order
           of the layers within one burst.
         - Not known: men shielding men, terrain (ridge, crater, trench) blocking a ray,
           partial exposure over a low wall. The chart job reads the code for these and
           adds "Cover and shielding under F-long" to section 8.
      u  Job back 2026-11-30 (final hand-back): six charts chart-f-* redrawn with the long
         skirt as the main curve (Claude looked at all six, sent to the owner); section
         8.6.1 (outright kill) and 8.9 (cover and shielding) added to
         notes/robz-blast-curve-proposal.md. Notes and charts only, nothing in the game.
         - Outright kill [V code read, T in game]: ("health_damage" c(100000)). It runs the
           normal damage path to {on "die"}, so kill credit, score, death animation and the
           impregnable and friendly-fire guards stay. {call "die"} is NOT used: it skips
           the harm check and would kill allies with friendly fire off. Largest human pool
           found 600 HP (body_level_7_charge), veterancy maybe 900 [I]. Item drop not
           traced [I]. Single-player heroes are knocked out, not killed (engine rule).
         - Seen on the way, for the canister build: canister_kill 500 and stab 1000 do not
           kill a man with 600 HP or more.
         - Cover, CORRECTION of t: every layer judges its rays at the instant of the burst;
           breaks act only when the wave front arrives. So light cover that a strong layer
           breaks (hedge 0.75, small flora 0.8, sandbag 2.5 / 5) still blocks the weak
           chance layer of the same burst, always, whatever the layer order. A man behind
           a hedge inside the core can live where today he dies.
         - Also corrects the earlier note line: ground does block a ray fully; men stand on
           rays (an ally of the shooter with friendly fire off shields fully [V], other
           men [T]). Volumes with no armour pass almost all energy but keep about 0.001,
           which may swallow the outermost rungs [I][T].
         - Ways out (section 8.9): W1 accept; W2 the handler falls back to a roll from the
           strong layers' energy when no chance-layer event came; W3 delay the chance
           layer; W4 lower light-cover armour; W5 raise the chance band. The job advises
           W1, plus W2 if a hedge must not save a man inside the core. Claude leans to W2
           (light cover that breaks behaves as today). Put to the owner as Set 51.
         - Claude's own look at the charts: held to today's kill total (w 0) the long skirt
           drops in a step at the core edge (75 mm 100 % to about 65 %, 81 mm to about
           60 %); at w 0.5 the step is small.
         Next: build on the blast test range sub-mod only (five rounds first: F-1, 81 mm
         mortar, 75 mm, 105 mm, 152 mm), W2 as a switch, w 0.5.
      v  Owner 2026-11-30: "Begin implementing the now current version of the blast
         rework" (with "51.1 a"). Claude's reading, recorded as such: go for the full
         build. It still goes into the test range sub-mod (it loads over RobZ, so with
         every round covered the owner plays the rework by loading it); the main mod tree
         stays untouched and a ready script (patch-mod.js, run on a copy only) puts the
         same result into the mod when the owner says so. Job told: after the five rounds
         pass the static check, cover every round and every HE ammo on the blast presets,
         20 mm class skirt only (no core), rounds without a real figure marked [I].
         - From N-53: the handler gets a guard against several blast events from one
           shell (one kill roll per man per burst), with its own named alert.
      w  Build back 2026-11-30, in the sub-mod "robz blast test range" only; NOT run in the
         game; not committed. Claude ran build/blast_f/fcheck.js (ALL PASS), read the
         handler lines and the README test plan, and checked that the main mod's human.inc
         is untouched (last written 2026-11-29). Records:
         E:/arsenal-tmp/wave11/blastbuild/blastbuild.records.md.
         - Sub-mod files: set/interaction_entity/human.inc (RobZ copy plus the handlers
           blast_f, _core, _ladder, _rungs, _kill, _spared, _lock_on, _locked, _flags and
           the define robz_blast_f_w2), properties/robz/weapon.inc (RobZ copy plus 12
           strong-only preset copies, no RobZ define changed), 174 ammo files (one ladder
           layer first, strong layers byte for byte as today, flat 0.1 ring cut).
           README has the build order and a 9-step test plan.
         - Bands on a man: strong E > 0.006001 -> today's handler unless a ladder event of
           the same burst locked him; core 0.00599 to 0.006001 -> 100000 damage; ladder
           below -> one roll; a spared man takes 150 x chance and the bleed roll.
         - CHANGE against the plan: the handler can not tell which round burst (for gun
           and mortar shells "stuff" reads the launcher, eBullet.cpp Detonate [V]). So
           there is ONE shared table of 32 rungs for all rounds; each round sets only its
           core radius and its zero radius. No group tags, no no_group alert. Worst
           misfit to the round's own curve: 0.025 to 0.084 for the five test rounds,
           0.29 for the 20 mm class (skirt only, no core).
         - CHANGE against the plan: W2 is not a second roll. A man who gets a strong
           event and no ladder event takes today's blast handling (blast_hit_main). It
           also carries every round that is not on the ladder (AP steel-hit blasts,
           HEAT, anti-tank grenades, mines, WP, incendiary: 174 files left on today).
           So W2 off is for tests only and must never ship.
         - Guard: tag blast_f_lock for 0.05 s merges the layers of one burst. Lost [T]: a
           second shell bursting on the same man inside 0.05 s gets no roll.
         - Five rounds, core / 50 % / 10 % / zero in m: f1 3.1 / 4.9 / 9.1 / 13.6;
           mortar82.rus.fg 2.8 / 5.3 / 11.1 / 17.3; bullet75.us.fg.art 3.0 / 5.5 / 11.3 /
           17.5; bullet105.us.fg 5.4 / 9.2 / 17.9 / 27.2; bullet152.rus.fg 9.0 / 13.6 /
           24.1 / 35.4. 174 rounds converted: 89 with their own row, 85 on the nearest
           family [I] (list: build/blast_f/fbuild-out.tsv).
         - Alerts with rows in notes/robz-script-alerts.md: robz_blast_f_band_gap,
           _two_ladder, _core_alive, _player.
         - [I]: the roll uses rand, the synced generator, so no desync; the ladder event
           arrives before the strong layers of the same burst (W2 and the lock depend on
           it). [T]: everything in the game. Ramp-edge misread ring: median 2 mm, widest
           9 cm (60 cm shell).
         - patch-mod.js (puts the same 176 files into the main mod) ran on a copy only.
         - Trap: build/canister_test.js rewrites the sub-mod's human.inc and removes the F
           handler; run build/blast_f/fbuild.js again after it.
         Next: the owner runs the README test plan on the range; then the main mod.
      x  Owner 2026-11-30: "Give 20mm itd own sure kill zone based on those around it".
         The 20 to 30 mm class was skirt only (today's sure-kill radius is 0.13 m, a core
         of half that means nothing). Claude's reading, recorded as such: the class gets
         a core fitted from the neighbouring rounds (core against filler mass over 37 to
         50 mm shells, rifle grenades, small hand grenades), capped by the neighbours'
         core-to-real ratio if the fit runs wide. Job told 2026-11-30, sub-mod only.
         The same job makes the build drop its own stale ammo copies, so the rebuild
         after the ammo renames is two commands.
      y  20-30 mm core back 2026-11-30, sub-mod only, NOT run in the game, not committed.
         Claude ran fcheck.js (ALL PASS, 174 converted, manifest 174) and read one round
         (bullet20.eng.zenite.fg: ladder layer energy 0.006, area 0.79 1.40).
         - All 13 rounds of the class get a sure-kill core of 0.79 m (today 0.13 m).
           The fit against calibre over the 22 neighbouring 37-57 mm shells reads 1.41 m
           for 20 mm; the cap (median core / real radius of the neighbours, 0.491, times
           R 1.6 m [I]) is 0.79 m and sets the value for all 13. The fit against filler
           was rejected (r2 0.11) [I].
         - 20 mm AA, 25 mm AA, 28 mm, ptr_fg: core 0.79, 50 % 0.89, 10 % 1.14, zero 1.40.
           30 mm: 0.79 / 1.00 / 1.50 / 2.03. 20 mm 105b hun and 25 mm fra (fg preset):
           0.79 / 1.8 / 4.0 / 6.38-6.45. Kill total (area / pi) of the 20 mm AA round:
           0.89 now, 0.21 without a core, 0.02 today, 2.56 real.
         - The build keeps build/blast_f/fbuild-manifest.txt and drops its own stale
           copies: ptr.fg.ammo, 8cm_wurfgranate.ammo, bullet37.us.zenite.fg.ammo are gone,
           the new names are in. fcheck fails on a ladder copy with no RobZ file.
         - README has test 10 (20 mm AA gun, men at 0.5 to 2 m around a post, 20 shots).
         - patch-mod.js re-hashed against the main mod as it is now; copy run 176 files.
         - Still owed: one more rebuild after the shell job (Set 54) is back.
      z  Rebuilt 2026-11-30 after the rename and shell jobs: Claude ran fbuild.js (174
         converted, 176 files, 0 stale copies) and fcheck.js (ALL PASS). The range is
         ready for the README test plan (tests 1 to 10). NOT run in the game.
N-51  Two list-only audits running (owner 2026-11-29: "batch find ammo that is not resupplyable in
      the relevant nations resupply, also cases where certain ammo is high enough to where it
      takes up the whole ammo request for the gun; so like 8 he, but also only 8 total, so no ap
      Also batch abms that are out of line."). Nothing is changed by them.
      a  Resupply: properties/resupply_generic.inc (the truck_ammo_* / box_ammo_* macros) against
         every ammo type the units carry; first the engine rule for {max} is settled. Out:
         E:/arsenal-tmp/wave11/resupply (rules, not-resupplied.tsv, crowded-out.tsv, oddities.tsv).
         Back 2026-11-29 (list only; not run in the game; Claude checked two lines of
         resupply_generic.inc against it). Also there: resupply-rules.md, dead-lines.tsv,
         sim-all.tsv, audit.js (Q="words" looks up a line).
         Rules as the job read the engine (eSupplyZoneExtender.cpp, eStuffs.cpp:27-56):
         a line gives to the first stuff whose tags hold all its words, and nothing, with
         no error, when none matches; lines run in order; the {max} of a line counts the
         rounds loaded in the weapon (any type) plus every stack whose tags contain the
         line's tags, so a type whose tags sit inside another's counts both: this is the
         "8 HE, only 8 in total" case. The main weapon is also held to its start stack; a
         second weapon gets up to max with no stock check; men are held to the breed count.
         Suppliers serve allies, not nations. [V] code, [T] game.
         Not resupplied: 124 types (103 no line, 21 a line that lands on another stuff):
         axis minor 47, ger2 14, ger_ss 13, rus 13, rus_guard 11, usa 10, ger 7, eng 5,
         jap 4. Clearest: resita 75 ger apcbc; Hungarian Tiger MG belt; tacam 76 rus apcr;
         Italian 20 mm AA (ab41, fiataa35, m15_contraereo); nimrod 40 mm; toldi1 and
         csaba39m 20 mm; turan / zrinyi apcr; panhard_rom 25 mm; ger kblitz 30 mm AA;
         pzkpfw38t_b 37 apcbc; sdkfz250_11 28 mm; captured t34 (ger2) with rus shells;
         rus grant_m3r and rus_guard m4a2 / m4a2_76w with us shells; eng 37 us canister;
         pdr25 88 smoke; m4a3e8 76 smoke. Infantry: flares, sniper clips, rifle grenades,
         bazooka wp, captured weapons. 29 axis minor lines match nothing
         (resupply_generic.inc:2255 on, truck_ammo_axm_art).
         Crowded out: 95 cases (60 the loaded magazine counts against the cap, 7 it takes
         the whole cap, 26 shared count, 2 short of space [I]): ger 20, ger_ss 20, usa 14,
         ger2 10, rus_guard 10, rus 9, jap 8, eng 3. Clearest: 2cm_flakvierling38 apcr
         (max 80, an 80-round magazine loaded: gets 0); sdkfz4 nebel smoke; zgkw303f 8 cm
         smoke; swg41; nebelwerfer41; usa grant_m3 37 ap and fg get 0 (the 37 zenite stacks
         fill the count); dshk belt on is2 / isu152 gets 150 of 300; welberwind; t60 20 mm;
         chi-ri; 150 heat on sig33 / grille; wp on zis3, su76, m4sherman, m4a1,
         m8_howitzer; US recoilless breeds.
         Oddities 1433: 871 lines give a type the unit never had, 162 types with tags
         inside another's, 120 lines that match more than one stuff (e.g. "ammo nebel"
         lands on mortar120.rus.inc.ammo), 119 units that end below their start load.
         Not judged: the real order of the stuff table [I], space, map and mission
         suppliers. Question to the owner: Q-66 (Set 45). Nothing fixed.
         Owner 2026-11-30: "45.1 a but make captured or lend lease stuff 10x as expensive and
         comment it", "45.2 raise it or lower the other side where relevant", "45.3 yes".
         Fix job running (wave11/resupply/fix; change list resupply-fix-changes.tsv, records
         wave11/resupply/resupplyfix.records.md): a line for every type a side's own units
         start with; captured and lend-lease types at 10 x the home value, with a comment;
         each crowded case solved by raising the line's max or lowering the other line, so a
         unit ends a resupply at its start load; dead and misdirected lines corrected.
         Claude's reading, listed apart for the owner: axis minors firing German-pattern
         ammunition in their own service pay the normal value. Changes that would need a
         unit def go to needs-def.tsv, not made.
         Fix job back 2026-11-30 (not run in the game, not committed; checked in the job's
         simulator only, which assumes stuff files are read in name order [I]). One game
         file: properties/resupply_generic.inc, 2806 -> 3015 lines, CRLF and ASCII (Claude
         checked the bytes, the dated comments and sample lines). Original in
         wave11/resupply/fix/orig; change list fix/resupply-fix-changes.tsv (175 rows);
         records wave11/resupply/resupplyfix.records.md (not in BALANCE / CHANGES yet).
         - 45.1: 131 lines added: own 58, captured 39 and lend-lease 27 (value 10 x the
           home value, each commented), 7 axis-minor lines for German-pattern ammunition at
           the normal value (Claude's reading: Walther magazines, MG 34 / 42 belts, mortar
           flares).
         - 45.2: 27 lines changed, 23 raised, 4 lowered. Raised: German 20 mm HE max to
           1600 (Wirbelwind), DShK AP belt 300 -> 1000 (IS-2, ISU-152), Italian and
           Hungarian AA plain 100 -> 200, Obice 210 10 -> 18, Crusader AA to 500, Chi-Ri
           HE box 7 -> 32, Isuzu AA and T-60 to 200, M18 recoilless plain 6 -> 11. The one
           "lower the other" case: M18 recoilless HE 6 -> 3, so the teams end at their 8
           plain and 3 HE (sturmovik3 then ends at 8 plain against a start of 5).
         - 45.3: 13 dead lines now resolve (Resita apcb typo, KwK 37, Soviet 20 mm and
           85 mm); 4 US bazooka lines now ask for "bazooka" "ap" "cumulative_small" so
           they can not pick the Italian Brixia round. A flare line for radio operators on
           every side (5 / 50, value 15, the job's numbers).
         - After: missing types 124 -> 12, crowded rows 95 -> 76, dead lines 29 -> 16. No
           unit that was at or above its start load is below it now.
         - Left: 11 sniper / anti-tank-rifle special rounds (a line for them fits every
           rifle of that make and pushed plain clips out for 844 rows in the simulator;
           needs a tag of their own in the stuff files) and the Goliath; 16 dead lines
           whose meant round can not be told (350r, bullet76_ger, a doubled bullet75_ger
           group, 7,5x55, 9x19b); 76 crowded rows that need unit file changes
           (fix/needs-def.tsv, fix/not-done.tsv).
         - Worse: unit 22 plain 20 mm 42 -> 22 and Nimrod plain 40 mm 76 -> 56, both now
           with their HE (0 -> 42, 0 -> 76).
         - New captured / lend-lease lines use the home numbers, so some fill far above
           the start load (Kosaken DP-27 up to 1504 against 235; 9x19c 200 against 35).
         - Numbers the job is unsure of: French 25 mm and Reibel belt base values, 30 mm
           Kugelblitz (copied from the 20 mm lines), 76 mm US and 88 mm British smoke,
           9x19c, Breda; classes: Boys rifle on the US side as lend-lease, TACAM 76 APCR
           as captured.
         - Claude found box_ammo_small_us (line 1328) still asks "bazooka" "ammo" and M18
           max 6: the job is asked why. To test in the game: a US bazooka team gets AP
           rockets from a box (the result depends on the real read order of stuff files).
         Questions: Q-70 (Set 49).
         Follow-up 2026-11-30: box_ammo_small_us was missed (no supplier in the simulator
         calls it). Now changed the same way (Claude checked the three lines): bazooka
         line asks for "bazooka" "ap" "cumulative_small"; M18 plain max 6 -> 11, HE 6 -> 3.
         Change list 178 rows. Left unchanged: the restored vanilla macros para_ammo,
         truck_ammo and truck_ammo_art (callers crate8_art.def, crate8_inf.def and vanilla
         defs) still ask "bazooka" "ammo", so the Brixia risk stays there; they have no
         M18 HE line. Bring up with the owner if the game test shows the Brixia pick.
      b  abm = the accuracy_by_motion macros of properties/*.ext (the same name is defined in
         several files). Out: E:/arsenal-tmp/wave11/abm (macros, units, out-of-line list).
         Back 2026-11-29 (list only; not run in the game; Claude checked one finding, the
         KV-1 defs, and the first rows of the list). Files: abm-meaning.md, abm-macros.tsv
         (33 definitions + 18 base game), abm-units.tsv (1260 weapon places on 595 units),
         abm-out-of-line.tsv (403 rows with a severity), scripts abm-scan.js, abm-judge.js.
         Meaning, as the job read the engine (eWeaponPlace.cpp:68, :131): accuracy is the
         lower of a moving and a turning value, each falling from 1 to accuracy_by_* at
         max_linear km/h or max_angular deg/s, measured on the gun, so turret traverse
         counts; it falls over disorder_time and comes back over order_time. A place with
         no block has no penalty at all. A macro name defined twice: the last one read wins.
         Tank ladder (at 10 km/h / turning / settle): low_v4 0.30 / 0.4 / 2 s, medium 0.35,
         high 0.40, veteran 0.40 / 0.4 / 1.5 s, ace 0.40 / 0.5 / 1 s, stabilized 0.79 / 0.6
         / 1.5 s. Same name, other numbers: abm_zenite 15 / 0.3 in three files, 10 / 0.9 in
         cannon.ext; abm_mgun 16 km/h on tanks, 18 on cars; abm_howitzer settles 1 s on
         tanks, 2 s on towed guns. abm_low_v2 / v3 (0.70) are looser than abm_low (0.43).
         Never called: abm_field_gun_elite, abm_mgun_v2, abm_medium_v3, abm_low_v3.
         Clearest finds:
         - no block on a gun: crusaderaa1 40 mm, np_t48 (3 defs) 57 mm, np_t15 75 mm, np_t19
           105 mm indirect place, cannone9053 direct place, Japanese towed pak47, pak57,
           type4_75mm (2), type2_20mm (2), Scotti 20 mm;
         - machine-gun macro on a main gun: kv1_40, kv1_41, kv1s, kv1s_42, kv1s_guard
           (0.69 / 0.8; kv1 and kv1_42 with the same gun use medium); l335c 20 mm;
         - big guns on cars and half-tracks on abm_low_v2 (twice as steady as a tank on
           medium): sdkfz8 and np_sdkfz8_flak 88 mm, sdkfz234_3, _4, np_sdkfz251_9,
           staghound_mk3; np_t19 direct place on its own abm_medium_v2 (0.79);
         - same gun, other rung: 88 L/71 elefant low_v4 / nashorn medium / jagdpanther high;
           ML-20S su152 low_v4 / isu152 direct_how; sIG 33 sdkfz138_1 medium / grille
           direct_how; 17 pdr archer medium / achilles high; chi-nu / ho-ni_3; chi-ha47 /
           chi-he; 95 mm churchill_mk_v_cs high / cromwell direct_how; 20 mm KwK 38
           pzkpfw38t_aufk and t60 low_v4 / pz2l zenite; sdkfz234_1 low_v2 / np copy zenite;
         - guard and veteran copies equal to their base: is1_guard, is122_guard, kv85_guard
           (is2_guard, t34_3_guard, su85_guard step up to veteran); m9053_vet, pak38_elite,
           pdr25_vet, elite_resita;
         - vehicle machine guns with no block where 97 % have one: stug3g family, stuh42,
           sig33b, m3grant, m4a1_76w, m4a3e8, lcvp, m4halftrack, np_sdkfz250_1, np_251_1w.
         Not judged: mortars, rockets, flamethrowers (none has a block: reads as design);
         _ger2 / _ss copies on veteran; the stabilizer check rests on general history [I].
         Question to the owner: Q-65 (Set 44). Nothing fixed.
         Owner 2026-11-30: "44.1 block of class", "44.2 down to tank settings", "44.3
         elaborate". Fix job running (wave11/abm/fix; change list abm-fix-changes.tsv, records
         wave11/abm/abmfix.records.md): 44.1 a guns with no block get the block of their
         class, b KV-1 main guns and l335c off the machine-gun block, c same gun = same rung
         (the lower, unless a veteran copy), d guard / veteran copies step up one rung, e
         vehicle machine guns with no block get abm_mgun; 44.2 guns of 37 mm and up on cars
         and half-tracks leave abm_low_v2 / v3 / medium_v2 for the tank rung of the same gun,
         else low_v4 (open mounts) or medium (turreted cars). Claude took "block of class" as
         the whole of 44.1 a and applies without listing first; the list goes to the owner
         after. Held, another job is in them: isu152, isu122, IS-2 and pz3_m defs (held.tsv).
         44.3 laid out for the owner by Claude from abm-macros.tsv: the three names are
         separate copies per class file, each equal to the base game copy of that file, and a
         unit reads the copy of its own class. abm_zenite: tanks and cars 15 km/h / 0.3 (0.53
         at 10 km/h, settle 1.4 s, 23 places), towed guns 10 km/h / 0.9 (0.90, settle 1 s, 11
         places). abm_mgun: tanks 16 km/h (0.69 at 10, 437 places), cars 18 km/h (0.72, 82
         places). abm_howitzer: tanks 10 km/h, settle 1.0 s (49 places), towed 12 km/h,
         settle 2 s (46 places), 0.90 against 0.92. Not run in the game.
         Fix job back 2026-11-30 (not run in the game, not committed; Claude checked
         cannon.ext, armoredcar.ext, kv1_41.def and their CRLF). 74 game files, 98 weapon
         places; change list wave11/abm/fix/abm-fix-changes.tsv, originals fix/orig, records
         wave11/abm/abmfix.records.md (not in BALANCE / CHANGES yet). Places per rule: 44.1
         a 14, b 7, c 13, d 8, e 31; 44.2 14; 44.3 11 more towed anti-aircraft places.
         New definitions: abm_low_v4 and abm_medium in armoredcar.ext (tank numbers),
         abm_howitzer inside np_t19.def, abm_mgun inside lcvp.def.
         Accuracy at 10 km/h, before -> after: KV-1 1940 / 1941 / KV-1S / 1942 main guns
         0.69 -> 0.35 (guard 0.40); T48 57 mm 1.00 -> 0.35; np_t15 75 mm 1.00 -> 0.30; T19
         direct 0.79 -> 0.30, indirect 1.00 -> 0.90; Japanese towed 47, 57, Type 4 75 mm
         1.00 -> 0.20; Crusader AA 1.00 -> 0.53; towed anti-aircraft guns 0.90 -> 0.53
         (44.3 b); BA-11, Daimler, Sd.Kfz.8 88 mm, PaK 35 half-tracks 0.70 -> 0.30; M8,
         Sd.Kfz.234/3 and /4 0.70 -> 0.35; Pz II L 0.53 -> 0.30; Sd.Kfz.234/1 0.70 -> 0.30;
         vehicle machine guns that had no block 1.00 -> 0.69.
         Rungs chosen by the job's judgment: M8 and Staghound 37 mm medium (the Stuarts
         with that gun sit on abm_stabilized: Q-68); 234/3 medium as the L/24 tanks; su152
         abm_direct_how as isu152; np_t19 direct low_v4; m15_contraereo had two calls, the
         abm_mgun one removed; np_m15a1 abm_mgun_heavy_v2; elite / vet towed copies
         abm_field_gun_veteran; guard copies abm_veteran.
         Seven defs refused the write (staghound, staghound_e1, staghound_mk3, sdkfz234,
         sdkfz234_ger2, np_sdkfz251_9, np_sdkfz8_flak): Claude found they carry the Windows
         Hidden attribute, and node cannot open a hidden file for a plain write. The job was
         resumed to write them in place with the attribute kept. Why they are hidden is not
         known; other hidden files may exist in the tree.
         Not done, 24 rows in fix/not-done.tsv with reasons (tacam_t60 against su76, mk7,
         m18, cromwell 75 mm, Hungarian copies, matilda 12.7 mm, pdr25 and t91 indirect
         places, toldi1 / csaba / humber zenite places, the 28 mm sdkfz250_11, towed
         anti-aircraft guns on the field-gun block). Re-run of the audit: 343 rows out of
         line, was 403; no gun without a block is left; every call has a definition.
         The 7 hidden defs written in place 2026-11-30 (attribute kept; Claude checked
         staghound.def): Staghound, Staghound E1, Staghound Mk III, Sd.Kfz.234/2 and its
         _ger2 copy, np Sd.Kfz.251/9 abm_low_v2 -> abm_medium (0.70 -> 0.35); np Sd.Kfz.8
         Flak -> abm_low_v4 (0.30). Totals now 81 files, 105 places (44.2: 21); held.tsv
         empty; audit re-run 330 rows out of line. Also hidden, seen by the job:
         btr/sdkfz234/crew.ext, btr/np_sdkfz251_9/crew.ext. Lesson for later jobs: a write
         to a hidden game file needs open "r+" and truncate, not a plain write.
N-52  Set 40.1 approved 2026-11-29 (owner: "40.1 approved"): gate 5.6 is open, the 9 held splits
      are released in three jobs, common brief E:/arsenal-tmp/wave11/splits/BRIEF.md:
      a  is1, is122, isu152 (nearest built: T-23), with the upper glacis slot of body1.vol.
      b  pz3j, pz3_l, pz3_m_flamer (nearest built: T-25, cupola and box pass T-45).
      c  jagdpanzer_iv_l48 (T-15), pz6e_hun and pz6e_hun_vet (T-12), pzkpfw38t_aufk (T-24; its
         turret is the 234/1 one, its mantlet reads 0, the sweep flags the turret volume).
      Records to come: wave11/splits/<group>.records.md. Not run in the game.
      2026-11-29: the three jobs are running (groups is, pz3, mix). pz3j, pz3_l, pz3_m_flamer
      and pz6e_hun were not found as folders by Claude; each job finds its defs by name.
      b back 2026-11-29 (not run in the game; Claude saw the three after sheets, checked CRLF
      of the 6 text files and sent the sheets: split-pz3j.png, split-pz3_l.png,
      split-pz3_m_flamer.png). Files: tank_medium/pz3/pz3j.def, pz3_l.def, pz3j_kwk38.mdl,
      pz3_l.mdl, pz3n/pz3_m_flamer.def, pz3_m_flamer.mdl and the body1 / body2 .vol of each.
      - Hull macro body(50 30 50 22) -> body(50 0 50 0), flamer body(0 0 50 0). In each
        body1 / body2 .vol 8 side bytes changed: both side walls now use the left slot, the
        right slot is free for the glacis 25 (it read 30) and the floor of the rear overhang
        (15 on the J, 16 on the L and flamer). Roof, engine deck 22 -> 16; belly 22 -> 15 /
        16; inner faces between body1 and body2 22 -> 0.1 (as pz3 and pz3n). Driver plate
        50, rear 50, sides 30, turret 50 / 30 / 10, mantlet 30 unchanged.
      - New volumes taken from the sister models (same bones and meshes): cupola 50, top 10,
        turret tag; zip1 (turret bin) 5; detail6 (spare track on the nose) 10.
      - pz3_l: spaced plates 30 -> 20 (five shield volumes). Turret front stays 50 (Gates of
        Hell) against a recalled real 57: kept by the owner rule "Assume goh is right".
      - pz3_m_flamer: nose 50 -> 80 (50 + 30 welded on, Gates of Hell panzer3_flamm.ext:24);
        skirts 8 -> 5 (the Ausf M figure, brought over and noted; the Gates of Hell flamer
        has none); spaced 20 plates kept.
      Left: the body1 rear slot holds the upper rear plate and the 42 degree rear deck
      slope, both read 50; on the flamer three shield pieces (shieldl8, shieldr7, shieldr9)
      read the skirt 5 where the L reads 20 (needs a volume rename); the wrecks in x/ have
      no armour. The sister pz3_m (T-25) still has 22 on its inner faces and its glacis in
      the side slot: to bring in line with these three. The tracks are square slabs
      (sheetfix/track-slabs.tsv). Records: wave11/splits/pz3.records.md (not in BALANCE /
      CHANGES yet); originals and scripts in wave11/splits/pz3. To test in the game:
      glacis, belly and roof shots; the 20 mm plates in front of the 50s on the L; the
      flamer nose at 80; a cupola hit; game.log for .vol errors.
      c back 2026-11-29 (not run in the game; Claude saw three after sheets and sent them:
      split-jagdpanzer_iv_l48.png, split-pz6e_hun.png, split-pzkpfw38t_aufk.png; CRLF as
      the job reports). Records: wave11/splits/mix.records.md (not in BALANCE / CHANGES
      yet); originals and scripts in wave11/splits/mix.
      - jagdpanzer_iv_l48 and _ss (both only include jagdpanzer_iv_l48_body.inc): the early
        figures of Gates of Hell jagdpanzer4_l48_early; it is the only early one in RobZ and
        stands in the 1944 / 45 sets beside jagdpanzer_iv with the late 80 mm (noted).
        Casemate front 60 kept, lower nose 60 -> 50, gun housing 60 -> 75, mantlet 80 ->
        68.0 (cast: 75 x 0.9066), sides 40 / 30 kept, casemate rear 20 -> 30, engine side
        40 -> 30, rear 40 -> 22, firewall 30 -> 10, roof and belly 22 -> 20, inner faces
        0.1, skirts 10 -> 5, mantlet tag "-turret mantlet_gun" added. No model edit.
        Left: the body2 front slot also covers a hidden inner face (reads 60); the 80 mm
        "around the gun" of Gates of Hell has no volume.
      - pz6e_hun and pz6e_hun_vet: the T-12 values. Driver plate and nose 100 -> 102,
        glacis 60 -> 62, upper side and rear 80 -> 82, lower side 80 -> 62, hull roof 25 ->
        26, turret roof 25 -> 40, turret side and rear 80 -> 82, mud guards 8 -> 4; mantlet
        129.3 kept. No model edit. Left: the Hungarian models have no zip1; their turret
        bin is volume turret2 with the turret tag and reads the turret 82 (the five German
        Tiger defs have zip1 at 5). A 5 mm bin there needs the turret area zeroed and a new
        tag or component, and a thin volume with the turret tag would let rifle fire into
        the turret: for the owner. No cupola, machine-gun port or exhaust guard volumes.
      - pzkpfw38t_aufk (def + body2.vol, 4 side bytes as T-24): the hull of the Panzer
        38(t) G from Gates of Hell. Front 50 kept, glacis 50 -> 12, belly front 50 -> 8,
        lower side 30 -> 15, upper side 30 kept, upper rear 30 -> 15, lower rear 30 -> 8,
        roof and belly 15 -> 8, engine 12 -> 8 / 15 / 15 / 10. Turret 30 / 8 / 8 / 8 kept
        (matches the Gates of Hell 234/1; the mesh screen roof reads 8). The mantlet stays
        at 0: it sits inside the turret volume behind the 30 mm front and neither 234/1
        has one (owner 3.2: internal parts read 0). "Turret floats 0.98 m" of the sweep is
        a false alarm: the mesh includes the basket down into the hull. Noted, by the owner
        rule on versions: the real Aufklaerer stood on the Ausf M chassis (15 / 15), the
        model is the Ausf G tank hull, so the G figures were brought over. The gun reads 15
        from a shared macro, the Gates of Hell 234/1 says 25. Seen by Claude on the sheet:
        the tracks are slabs that cover the whole hull side.
      To test in the game: nose, glacis and side shots on each; the Tiger lower side 62;
      the Jagdpanzer mantlet; game.log for .vol errors on the Aufklaerer.
      a back 2026-11-29 (not run in the game; Claude saw the after sheets of is122 and
      isu152 and sent them: split-is122.png, split-isu152.png). Records:
      wave11/splits/is.records.md (not in BALANCE / CHANGES yet); originals in
      wave11/splits/is/orig.
      - Claude's premise was wrong: the body1 faces on the side slot are the upper glacis
        of the stepped nose, 60 mm in reality (Gates of Hell body1 top 60 "Glacis"; the old
        comment in is1.def agrees). The 120 plate is the driver plate (body2 front), which
        read 60. So no .vol or model change on the IS-1 / IS-122.
      - is1, is1_guard, is122, is122_guard, the same values: driver plate 60 -> 117.4
        (cast 120), glacis 90 -> 53.0 (cast 60), lower nose 120 -> 94.7, lower sides 90 ->
        83.8, body2 sides 90 -> 117.4, roof 30 -> 25, belly 30 -> 16.4 / 20.7, inner faces
        0.1, turret 100 / 90 -> 94.7 all round, top 25. Mantlet 100 kept, tag "-turret
        mantlet_gun" added (a plate stands behind it on 49 of 49 rays). In the is122 defs
        the three vol_body_part_lower lines became full body and turret blocks.
      - isu152, isu152_guard + body2.vol (2 faces top -> bottom, now the same bytes as the
        built isu122 file): armor(90 75 60 30) -> armor(90 0 60 0); upper nose 30 -> 60,
        roof strip ahead of the casemate its own slot at 30, hull sides 75 -> 90, gun
        housing body5 30 / 75 -> 65, belly 30 -> 20, mantlet 60 -> 94.7 (cast 100) with
        the layered tag.
      Left: tools_box1 / 2 without a mesh on one side; armorf, a 10 mm box on the lower
      nose of unknown purpose; turret_drive in neither IS model; no cupola, rear machine
      gun, fuel tank or box volumes on the IS-1 / IS-122; no hatches, fuel tanks, mud
      guards or second mantlet on the ISU-152 (the ISU-122 got them); wrecks untouched.
      - On the ISU-152 and the built ISU-122 the macro front 90 still overrides body5 front
        (65 meant) and body3 front (10 meant).
      - The built IS-2 (T-23) has 117.4 on a 60 degree body1 face: Claude reads that as
        the straight 1944 nose, where 120 is right [I, not checked per def].
      Running 2026-11-29, a follow-up job (wave11/splits/follow): macro front to 0 with a
      front value per volume on isu152 and isu122; pz3_m brought in line with the J, L and
      flamer (glacis slot, inner faces 0.1); a check per IS-2 def of which nose its model
      has. To test in the game: an 85 to 88 mm AP shot on the IS driver plate (was 60, now
      117.4), the glacis 53 as the weak spot, a mantlet hit harms only the gun; ISU-152
      upper nose 60 and mantlet 94.7; game.log: no "Incorrect thickness".
      Follow-up back 2026-11-30 (not run in the game; Claude saw the after sheets of pz3_m and
      isu122, checked CRLF of two files and sent split-pz3_m.png, split-isu122.png). Records:
      wave11/splits/follow.records.md (not in BALANCE / CHANGES yet); originals, scripts and
      sheets in wave11/splits/follow.
      - isu152, isu152_guard, isu122, isu122_44, isu122_guard, isu122_guard_44: macro
        armor(90 0 60 0) -> (0 0 60 0), each volume has its own front: body1, body2, body4
        90 as before, gun housing body5 front 90 -> 65, inner engine bulkhead body3 front
        90 -> 20 (the Gates of Hell engine2 figure, not the 10 the records named: owner rule
        "Assume goh is right"). Left: the macro rear 60 still hides the 0.1 inner rear faces
        of body2 and body5.
      - pz3_m, pz3_m_ss (pz3_m_body.inc, used by these two only; body1 / body2 .vol, 8 side
        bytes each, now the same bytes as the flamer): macro body(50 30 50 0) -> (50 0 50 0);
        glacis 30 -> 25, rear overhang floor 30 / 22 -> 16, inner faces 22 -> 0.1, roof, deck
        and belly 16; nose 50 and rear 50 stay. Left as on the J, L and flamer: the rear slot
        holds the rear plate and the deck slope; shieldl8 / r7 / r9 read the skirt 5.
      - IS-2, check only, nothing changed: all 6 defs use is2.mdl; the faces show the
        straight 1944 nose (one plate at 60 degrees, no 72 degree glacis), which reads 117.4
        (cast 120). The 1943 defs carry the 1944 nose because RobZ has one IS-2 model.
        Gates of Hell is2_44 / is2_45 give this plate 100 cast (94.7): Q-67 (Set 46).
N-53  Owner 2026-11-30: "Batch some he shells like the Japanese mountain gun detonate multiple
      times and she'll seemed really fast in old versions."
      - Claude's reading, recorded as such: both were seen in older versions of the mod; the
        job checks whether they are still in the loose 1.31 tree, finds the cause, and
        lists every other round with the same pattern.
      - Tie to the blast rework: under the new blast every burst of one shell rolls the
        kill chance again, so a shell that bursts three times kills far more than its
        table says. The count per shell goes to the blast build.
      - List-only job started 2026-11-30 (scratch E:/arsenal-tmp/wave12/shells, note
        notes/robz-shell-burst-audit.md, ready patch script NOT run). No game file is
        changed: the cause may sit in the blast files, which wait for the test range.
      Job back 2026-11-30 (list only, 1.31.0 against the published 1.30.10, no older
      version installed; not run in the game; note notes/robz-shell-burst-audit.md; data
      and patch-shells.js in E:/arsenal-tmp/wave12/shells, run on a copy only). Claude
      checked: bullet75.japs.fg.ammo is pattern fg with fg_minimum 3.5; the gun's
      indirect mode 75mm_type41_2 has {burst {min 6}} and speed_lowarc 435.
      - Several bursts, the Type 41 mountain gun: ONE damage burst per HE shell in both
        versions (tag fg bursts once on ground, water or man, no ricochet,
        eBullet.cpp:723-741 [V]); a man gets at most 3 blast events, one per layer.
        What can look like several bursts: its indirect mode fires 6 shells per order
        (31 weapons do); the HE explosion effect ex_fg_small went from 20 to 40 views
        with delayed layers in 1.31.0 [I that it reads as a double flash].
      - Real faults: 3 rounds can bounce off the ground with a bang at each bounce and
        then burst (mortar120.rus.hefg has no fg tag, in both versions; mortar120.rus.inc
        and nebel.incendiary lack no_ricochet); 6 more small-blast rounds can bounce.
        108 AP-type rounds get a script blast on every hit on steel, also before a
        ricochet (generic.inc:95-116), up to 3 damage events [T how often].
        10 shrapnel / canister rounds give many pops by design (new in 1.31.0).
      - Speed: direct fire still flies at 1.0 x real muzzle velocity on maps scaled 1/15
        to 1/40 (Type 41 direct HE 435 m/s, 180 m in 0.41 s), same in both versions.
        Howitzer and rocket modes are slower now (0.33 x). 25 rows above 1.2 x real
        (largest leig18 direct HE 1.72 x; the AP rows at 1.3 to 1.45 x may be APCR [I]).
        One gun got faster: skoda_75mm_gebirgskanone_2, 210 adaptive -> 349 direct with
        gravity 49.6, about 1 s of flight against about 3 s for other indirect modes.
        Real muzzle velocity missing for 146 of 516 rows.
      - Fix choices from the job (ranges kept in all): A tags on the 3 bouncing rounds
        (patched on a copy); B steel-hit script blast only on the first hit or on a
        penetration; C trim the delayed views of ex_fg_* or put the 1.30.10 effect back;
        D one shell per indirect order; E keep speeds; F speed 0.5 with gravity refit
        for direct HE of infantry and mountain guns; G clamp the outliers to 1.0 x and
        put the Skoda indirect mode back on speed_lowarc 0.33. Asked as Set 54 (Q-75).
      - To the blast build: no HE shell bursts twice; six-shell orders are six separate
        shells, each rolls on its own; the per-burst guard must not swallow them.
N-54  Owner 2026-11-30: "Batch some models have weird damage models like the gaz aa in old
      versions."
      - Claude's reading, recorded as such: "damage model" = how the vehicle takes hits
        (hit volumes, which part each belongs to, plate values, what breaks and when), not
        the damage picture. Seen in older versions; the job checks the loose 1.31 tree.
      - List-only sweep started 2026-11-30, GAZ-AA first as the worked case (scratch
        E:/arsenal-tmp/wave12/dmgmodels, note notes/robz-damage-model-audit.md). Volume
        files are binary; text-side fixes come as a ready patch script NOT run.
      Job back 2026-11-30 (list only, not run in the game; note
      notes/robz-damage-model-audit.md; faults.tsv, dmgcheck.js, patch-dmg.js in
      E:/arsenal-tmp/wave12/dmgmodels, patch run on a copy only). Claude checked in the
      files: gaz-aaa_4m.mdl has Volume "shield" with its view line commented out; the def
      names cabine, turret1, turret2, gun_rot and fuel.
      - GAZ-AA (one unit, car/gazaaa4m): STILL odd, model and volumes byte-identical in
        1.30.10 and 1.31.0.
        * An invisible "shield" volume (the removed cargo sideboards, 2.7 x 2.0 x 0.95 m
          above the bed, 0 mm, no part). RobZ car.inc:57-63 breaks the body when a shell
          pierces any volume (half the time for an AA round); a broken body makes the
          truck unselectable and the crew bails. So a shot through empty air above the
          bed can disable it [I that a 0 mm volume fires the pierce handler; T in game].
        * The gun pedestal body_gun is also 0 mm with no part.
        * Rear wheels wheelleft3 / wheelright3 belong to no part and never break.
        * The def names volumes the model does not have (fuel, cabine a typo of cabin,
          turret1, turret2, gun_rot): dropped without a message, so the fuel tank can
          not be hit.
      - Sweep: 636 units, 2484 rows; severity 4: 12, 3: 110, 2: 239, 1: 1661, right by
        the mod's rules: 462. Nearly all severity 3-4 rows are in units the mod added.
        Largest groups in mod-added units: 0 mm plates 301, volume with no part 155,
        visible mesh with no volume 236, part with no volume 68, hidden volumes 4.
      - Ten worst: gazaaa4m; bredasafat77_stan (gun volume 0 mm, 92 % in empty air);
        as423 (body4 breaks the engine); np_sdkfz251_16 (flame shields 0 mm);
        guzzi-sa500; np_sdkfz234_3 (hull meshes with almost no volume); dshk_stank
        (barrel 0 mm); dodgewc55 (base game fault: wheel volumes break no part);
        panhard_rom (same); fiataa35 (no engine volume). Then m149 / m149_vet (hidden
        4.23 m gun cylinder), ba11, np_sdkfz250_7.
      - Ready text patch, NOT run on the mod, 5 defs: gazaaa4m (shield volume disabled,
        rear wheels joined to the wheel 2 parts), panhard_rom, dodgewc55, ba11,
        np_sdkfz250_7 (wheel volumes joined to their parts). On the copy it removes 28
        severity 3-4 rows and adds none. [I][T]: that {disabled} in a def turns a model
        volume off; that the wheels then break and show broken.
      - Not done: marder_3m / marder_3m_ss gave no model; MG armour-piercing rounds
        against the 10 mm GAZ engine not checked. Asked as Set 56 (Q-77).
N-55  Owner 2026-11-30: "the old robz damage script system was not setup to handle rifle
      caliber bullets, it specifically raised armor to prevent this. So that needs to be
      realistically handled".
      Claude's reading, recorded as such: the vehicle scripts treat a round that goes
      through a volume as a shell, so thin and soft parts carry more plate than they
      really had; the goal is real plate values plus scripts that give a rifle-calibre
      bullet a realistic effect. Data and script only.
      Consequence for work already done: values copied as "the mod's plate value" in
      Set 56 (GAZ-AA pedestal 8 mm, Sd.Kfz. 251/16 flame shields 15 mm) and 57.3 follow
      the raised values and are to be looked at again with the audit.
      Job started 2026-11-30, LIST ONLY: what bullets do today (engine and scripts),
      where armour was raised (table by unit), design options, a pilot on a copy for a
      truck, a half-track and a shielded gun. Note to come:
      notes/robz-small-arms-vs-armour.md. Questions to the owner follow the hand-back.
      Job back 2026-11-30: note written (405 lines), nothing else in the mod changed, pilot
      on a copy only (E:/arsenal-tmp/wave13/smallarms/). Seen by Claude: the note's format,
      the engine calibre gate (eGameEntityArmor.cpp:156-157), the 30 in 100 roll in car.inc
      {on pierce}. The rest is the job's reading [V agent] or [I] / [T] as tagged there.
      What it found, in short:
      - The statement holds for soft vehicles, but most of the extra plate is base-game
        data RobZ kept (truck bodies 7 to 8 mm, engines 10, cabins and wheels 5; real sheet
        about 1 to 2 mm). Only 21 of 1040 car rows are thicker than the base game.
      - What RobZ changed: the rifle / MG table went from 5 mm at 50 m to 8 mm at 50 m and
        reaches 250 m; the truck engine roll on any round that goes through went from 15
        to 30 in 100 (engine breaks and burns, truck lost). The thick soft plates are what
        keep rifles away from that roll.
      - Clear RobZ raises: tracks 6 -> 15 / 20 / 30 mm (about 410 rows, new in 1.31.0),
        MG tripod and DShK stand bodies 1 -> 10 mm, a few armoured car parts (raised.tsv).
      - Scripts treat a bullet like a shell in most places (car.inc engine and fuel tank
        rolls; tank family crew and engine rows; AI-owned units lose crew when a body
        plate wears through). moto.inc and cannon.inc ignore bullets.
      - The engine has a data-only gate: an area {threshold {pierce {calibre X}}} makes
        rounds below that calibre add no wear. Rifles and MGs are 7.92, HMG 12, AT rifles
        14 in the data.
      - Odd points: AT rifles are tagged zenite, so car.inc treats them as 20 mm; every
        DShK round is tagged incendiary; a plate at or below its area threshold breaks on
        the first hit [I][T]; the Pak 40 shield is too thin (4 mm), not too thick.
      - Pilot of option B on the copy (Blitz body 8 -> 4, engine 10 -> 6; Pak 40 shield
        4 -> 8; bullet branch in car.inc; calibre 12 gate): lint unchanged (28 findings,
        flag table 120 of 128). Not run in the game.
      Asked as Set 59 (Q-80).
N-56  Safety stage 2, packages W9 (open tops and hatches) and W7 (fire). Owner 2026-11-30,
      asked "should I start the safety packages that do not wait on your blast test now?
      a yes: fire and open tops (W7, W9) go now, crew injuries (W6) follow the Set 59
      answer / b wait":
      "A".
      Job started 2026-11-30 (writes to the mod: tank.inc, NEW safety_open.inc and
      safety_fire.inc, alert rows). Limits set by Claude in the brief, recorded as such:
      - W9 needs W6 for its wounds and W6 is not built: every wound outcome goes through
        one named call that W6 takes over later; until then a stand-in from what the mod
        does to crew today. The stand-in is to be told to the owner at the hand-back.
      - W7 needs the unit tags of W13 for the full version: built with the class fallback;
        safetygen --write is not run.
      - HELD: no blast size is changed anywhere. "The explosion grows with the load
        carried" (W7) waits for W12, after the blast rework is in the main mod.
      Still not built after this job: W6, W11, W12, W13; W8 and W10 are in the blast test
      range only (N-50).
      Job back 2026-11-30: WRITTEN, not run in the game. tank.inc (21 anchored changes),
      NEW safety_open.inc (248 lines) and safety_fire.inc (425 lines), 14 alert rows, 46
      new tags, no new flag (120 of 128). Records: E:/arsenal-tmp/wave14/safety79/
      safety79.records.md; BALANCE topic 0zzp. Lint: 6 findings before and after.
      Read by Claude: safety_open.inc whole, the head and pierce defines of safety_fire.inc,
      the tank.inc diff; the restarted delay is real (eInteractionEntity.cpp:58-75).
      - Wound stand-in (robz_open_wound): killed = the seat is killed; badly hurt = the
        whole vehicle is stunned 3 s; lightly hurt = a report line only.
      - Class fallback: armoured car HF FR, light SL SR HF, medium and heavy SL SR HF TB;
        all dry, all petrol; references 250 / 250 / 300 / 360.
      - Review fix by Claude (gate79.js): the ammunition and electrical fire rolls ran for
        every round class, so a rifle bullet through an armoured car had 0.68 to burn it.
        Now a class whose old chance was 0 (bullet, cumulative_charge) starts none.
      - Settled by Claude, not asked: one set of fill references for hull and turret
        (300 / 360; the turret rows used 290 / 340), as the plan A2.2 says.
      - 9 alerts of the plan not written (cannot happen, static, or their feature is held);
        listed in the alerts note.
      - Held: blast sizes, load-sized explosion (W12), propellant fire, inside burst,
        mortar x 2, Ferdinand x 2, nine open-top units with no "opened" marker.
      - Old bug seen, not touched: the commander duck code uses "%mgun" outside a define.
      Questions asked as Set 60 (Q-81).
----------------------------------------------------------------------------------------------------------------

## 3. Built, not run in the game

Nothing built on 2026-11-29 has been run in the game. Each line is a thing to see in a test.

T-01  Spall gate: spall and fg seat kills only on body, turret, engine and mantlet hits; none on gun, tracks,
      wheels, skirts.
T-02  Mantlet: every mantlet hit gets the turret spall rows (was 13 units only).
T-03  Alerts: do the {con "ROBZ-ALERT ..."} lines reach game.log? Do the three renamed on-screen texts show?
T-04  Canister carrier: flies level, stops at walls and sandbags, passes men; ring deaths follow the density
      table; nobody behind a wall dies. Test lanes: robz blast test range, "Canister lanes".
T-05  Canister AI: guns pick canister at close range through the two hand-loading rules in set/target/ammo.set.
T-06  Class tags for the classless rounds: the hit check no longer reports a missing class for them.
T-07  HE of 183 mm and up (shell_maximum): direct hits destroy armoured cars and light tanks; medium and heavy
      tanks roll spall, crew loss, engine fire; turret tear; AI prefers these rounds against vehicles.
T-08  Rockets (8 shell_maximum, 2 shell_verybig): same effects on a rocket hit; how the AI now uses rockets
      against vehicles.
T-09  AZh ampoule: bursts and burns where it lands, never penetrates. Does a direct hit still harm a soldier?
T-11  Panther G (5 unit files): lower glacis 52, lower side 40, upper side 50, belly 25, engine deck 16, mantlet
      88.7 (cast), skirts 5. Jagdpanther (3): lower side 40, skirts 5. Tiger II (3): lower glacis 100, belly 25,
      turret front roof 40, skirts 5. Test: AP into each plate; HE or mortar on the Panther engine deck; a shot
      from above on the Tiger II turret roof; crew kill, fire and the penetration report still fire.
T-10  Armour split: a macro side argument of 0 really gives an area value of 0, so the slot's own value shows
      [V in the AS64 engine code and the armour table; the original game exe is assumed the same, T].
      Game test plan: outlines note, closing section. The build jobs prove it from the
      loader code and the armour table first; if it fails on a model, that model is undone. A wrong 0 would
      leave a face with no armour.
T-12  Tiger I E (5 defs) and H (1 def), armour split: driver plate 62 -> 102, lower side 82 -> 62, upper side
      62 -> 82, roofs 26 / 40, cast mantlet 104.8. Test: AP that went through the driver plate at 62 now fails;
      a shell from above goes through the turret front roof at 40; crew kill, fire and the penetration report
      still fire on body hits; game.log has no volume or armour warning.
T-13  T-34/76 1942 (3 defs), armour split: sides and rear 45 -> 40, roofs 20 -> 16, cast turret 70 / 52 -> 42.7,
      nose beam 80.6, driver hatch 60.5. Test: no "Incorrect thickness for volume" in game.log; a turret front
      hit reads 42.7; a 45 mm AP round goes through the upper side more often than before.

T-14  Panzer IV H (3 defs) and Hetzer (4 files), armour split, in commit 9bb03fde2. pz4h: glacis 20, belly 10,
      roofs 12 / 16, engine deck 10, skirts 5. Hetzer: hull cast (sides 16.1, belly 8.1, roof 6.5, gun mount
      and mantlet 48.4), front 60, rear 20, skirts 5. Two collision volume files had side slots moved (pz4h
      body1.vol 4 bytes, hetzer body.vol 2 bytes; same file sizes). Test: pz4h glacis, belly and lower front
      shots; Hetzer side at 16.1; the game accepts the turret_drive block; no "Incorrect thickness" in game.log.
      Shared slots kept: Hetzer rolled engine sides 20 and belly 10 read the cast 16.1 / 8.1; the pz4h turret
      rear roof (Gates of Hell 25) reads 16. Splitting them needs new volumes.
T-15  Jagdpanzer IV (3 defs), armour split, late L/48 figures: hull sides 40 -> 30, lower nose 80 -> 50,
      casemate rear 20 -> 30, roofs and belly 22 -> 20, gun housing 80 -> 75, cast mantlet 80 -> 60.5, skirts
      10 -> 5. Test: AP at the lower nose and hull side; HEAT at the mantlet; a roof shot is not stopped oddly
      by the 0.1 inner walls; the 5 mm skirts stop rifle fire only. jagdpanzer_iv_l48 (other model) not done.
T-16  Gun barrel pass (owner: "change it"): the gun barrel value in 12 armour class macros of
      properties/tank_unarmed.ext now follows Gates of Hell: medium 35 -> 25, heavy 45 -> 30, assault guns
      35 -> 25 and 45 -> 30, Jagdtiger 45 -> 35, Sturmtiger 45 -> 80, light stays 15. One value per class: 13
      tanks differ from their own Gates of Hell figure by 5 (list in E:\arsenal-tmp\wave5\armour\t34.records.md).
      Test: a hit on the gun barrel knocks the gun out more easily on medium and heavy tanks than before.
T-17  Panzer II F and Luchs (1 def each), armour split. pz2f: sides and glacis 20 -> 14.5, fronts 35 -> 30,
      roofs 15 -> 10, belly 15 -> 5. pz2l: sides, glacis and turret sides 15 -> 20, roofs 8 -> 10 and
      15 -> 10, belly 8 -> 5.5. Test: pz2f glacis 14.5 and turret front 30; pz2l glacis 20 and the slope under
      the nose (entered 5.5, a guess: that face sits in the hull rear slot); the turret_drive block is accepted.
      Left: the Luchs 20 mm spaced front shield has no volume in the model (needs a new box).
T-18  M5A1 Stuart (2 defs) and Tetrarch (2 defs), armour split. m5a1: lower front 29 -> 63.5, glacis and sides
      25 -> 28.5, belly and roofs 29 -> 12.7, turret roof 38 -> 12.7, turret front plate 38 -> 44.4, mantlet
      50.8, sand shields 2.5 -> 5. mk7: sides 16 -> 14, glacis 8 -> 10, roofs 8 -> 7, belly 8 -> 6. Test: the
      m5a1 lower front, glacis and turret front and the mk7 sides and glacis read as in the table; a hit to the
      turret floor or ring does not destroy the turret. Left: the Tetrarch 4 mm track guards have no volume.
T-19  StuG III G (3 defs) and StuH 42 (2 defs), armour split: belly 30 -> 15, glacis 30 -> 25, rear 30 -> 50,
      casemate roof 30 -> 10, engine deck 30 -> 16, skirts 8 -> 5 (StuG), MG shield 5 -> 6; fronts 80 and sides
      30 stay; mantlet already 80 (the Gates of Hell full figure). Test: belly, engine deck and rear shots; a
      casemate front shot is not let through by the 0.1 inner walls. Pannier floor 19 is inferred. The engine
      box adds 17 under the 16 mm deck (a deck shot meets 16 + 17).
T-20  Valentine III (2 defs) and Matilda II (1 def), armour split. mk3: sides 60 -> 50, glacis 22 -> 30, upper
      rear 60 -> 17, cast mantlet 65 -> 52.4; turret front 65 and sides 60 stay (not cast in Gates of Hell).
      mk2a, cast hull and turret: nose 78 -> 62.9, glacis 70 -> 37.9, lower side 70 -> 32.3, upper side 56.4,
      turret 75 -> 60.5, skirt face 25 -> 32.3. Test: front, side and roof shots; Matilda skirt plus lower side.
      Left: the Valentine lower rear plate (60) reads 50 (shared slot).
T-21  Panzer I B (2 defs) and "pz1" (2 defs; really a Flakpanzer I on the A hull, Panzer I B figures with a
      version note), armour split: hull sides 10 -> 13, glacis 10 / 13 -> 8, belly and roofs 6 -> 5, engine
      deck 6 -> 8, turret sides 15 -> 13, turret roof 15 -> 8. Test: glacis 8, hull side 13, turret roof 8, a
      shot from behind through the 5 mm firewall. Flak shields stay 6 (no source).
T-22  Cromwell IV, VI, VII, VIII (4 defs), armour split, each volume's own cast factor (0.77 to 0.87): sides
      44 -> 39 lower and 44 / 46 upper, belly 14 -> 10, glacis roof 14 -> 30, rear 32 -> 38; turret front
      76 -> 65.2 (VII / VIII 86.2), sides 64 -> 54.1, rear 57 -> 48.2; VII / VIII hull front 102 -> 78.5 / 66.7
      (the add-on plates have no own volume yet). Test: front shots on the VII / VIII hull and turret, side
      shots, decimal values load. Left for new volumes: side spaced arrays, engine extra armour, hull MG mount,
      VII / VIII turret add-on plate.
T-23  IS-2 (6 defs) and ISU-122 (4 defs + body2.vol, 2 bytes), armour split. IS-2, cast hull and turret: lower
      nose 100 -> 80.6, stepped upper nose and upper side 90 -> 96.8, lower side 90 -> 72.6, belly 30 -> 16.1,
      hull roof 30 -> 24.2, turret 100 / 90 -> 80.6, turret roof 24.2, engine bulkhead 20; mantlet stays 100,
      layered in front of the turret front. ISU-122: lower sides 75 -> 90, upper nose 30 -> 60 (own slot),
      belly 30 -> 20, gun mount 65, mantlet 60 -> 80.6 (ISU-122S figures, version note), layered. Test: IS-2
      turret front 80.6 against an 88; ISU upper nose 60; the roof strip moved to the bottom slot reads 30.
T-24  Panzer 38(t) B (1 def + body2.vol, 4 bytes) and T-60 (1 def), armour split. 38(t): Gates of Hell Ausf A
      figures, not the F (Q-37, 1): nose 30 -> 25, glacis 30 -> 12 (moved to the top slot), belly front
      30 -> 8, turret roof 10 -> 8, engine 12 -> 8 / 15 / 15 / 10, mantlet none (read 0) -> 25. T-60: roof
      10 -> 13; front 20, sides 15, rear 25 kept. Test: 38(t) nose 25, glacis 12, belly front 8, mantlet 25;
      T-60 roof 13; the engine area threshold still holds. Not built: pzkpfw38t_aufk (own model copy).
T-25  Panzer III N, M and J (7 units: 4 defs / incs + pz3n.mdl, one volume renamed), armour split: glacis
      30 -> 25, belly 22 -> 16 (J 15), hull roof and engine deck 22 -> 16; mantlets layered 50 -> 30 in front
      of the turret front 50; pz3_m mantlet volume is named "mantled" and read 0 on every slot: now 30; pz3n
      spaced driver plate (volume shieldr8 renamed armor_hull) 8 -> 20; skirts 8 -> 5. Test: glacis, belly and
      roof shots; the pz3_m mantlet (0 before); the pz3n spaced plate reads 20 and no longer reports "Hit:
      Shield". Left: belly edge and pz3_m glacis (form b), pz3n spaced mantlet plate (form c).
T-26  Brummbar (2 defs, two different models, 3 .vol files) and Panzer IV G (3 defs + body1.vol), armour
      split. Brummbar: nose 100 -> 80, hull side 50 -> 30, glacis 50 / 100 -> 20, belly 20 -> 10, skirts
      10 -> 5; mantlet 100 / 110 -> 88.7 (110 x cast factor, layered in front of the casemate front 100; Gates
      of Hell has 250: Q-37, 9). Pz IV G: glacis 30 -> 20, belly 22 -> 10, hull roof 22 -> 12, engine deck
      22 -> 10, turret roof 10 -> 16; mantlet 50 layered in front of the turret front 50; pz4g_42 keeps front
      50. Test: nose, glacis and lower nose of all three hulls; HEAT on the Brummbar mantlet; engine deck from
      above. Left: Brummbar front cheeks 60 (read 50), lower nose 60 (reads 80), sloped rear deck.
T-27  Layered mantlets (N-21), built: on every split tank that has a mantlet volume a plate sits behind it
      (ray test, wave6/mantlet/behind.js), so all are tagged "-turret mantlet_gun" in their defs (66 defs and
      incs) and tank.inc sends a pierce to the gun rows only (no spall, crew hit, cook-off, turret tear).
      Figures: Jagdpanther 250 -> 120, Tiger II 161.3 -> 88.7, StuG G / StuH 42 80 -> 50; the rest kept.
      Alerts: robz_mantlet_gun_turret_tag, robz_mantlet_gun_no_mantlet_tag (tank.inc). Test: pierce a tagged
      mantlet (Tiger E, Jagdpanther, StuG G): only the gun breaks, no "Internal spalling", no crew kill, no
      ROBZ-ALERT line; pierce an untagged one (pz4j): spalling and turret rows as before.
      Not done: ot34_2, pz3j, pz3_l, pz3_m_flamer have a volume "mantled" that reads 0 (Q-39, 1).
T-28  Calliope and Goliath (N-22 a, d), built. set/target/ammo.set: the Calliope rocket leaves the armoured
      car, light tank and tank blocks ("calliope" disable row first) and gets priority 0 in new one-row
      blocks, so the 75 mm AP (and HE) rank above it; all other rounds rank as before (489 ammo files
      compared). goliath.ammo: tag shell_maximum (100 kg charge). Test: a Calliope AI opens on a tank with AP,
      rockets only when the gun has nothing; a Goliath hit on a medium tank runs the shell_maximum rows.
      Open: the rocket now also ranks below the 75 mm HE against armour (a place between AP and HE would
      need about 90 padding rows).
T-29  tools/armorview (tools repo, not committed): one sheet per tank, six faces, each plate with its volume
      name and the mm the game reads; test 61 checks pass. 42 sheets in E:/arsenal-tmp/wave7/armourview
      (33 split tanks, 9 waiting in next/). They were drawn while the pass over the split tanks was still
      writing: re-render (render.sh, about 8 min) before they go to the owner for the gate N-22 l. A sample
      (pz5g) went to the owner on 2026-11-29 to ask whether the form is right. Owner: "armor looks good to
      me on the panther" (form approved, Panther G approved; the other sheets go in one batch once the
      jobs writing defs are done and the set is redrawn). Limits: rest pose only;
      colours go by rank; small plates may land in a "not labelled" line (always in the JSON); no MCP tool
      module yet (needs the GUI catalog step).
T-30  Pass over the split tanks (builds N-22 f, g, h, j, n and the T-60 part of k). Static proof only:
      tablediff 0 unexpected, 82 units 0 unset slots, lint STATS unchanged, 59 files CRLF.
      A  cast formula 0.7866 + 0.0016 x mm on 188 values in 43 files (130 mm: 104.8 -> 129.3; 100 mm:
         80.6 -> 94.7; thin plates barely move).
      B  Brummbar mantlet 88.7 -> 250 (both defs).
      C  turret_drive own slots 0 in 38 files, old value kept on the line. Some sides still read the turret
         area on pz4g / pz4h, pz6e, pz6h, pz6bh (being fixed, N-25).
      D  Tracks 6 -> 15 / 20 / 30 per class in properties/tank_unarmed.ext: EVERY tank in the mod, not only
         the split ones. Most in need of a game run (how easily tracks break).
      E  T-60 hull rear 25 -> 15. Its engine box rear stays 25 (internal; Claude's reading: keep).
      F  17 hidden inner faces to 0.1 (Brummbar 14, Pz IV G body1 top x3), by a ray test from outside; the
         faces an outside ray can meet first were kept.
      Records: E:/arsenal-tmp/wave7/defpass.records.md (in the second merge).
T-31  tools/carddesc, preview stage (tools repo, not committed; nothing written into the mod). Defaults are
      the owner's Card set answers (N-23 a to e). 1321 cards read, 1262 with full facts, 59 with problems
      (75 unread card lines, 16 missing breeds, among them the Volksgrenadier hero platoon). 244 cards
      split into year copies; on 164 of them only the breed names differ, so the text is the same. Final
      level = breed level + what the start rank adds (101 cards have a start rank; sums reach 10, above
      the breed table of 7: being checked whether that is capped). Preview files:
      E:/arsenal-tmp/wave7/carddesc (sample.md went to the owner 2026-11-29).
      Second pass back 2026-11-29 (tool's test 51 pass; card reader test 17 pass): mechanised squads
      show their riflemen; year copies with the same text merge (175 cards need a split, 67 have the
      same text); wider fact filter; the level shown is capped at the table's last level as the
      engine does (0 cards go over the table); 234 old sentences about armour, gun or penetration
      are listed as stale, not dropped. The write stage is built and proven on a scratch copy only
      (686 keys changed, 614 added, a second write changes nothing, undo gives back the same bytes);
      the tool refuses the real mod, as the owner said no card texts go in now.
      The card reader now splits card content the engine's way. Against the mod as it is now: 6
      soldier names without a file (jap__type99_at, ost_rifle, para5, volksgren_at, volksgren_at2;
      rus_at_rifle_ptrs has its file since, read before it was made [I]) and 15 cards with a ")"
      glued after a count (the _seqx2 cards, red_ball_express, sturmkampfgruppe, hungarian_,
      mechanized_guards). Both lists go into the multiplayer set-up audit (N-33).
      Not started: writing into the mod, the card split build (C3), colours, MCP module and skill
      pointer. The same reader fault is still in tools/pricecalc/mod.js:236 (breedmove uses it).
T-32  Small plates, wrong figures fixed (N-24 a) in 21 files, each from the volume's own slot: StuG G and
      StuH 42 nose spare track detail7 0 -> 10; turret bins zip1 6 -> 5 on Pz IV G / H and Pz III J / N
      (Valentine zipr1 6 -> 4); T-34 detail5 15 -> 10; Pz III detail6 7.5 -> 10; Matilda shield1 / 2
      22 -> 25. Static proof: 156 expected slots, 0 unexpected; lint STATS unchanged; CRLF.
      Settled by Claude: Cromwell track-guard ends stay 10 (Gates of Hell has no plate there); the Gates
      of Hell Cromwell engine side plates (armor1 / 2, 25 mm) have no RobZ volume and join the new boxes
      (N-24 b); the pz3n mantlet stays 30 (the study's 20 is the spaced plate). Held: pz6e zip1 (with the
      boxes pilot). Rows that differ from the study without a FIX mark are listed in
      E:/arsenal-tmp/wave7/listA.records.md. Running: a scan for cast values the formula pass missed (E-33).
T-33  Built 2026-11-29, static proof only (lint STATS unchanged, 14 files CRLF):
      a  N-22 e: a mantlet with no plate behind it counts as turret. The three mantlet macros carry
         {tags "mantlet turret"}; 140 mantlets gained the tag, the 76 gun-group mantlets keep
         "mantlet mantlet_gun" (order proven: eGameEntitySerialize.cpp:390-405). A pierced turret-treated
         mantlet now runs the turret rows (fire, crew, turret destroy) and counts as a turret hit in the
         safety counters. It shows both "Hit: Turret" and "Hit: Mantlet" (Claude: keep both).
      b  N-22 f: turret_drive reads 0 on all six sides on all 241 defs that have it, by a new armour
         setting "turret_drive" placed before "turret" in properties/tank_unarmed.ext; old values in the
         comment and in E:/arsenal-tmp/wave7/mantlet31/tdold.txt.
      c  N-22 c: quiet first-hit branch in the 30 damage counter files. The alert
         robz_damage_counter_no_row now logs only a real missing row (entity tag dam_no_row); totals
         unchanged by trace. A quiet first-hit case can recur on blast totals [I].
      [T] pierce a pz4j mantlet (turret rows), a Tiger mantlet (gun only), a first pierce on a fresh tank
      (no alert in game.log).
T-34  Shrapnel, stage 1 (field and tank guns), built 2026-11-29, static proof only (lint STATS unchanged,
      64 files CRLF, unit shell totals kept, rangescale test 137 passed).
      a  Five rounds: Soviet 76 mm (Sh-354; ZiS-3, F-32, F-34, ZiS-5, L-11), Soviet regimental 76 mm
         (KT-28, M1943), Finnish 76 mm M1909, Italian 75/27, Japanese 75 mm Type 90. One fixed fuze:
         burst at 89 m game, ball zone 89 to 180 m, 19 rings of two blasts, kills as canister.
      b  25 unit defs carry it by year with totals kept (zis3_41 2, t34_41 4, kv1_41 4, BT-7A 10);
         table in E:/arsenal-tmp/wave7/shrapnel.records.md. The two held T-34 1943 loads are in:
         t34_2 60 HE + 4 canister + 1 shrapnel = 65, t34_2_guard 56 + 4 + 1 = 61 (totals as before).
      c  Found: on the three vet guns (ZiS-3, F-34, ZiS-5 vet) the vet file's range 200 and AP damage
         table overwrite the inherited canister block [V code read by the job]. Fixed: the parent gun's
         canister block is listed again at the end of each vet file (range 95, its own pierce table;
         before: range 200 and the AP table). Claude: a defect of the canister build, not a question.
         The time fuze idea is entry 16 of notes/robz-as64-engine-ideas.md (broad, nothing written).
      d  Differs from the design note: the carrier flies the shell's own arc (not level flight); the
         L-11 has its own carrier; shrapnel range is 190 on the vet guns (follows their HE range); no air
         puff (no pattern for a delayed show found); no Finnish resupply rows (none exist for that round).
      e  Alerts: robz_shrapnel_carrier_not_deleted, robz_shrapnel_carrier_stopped_before_burst (fires on
         every aim under 89 m: kept loud for the first game run, then to be gated),
         robz_shrapnel_ring_with_source, and a static check robz_shrapnel_round_without_block (five guns
         can load the round and have no block; no unit gives them the item).
      f  Tools: the range scale has a new aim kind "zone" for the shrapnel group; the MCP text for it
         still prints "-" for the game range (to fix with the MCP modules, section 6).
      g  Sources: the Soviet fuze tables were not read (the site refused the fetch); masses, the 260-ball
         count and the ring chances are [I].
      [T] all flight: burst point and height, the first tick of the tail (moves a ring 2 to 6.5 m), the
      AI choosing among 7 ammo types on the ZiS-3 (the brain weighs 4), men lying down (Q-34).
T-35  Card data faults (owner: "Just fix the mod data reader ..."), built 2026-11-29, static proof only
      (the job's recheck: 186 pass; 12 files under set/multiplayer/units, 54 lines, CRLF).
      All 91 problem rows of the card preview were faults in the mod data, none in the reader: 84 fixed,
      7 held as questions (Q-46).
      a  75 unread card lines: the card used a macro with one member slot more than it filled; the game
         pastes the slot name into the text and gets a broken soldier name. Each went to the macro with
         one slot fewer; the same men spawn (31 Japanese banzai cards, US, German, Soviet squads).
      b  9 wrong soldier names fixed by the only matching name [I]: US radioman 105 / 155 (1942), Jumbo
         hero crew man, Italian Bersaglieri gunner, British Comet / Achilles elite crew, Japanese
         rocket and twin AA crews.
      c  These cards now bring men they did not bring before: US radioman 105 and 155 of 1942 (the cards
         were empty), Jumbo hero +1, Sturmkampfgruppe +2, Comet and Achilles +1 crew, Japanese 200 mm
         rocket +2 crew, twin 75 mm AA +8 crew (the guns had none). Prices not changed; the price
         notes on those cards are stale until the price tool runs again.
      d  The game's own log of 2026-11-28 already named one of them ("Can't preload ... mp/ger_ss/9007").
      e  Three reader notes (a ")" glued to a name, a count form, roster keys) went to the card tool job.
      [T] after a game run: no "Can't preload 'mp/" lines; the Jumbo seats 6; each Sturmkampfgruppe
      halftrack carries its engineer; the Japanese guns have crew.
T-36  Gun and launcher answers (N-27 b, e, f), built 2026-11-29, static proof only (4 files CRLF; range
      scale check totals unchanged: ok 469, exception 32, off 4, noreal 98).
      a  3.7-inch SAP row 135 117 101 87 77 -> 153 136 117 101 87: the Gates of Hell row of its 94 mm QF
         3.7 AA "SAP Shot Mk.I-Mk.V". Its a..e cells are read as real mm at real 100 .. 2000 m [I], the
         same distances this file uses, so factor 1. Owner 2026-11-29 ("25 yes"): the solid shot row
         takes the Gates of Hell row too (150 137 123 109 97 -> 170 159 143 126 110), so both rows have
         one source. Built: the shot row is written, and the round's own damage figure follows its
         first cell (150 -> 170; Claude: kept, it was always that cell). SAP is now below the shot at
         every range, as in Gates of Hell. The APDS row (176 163 149 135 120) stays and is only 4 to
         10 mm above the shot.
      b  20 mm KwK 30: speed 780 -> 800; range stays 160; arc top 56.7 -> 57.4 m. The KwK 38 L/55
         (Sd.Kfz. 234/1) takes its values from this file, so it flies at 800 too; its real figure was
         not checked [I].
      c  Nebelwerfer 41 launcher mass 800 -> 1130. Ha-To mass 24000 -> 14300 (the 1530 kg bomb load is now
         10.7 percent of it, was 6.4; no script tests a mass between the two figures).
      d  Littlejohn Daimler price (N-27 d): there is no plain Staghound I card in the 1943-44 list; the
         only one is the sequence card at 250 [I]. So 210 -> 250 in 1943-44 and 250 -> 300 in 1945.
         Built (score and cost; the price tool reads both as hand-priced, nothing flagged). The
         cooldown figure of the 1943-44 card (-29.0) differs from the Staghound card's (-41.0); left.
      e  Texts left as they are (owner: card texts are regenerated later): two weapon descriptions
         still say "Penetration APCBC - 151 - 115 mm" (desc/mod/weapon/eng/gun.inc:19, unlisted.inc:5)
         and a comment in desc/mod/entity/eng/v3.inc:31 quotes the old Littlejohn cost.
      Records: E:/arsenal-tmp/wave8/gundata.records.md (to merge).
T-37  Small plates, new boxes pilot (Tiger E, Tiger H, Tiger II H, Panther G), built 2026-11-29, static
      proof only (16 units: tables 0 unexpected; ray test: every box is hit first on 403 to 636 rays;
      23 files CRLF; lint STATS unchanged). Sheets in E:/arsenal-tmp/wave7/boxes/sheets (pz6e looked at
      by Claude: cupola, bin and guards sit right).
      a  Cupolas (turret tag, owner 17.3 "yes"): Tiger E 73.2 / top 34.0 (cast), Tiger H 73.2 / top
         21.5, Tiger II H 150.0 / top 34.0 / bottom 20.7, Panther G 80 / top 16 (rolled).
      b  Tiger E turret bin zip1 6 -> 5. Tiger H: the volume "turret2" was the bin and read turret
         armour (100 / 82 / 26); it is renamed zip1 in the model and reads 5 [I]. A hit there is no
         longer a turret hit (Claude: kept, it matches the Tiger E and Gates of Hell).
      c  Tiger H: shield l4 hung on the right-side bone; moved to its own. New side guard boxes l1, r1,
         l6, r6 and exhaust guards l7 / r7 at 4 mm (Tiger E: l7 / r7). Kept: 4 mm bursts HE (owner 5.1).
      d  Not built, no such part on the RobZ model: spare tracks on the Tiger E nose and turret, Tiger H
         front, Tiger II H turret sides, Panther G rear sides.
      e  Cupola figures use the cast formula, so they differ from the study (64.5 -> 73.2, 120.9 -> 150).
      [T] every new box needs a hit test in the game; the exhaust guards have a component with no bone
      (a cut does nothing, by the code).
      Records: E:/arsenal-tmp/wave7/boxes.records.md (to merge); method: boxes/METHOD.md.
T-38  Fragment inputs set B (N-28 j), built 2026-11-29, static proof only (8 ammo files CRLF, 8 seed rows;
      no range changed). Blast value = the tier line of the real filler (BALANCE 0zf).
        round                      filler kg        blast value
        Japanese 120 mm HE         3.83 -> 2.64     7.3 -> 6.7
        Japanese 150 mm HE         5 -> 6.35        11.9 -> 14.2   (also the Type 38 / 96 howitzers)
        Japanese 37 mm HE          0.1 -> 0.058     1.8 -> 1.9     metal 0.537: one ring (owner 21.2)
        Japanese 50 mm grenade     0.25 -> 0.141    1.0 -> 1.2 near, 0.1 outer (small-mortar form)
        Soviet 120 mm OF-843A      1.58 -> 2.789    4.0 -> 6.8     (as its sister round)
        Japanese 105 mm HE         2.3 -> 2.52      6.5 -> 6.6     (owner 21.3 "take the mods")
        Japanese 90 mm mortar      1.0 -> 1.5       5.7 -> 5.9
        Japanese 150 mm mortar     4.07 -> 7.0      7.9 -> 10.2
      The shifts are larger than the "small shifts" the question named (it quoted a note's rough
      figures); the lines of 0zf were used. Fillers from the MACE mod and Gates of Hell [V read].
      Settled by Claude: the 150 mm mortar stays on the medium line (10.2, kill radius about 14 m);
      by filler mass it could sit on the heavy line (15.4, about 19 m), which overshoots the fragment
      fit (15 m).
      Left: the OF-843A hand ring (1 at 12 to 17) was built on the old filler; the Japanese 12 cm
      {mass 22} does not fit a 13 kg projectile (to read again); the seed row of mortar120.rus.fg reads
      7.7 where the mod has 6.8; notes/robz-fragment-inputs.md 8.1 and 8.5 quote the old rough figures.
      Records: E:/arsenal-tmp/wave8/fraginputs.records.md (to merge; proposes topic 0zv).
T-39  Japanese HE rifle grenade (N-27, owner 13.5 "use mace as reference"), built 2026-11-29, static proof
      only (2 new files CRLF + ASCII, 3 files changed; range scale check ok 470, exception 32, off 4,
      noreal 98; looked at by Claude). Not run in the game.
      a  Round ammo/type99_grenade.fg.ammo: the Type 99 hand grenade fired from the Type 100 discharger.
         Mass 0.3 kg, filler 58 g; blast 1.0 at 3.3 to 6.3, the same as the hand grenade it is; metal
         0.242 kg is under the 0.5 kg floor, so no fragment ring.
      b  Launcher rifle/type99rifle_he: range 95 (real max 95 m on the Type 99 rifle, two sources), mass
         4.7 (rifle 3.8 + launcher 0.9 [I]); speed 75, gravity 2 and spread 9 from the German and US HE
         launchers [I]. Member of the "grenade" range group; two text lines (English).
      c  Soldier and squads, applied 2026-11-29 (looked at by Claude): new soldier file
         breed/mp/jap/rifle_grenadier_he.set with 6 rounds (as the German HE man [I]; MACE gives 15);
         the two 1942-43 rifle squads (riflemans_t96_42, riflemans_42) trade one rifleman for him, size
         stays 15; roster key in years_soldiers.set (as mp/jap/rifle); name line in
         desc/mod/human/jap.inc. Price tool: both cards still 163 by rule (he is priced as a plain
         rifleman, the launcher adds nothing), card cost stays 160.
      d  Claude: range kept at 95 (the real figure). The HEAT launcher on the same rifle sits at 75 and
         the range check already lists it as off; not touched.
      e  Looks are reused (no new models): on the ground the launcher shows as the HEAT launcher and the
         grenade as the generic rifle grenade [T]. Reaching 95 m in the game is untested [T].
      f  Not built: Type 91 and Type 3 rifle grenades, smoke (WP) rounds. The tools repo seed rules now
         have the launcher's row (range scale test 137 passed). Squad card texts follow with the text
         regeneration.
      The 1944-45 squads keep their HEAT man (owner 26.1). Records:
      E:/arsenal-tmp/wave8/jgrenade.records.md (to merge).
T-40  Card data, second pass (N-29 a to e), built 2026-11-29, static proof only (job's recheck 53 pass,
      0 fail; first pass recheck still 186 pass; files CRLF; five lines and two new files looked at by
      Claude). Not run in the game. Prices not changed.
      a  Volksgrenadier assault platoon: the 30 men stay; the two members with no file become one
         Panzerschreck man and his assistant. No Volksgrenadier Panzerschreck file exists, so both wear
         regular army skins [I].
      b  Captured T-34-85: 3 + 1 tank crew only (the def seats 4); the four riders with no file are
         gone, so its 4 rider seats are empty.
      c  Wasp: two crew, engineer member gone, in the 1943-44 list and the 1945 list (the 1945 card
         had the same entry, saper3:0; fixed under the same answer, Claude's reading).
      d  Japanese AT rifle grenade squad: 4 rifle grenadiers + 4 assistants + 4 riflemen = 12 (was 8
         riflemen in the game). The 4 / 4 / 4 split is [I], no source gave the section count. New
         soldier file jap_rifle_grenadier_asst: a rifleman carrying 6 AT rifle grenades [I]; whether
         they fit his inventory is [T].
      e  Soviet PTR detachment: 2 PTRD men, 3 assistants, 1 PTRS man = 6 (was 2 in the game). New
         soldier file rus_at_rifle_ptrs: the PTRD man with a PTRS, 25 rounds (the guard PTRS man has
         35) [I].
      f  New roster keys in soldiers.set and name lines in desc/mod/human/jap.inc and rus.inc. The price
         notes in notes/robz-hero-names.md:317-326 are stale for four of these cards (price tool run
         is in housekeeping).
      [T] after a game run: no "Can't preload" lines for these five cards.
      Records: E:/arsenal-tmp/wave7/cardfix.records.md, section "Second pass" (to merge).
T-41  Shell shatter on small plates and two blast counter typos (N-28, owner 17.1, 19.1 "fix", 19.2
      "fix"), built 2026-11-29, static proof only (3 files CRLF; lint STATS unchanged, findings the
      same; lines looked at by Claude; the empty-branch form already exists in cannon.inc and
      tank.inc). Not run in the game.
      a  Typo A: damage_counter_blast_add1.inc:9 removed a tag no script adds ("3_dam_b_b"), so a
         stray total of 3 stayed on the vehicle; now removes "3_dam_b". Effect: the totals per face
         count 3, 4, 5 as meant (before, later steps jumped).
      b  Typo B: damage_counter_blast_add8.inc:23 tested "8_2_dam_b", the scripts add "8_dam_b_2".
         Effect, a real change in play: a second heavy blast on a face at 8 now gives 16 and the
         combat check knocks the tank out for armour fatigue; before it stayed at 8 and the alert
         robz_damage_counter_no_row fired.
      c  Shatter (tank.inc, macro damage_process_pierce): no roll on shields, skirts, MG shields, bins
         (zip), spare tracks (detail), cupolas and tracks (75 names plus the shield tag). Hull, turret,
         mantlet volumes roll as before. Engine, gun and any other volume: first pass rolled as before,
         now no roll (rule R1, N-31 c). The list is 69 names plus the shield tag. Example: uncapped
         75 mm AP through a skirt into the hull, shatter chance 14.4 -> 7.5 percent.
      d  Today's chances, by round class only: 37-47 mm 0.15, 50-57 mm 0.10, 75-76 mm 0.075,
         85-105 mm 0.025, everything else 0. Nothing ties them to plate thickness yet (N-31 c).
      e  To do when the box pass is back: add the names of the new boxes to the no-roll list. Until
         then a new cupola tagged turret rolls as a main plate.
      f  Found, not changed: damage_counter_blast_add7.inc is never called; the blast combat check
         tests two tags nothing adds (0_dam_b, 22_dam_b).
      [T] two 122-class blasts on one face of a medium tank: knock-out; three 85-class blasts on a
      heavy tank's front then one more: 4, then 5, no "No Row" line; uncapped AP through Panzer IV H
      skirts: fewer shatters than hull-only hits.
      Records: E:/arsenal-tmp/wave8/shatter.records.md (to merge; one alert row for the alerts note).
T-42  Shrapnel follow-up (N-27 c, N-28: 20.2, 20.3, 23.2), built 2026-11-29, static proof only (job's
      check PASS on 13 shrapnel gun blocks with a new arc check; range scale check: new rows ok;
      lint STATS unchanged; new files CRLF; lines looked at by Claude). Not run in the game.
      a  KT-28 speed (owner 10.1 "use goh"): HE and APCR 370 -> 390, HEAT 290, shrapnel stays 370
         (Gates of Hell lists real m/s). Gravity 4.0 -> 4.4441 (HEAT 2.4573), so the 45 degree range
         stays 3489 m and the range stays 180. [T] the AI aims with the base speed 390.
      b  Defect of the stage 1 build, found and fixed: every shrapnel block had gravity 10, not the
         gun's own HE gravity (1.5 in nine files, 4 in 76mm_m43). Six carrier scripts follow (their
         gravity fell, for example the 76 mm carrier 2.12 -> 0.32). The ring heights of the two
         regimental carriers were set for the old, steeper arc [I, T].
      c  Regimental canister (owner 20.2 "add canister data"): the regimental filling cannot load
         the divisional round, so a new round bullet76.rusreg.canister (mass 8.2 [I]) and a canister
         block in 76mm_kt26 and 76mm_m43: range 95, as the other 76 mm blocks; speed = each gun's HE
         speed, 390 and 262 [I] (Q-51, 1). Text key, two resupply rows. In no unit's load (Q-51, 4).
      d  Canister speed from Horten's Frontline (owner 20.3): no usable figure found; 550 kept
         everywhere (Q-51, 2).
      e  105mm_type91_2 shrapnel round (owner 23.2 "yes"): new round, carrier and tail; burst at
         89.2 m, 19 rings, zone inside the HE range 190, nothing raised. Loads, totals kept: Ho-Ni II
         HE 30 -> 27 + 3 shrapnel; towed Type 91 HE 8 -> 6 + 2 [I]. The ball count was not found:
         the 76 mm ring set (260 balls) is used [I]. The gun preset's curve may bend the shell's
         path away from the carrier's arc [I, T].
      f  Not built: the traced-back time fuze for howitzers (23.1) and the pierce entity at the
         burst point (23.3); findings in the records and Q-51, 3.
      Records: E:/arsenal-tmp/wave7/shrapnel.records.md, sections A to F (to merge); design note
      robz-shrapnel-design.md 10.1, 10.2.
T-43  Box pass, Panzer IV family (N-30), built 2026-11-29, static proof only (tables: 0 unexpected, no
      row lost; ray test: each box hit first on 95 to 549 rays; 10 files CRLF; lint STATS unchanged;
      the pz4h sheet looked at by Claude: cupola and spare wheels sit right). Not run in the game.
      a  Cupolas, tag turret: pz4h (3 units) 50 / top 8; pz4g (3 units) 50 / top 8 / bottom 5. Rolled.
      b  pz4h: spare road wheels on the left fender, new box detail4 at 20 (Gates of Hell shield1 /
         shield2 are those wheels). pz4g has the same part but Gates of Hell has no volume for it;
         built the same at 20 [I] (Claude: same part, same plate). Built 2026-11-29 on pz4g, pz4g_42,
         pz4g_ger2: only the new row differs in the tables; first hit on 349 rays; CRLF.
      c  Brummbar "keep the shields" (owner 17.2): the RobZ model has no side shield besides the
         skirts; the Gates of Hell shield lines are spare road wheels, and the RobZ model carries
         two on its rear plate. Built those two at 20 (detail1, detail2) [I]. If the owner meant
         side plates only, the two boxes go.
      d  Not built, no such part on the RobZ model: Brummbar roof MG shields. The pz4h turret skirts
         already have their volume (5). brummbar_early has its own model and is not in this pass.
      e  The wheel boxes are boxes around round wheels: about 21 percent more area than the wheel [I].
      All new names (cupola, detail1, detail2, detail4) are already on the no-shatter list.
      Records: E:/arsenal-tmp/wave8/boxes/pz4.records.md (to merge); sheets in boxes/pz4/sheets.
T-44  Box pass, Panzer III and StuG (N-30), built 2026-11-29, static proof only (tables of 12 units:
      only the new rows, none lost; ray test: each box hit first on 667 to 1378 rays; 16 files CRLF;
      lint STATS unchanged; def lines and the pz3_m sheet looked at by Claude: cupola on the turret
      roof, bin at the turret rear, spare track on the nose). Not run in the game.
      a  Cupolas: Panzer III J (pz3, pz3_ger2), N (3 units), M (2 units) 50 / top 10, tag turret.
         StuG III G (3 units) and StuH 42 (2 units) 30 / top 10, tag body: these have no turret, and
         a turret tag would run the turret tear and destroy rows on them [I] (job's choice, kept by
         Claude; "cupola = turret" read as meant for turreted tanks). Rolled figures.
      b  Panzer III M: turret bin zip1 5 on every side and nose spare track detail6 10; both were
         mesh only. The pz3n bin keeps 0.1 on its front, the M bin has 5 there [I].
      c  Not built, no such part on the RobZ model: StuG / StuH casemate spare track and rear wall
         shield; Panzer III glacis spare track; the engine deck box and fender tube on J and N.
      d  pz3j, pz3_l, pz3_m_flamer have their own models and are not in this pass (held, gate 5.6).
      [T] turret hit rows on the Panzer III cupolas; the body tag on the casemate cupolas.
      Records: E:/arsenal-tmp/wave8/boxes/pz3.records.md (to merge); sheets in boxes/pz3/sheets.
T-45  Box pass, light German tanks and Jagdpanther (N-30), built 2026-11-29, static proof only (tables
      of 10 units: only the new rows, none lost; ray test: each box hit first on 385 to 2011 rays;
      12 files CRLF; lint STATS unchanged; the pz2l sheet looked at by Claude). Not run in the game.
      a  Pz I B (2 units): glacis spare track detail1, 7.5.
      b  Pz II F: cupola 15 / top 10 / bottom 5, tag turret. Pz 38(t) B: cupola 15 / top 8, turret.
      c  Pz II L: shield1, the spaced plate in front of the lower nose, 20 on every side. The box is
         upright around a plate that leans back, so from ahead it now covers the lower nose over
         the full width between the tracks (body front first hits 1565 -> 493 rays) [I, T].
      d  Jagdpanther (3 units): spare track runs on the rear side slopes, detail1 and detail2, 10.
         Named detail, not shield, so the side skirt figure 5 does not apply to them.
      e  Not built, no such part on the RobZ model: Pz I spare tracks, the second Pz I B track row,
         Pz II F nose plate and logs, Pz 38(t) spare tracks, log and deck box, a third Jagdpanther
         run on the right.
      All new names are on the no-shatter list (shield, detail, cupola families).
      Records: E:/arsenal-tmp/wave8/boxes/light.records.md (to merge); sheets in boxes/light/sheets.
T-46  Box pass, Soviet and British tanks (N-30), built 2026-11-29, static proof only (tables of 20
      units, only the intended rows; ray test per box; 23 files CRLF; lint STATS unchanged; two def
      lines read by Claude). Not run in the game.
      a  T-34 1942 (3 units): front and rear fenders shieldl1 / r1 / l2 / r2 at 5; three outside
         fuel tanks detail6, detail7, detail2_1 at 5 (boxes around round tanks, no fuel link [I]).
         The flame T-34 (ot34_2) was left out, another job held its file: to add.
      b  IS-2 (6 units): four fuel tanks at 5; cupola, tag turret, cast 83.8, top 25.0.
      c  Cromwell VI / VIII and VII / IV: engine side plates armor1 / armor2, 25, front 14,
         bottom 32. The boxes cover the whole sloped side of body6, so a side shot always meets
         the plate first and the hull side behind it only after piercing. Claude's call: kept,
         Gates of Hell layers it the same way ("Assume goh is right") [I, T].
         armor1 / armor2 are not on the no-shatter list of tank.inc yet: being added.
      d  Tetrarch (2 units): track guards 6 -> 4 as Gates of Hell [I]; tail fuel tank detail1, 4.
      e  Matilda II: cupola, tag turret, cast 68.0, top 14.7.
      f  Nothing built: T-60 (no small plates in Gates of Hell), Valentine mk3 / mk3_43 (no such
         part on the RobZ model); several Cromwell bins and spare tracks (no mesh).
      Records: E:/arsenal-tmp/wave8/boxes/allied.records.md (to merge); sheets beside it.
T-47  Mantlets B and per-unit tracks, built 2026-11-29, 47 files, static proof only (armour table of
      61 units: 552 slots changed, all intended, 12 control units unchanged; CRLF). Not run in the
      game. Read by Claude: pz3j mantlet lines, the Hungarian Tiger line, two track lines.
      a  Four mantlets that read 0 because the model calls the volume "mantled": flame T-34 45,
         Pz III J, L and flame Pz III 30 (Gates of Hell figures); each has a plate behind, so each
         is in the gun group (no spall, gun damage only).
      b  Hungarian Tiger E (2 units): mantlet 120 -> 129.3 (cast formula on 130), as the other
         Tiger E units.
      c  Track thickness per unit, from Gates of Hell, by one line after the class macro:
         20 -> 15  M5A1, M24, Marder III H and M, SU-76, Wespe, Hetzer family
         30 -> 20  KV-1 family, KV-2, KV-8, Panther A / D / G, Jumbo 75 and 76
         20 -> 30  ISU-122, ISU-152, SU-152, Elefant
         Tigers, Tiger II and KV-85 already match. The track's blast threshold was not changed.
      d  Figure taken from the nearest version, the exact vehicle is not in Gates of Hell [I]:
         Marder III H (from M), Flammpanzer 38 (Hetzer), ISU-122 (ISU-122S), Elefant (Ferdinand).
      e  Game checks: pierce a "mantled" mantlet (gun damage only, no spall, no alert); track hits
         on an M24 (15) and an ISU-152 (30).
      Still to do when they are split: plate-behind check for pz4j, pz4j_vet, pz5a,
      jagdpanzer_iv_l48. Records: E:/arsenal-tmp/wave8/mantletB.records.md (to merge).
T-48  Last box pass back 2026-11-29 (not run in the game): flame T-34 (ot34_2: fenders and fuel
      tanks at 5 mm, as t34_2), Hetzer family and Flammpanzer 38 (roof MG shield 10 mm),
      hetzer_ger2 (three spare tracks at 7.5 mm, MG shield 10 mm), four ISU-122 (fuel tanks
      5 mm, front mud guards 4 mm as zipl1 / zipr1), early Brummbar (rear spare wheels 20 mm,
      nose spare track 7.5 mm [I, no Gates of Hell row]). M5A1: nothing to add. 14 files.
      Seen by Claude: three of the new def lines. Not built (no such part on the mesh): Hetzer
      spare tracks, ISU-122 nose tracks and rear mud guards, Brummbar side tools.
      To look at on the sheets: on the ISU-122 the body side strips now sit behind the 4 mm mud
      guards; the early Brummbar left wheels use component detail8, which is not on the
      no-shatter list. Model lint: duplicate bone "visor2" in the early Brummbar (was there).
      All armour sheets are being redrawn for gate 5.6. Records: wave8/boxes/last.records.md.
T-49  Carrier launch fault in the mod's canister and shrapnel rounds, found by the grid job and
      fixed by Claude 2026-11-29 (not run in the game). The 11 tail files of the mod
      (fx/weapon/canister_tail_37 / 45 / 76, shrapnel_tail_*) and 4 test range tails had
      {speed 0} in the emission area and no radius:
      a  rate 0: the emit loop of an entity generator only stops on a negative rate; with 0
         the next delay is FloatToInt(1000 / 0), most likely 0, so the loop never ends: an
         endless spawn (a freeze) on the first canister or shrapnel shot
         (eParticleGeneratorEntity.cpp:60-131, read by Claude) [I, undefined shift].
      b  default radius 1 m: the carrier started 1 m off the shell's line at a random angle,
         so often in the ground (eParticleGenerator.h:35, eParticleGeneratorEntity.cpp:84-86).
      Scan of the mod's 171 entity generators: only these used rate 0; the rest use the default.
      Fix: {speed 0} removed (default = one carrier, then stop), {radius 0.01} added. 0.01 and
      not 0, because a radius of 0 is guarded in AS64 only; the grid def of the test range
      still uses 0 [T on the 32-bit game]. Scripts: E:/arsenal-tmp/wave10/grid/rate0fix.js,
      originals rate0fix_orig; the two generators (wave1/canister/build.js,
      wave7/shrapnel/build.js) are patched. Not yet in BALANCE / CHANGES. First game test of
      any canister or shrapnel round: one shot, watch for a freeze and where the carrier starts.
T-50  Small arms against soft vehicles, built 2026-11-30 by two jobs (owner Set 59), not run in
      the game. Checked by Claude: 113 changed mod files pure CRLF, braces as before, lint
      findings unchanged in the changed scripts.
      a  Scripts (car.inc, moto.inc): a bullet through an engine stops it 10 in 100 and it
         can be repaired (was: 30 in 100 engine kill plus fire for every round; motorcycles:
         nothing). An incendiary bullet also starts a fire 10 in 100. A worn-through fuel
         tank burns 10 in 100 for ball and AP bullets (was 50), 50 for incendiary. Shells,
         20 mm and AT rifles keep the old lines. Alert robz_smallarms_shell_tag.
      b  Penetration tables: 27 tables in 25 weapon files set from real figures [I, secondary
         sources] on the gun scale (real 500 m = 62.5 m). None longer; the carbine table is
         shorter (150 -> 125). One value rose: Type 97 AT rifle at 250 m, 5 -> 9 mm (real).
         Not changed, no figure found: .50 ball and the DShK belts. List: tables.tsv.
      c  Plates, 64 files, 120 units, 651 volume rows: truck and car body 4 mm, engine 6 mm,
         cabin 1.5 mm, wheels 2 mm; rifle-calibre rounds add no wear to a soft body (calibre
         gate 12, Claude's interim until the wear plan is built); MG tripods and stands 3 mm
         with three 12.7 mm passes of wear; gun shields per gun: Pak 36 5 mm, Pak 38 and
         Pak 40 8 mm (two 4 mm plates as one), 53-K 4.5, M-42 7, ZiS-3 and ZiS-2 4.5 [I].
         Sets 56 / 57 again: AS.42 deck 15 -> 4, GAZ-AA pedestal 8 -> 4, 251/16 flame shields
         15 -> 8, DShK barrel kept 7. Tracks untouched (owner 59.5).
      d  What it adds up to [I]: rifle ball passes a truck engine only at point blank, a body
         to about 40 m, a cab to about 125 m; MG AP passes an engine to about 95 m. So trucks
         lose crew and wheels to rifle fire, engines mostly to MG AP and heavy MGs. The
         no-wear gate is on the body part only: a round that passes the 6 mm engine still
         wears it.
      e  Not sure: whether the round's tags can be read in the wear event ("stuff" inside
         on break_armor); if not, the old fuel roll stays [T].
      Work files: E:/arsenal-tmp/wave15/smallarms-scripts/ (scripts.records.md, changes.tsv,
      tables.tsv), E:/arsenal-tmp/wave15/smallarms-plates/ (plates.records.md, changes.tsv,
      changes-volumes.tsv). Note sections 11 and 12 of notes/robz-small-arms-vs-armour.md.
      NOT yet in BALANCE.md / CHANGES.md. First game tests: note section 11.6.
T-51  Fire and open tops, follow-up to Set 60, built 2026-11-30, not run in the game. Checked
      by Claude: files, row table of the four class files, lint.
      a  Ammunition fire halved: 0.425 x load share (8.5 / 21 / 34 / 42.5 in 100 by load);
         the instant detonation 0.3 is not halved.
      b  No storage-type factor any more (owner: "drop the whole dry vs wet stowage
         notion ... Its about where the ammunition is"): three unit tags, a helper tag and
         two alerts are gone from safety_fire.inc; 42 tags left (fire 26).
      c  AT rifle, 20 mm, small APCR keep their old fire chances (60.2 c); so does the bullet
         row of the armoured car, 5 in 100 (review fix by Claude; the job had 34 in 100).
      d  Engine fire per engine pierce: 10 in 100 for bullets, AT rifles and 20 mm, 25 for
         other rounds (petrol); diesel x 0.4 [I]; worn engine +5.
      e  Open-top marker on 14 unit files (M10 x3, M36 x3, M18, Achilles x2, Grille, M12 x2,
         Crusader AA x2); Bishop and ZSU-37 held (61.3).
      f  Pressure stun only for open-topped vehicles; the 3 s stun stand-in stays.
      g  The AI-only crew loss on a worn-through plate no longer runs for bullets. Alert
         robz_tank_break_bullet_shell.
      In BALANCE.md topic 0zzp and the CHANGES.md safety block. Work files:
      E:/arsenal-tmp/wave15/set60/ (set60.records.md, changes60.tsv).
----------------------------------------------------------------------------------------------------------------

## 4. Edge cases and known risks

E-01  Flag table is at 127 of 128 flag names. No script may add a flag name; state lives in tags.
      Counted 2026-11-29 over what the game loads: RobZ's own files hold 102 names, the 14 base game
      files its entity.set includes hold 25 more = 127 (82 base game names + 45 of RobZ). The lint
      line "102 flag names" is RobZ's own files only. By the engine code 128 names still load and
      the 129th stops the game [V code read]. Check: ialint <mod> --game <AS2 folder>.
      [I] names in GUI page scripts and fortification action blocks may share the same table.
E-02  Collider names: 29 of 32 used.
E-03  robz_damage_counter_no_row logs on every vehicle's first counted hit (see Q-04).
E-04  Spall still rolls on ricochets (see Q-31).
E-05  KV-1 body2 / body3 and the M19 turret plates pass the spall gate through their component, not their tag.
E-06  Canister rings have no owner: ring kills credit nobody and hit every side, own men included.
E-07  Canister cost: 32 to 38 small blasts per shot; a volley of 10 guns is about 380 blasts in one second [T].
E-08  Canister rings break windows and make commanders duck. Accepted by the owner, on purpose.
E-09  A gun with canister loaded waits when the target is beyond canister range.
E-10  The AI rates canister above HE for men in bushes.
E-11  A scripted blast with no source whose energy falls through the canister band could roll a canister kill
      (in practice never) [I].
E-12  Big HE and rockets: AI preference against vehicles may be too strong; a salvo will often kill a light
      vehicle (see Q-01, Q-02).
E-13  Rockets have detonationThickness 1 (Nebelwerfer 41: 2), so the pierce-side effects (pierce chain, turret
      tear) almost never run for them [I].
E-14  Tags nothing reads: shell_verybigfg in shell/bullet114_fin.fg. shell_big_mortar (7 mortar HE files) is read
      by terrain effects only. mortar120.rus.inc has no class (incendiary).
E-15  The game.log text of robz_pierce_class_missing still ends in ", ERROR 2". Cosmetic.
E-16  Plan A5.2 band table: 75 mm on an 80 mm plate is listed as band F3 but sits at r 0.346, just under the
      edge. A note beside it says so; the label was not recomputed.
E-17  Commander view: 122 unit files give the top seat the wide view, 5 give it a second-turret sight, 45 name
      the seat by other means and were not sorted [I].
E-18  Armour split real figures are recalled from named books, not read; T-60, ISU-122 and Tetrarch have no
      trusted document. Being replaced where a Gates of Hell or mod model gives the plate (see N-04).
E-22  Gates of Hell armour thickness is real nominal mm per volume, set in each unit's own .ext (for example
      tiger1e.ext:41-79) [V]; its cast-steel, flaw and hardness factors are applied by its engine on top and are
      not carried over (see Q-08, 11). No RobZ model shares a volume layout with its Gates of Hell counterpart
      (0 of 30), so nothing is a table copy. Reference only; its files do not go into the mod.
E-24  Armour split: the class macro's side value feeds left and right together, and its top value feeds top and
      bottom together, so zeroing one needs an own value on both faces of the pair on every volume [V].
E-25  Armour split leftovers on Panther, Jagdpanther, Tiger II: belly is one slot spanning 25 front / 16 rear
      (25 entered); cast parts with no RobZ volume (Panther second mantlet, Tiger II cupola and MG port);
      the hidden turret_drive volume now reads 0 but has no shape and cannot be hit [V].
E-23  Only Gates of Hell base models were read for the outlines; the packed godnymod was not opened.
E-19  Explosive total (general_scripts_defines.inc) sums blast-energy units and misses passengers' kit.
E-20  Unknown weapon masses remain in the masses pass (BALANCE.md topic 0zo).
E-21  ialint counts differ with and without the game mounted (102 against 127 flag names). Not a fault.
E-26  Cast parts are entered with the flat 0.8063; Gates of Hell's own engine gives a higher factor on thick
      plates (Q-16). Until decided, cast turrets and mantlets are weaker than in Gates of Hell.
E-27  Internal boxes without own thickness (turret_drive) read 0 once their area side is zeroed. The build
      jobs give them own values and their check scripts look for it; a missed one is a part with no armour.
E-28  Mantlet with a turret front plate behind it (Tiger I H): both plates count one after the other for AP;
      what a HEAT shell does at the second plate is being read in the engine (Q-18).
E-29  The mantlet rule (full thickness on the whole mantlet) makes mantlet edges as thick as the overlap:
      Jagdpanther 250, Tiger II 161.3 on every mantlet face. Wanted by the owner; AP is affected too.

E-30  The class macro armor_spa_medium passes t(8) for tracks instead of track_mm. No unit uses it today, so
      nothing reads wrong; fix it when a unit starts using it.
E-31  The armour view sheets carry the file time of the def they were drawn from; a sheet drawn while a job
      was writing can be half old. Redraw after every armour job before showing sheets to the owner.
E-32  Seen on the redrawn armour sheet (2026-11-29, all 42 sheets redrawn after the pass over the split
      tanks): the Brummbar uses the heavy class macro, so its tracks now read 30, although it stands on
      the Panzer IV chassis (class medium: 20). It is not in the pass's list of units whose Gates of Hell
      figure differs from the class. Check its Gates of Hell figure with the per-unit track pass (Q-42),
      and look for other units whose class macro does not match their chassis.
----------------------------------------------------------------------------------------------------------------

## 5. Left out on purpose

L-01  Goliath, bombs, smoke, HEAT launchers, the flare: no damage class (see Q-30 for the Goliath).
L-02  BM-8 (82 mm) and Land Mattress (76 mm): no class, because HE shells of that size carry none.
L-03  Nebelwerfer incendiary round: not HE, no class.
L-04  AZh ampoule keeps its "ap" tag (the AI rows that fire it look for it) and projectileDamage 27.
L-05  Hybrid far ring (shell layer plus dummy): considered, not chosen (owner: dummy only).
L-06  Plate constant 28: considered, not chosen.
L-07  Open-topped vehicles and gun tractors: not in the armour split list of 30.

L-08  "buy group d3" (old price question 11.3): named in no note, book or git history. Owner 2026-11-29:
      "Mark 11.3 to look for if it comes back up much alter". Nothing to do; if a buy group d3 ever turns
      up in the card or price work, bring it to the owner.

L-ENG No engine work is written for now (owner 2026-11-29: "Add to notes no writing engine work for now."; earlier the
      same day: "Also drop the as64 engine changes. Only describe them broadly for jow"). Items that need the
      engine stay as broad ideas in notes/robz-as64-engine-ideas.md with their data-only fallback. Blocked
      by this today: the turned-out view (N-22 b, idea 15), the captured-unit round roll (Q-26).
----------------------------------------------------------------------------------------------------------------

## 6. Housekeeping

H-01  Committed and pushed on the owner's word ("Commit and push all", 2026-11-29): mod repo main 9bb03fde2,
      tools repo gui-range-scale 6d101035a. Work after that is uncommitted again; commit only when asked.
      Two stray files in the tools repo root were left out (b1-as64-b.out, gohsum.js: an error dump, an empty
      file).
H-02  The static check script lives in scratch (E:\arsenal-tmp\wave3\alerts\static.js). Move it into the tools
      repo with a test.
H-03  The dropped engine change is kept as a diff: E:\arsenal-tmp\wave3\canister-engine\ring-owner.patch.
H-04  Every open item that needs a game run needs someone to run the game; Claude's tools do not start it.
H-05  armorsim shot mode is broken: pen 0 and "missed" on every shot, also on untouched tanks (found by the
      T-34 build). Tool fault in the tools repo; the armour tables are the proof until it is fixed.
H-06  The 15 armour build records are merged: BALANCE.md topic 0zt (sections 1-16, the barrel pass is 16) and
      a CHANGES.md section. Owed: the mantlet job rows (a marked placeholder waits in topic 0zt) and the
      fragment input records (E:/arsenal-tmp/wave6/masses.records.md; no mod file changed).

H-07  An owner message sent while a turn is ending can stay queued and never arrive. When the owner says a
      thing was already answered, read the queue entries of the session record before asking again.
H-08  Second records merge done 2026-11-29 (BALANCE.md 4632 lines, CHANGES.md 445): the mantlet rows are in
      topic 0zt (placeholder gone), fragment inputs in 0zk, Calliope and Goliath in the new topic 0zu, the
      tank pass in 0zt sections 17 (tracks on every tank) and 18, 79 cast figures updated in place. The
      mantlet table keeps its pre-formula figures with the new ones beside them. Still to merge when the
      jobs hand back: mantlet as turret and turret drive, quiet branch, small plates (fixes and boxes),
      shrapnel.
----------------------------------------------------------------------------------------------------------------

## 7. Closed (latest first)

2026-11-30  Test mission stopped the game on load (owner's screenshot, 13:17): "unexpected token", 0.mi line 50,
            in eScene::ReadEntity. Cause [V by the engine code, game/entity/eActorSerialize.cpp:42-46]: the
            placed mine_antipersonnel carried {Player 1} and {MID 8}; only actors (men, vehicles, guns) may
            carry those two keys in a mission file, a plain entity may not. Fix: the two lines are out of the
            mine block in 0.mi, and build/post.js no longer writes them for a plain entity (the mine keeps
            its tags "enemy" and "rb_x_mine"). The mine is the only non-actor entity in the mission. Mission
            lint (tools/milint) has no finding for the test mission. Owner: "Just set it up for the editor".
            Done 13:23: the fixed test range copied to the game's mods folder (2 files, then no difference
            left), as64_ed.exe started from the game folder with the mod list RobZ, then the test range.
            Seen 13:25 in log/game.log of the editor run [V by the log]: map and mission
            single/robz_blast_test/blast_range loaded, no "unexpected token", no ROBZ-ALERT line; 981
            entities, 162 actors (137 men, 25 vehicles and guns). NOT yet seen: any test run; whether a mine
            placed as a plain entity is armed and belongs to nobody [T] (test 9 or 10 may need it laid by
            hand in the editor). Two kinds of lines in that log are open, cause not traced:
            a  32 x Volume "<name>" of <unit>[raw] names bone "", which its model lacks: the volume is left
               out (e.g. "crew" of pz4h, "body" of sdkfz222, "shield" of blitz3_6, "wheelright" of pak36).
               To check: which file names these volumes, and whether a plate value of today is lost by it.
            b  5 x Unknown props : "emit_on_sink blast_check" (universal_carrier, pz2f, pz4h, pz6e, 203b4).
            Also in the crash run's log, not looked into: media file
            /sound/mission/single/robz_blast_test/blast_range/story not found (a missing story sound, most
            likely harmless) [I]. Scratch: E:/arsenal-tmp/wave15/deploy/minefix.js, miscan.js, milint.txt.
2026-11-30  Owner: "launch as64 with the test setup for me". Done 13:14: mod list of the profile set to
            robz realism mod 1.31.0, then robz blast test range (tools/modswitch, backup
            options.set.modswitch.bak beside the profile's options.set); as64.exe started with -console
            from the game folder. The window is up and responding. The game log had not been written
            for this run when checked, so load errors are NOT yet read: read log/game.log after the
            owner's session (ROBZ-ALERT lines, script errors), then note the test results here.
2026-11-30  Owner: "does that require this local build of 1.31.0 or the one already in mods? Deploy it all
            for me", then "you can just delete that one old copy". Answer: the test range needs the local
            build (its copies of the soldier script, the weapon rules and 174 HE rounds are made from
            it). Done 12:58: the loose tree was packed (tools/packer, --package: 7 paks, 554 files,
            8.2 GB; packer check clean but for 66 old bare-LF warnings) AFTER the three jobs were back,
            copied to the game's mods folder, two paks and mod.info compared by hash, then the packed
            copy of 2026-11-28 was deleted and the new one put under the name robz realism mod 1.31.0.
            The test range was rebuilt (no file changed, check ALL PASS) and copied; both folders in the
            game equal the E: state. The two older folders in mods (_loose-before-20261128,
            robz 1.31.0_backup) were not touched. A first pack at 12:17 caught the jobs mid-write and
            was thrown away. Deployed state = commit 54f5cdb9b plus all uncommitted work of today
            (T-50, T-51, fire and open tops). NOT run in the game. Logs: E:/arsenal-tmp/wave15/deploy/.
            Every later mod change needs a new pack and copy: loose files beside the paks do not work
            for entity, interface, map, texture and sound (the pak wins there).
2026-11-30  Owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the
            ammunition is for the most part". Done: the factor, its three unit tags and two alerts are out
            of safety_fire.inc (T-51 b); the notion is out of the safety plan, the deep-dive review, the
            damage overview, BALANCE.md, CHANGES.md and this file, each keeping one dated line. Left as
            they are, Claude's choice: the 60 to 80 in 100 burn figure the base chance was set on (without
            the storage wording), and other meanings of the word (bins as armour parts, rounds carried).
2026-11-30  Owner answered Sets 59 and 60; three jobs built the answers (T-50, T-51). New question sets
            61, 62, 63 (Q-82, Q-83, Q-84).
2026-11-29  Set 40, owner's words: "40.1 approved, also the aufk is missing its gun. Its just from the 234/1
            20mm puma". Q-61 closed: the sheets are approved after the three fixes (N-48); the 9 held
            splits are released (N-52); the Aufklaerer barrel volume is in (N-48 d).
2026-11-30  Owner: "Put all the armor split images you generated in a the high level folder if the robz
            repo. / Also commit and push". Done: folder armour-sheets at the repo root, 164 pictures
            (shown 59, first-30 26, sheet-fixes 15, splits 64) with a README. NOT copied: the 135
            close-up working views of the first batches (E:/arsenal-tmp/wave8/boxes/*/look); Claude's
            choice, told to the owner. Commit and push of the RobZ repo: Claude read "commit and push"
            as the RobZ repo only; the tools repo is not committed.
2026-11-30  Owner asked "Was the blast system overhaul and safety system completed? What's our status
            and direction". Answered: neither is complete (blast rework in the test range only;
            safety W1 to W5 in the mod). To the follow-up question the owner answered "A": the
            safety packages that do not wait on the blast range test start now (N-56).
2026-11-30  Owner: "Remove the windows hidden attribute." Done: 796 files and folders in the mod tree
            carried it (a block of half-track and armoured car folders, shell.def), not only
            panhard_rom.def; all cleared. List: E:/arsenal-tmp/wave13/hidden-list-20261130.txt. The
            tool undo folders were left alone. Git does not track the attribute.
2026-11-30  Fourth records merge back, two passes: BALANCE topics 0zzg (sheet fixes), 0zzh (armour
            splits), 0zzi (tail fix T-49), 0zzj (accuracy on the move), 0zzk (resupply), 0zzl (shells,
            Set 54), 0zzm (damage models, Set 56), 0zzn (blast F-long, test range only); CHANGES has a
            block for each plus the canister grid. Claude checked headings and format only. Left out
            by the merge job: Set 44 towed guns named two ways in the record (Cannone 90/53, Type 2,
            Scotti), the Set 45 "20 fewer plain rounds" sentence for the Fiat and Nimrod, figures for
            the other limits Set 45 raised (not in the record), rows in the old wide tables.
2026-11-29  Third records merge back: BALANCE 4632 -> 6513 lines, CHANGES 445 -> 649, alert list 206 -> 264;
            topics 0zv to 0zzf (W3 + W4 included). Not spot-checked by Claude. Not in it yet: the 3.6
            guard (N-47), the tail fix (T-49), the grid (N-49), the sheet fixes (N-48). The merge job
            lists old wording still in this file at N-03, 15.8, N-40 a, E-01, E-21, E-03, and stale
            lines 315 and 333 in the hero names note.
2026-11-29  Set 41, owner's words: "41.1 raise it / 41.2 take them". Q-62 closed: blast guard 3.6, module
            chances as picked (N-47).
2026-11-29  Owner on the options page: "you are aware that the energy fades correct? So it should be assumed
            the kill chance and health damage based on say a german grenadier health pool". Page
            being redone as damage by distance: Q-60.
2026-11-29  Set 38, owner's words: "Yes do real names for set 38". Q-59 closed; being written (N-45).
2026-11-29  Owner: "I should say I need a better view of what options we can do for the blast rework, a few
            examples, and vs real life and vs current in game". Blast write taken back, options
            page being built: N-42 b.
2026-11-29  Owner on the blast rule: "the amount of metal should make the chance of damage/kill rings
            larger. The overall kill range was supposed to stay about the same as when filler was
            just being factored in". Kill radius back to the filler values, metal to the rings: N-42.
2026-11-29  Owner on canister: "would it make more sense to just have a grid of dummy models that change
            shape ... and to then disable themselves if they hit something. Then the no contact
            carrier just keeps going". Test variant being built: N-43.
2026-11-29  Sets 34 to 36, owner's words: "Okay resolve as stated for 35.1 a for all of those / 36.1 a /
            36.2 yes / 36.3 a". Before it the owner asked: "why are grenades and 20mm so high above
            the curve then?" (answer: the per-kind factor was fitted to the old files on the old
            curve and then held on the new one). Readings: N-40. Q-55, Q-56, Q-57 closed.
2026-11-29  Set 33, owner's words: "33.1 yes / 33.2 yes / 33.3 yes / 33.4 yes / Make sure all entity and
            unit localizations are standardized by grouping. All should have capital letter at the
            start of every word". Readings: N-36. Q-54 closed.
2026-11-29  Set 32, owner's words: "32.1 drop canister off of it / 32.2 drop the zis then / 32.3
            recommended / 32.4 drop it" (the first line was typed "321.1"). Readings: N-35. Q-53 closed.
2026-11-29  Set 31, owner's words: "31.1 keep / 31.2 no / 31.3 take / 31.4 drop / 31.5 kill / 31.6 take
            these / 31.7 take". Readings: N-34. Q-52 closed.
2026-11-29  Sets 29 and 30, owner's words: "30.1 do some more research online, general ballistics works /
            30.2 same as 30.1 / 30.3 build the test set / 30.4 as reccomended / 29.1 yes". Readings:
            N-32. Q-50, Q-51 closed.
2026-11-29  Sets 26 to 28, owner's words: "26.1 keep the heat man / 27.1 go with 34 men, increase its
            price by 1 / 28.1 do R1 for now is fine". Readings: N-31. Q-46, Q-48, Q-49 closed.
2026-11-29  Safety rework, owner: "Start the safety rework as well". Started in stages (N-10).
2026-11-29  24.8 (brackets in 47 card templates), owner: "no it can spawn multiple vehicles each with their
            own crews by grouping them together". The templates work as meant; nothing is changed.
2026-11-29  Set 25, owner: "25 yes": the 3.7-inch solid shot row takes the Gates of Hell row as the SAP row
            did (T-36 a). Q-47 closed.
2026-11-29  Card data set, owner's words: "23.1 its multiple volks grens plus a pznershreck / 24.2 they
            should be tank crew / 24.3 wasp should just have to the two tank crew / 24.4 Check the
            historical toe and ask again / 24.5 it should just be rifle men, riflegrenadiers, and the
            rifle grenadier assts. I dont know the specifics / 24.6 it should be one with a ptrs, 2 with a
            ptrd, and 3 assistants / 24.7 probably note / 24.8 I dont follow". The first line is read as
            24.1 (it is about the Volksgrenadiers). Readings: N-29. Open: 24.4, 24.8 (Q-46).
2026-11-29  Owner: "armor looks good to me on the panther. Mark 11.3 to look for if it comes back up much
            alter". Claude's reading: the sheet form is right and the Panther G is approved (T-29); the
            other sheets still go to the owner for the gate N-22 l. Q-24 closed and parked as L-08.
2026-11-29  Owner, after the plain-words explanation: "14.2 sure / 15.8 go with 0.35". Readings: N-27 u, v.
            Closed: Q-28, Q-29. Still open of batch 2: 11.3 (Q-24).
2026-11-29  Batch 3, sets 16 to 23, owner's words: "16.1 show the picture / 17.1 the shatter chance only
            happens to uncapped, and only thick plates / 17.2 keep the shields / 17.3 yes / 18.1 yes / 19.1
            fix / 19.2 fix / 20.1 same / 20.2 add canister data / 20.3 use hortens speed / 21.1 yes / 21.2
            one ring / 21.3 take the mods / 22.1 fix it / 22.2 yes / 22.3 yes / 23.1 can you trace back the
            vector so that you have a psuedo timed fuze / 23.2 yes / 23.3 for shrapnel it needs to create a
            new pierce entity following 23.1". Readings: N-28. Closed: Q-20, Q-21, Q-34, Q-38, Q-39, Q-41,
            Q-42, Q-44, Q-45. The owner then asked what 11.3, 14.2 and 15.8 mean; explained again in
            plain words, answers still open (Q-24, Q-28, Q-29).
2026-11-29  Batch 2, sets 9 to 15, owner's words: "9.1 thats fine / 9.2 use gohs / 10.1 use goh / 11.1 match
            its price to staghound 1 / 11.2 fine / 12.1yes / 13 set 1130 / 13.2 Keep / 13.3 yes / 13.4 keep
            / 13.5 use mace as reference / 14.1 no keep double damage / 14.2 wdym holes the plate is that
            not a pierece? / 14.3 yes / 14.4yes / 14.5 yes / 15.1 one per half / 15.2 It should be treated
            as dead / 15.3 yes / 15.4 yes / 15.5 bail as they already do in robz / 15.6 no / 15.7 us tests
            in cold war / 15.8 which radius is this, the chance or the evening with current systems / 15.9
            move them in to the curve and sjust where needed". Readings: N-27. "13 set 1130" is read as
            13.1. Not answered: 11.3. Asked back: 14.2 (Q-28), 15.8 (Q-29). Closed: Q-22, Q-23, Q-25, Q-27.
2026-11-29  Card extras set (Q-43): "Just fix the mod data reader and we will regenerate them later". Claude's
            reading: fix the mod data the card reader tripped on (16 missing soldier files, 75 unread card
            lines; a job classifies each as mod fault or reader fault and fixes both sides); no extra card
            lines (pierce, range, notes) now; no card text goes into the mod now, the texts are generated
            later. The write stage is finished on a scratch copy so the tool is ready.
2026-11-29  E-33 closed: the cast formula pass had missed four values with no cast comment; fixed: T-34/76
            1942 turret roof 12.1 -> 12.2 (three defs) and Hetzer (ger2) mantlet rear 48.4 -> 53.0. A scan
            of the 87 pass files against the Gates of Hell cast volumes found no other miss; it cannot see
            a cast value whose nominal figure does not come from a Gates of Hell cast volume [I]. Static
            proof only. Records: E:/arsenal-tmp/wave7/listA.records.md (to merge).
2026-11-29  Card sample (40 cards, layout B with the owner's seven answers): "Form seems right. Any suggestions
            beyond that?" The write stage is being built on a scratch copy; the suggestions are Q-43.
2026-11-29  FOUND LATE: the owner's message of 23:19 UTC was queued and never delivered; it was found in the
            session record after the owner said "I already answered those questions". Its words:
            Cast set: "1 yes" "2 yes" (same as 4.1, 4.2 later).
            Mantlet set: "1 0 for now store otherwise" (turret drive box; the old value stays in the comment).
            Armour set: "1) if they have a hit box and or armor then they need to be in the split"
            "2) change them" (tracks; same as 5.2 later).
            Shrapnel set: "1) yes" "2) one fixed fuse distance per round for now, note historical settings"
            "3) I dont follow" "4) add them" "5) sure" "6) whatever sounds right" "7) yes"
            "8) use the penetration you made for the canister balls".
            Card set: "1 yes" "2 yes" "3 card split" "4 raw levels, remember you are using final level
            post vet" "5 yes" "6 yes" "7 yes".
2026-11-29  "Add to notes no writing engine work for now." Recorded as L-ENG and in the engine ideas note.
            Claude's reading for Q-40 (turned-out view): today's behaviour stays, nothing is written; the
            other choice (take the wide view off that seat altogether) was not asked for.
2026-11-29  Batch 1, set 1 Rockets: "1 lower calliope rocket below its ap specifically" (Q-01); "2 this is
            accurate" (Q-02: a direct rocket hit keeps destroying armoured cars and light tanks).
2026-11-29  Batch 1, set 2 Damage rules: "2.1 yes" (Q-03: going down takes the view away); "2.2 it can kill
            when it caps" (Q-05); "2.3 yes" (Q-04); "2.4 yes" (Q-07: keep); "2.5 fit it into where it would
            fit" (Q-30, Goliath); "2.6 this is accurate" (Q-31: a ricochet rolling spall stays; Claude's
            reading, as in 1.2).
2026-11-29  Batch 1, set 3 Mantlets: "3.1 it should be treated as turret" (Q-06); "3.2 0" (Q-19); "3.3 as the
            rules declared" (Q-37, 9: Claude reads this as the Gates of Hell 250 with the cast factor, not
            the build's 88.7); "3.4 own value" (Q-37, 4).
2026-11-29  Batch 1, set 4 Cast armour: "4.1 As recommended" (Q-16: the formula 0.7866 + 0.0016 x T, capped at
            1); "4.2 yes" (Q-17); "4.3  rec" (Q-37, 11); "4.4 rec" (Q-37, 5).
2026-11-29  Batch 1, set 5 Armour plates: "5.1 if they can stop an he shell or affect pen keep them" (Q-32);
            "5.2 change to gates" (Q-33, tracks); "5.3 rec" (38(t) keeps Ausf A); "5.4 split"; "5.5 rec"
            (T-60 rear 15); "5.6 after screenshots of armor view of all faces of the entire model are
            approved"; "5.7 yes"; "5.8 yes"; "5.9 remove inner wall if pen is the same"; "5.10 keep".
2026-11-29  Layered mantlet rule: the owner confirmed the reading ("Yes the read is right"): a mantlet with a
            plate behind it takes its own base figure, counts as gun and is out of the spalling; one with no
            plate behind keeps the full figure and stays turret (N-21).
2026-11-29  Mantlet set, stacked plates (Q-18): "Okay if heat is not an issue  and there is a plate behind the
            mantlet then use layered plates and move the mantlet to gun group , remove it from the spalling."
            Claude's reading: a mantlet with a plate behind it keeps its own base figure (no full figure, no
            sum), counts as gun, not turret, in the damage scripts, and is left out of the spalling. A mantlet
            with no plate behind it keeps the full-thickness rule and stays turret. See N-21.
2026-11-29  Fragment inputs set (Q-36): "1 reference goh", "2 warhead only". Claude's reading: the seven wrong
            rows are corrected with Gates of Hell (base game first, then its mods) as the reference, and the
            source is cited; rocket metal is the warhead case only. Correction job started.
2026-11-29  Built: mantlet rule on Jagdpanther (3 defs, 250, was 100) and Tiger II (5 defs, 161.3, was 150);
            Tiger II veteran and ace split (belly 25, skirts 5). Fixed with it: turret_drive on the Tiger II
            read 0 on left and right after the first build; it has its own values again. Not run in the game.
2026-11-29  "Commit and push all": both repos committed and pushed (H-01).
2026-11-29  Armour build set 1, 2 (Q-12, Q-13): "The mantlet should assume the full thickness over both
            sections. Otherwise things like heat over perform. This should be noted where the mantlet gains
            thickness". Claude's reading: the full Gates of Hell front-face figure on the whole mantlet
            (Jagdpanther 250; Tiger II 200 x 0.8063 = 161.3), with a comment where it gains. Being built.
2026-11-29  Armour build set 3 (Q-14): "3 split them": the pz6bh_vet / pz6bh_ace split is being built.
2026-11-29  Armour build set 4 (Q-15): "4 change it": gun barrel pass in the shared class macros, being built.
2026-11-29  Armour set 1-9 (Q-08): settled by "Assume goh is right" and the version rule. Tiger I lower nose
            82, Tiger I E turret roof 40, 38(t) takes the F figures (version note), T-60 turret 15 / lower
            front 20, Jagdpanzer IV late (front 80), IS-2 upper side 120, ISU-122 upper nose 60, Cromwell sides
            39 lower and 44 / 46 upper, M5A1 lower front 63.5. All 30 tanks are SURE.
2026-11-29  Armour versions: "If versions are different and the only option in robz then just bring the info
            over and note it": a different-version Gates of Hell unit still supplies the figures, with a note.
2026-11-29  Armour set 10: "Spaced plates are their own thing": every spaced plate is its own volume.
2026-11-29  Armour set 11: "Build the cast factor in but comment it": cast parts = nominal mm x 0.8063, with a
            comment naming the nominal figure and the factor.
2026-11-29  Armour figures: "Assume goh is right": Gates of Hell plate figures win over books and today's values.
2026-11-29  Fragment set: 1 yes (floor at 0.5 kg of metal), 2 projectile only, 3 yes (bombs and off-map in).
2026-11-29  Armour rework: build started in parallel on the 8 SURE models.
2026-11-29  Gates of Hell and mod models allowed as the reference for building armour plates.
2026-11-29  Far ring: dummy entity only, all HE, by round mass minus filler (Design decisions set, 4).
2026-11-29  Plate constant 32 (Design decisions set, 1).
2026-11-29  Rockets get damage classes (Big HE set follow-up). Built.
2026-11-29  HE of 183 mm and up get the top class; AZh ampoule fire only (Big HE set). Built.
2026-11-29  Commander vision fact check (Design decisions set, 7): partly yes; follow-up is Q-03.
2026-11-29  Design decisions set 3, 5, 8, 9, 10 decided; 6 dropped.
2026-11-29  AS64 engine changes dropped; ideas described only.
2026-11-29  Mantlet always counts as the turret for spall. Built.
2026-11-29  Alerts set: small-cost alerts allowed; class tags for the 8 rounds; ERROR 1 / 2 / 3 renamed. Built.
