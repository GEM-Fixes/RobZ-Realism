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
         2026-12-06 note (notes10): sight and fittings lines removed, the suspension result now caps top speed
         (movement_limit slow, tracked only); add_view is an effect action and can never change a sight. See
         N-581 and BALANCE 0zzzzzzzV.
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

2026-12-05  Owner: "when was the mod last deployed. if not in the last 2 hours deploy it". Last deploy was
            2026-11-30 12:52. Done 06:32: loose tree packed (tools/packer --package --exe mowas_2: 7 paks, 554
            files, 8.4 GB; packer check clean but for 68 old bare-LF warnings) at commit 03d3f0268 with no game
            file changed during the pack; copied to the game mods folder, 3 paks and mod.info compared by hash,
            swapped in as robz realism mod 1.31.0. The 2026-11-30 packed copy was not deleted: moved to
            E:/arsenal-tmp/wave23/deploy/old-game-copy-20261130. Blast test range not rebuilt (standing rule),
            so its game copy still matches the 2026-11-30 build. Not run in the game. Everything written to the
            tree after 06:04 (job spvehicles) is NOT in this deploy.
2026-11-30  OPEN. Canister fourth test build, shrapnel plan 2, Set 72 answers. Owner after the third build:
            "The shrapnel is not setup properly for both artillery and indirect. Plan this. Also the bullets
            in the skeletons are spinning, way to large, and not numerous enough. Cannister is also still
            killing way passed its max range". Then "Continue the next armor wave", then the Set 72 answers
            "72.1 yes / 72.3 correct to gates / 72.3 yes / 72.4 yes / 72.5 yes / 72.6 each layer" (Claude
            reads the first "72.3" as 72.2: the M4A3 nose follows Gates of Hell).
            Log of that test (game.log): mission 0.mi loaded; 40 lines robz_blast_f_player (blasts with a
            source on player-controlled men; which shells is not known); one line Volume "body1" of zis3
            names bone "", which its model lacks (zis3.def line 98): row T-65. No line about the models.
            FOUND in the engine code (Claude read it):
            - Spin: the tail generator pushes the carrier at a random point on a disc of the emission
              radius (0.01) around its centre (eParticleGeneratorEntity.cpp:84-127, ImpulsiveForce at that
              point); the carrier body is a sphere of 0.1, so its inertia is tiny and it spins fast.
            - The generator never turns the carrier along the shot (SetPosition only, :90): the model
              keeps the map axes. A flat cross-section looked right only when firing along the map x axis.
            - Mesh size: howitzer_shell_lod1.ply is 12.16 units long, 2.70 across; at scale 1 x 0.3 x 0.3
              that was 0.61 m long and 4 cm thick.
            - Kills past the range end, third build, 76 mm: chance per man 0.19 at 90 m, 0.14 at 110 m,
              0.05 at 130 m, with layers up to 22 m in radius: about 3 to 4 men per shot on the lane.
            BUILT, test range only (build/canister_v2.js, fourth build), copied to the game 15:36:
            - Emission radius 0: the push goes through the centre (the 0 / 0 case is guarded in this
              source, :116-121). No spin expected.
            - Each carrier model is a round, level cloud of 6 cm balls: 122 per model on the 37 mm, 200
              on the 76 mm (were 36 / 60). 76 mm: near cloud 3.4 m across, far cloud 11.9 m across.
              The model tool reads canister_carrier_76.mdl: 201 bones, 200 meshes, nothing unresolved.
            - Past the range end: one narrow layer (0.7 of the half-width, was 1.6) and the real chance
              x ((END - d) / (END - range end))^2. 76 mm: 0.19 at 95 and 100 m, 0.05 at 105 and 110 m,
              none from 115 m. 37 mm: 0.15 at 85 m, 0.10 at 90 m, 0.05 at 95 and 100 m, none from 105 m.
              Expected ring kills per shot on the 76 mm lane: 11.1 inside the range end, 0.4 past it
              (before: about 3 to 4 past it). The carriers still fly to 1.5 x, harmless at the end.
            - Test print ROBZ-TEST robz_ring_kill_row in the test copy of human.inc (on canister_kill):
              each ring kill on a living man of the 76 mm lane prints its row and distance.
            Needs an editor restart. NOT run in the game [T].
            DONE on the owner's 72.1 "yes": the bare multiplayer map map/multi/robz_blast_range is removed
            from the sub-mod and from the game copy (it is in git). The test mission has its own map
            files. To rebuild the mission from nothing, tools/testmap makes that map again (build/post.js
            header, step 1; build/spec.json still names it).
            Set 72 answers 72.2 to 72.6: sent 15:40 to the running left-overs job of wave 18b (M4A3 nose
            to the Gates of Hell figures; M4A1 hull lines body1 -> body; Firefly radio box; Nashorn and
            Hummel open tops 0.1; bolted-on plates each as its own layer on Panzer IV E, StuG III F/8,
            StuG IV). Results: when that job reports.
            WAVE 18b running since about 15:30 (usage before 90 %, at 15:37 91 %): ustd (m10wolverine m36
            m36b1 m18 m7 m12gmc m19 m4a3m), ustank (m8 m24 m15_contraereo lvt4 grant_m3 m3grant
            m3stuart_early m26_pershing m26e4), british (churchill_avre churchill_crocodile
            churchill_mk_vii challenger_a30 cometa34 crusaderaa1 crusaderaa2 crusaderi achilles archer
            matildamk1 mk4 mk6), gerlight (ostwind welberwind kblitz sig33b sdkfz138_1 grille marder_3h
            marder_3m wespe sdkfz303), left-overs of 18a (+ the Set 72 answers). No stop line given by
            the owner (72.7 open).
            RESULT ustank (back 15:50; checked by Claude: 11 files / 13 defs CRLF, braces, 3 to 81 dated
            lines each, no apostrophes; no .mdl or .vol changed; records ustank.records.md, 164 lines;
            26 before and 26 after sheets). No folder was split before. Not run [T].
            - M8 HMC: lower nose 38 -> 63.5, sides 28.5, roof 12.7, open turret top 25 -> 0.1, turret
              front and gun face 38.1, fenders 5, gun 15 -> 25.
            - M24: belly 13 -> 19, turret roof 25 -> 13, transmission hatch 13; the rest already matched.
            - LVT(A)(4): hull [I] (Gates of Hell has only the cargo LVT): front 38 -> 12.7, sides, rear
              and roof 6.35; M8 turret figures, open top 0.1; track 20 -> 15; a second ballast1 block
              (it read 0) renamed ballast2, reads 6.35.
            - M15/42 contraereo: open top 42 -> 0.1 only; the rest has no source, kept.
            - M3 Lee (grant_m3 inc, also grant_m3r): cast nose 44.1, roof 22, belly 51 -> 25, sides 38.1;
              turret 76 / 51 / 32 -> 44.1 / 32.3 / 18.3 (cast); sponson mantlet 76 -> 38.1.
            - Grant (m3grant): hull front 50.8, roof 12.7, belly 51 -> 25; cast turret front 69.2, roof
              26.6, rear 44.1; mantlet 76 -> 38.1.
            - M3 Stuart early (inc, also m3stuart_eng): front 29 -> 44.4, roof 15.8, belly 10; turret
              front 38.1, sides 25 -> 31.8; gun 15 -> 20.
            - M26 Pershing and vet: cast hull, glacis 102 -> 96.9, sides 76 -> 69, roof 18.1, belly 20.7,
              glacis hump 162, firewall 102 -> 40; turret 96.9 / 69; new rotor block 102; mantlet
              114 -> 110.5.
            - M26E4 and ace: as the Pershing; boiler plates 13 (read 8: the shield area hid their own
              19.05, now 0); shield5 plate 80; counterweight 6 -> 50; mantlet 127 -> 110.5.
            - Left: M15 figures (no source); Grant and Lee hull front is one slot; their gun area 20
              (Gates of Hell barrels 38.1); M24 sides one slot; M26E4 turret side plates and track links
              have no volumes; M26E4 component named "zipl1" and a dead "sheild5" block untouched; M8
              body4 is in the def, not in the model.
            - The job's picks, kept under "Assume goh is right" unless the owner says otherwise: M8 and
              LVT open top 0.1 (Gates of Hell 12.7), cast factor on every Pershing hull slot, boiler
              plate 13, Pershing firewall 40, M24 belly 19, LVT belly 6.35, Lee / Grant mantlet 38.1.
            RESULT gerlight (back 15:57; checked by Claude: 11 defs / incs CRLF, braces, 9 to 35 dated
            lines each, no apostrophes; 5 .vol files same size as before; records gerlight.records.md,
            143 lines; 24 after sheets). No folder was split before. Not run [T].
            - Ostwind (2 defs), Wirbelwind: hull read 80 / 30 / 30 / 20 on every slot -> nose 80, walls
              30, glacis 20, rear 20, belly 10, roof 12; turret 20 -> 25 (Ostwind), 16 (Wirbelwind), open
              top 0.1.
            - Kugelblitz (no Gates of Hell file): Panzer IV J hull brought over: glacis and rear 30 -> 20,
              belly 20 -> 10; turret 30 kept (no source).
            - sIG 33 B: casemate sides 30 -> 50, deck 22 -> 25, belly 22 -> 15.
            - Grille M, Marder III M (one chassis): hull front 50 -> 15, glacis 10, belly 8; compartment
              walls 50 / 15 -> 10 outside, 0.1 inside; mud guards 4 [I]. The Marder III M model is usable
              (the earlier "no usable model" finding was wrong); split through marder_3m_body.inc.
            - Grille H (sdkfz138_1, no Gates of Hell file): Grille M figures brought over, front 50 -> 15,
              open top 0.1.
            - Marder III H (no Gates of Hell file): Panzer 38(t) G hull + Marder III M compartment:
              glacis 15 -> 12, roof 8, walls and mantlet 15 -> 10.
            - Wespe (2 defs): walls 20 -> 15, glacis 30 -> 20, belly 15 -> 8, cab 20 / 8, open top 0.1.
            Model edits, form b (side bytes): kblitz body1.vol; grille body1 and body5; marder_3m body10
            and body9.
            - Skipped: sdkfz303 is the Goliath (one box, nothing to split).
            - Left: engine volumes on their class value; Ostwind / Wirbelwind "mantlet" reads 0 (no
              source); sIG 33 B deck 25 also runs under the casemate; Grille / Marder III M cab roof
              shares the glacis slot; Marder III H side shield boxes stay 15; Kugelblitz def names a
              volume "turre" the model lacks.
            - The job's picks, kept unless the owner says otherwise: open tops 0.1 (as the owner's 72.5
              for Nashorn and Hummel); brought-over figures on Grille H, Marder III H, Kugelblitz; mud
              guards 4 [I] (body-tagged, so a hit there counts as a hull hit).
            RESULT ustd (back 16:02; checked by Claude: 15 defs CRLF, braces, 5 to 31 dated lines each,
            no apostrophes; no .mdl or .vol changed; records ustd.records.md, 175 lines; 30 before and
            30 after sheets). No folder was split before. Not run [T].
            - M10 (3 defs): nose 38 -> 44.1 (cast), glacis 51 -> 38.1, lower sides 19 -> 25.4, upper
              sides 25 -> 19.05, deck 223 -> 9.5, turret front 35 -> 57.15, turret top 19 -> 0.1,
              counterweights 43.3 (50 cast), layered mantlet line added.
            - M36 (2): nose 44.1, its upright faces 103.4 (107.8 cast); turret 32 / 127 -> 31.7 all
              round, top 0.1; bustle 127 -> 25.4.
            - M36B1 (m4a3_75/m36b1.def): volume blocks added: glacis 64 -> 63.5, sides 38.1, nose
              51 -> 44.3 (cast), turret 31.7, bustle 25.4, skirts 8 -> 5.
            - M18: hull 32 / 8 -> 12.7, floor 8, firewall 5 + 5, turret front 25.4, sides 12.7, top 0.1,
              mantlet 19 -> 25.4.
            - M7 (2): nose 64 -> 44.1, superstructure front 50.8, sides 38 -> 12.7, top 0.1.
            - M12 (2): nose 44.1, sides 19 -> 38.1, cab front 50.8, sponsons 25, engine 10.
            - M19: class areas set to 0 only, so its own values are read (hull 12.7, cover 25.4, turret
              13), all [I]; no Gates of Hell file.
            - Mine roller Sherman M4A3M (3): nose 64 -> 44.1, glacis 51 -> 50.8, roof 19.5, belly 25.4 /
              12.5, driver hoods 0 -> 32.3 / 44.1 / 15.9, shields 5.
            - Left: M10 belly (front 25.4 and rear 12.7 in one slot, 12.7 used); M36B1 nose (upright and
              curve in one slot, 44.3 used) and its engine bottom 19.5 (real 9.5); M4A3M firewall reads
              the belly 25.4, its hoods have no tags; M18 shields 10 (no figure); M12 mantlets and
              engine box; M7 unused shield blocks; engine boxes and gun barrels on all.
            - Asked as Set 74: 74.1 M10 upright nose faces 44.1 as built (Gates of Hell: flat 50.8) or
              103.4 as on the M36; 74.2 the 1942 M10 got the 43.3 counterweights (the real early M10
              had none): keep or take off.
            SET 74 ANSWERED, owner 2026-11-30: "74.1 a / 74.2 a".
            - 74.1 a: M10 upright nose faces stay 44.1 as built. No change.
            - 74.2 a: DONE in m10wolverine_42.def only: the counterweight volumes turret2 and turret3
              got {able {bullet 0} {blast 0} {throwing 0} {contact 0} {obstacle 0}}: shells, blasts and
              thrown things pass them (engine: eGameEntityVolume.cpp:79, eVolume.h:137). The turret
              rear behind them is the rear face of volume turret, 25.4. The model still shows the
              counterweights (one model for the three M10 defs; hiding them needs a model edit).
              Script E:/arsenal-tmp/wave18/splits/m10_42_cw.js. Not run [T].
            RESULT british (back about 15:55; checked by Claude: 24 files (23 defs, 1 inc) CRLF, braces,
            2 to 61 dated lines each, no apostrophes; no .mdl or .vol changed; records
            british.records.md, 634 lines; 46 before and 47 after sheet files). No folder was split
            before. Not run [T].
            - Churchill VII, Crocodile: nose 152 -> 139.7, driver plate 152.4, sides 95 -> 82.55 /
              57.15, pannier 95.25; turret cast 89.4 sides, 152.4 front, roof 20.
            - Churchill AVRE (Mk IV figures): front 152 -> 76.2 / 89, sides 50.8 / 63.5; turret
              152 -> 82.7 front, 69.2 sides; engine side 95 -> 63.5.
            - Churchill IV, IV 1942, V CS, IX hull, Kangaroo: driver plate 89, glacis 38, nose 76.2,
              sides 50.8 / 38.1; Mk IV turret 82.7 / 69.2; Mk IX turret with Mk VII figures [I];
              Kangaroo hull 152 -> 89 [I]. Mk IX and Kangaroo have no Gates of Hell file.
            - Comet: hull front 76 -> 76.2 upper / 63.5 nose, sides 43 -> 36.1 / 42.5 (cast); turret
              102 front, 63.5 sides.
            - Challenger: hull 64 -> 63.5, sides 51 -> 29; turret front 101 -> 102, sides 20 -> 63.
            - Crusader I, I CS, II: hull front 28 / 32 -> 20 / 34.3, sides 27 -> 14; turret 20 / 31.75;
              mantlet 20 -> 33.1 (cast). Crusader III: class 46 / 27 -> per plate 14 to 40.2, mantlet
              31.75 -> 50.8. Crusader AA I: turret 25 -> 6 (open shield). AA II: turret 49 -> 50.8,
              mantlet 20 -> 44.1.
            - Achilles (2 defs): cast nose 44.1, engine deck 223 -> 10, mantlet 57 -> 50.2, open top
              0.1. Archer: nose 60 -> 20, sides 15 -> 20, open top 0.1. Matilda I: front 60 -> 65,
              sides 30 -> 60, turret walls 60, roof 12.
            - Mantlet moved to the gun group on Churchill IV, IV 1942, V CS, IX, Crusader I, I CS, II,
              AA II, Achilles, Matilda I.
            - CORRECTED by Claude after the check: the job left the Achilles counterweights (turret2,
              turret3) on their old own 100 / 50, which came into force when the turret area went to
              0 (25 / 19 were read before). Now 43.3 on every outer slot: Gates of Hell
              achilles_mk2.ext:100-119, basket1 to basket4 50 cast, the same as on the M10. Script
              E:/arsenal-tmp/wave18/splits/achilles_cw.js.
            - Left: Churchill IV family: the 63.5 pannier wall has no volume (inside the track
              volume), the side reads 38.1; Challenger belly 10 shares the roof slot; no volume for
              the Crusader outer 14 side plates, the Comet hull MG mount 89, the Crusader III cast
              mantlet 88.9, the AVRE 178 plate; dead mantlet lines on Churchill VII inc, AVRE, Archer;
              Mk IX engine 40 (no source); Matilda I turret.vol side tags odd, set by geometry [I].
            RESULT leftover (back about 15:55; checked by Claude: 22 defs / incs CRLF, braces, 3 to 42 dated
            lines each, no apostrophes; 4 .mdl balanced, CRLF: su152 +1 box (body4), pz4e +3 (body3 to
            body5), stug3f8 +3 (body4 to body6), stug4g +4 (body4 to body7); ot34__body1.vol and
            su76 body.vol same size, 2 and 6 bytes changed; records leftover.records.md, 161 lines;
            22 after sheet files). Not run [T].
            - Engine boxes (all inner, 0 % exposed): Nashorn (inc + nashorn_ger2) and Hummel sides 20,
              front 10, rear 10, deck 10, belly 15 (was class 30 everywhere); Panzer IV E
              30 / 30 / 20 / 22 -> 10 / 10 / 20 / 30; SU-100 (2 defs) front 110 -> 10.
            - OT-34 (ot34_2.def): triangles 18, 19 of ot34__body1.vol bottom -> top (inner roof); body
              area 0, body1 45 / 40 / 0.1 / 20 and body2 40 / 45 / 16 / 16 from Gates of Hell t3476_42.
            - SU-152: new box body4 under the hull (front, sides, rear 60, belly 40, top 0.1); body1 and
              engine bottoms 40 / 30 -> 0.1.
            - SU-76M (2 defs + body.vol re-tag): glacis 25, both walls 15, lower nose 30.
            - 72.2 "correct to gates": M4A3 nose in m4a3_75, m4a3_zippo, m4a3c reads 44.1 on the three
              nose slots (cast 50.8 x 0.8679; Gates of Hell m4a3_75_late.ext:30-34); was 44.3 on the
              curves, 103.5 on the middle and front. m4a3_105 and m4a3m not touched.
            - 72.3 "yes": m4a1, m4a1_eng, m4a1_76w, m4a1_76w_eng hull lines "body1" -> "body" (the _eng
              defs use the same model and had the same fault). Figures unchanged.
            - 72.4, 72.5 "yes": nothing to change: the Firefly radio box already reads 44.3 / 56.4 in
              the three defs on m4a4_firefly.mdl (the tulip model has no radio box); Nashorn and
              Hummel open tops already read 0.1.
            - 72.6 "each layer": every bolted-on plate is a thin box over its face (back face 0.1),
              the base plate back on its own figure, every total as before: Panzer IV E driver plate
              60 -> 30 + box 30, superstructure sides 40 -> 20 + boxes 20 (flat crew wall only);
              StuG III F/8 nose 80 -> 50 + 2 boxes 30, casemate front 80 -> 50 + box 30; StuG IV G
              (2 defs) nose, lower nose slope, cab front, casemate front 80 -> 50 + 4 boxes 30.
            - Left: SU-152 cast nose band 85 has no volume, rear belly 30 shares a slot with 40;
              Panzer IV E angled front corners and the engine-bay length of the side walls now read
              20 (were 40), its hull sides got no bolted box [I]; StuG lower nose 50 + 30 kept only
              to hold the total, the real plate is thinner [I]; StuG IV casemate front box body7:
              the sheet shows the base face 0 % exposed (13 % before) [T].
            WAVE 18b CLOSED: 5 jobs, 83 defs and incs, 7 .vol side re-tags, 4 .mdl (11 new boxes).
            Usage after: weekly all models 93 %, Fable 78 % (15:58).
            Owner 2026-11-30 about 15:57: "build the shrapnel plan. Remove usage limit". 72.7 CLOSED: no
            stop line. 73.2 ANSWERED: shrapnel plan 2 is built (test range sub-mod).
            Asked as Set 75 (jobs' open points; Claude's pick first):
            75.1 Churchill IV family (5 defs): build the 63.5 pannier wall as a thin box: yes / no.
            75.2 Archer nose 20 as in Gates of Hell (was 60, the Valentine nose): keep 20 / back to 60.
            75.3 Crusader AA II turret 50.8 as in Gates of Hell (looks high for that turret): keep /
                 a lower figure.
            75.4 Challenger belly 10 shares the roof slot (reads 20): re-tag to the bottom slot: yes /
                 no.
            75.5 An engine box behind a hull plate counts that plate a second time (the way all
                 built tanks have it): keep / 0.1 on every engine box face.
            SHRAPNEL PLAN 2 BUILT (16:17, test range sub-mod only, copied to the game, not loaded by the
            running editor, not run [T]): build/shrapnel_v2.js, steps 1 and 2 of plan 11.6. Record:
            notes/robz-shrapnel-design.md 11.8. Rows N-59, T-66, T-67, L-20, L-21 below.
            WAVE 18c, armour split (3 jobs started 15:58: japan, italy, minor).
            RESULT italy (back 16:11; checked by Claude: 10 defs CRLF, braces, 17 to 49 dated lines each,
            no apostrophes; no .mdl or .vol changed; records italy.records.md, 111 lines). No folder was
            split before. Gates of Hell has no Italian vehicle: figures are the class figures moved onto
            the face they name, tagged [class]. Not run [T].
            - L3/35 and L3 cc (same .vol, slots turned): glacis, superstructure front, nose 10 -> 13,
              roofs 13 -> 6, one side 6 -> 10, engine deck 5 -> 6, inner floor and joints 0.1.
            - L3 Lf: inner joints 0.1; the hidden own 14 on body4 / body5 set to what was read (10).
            - P26/40 (turret slots turned): turret front 45 -> 60, roof 60 -> 20, rear 45 -> 40, sides
              40 / 20 -> 45; hull and engine floors 14 / 20 -> 0.1; layered mantlet line.
            - M11/39: turret roof 30 -> 7, superstructure floor 10 -> 0.1.
            - Semovente 149/40 and 90/53 (+ vets): gun platform top and bottom 20 -> 0.1, driver box
              floor 10 -> 0.1.
            - Semovente 75/18: nose 50 -> 30 [I], belly 15 -> 6 [I] (M13/40 type hull); casemate front
              50 kept, casemate floor 0.1.
            - Left: every figure unsourced; L3 lower hull holds belly 6 and lower nose 13 in one slot
              (6 used); L3 glacis side sliver reads 0.1; L3 MG mantlets read 0; M11/39 turret front
              wall reads 14 (class 30); engine boxes keep the plate figures.
            RESULT minor (back 16:15; checked by Claude: 15 defs CRLF, braces, 10 to 47 dated lines each,
            no apostrophes; no .mdl or .vol changed; records minor.records.md, 168 lines). No folder was
            split before. Gates of Hell: bt42.ext and t60_bm8_24.ext used; TACAM T-60 hull from t60.ext,
            TACAM R-2 hull from pz35t.ext; no Hungarian vehicle there ([I] web figures). Not run [T].
            - Turan I, I 1944, II (+ vet): Turan I hull sides 30 -> 25, hull rear 50 -> 25; joints
              22 -> 0.1; front 50 kept; mantlet tag added.
            - Turan III (+ vet): joints 22 / 20 -> 0.1 only (front 80, sides 30, rear 20 kept).
            - Zrinyi I, II: casemate roof 22 -> 13, joints 0.1; front 75, sides and rear 25 as own.
            - Toldi I (+ rocket): hull front, roof slot, turret front, mantlet 20 -> 13 (upper bound of
              7 to 13); joints 8 -> 0.1. Toldi IIa: joints 9 -> 0.1 only.
            - BT-42: sides 13 -> 15, glacis 10 -> 15, belly 10 -> 6, turret 20 -> 15 / 15 / 13, roof
              10, gun 15 -> 30.
            - BM-8-24: lower front and driver plate 35 -> 20, rear 25 -> 15, roof 15 -> 13, belly
              15 -> 10, launcher rails 15 -> 2.5.
            - TACAM T-60: sides 10 -> 15, roof 10 -> 13, engine deck 20 -> 10, engine rear 10 -> 15.
            - TACAM R-2: glacis 25 -> 16, roof 8 -> 12, rears 15 -> 16 or 12, open top 17 -> 0.1,
              tracks 20 -> 15.
            - Left: Nimrod not touched (28 all round, no source); Turan front 50 is 35 + 15 riveted
              (to be built as two layers, owner 72.6 "each layer"); Turan roof and belly 22, Zrinyi
              belly, Toldi deck, shields unsourced; BT-42 side "15 + 4" follows the open BT-7 point.
            Asked as Set 76 (jobs' open points; Claude's pick first):
            76.1 Tanks with no Gates of Hell file (8 Italian folders, m15_contraereo, Nimrod, Turan,
                 Zrinyi, Toldi): look up book figures and do a sourced pass: yes / keep as now.
            76.2 Semovente 75/18 nose 30 and belly 6 (taken from the M13/40 hull): keep / back to 50
                 and 15.
            76.3 L3 machine gun mantlets read 0 mm: give them the front plate figure (13 / 14) / leave.
            76.4 M11/39 turret front reads 14, the class figure says 30: re-tag the turret .vol / keep.
            76.5 Turan I 1944 turret sides 30 and engine rear 50: 25 as on the Turan I / keep.
            RESULT japan (back 16:21; checked by Claude: 18 defs CRLF, braces, 15 to 40 dated lines each,
            no apostrophes; no .mdl or .vol changed; records japan.records.md, 618 lines). No folder was
            split before. Gates of Hell has no Japanese vehicle. Every def carries an older own block
            (ported from another mod, "Godny" in the records) that the class areas hid. Rule used: class
            areas 0; a slot gets a real figure where one is sure [I], 0.1 on inner faces and open tops,
            the old own figure only where it is LOWER than what was read, else what was read before. So
            no unsourced figure rose. Not run [T].
            - Ha-Go: glacis 12 -> 9, engine wall 12 -> 10, deck and floors 9 -> 6. Ke-Nu: the same, and
              turret rear 12 -> 25, roof 8 -> 10.
            - Chi-Ha 57: sides 15 -> 20 lower / 25 upper, rear 7 -> 20, glacis 15 -> 12, roof 8 -> 10,
              turret rear 12 -> 25, cupola 25 -> 17.
            - Shinhoto 47 and 120: upper sides 20 -> 25, glacis 20 -> 12, turret roof slope 25 -> 10.
            - Ho-Ni I, II, III: lower side 25 -> 20, rear 7 or 12 -> 20, glacis 12; shield front 10 -> 25
              with top, rear, bottom 0.1 (I, II). Ho-Ro: side 20, rear 20, glacis 12, open top 0.1.
            - Chi-He: sides 30 -> 25 / 20, rear 8 -> 20, glacis 30 -> 12, belly 12 -> 9, turret sides
              45 -> 25, turret rear 12 -> 25, cupola 50 -> 25.
            - Chi-Nu, Ho-I: sides 30 -> 25 / 20, roof and belly 22 -> 12 / 9, glacis 12, turret sides
              and rear 25; Ho-I turret front 60 -> 50.
            - Chi-To (2): rear and glacis 35 -> 20, floors 20 -> 10, firewall 75 -> 10.
            - Chi-Ri (2), Ho-Ri, Ho-Ri I (paper designs): inner faces 0.1 and engine wall 10 only.
            - Left: SS-Ki (4 files) not touched; held back because they would read higher with no
              source: Chi-Ri front 100 (reads 75), Ho-Ri casemate front 180 (75), Ho-Ri I 150 (125),
              Chi-To cheeks 50 (35), roofs 30 (20), Ho-Ni and Ho-Ro roofs 12 (8), Chi-He upper rear 20
              (8); Ho-Ri mantlet 250 and Chi-Ri mantlet 100 as they were.
            WAVE 18c CLOSED: 3 jobs, 43 defs, no model edits. Usage after: weekly all models 94 %,
            Fable 79 % (16:24). Next in the queue: btr (52 folders), cannon (86), car (36).
            Set 76 goes on:
            76.6 Japanese tanks: put them into the sourced pass of 76.1; that also settles the figures
                 held back above: yes / keep as now.
            76.7 SS-Ki (4 files, uniform 25 / 10, no source): leave / split it too.
            WAVE 18d STARTED 16:30 (armoured cars and half-tracks, folder -vehicle/btr, 4 jobs): gercars
            (10 folders: 222, 223, 231, 234 family), gerhalf (18: 250 and 251 families, tractors),
            alliedcars (17: BA-11, BA-64, M3 half-track family, M8, M20, Humber, Daimler, Staghound,
            T-20, Universal Carrier), othercars (9: Lancia, AB 41, Csaba, Ha-To, Ho-Ha, Panhard, Type 93,
            folder x). Usage before: weekly all models 94 %, Fable 79 %. Queue after: cannon (86), car (36).
            OWNER 2026-11-30: "Use mace goh mod for another reference. War thunder wiki isn't the best but
            can give more info." Taken as the answer to 76.1 and 76.6 (sourced pass: yes) and as a source
            rule for all armour work from here on:
            - Source order for a plate figure: base game Gates of Hell [G]; then the MACE mod for Gates of
              Hell [M] for a vehicle the base game lacks; then the War Thunder wiki [W], a weaker source,
              only where the first two have nothing. [W] may replace an unsourced class figure, never a
              [G] or [M] figure (reading by Claude). Reference only, no file of MACE is copied.
            - MACE found: Workshop item 2905667604 of Gates of Hell (19 GB, vehicles in one 3.6 GB pak).
              Reader, file list and rule sheet: E:/arsenal-tmp/wave18/mace/ (mace_get.js, mace_list.txt,
              README.md). 1583 vehicle files only MACE has: all Japanese armour (535 files: Ha-Go, Ke-Nu,
              Chi-Ha family, Chi-He, Chi-Nu, Chi-To, Chi-Ri, Ho-I, Ho-Ni I to III, Ho-Ro, Ho-Ri, SS-Ki,
              Ho-Ha, Type 93), French (Panhard 178, B1 ter, D2), Swedish, some more German (Panhard in
              German use, 251/9, 251/21, Wanze, 221 with the 2.8 cm), a few US, Soviet, Finnish.
              No Italian and no Hungarian vehicle: those go to the War Thunder wiki [W].
            - The four wave 18d jobs were told while running (16:34).
            - SOURCED PASS over the wave 18c tanks started (3 jobs): japan2 (from MACE; also the figures
              held back and SS-Ki, 76.7), italy2 and hungary2 (from the War Thunder wiki, tagged [W];
              Turan front 35 + 15 as two layers).
              Rule sheet for the pass: E:/arsenal-tmp/wave18/splits/SOURCED.md. Usage before: weekly all
              models 95 %, Fable 80 % (16:33); week resets 2026-12-03 02:00 UTC. No stop line (owner).
            OWNER 2026-11-30, answers to Sets 73 and 75: "73.3 rarer, may have been resolved / 73.1 can be
            dropped / 75.2 yes / 75.2 if it's from goh do it / 75.3 lower / 75.4 yes / 75.5 keep".
            Read by Claude as: the first "75.2 yes" is 75.1 (the list had no 75.1 and two 75.2).
            - 73.1 dropped: the editor is not restarted by Claude. The canister and shrapnel builds in the
              game folder load the next time the owner starts the editor [T].
            - 73.3 rarer: was NOT resolved yet (L-18: the chance stopped at about 1.2 x). Built now, see
              N-60. L-18 closed by it.
            - 75.1 yes (Churchill IV family pannier wall as a thin box), 75.3 lower (Crusader AA II
              turret: a sourced lower figure, MACE or War Thunder wiki), 75.4 yes (Challenger belly
              re-tag): job british2 started 16:38, back 16:56 (13 files; checked by Claude: defs CRLF,
              braces, dated lines; the .mdl brace count equals the committed one; body.vol keeps 364
              bytes). Records: E:/arsenal-tmp/wave18/splits/british2.records.md. Not run [T].
              * 75.1 built: mk4 and mk4_42 (shared mkiv.mdl), Mk V CS, Mk IX, Kangaroo: two new thin
                boxes body4 / body5 on the body bone (2 x 107 x 14 units, 0.1 m thick, outer face on the
                pannier wall, x -2.80 to 2.55 m, z 0.70 to 1.40 m), 63.5 with the inner face 0.1. The
                sides read 63.5 outside, the hull side behind stays 38.1. Figures [G] churchill_mk4.ext
                and mk5.ext; Mk IX and Kangaroo take the Mk IV figures [I]; the box extents are sized
                from the model [I].
              * 75.2 nothing to change: Gates of Hell archer.ext gives the chassis front 20 (lines
                44-50 and 12); no plate in that file is above 20.
              * 75.3 NOT changed: no lower sourced figure exists. MACE has no Crusader; the War Thunder
                wiki page Crusader AA Mk II gives the turret 51 / 51 / 51, the same as Gates of Hell.
                Asked again as 77.10. (Crusader AA Mk I reads 6; its wiki page says 30 / 12 / 12: listed.)
              * 75.4 built: the two belly triangles of challenger_a30 body.vol moved from the top slot
                to the bottom slot; bottom 29 -> 10 in both defs, roof keeps 20. Left: the lower nose
                stays 63.5 with the front slot (Gates of Hell 25), no free slot.
            T-69  Churchill IV family from the side: a shot now crosses track 30, pannier wall 63.5 and
                  hull side 38.1. Check that side hits behave as three plates and that the new boxes do
                  not block the crew, the tracks or the damage picture.
            - 75.2: the Archer nose 20 is from the Gates of Hell archer.ext: stays 20; british2 proves the
              file and line.
            - 75.5 keep: the engine box keeps counting the hull plate. Closed.
            N-60  Canister fifth build (owner: "73.3 rarer"), test range sub-mod only, build/canister_v2.js:
                  past the range end a chance under 0.05 is kept in steps of 0.01 and every ring there
                  keeps at least 0.01, up to the last ring that touches 1.5 x the range end. 37 mm: rings
                  at 94.8 / 103.0 / 110.7 m with 0.02 / 0.01 / 0.01 (range end 78.3 m, end 117.5 m). 76 mm:
                  rings at 118.2 / 131.7 m with 0.02 / 0.01 (range end 95.0 m, end 142.5 m). Expected
                  kills per shot on the 76 mm lane: 11.1 inside the range end, 0.8 past it; farthest row
                  with a chance 140 m (was 110 m). Four new ring codes 0.000101-0.000104 with their bands
                  in the test copy of human.inc; alert robz_canister_ring_no_band now 0.0001-0.0001005.
                  Files changed: dummy.inc, human.inc (both CRLF, braces even); copied to the game 16:47.
                  shrapnel_v2.js was run again after it (canister_v2.js rewrites the ZiS-3 gun copy).
            T-68  Fine ring codes: the bands under 0.05 are 0.000001 apart (the others 0.000005). Check on
                  the 76 mm lane that kills past 110 m happen, are rare, and that neither
                  robz_canister_ring_no_band nor a wrong band shows in the log.
            WAVE 18d RESULTS (checked by Claude: CRLF, braces, dated lines, no apostrophes; .vol files
            keep their size; not run [T]). Armoured cars use a class macro with no areas, so the own
            figures of each def were already in force; the split is per-slot figures.
            - gercars (11 defs, 4 .vol re-tags, all [G]): 222 / 223 walls 8 -> 9, roof 8 -> 6, belly
              5 -> 4, turret 15 -> 10, open top 0.1. 234/1, /3, /4: roofs 18 / 13 -> inner 0.1, deck
              8 -> 5, belly 5 -> 8, rear 10 -> 14.5; 234/1 turret 14.5 -> 8. Puma: turret slots were
              turned (front read 10, roof 15): now front 30, walls 14.5, roof 8. np_234_3 / 4: one side
              wall read 30 and the nose 10: now walls 8, nose 30; the def volume body1 renamed body2
              (the lower hull read 0). np_231 6-Rad: the hull had no block and read 0: now 8 / 14.5 /
              5.5 from the Gates of Hell 8-Rad (version difference noted).
              Left: Puma and np_234_1 glacis 15 shares the 30 nose slot (needs a thin box); no volume
              for the Puma cast mantlet; np_234_3 / 4 open casemate top shares the deck slot.
            - gerhalf (13 folders, 1 .vol re-tag, [G] and [M]): np 251 family: every plate 15 -> sides
              and rear 8, nose 14.5, driver plate 10, deck 10, MG shield 15 -> 8; 251/9 gun shield
              20 -> 14.5 [M]; 251/17 shield 20 -> 10. 250 family: driver plate 14.5 -> 10, engine deck
              8 -> 6, open tops 0.1. Godny 250 / 251: belly 6 -> 8, deck 8 -> 6, driver plate 8 -> 10.
              Wanze: class areas 0, own figures front 20, sides 10, belly 5, launcher shields 10 -> 5
              [M]. Sd.Kfz. 8 flak: cab 8 -> 14.5, gun shield 25 -> 10.
              Left: sdkfz7, steyr_rso (soft), zgkw303f (held), sdkfz4 (no source), sdkfz7_2 (its
              body1.vol is not in the mod folder); np_8_flak soft parts and engine still 15 (Gates of
              Hell 5): to be lowered by rule ("Assume goh is right"), not done yet.
            - othercars (8 files, data only): Lancia 1ZM 15 -> 9 [I]; AB 41 turret sides and rear
              9 -> 8 [W]; Csaba 39M / 40M hull 10 -> 7 [W], front 13; Panhard gun 7 -> 20 [G]; Type 93
              roofs 6 -> 4, rear 8 -> 4, nose read 0.1 -> 8 [M]; Ho-Ha fronts 12 -> 8 [M]; Ha-To class
              areas 0, walls 12, deck 8 [M]. Folder x holds wreck models only: left.
            - alliedcars (back 16:55; 31 files: 28 defs, 3 incs; data only; checked by Claude: CRLF,
              braces, dated lines, no apostrophes, no doubled comments). [G] almost everywhere; T20 roof
              and deck 7 [I]. Half-tracks (M2, M3, M4, M5, M16, T19, T48 family): walls 6.35, windscreen
              and radiator armour 12.7, open tops and inner faces 0.1. M8 and M20: roof 6.35, sponson
              front 9.5. Staghound: turret front cast 38.6, new engine block, mantlet 25 (the Mk I had
              none). Humber hull 12 / 15 -> 10, roof 12 -> 8, floor 12 -> 4, turret front 15 -> 14.
              Daimler front 16 -> 14. BA-64, M3A1 to Gates of Hell figures. Carriers (T-20, Universal
              Carrier, Wasp, 3 inch gun carrier): class areas 0, tub 10, open tops 0.1.
              Left: BA-11 (no source, unchanged); np_t15 and np_t48 turret and gun 10 (no source);
              carrier body4 to body12 are named in the def but not in the model; mixed slots on the
              half-track cab front, carrier top, M8 / M20 roof. No sheets for 15 defs (L-22).
            WAVE 18d CLOSED 16:55: 4 jobs, 63 files, 5 .vol re-tags. Queue after: cannon (86), car (36).
            L-22  (also 15 Allied defs whose model name differs from the def name: the M2 / M4 / np_*
                  half-tracks and the defs that share the m3 inc; same message from mow_unit_armor.)
                  armorview draws no sheet for 12 defs ("No entity named ..."): the six np_sdkfz251_1
                  defs, np_sdkfz251_9, sdkfz251_1 _late, _late_single, _late_ss, _single and
                  ho-ha3mgun_single. Checked by text instead. Tool gap, to look at.
            SOURCED PASS RESULTS (checked by Claude as above; data only, no model edits; not run [T]).
            The War Thunder wiki gives automated reading only one line per vehicle (hull and turret
            front / side / rear): no roof, belly, mantlet or add-on plates. Its old pages with the full
            tables refuse automated reading (not worked around).
            - italy2 (8 defs, [W]): L3 fronts 13 -> 14, rears 10 -> 8; P26/40 turret front 60 -> 50,
              turret rear 40 -> 45; Semovente 75/18 hull rear 25 -> 27 (nose 30 and casemate 50
              confirmed); Semovente 90/53 hull front 40 -> 30, sides and rear 20 -> 25, platform sides
              20 -> 15; M11/39 confirmed (turret front 30 on the wiki, the model still reads 14).
              Semovente 149/40: no page, untouched.
            - hungary2 (6 defs, [W]): Turan I and II confirmed 50 / 25 / 25; the front as 35 + 15 is
              not confirmed, one plate of 50 stays. Turan I 1944 turret sides and rear 30 -> 25, engine
              box 30 / 30 / 50 -> 25 (76.5 closed by this). Turan III hull front 80 -> 75, sides
              30 -> 35, turret sides 30 -> 35. Toldi I and IIa hull rear 13 -> 9. Zrinyi confirmed.
              Nimrod: no page, 28 all round stays.
            - japan2 (back 16:54; 18 defs, data only, every figure [M] with the MACE file and line in
              the def comment; checked by Claude: CRLF, braces, dated lines, no apostrophes). MACE .ext
              figures taken as real mm. MACE files carry no geometry: a figure was set only where the
              role of the plate was clear.
              Ha-Go hull rear 6 -> 10, floors 6 -> 9. Ke-Nu the same, turret front 25 -> 32.
              Chi-Ha hull (Chi-Ha 57, Shinhoto, Ho-Ni I to III): lower side 20 -> 25, nose 25 -> 20,
              front deck 12 -> 25, belly 8 -> 12, roofs 10 -> 11, cupola 17 -> 25, mantlet 25 / 30 -> 35.
              Ho-Ni I / II shield front 25 -> 50, sides 10 -> 25. Ho-Ni III casemate rear 12 -> 25.
              Ho-Ro lower side 20 -> 25, nose 25 -> 20, superstructure front 25 -> 20, roof 8 -> 12.
              Chi-He / Chi-Nu / Ho-I upper side 20 -> 25, engine deck 10 -> 12; Chi-He upper rear 8 -> 20.
              Chi-To cheeks 35 -> 50, rear 20 -> 35, belly 10 -> 20, cupola 75 -> 68 (cast).
              Chi-Ri glacis 35 -> 20; front 75 and roofs 20 confirmed (the held-back 100 and 30 are not
              in MACE). Ho-Ri hull front 75 -> 120, casemate front 75 -> 200, lower side 55 -> 75;
              Ho-Ri I hull front 125 -> 120, casemate front 125 -> 200.
              Kept: mantlets with no MACE volume (Chi-Ri 100, Ho-Ri 250, Chi-To 75, Chi-He 50);
              Shinhoto turret front 25 (MACE 30 / 57 cannot be placed); open tops 0.1. Not taken as
              not plausible: MACE Chi-Ri belly 50, Ho-Ri inner sides 100.
              SS-Ki not split: MACE gives sides 8, front and rear 25, roof and floor 10, but two of its
              volumes hold every face on one slot: needs a .vol re-tag. Asked as 77.8.
            SOURCED PASS CLOSED for japan2, italy2, hungary2: 32 defs. Usage 16:50: weekly all models
            96 %, Fable 81 %.
            Set 76 after the pass: 76.1, 76.5, 76.6 closed. 76.2: nose 30 confirmed, belly 6 has no
            source and stays. 76.3 and 76.4 still open (the wiki says M11/39 turret front 30). 76.7 waits
            for japan2.
            N-61  OWNER 2026-11-30 17:03, asked about the open Set 76 / 77 questions: "The war thunder is
                  only a backup if you cant find historical sources or nothing in goh or mace. Does that
                  resolve any of these?" Source order now: [G] Gates of Hell, [M] MACE, [H] historical
                  sources on the real vehicle, [W] War Thunder wiki last. (Claude reading: [G] and [M]
                  stay ahead of [H], "Assume goh is right"; the owner has not ranked them.)
                  Job hist started 17:05 (brief E:/arsenal-tmp/wave18/splits/HIST.md): checks 77.1 to
                  77.5, 76.3, 76.4 and every [W] figure of italy2, hungary2, othercars against
                  historical sources; corrects the defs where a historical figure is clear; 77.10
                  report only. The running japan2 job was told the same for the Ho-Ri (77.7).
                  RESULT hist (back 17:22; 11 defs; checked by Claude: CRLF, braces, dated comments with
                  the quote, no apostrophes). Records: E:/arsenal-tmp/wave18/splits/hist.records.md.
                  Not run [T]. [H] = two references agree, [H1] = one.
                  * 77.2 RESOLVED: P26/40 turret front 50 -> 60 [H] (Wikipedia P26/40, OnWar).
                  * 77.1 report only: Turan III turret front 75 (English Wikipedia) or 80 (Hungarian
                    Wikipedia); hull rear: no figure. Unchanged (50 / 20).
                  * 77.3 not resolved: sources give ranges only (6 to 12 / 14 / 13.5 / 15), no face.
                    Sides stay 10; fronts 14 and rears 8 stay wiki only.
                  * 77.4 half: AB 41 hull front 15 confirmed [H1] (Wikipedia, Pignato 2004): the wiki 8
                    is NOT taken. Sides, rear, engine: no historical figure.
                  * 77.5 not resolved: Csaba 9 mm with no place named (Wikipedia) against 13 / 7 / 7
                    (a reference site that names no source). Stays 7.
                  * 76.3 not resolved: no figure for the L3 machine-gun mantlets. Stay 0.
                  * 76.4 not resolved: "turret armour 30" for the whole M11/39 turret, no face. No re-tag.
                  * 77.10 report: Crusader AA Mk II turret 30 front, 14 sides, 17 rear (Wikipedia,
                    Bingham 1969). The owner closed it at 51; asked again as 78.1.
                  * Other changes: Turan III hull sides and engine box sides 35 -> 25 [H1]; Semovente
                    75/18 hull rear 27 -> 25 [H]; Semovente 90/53 platform sides 15 -> 10 [H1];
                    Semovente 149/40 hull sides 20 -> 14 [H1]; M11/39 hull and superstructure rear
                    14 -> 8 [H1]; Nimrod hull sides 16 -> 10, rear 14 -> 7 [H1].
                  * Wiki only (no historical figure): L3 fronts 14 and rears 8; AB 41 turret sides and
                    rear 8; Turan III turret sides 35 and rear 25; Toldi hull rear 9; 90/53 hull rear 25.
                  * Refused automated reading, not worked around: three reference sites (HTTP 403).
            Q-92  Set 78, asked 2026-11-30 (from the hist job):
                  78.1 Crusader AA II turret: Gates of Hell 51 all round; a historical source says
                       30 / 14 / 17. Keep 51 / take 30 / 14 / 17.
                  78.2 Turan III turret front (now 50): 75 / 80 / keep. Hull front (now 75): keep / 80.
                  78.3 P26/40 turret rear: 45 (Wikipedia, now) / 40 (OnWar).
                  78.4 Csaba hull: 7 (now) / 9.
                  78.5 M11/39 turret: 30 on every face / 30 front, 14 sides and rear (re-tag) / as it is.
                  78.6 Semovente 75/18 casemate front: one 50 plate (now) / two layers 25 + 25 (OnWar).
                  78.7 Semovente 90/53 platform front: 20 (now) / 41 (OnWar).
                  78.8 Nimrod hull front: 20 (now) / 13 (sources say 10 to 13).
                  78.9 Turan I / II front: one 50 plate (now) / 35 + 15 / 30 + 20 (sources disagree).
                  78.10 Roofs and bellies with a historical figure, not changed: M11/39 roof and floor 6
                       (now 10), turret roof 6 (now 7); Turan belly 14 (now 22); 149/40 top 6 (now 10);
                       90/53 belly 6 (now 10): take them / leave.
                  OWNER 2026-11-30: "78.1 historical" and "do as you think best for the rest of the 78
                  set." Decisions by Claude: 78.1 turret 30 / 14 / 17; 78.2 Turan III turret front 75,
                  hull front stays 75 (this replaces the "keep" of 77.1 for the turret front if 77.1
                  meant the Turan; hull rear stays 20, SS-Ki engine rear stays 8); 78.3 keep 45; 78.4
                  keep 7; 78.5 front 30, sides and rear 14 [I for sides and rear]; 78.6 keep one plate;
                  78.7 keep 20; 78.8 Nimrod hull front 13; 78.9 keep one plate; 78.10 take the
                  historical roofs and bellies. Job set78 started 17:39 (brief
                  E:/arsenal-tmp/wave18/splits/SET78.md).
                  BUILT, back 17:50 (13 defs + 1 vol; checked by Claude: CRLF, braces, dated comments,
                  no apostrophes; turret.vol 468 bytes as before). Records:
                  E:/arsenal-tmp/wave18/splits/set78.records.md. Not run [T] -> T-73.
                  * 78.1 crusaderaa2.def turret front 30, sides 14, rear 17 [H1]; roof 20, floor 9 and
                    the cast mantlet 44.1 [G] stay (the mantlet now sits before a 30 plate).
                  * 78.2 turan3.def, turan3_vet.def turret front 50 -> 75 [H1].
                  * 78.5 M11/39: turret.vol re-tagged in place (6 side bytes; only m1139 reads it, the
                    wrecks have their own): front wall 30 [H1], sides, cheeks and rear 14 [I].
                  * 78.8 nimrod.def hull front 20 -> 13 [H1].
                  * 78.10 M11/39 turret roof 7 -> 6, belly, deck and roof 10 -> 6; six Turan defs
                    belly 22 -> 14; 149/40 (2 defs) deck and driver box roof 10 -> 6; 90/53 (2 defs)
                    belly 10 -> 6.
                  * Left: engine boxes read one figure top and bottom (Turan I 20, II and III 22,
                    149/40 and 90/53 20); M11/39 engine 25 on every face; Turan III turret rear still
                    reads 35 from the left slot (re-tag open).
            Q-91  Set 77, asked 2026-11-30:
                  77.1 Turan III turret front 50 and hull rear 20; the wiki says 75 and 35: take the
                       wiki front only / take both / keep.
                       OWNER 2026-11-30 17:14: "77.1 keep". Claude is NOT SURE which question is meant:
                       the answer came in the place of 77.11 (asked just before). Both are held as
                       "keep": the hist job was told 17:17 to report only for these two figures.
                       Asked back once.
                  77.2 P26/40 turret front now 50 from the wiki (was 60; the wiki line may mean the
                       plate, the mantlet stays 60): keep 50 / back to 60.
                  77.3 L3 side plates 10; the wiki says 14: keep 10 / 14.
                  77.4 AB 41 hull front 15, engine 10 / 15; the wiki says hull 8, engine 5: take the
                       wiki / keep.
                  77.5 Csaba hull now 7 from the wiki; histories say 9: keep 7 / 9.
                  77.6 Puma and 234/1 glacis (15, reads 30 with the nose): build it as a thin box of
                       its own, as on the Churchill: yes / no.
                       OWNER 2026-11-30 17:14: "77.6 yes". Job follow3 started 17:17 (re-tag if a slot
                       is free, else a thin box; shared files found first).
                       BUILT, back 17:27 (checked by Claude: defs CRLF, braces, dated comments with the
                       quote, no apostrophes; body.vol 936 bytes as before, 22 side bytes changed).
                       Re-tag, no model change: in body.vol the right side wall joined the left slot
                       (both walls 8) and the two glacis triangles took the freed right slot. Defs
                       sdkfz234.def, sdkfz234_ger2.def, np_sdkfz234_1.def: new {right 15} [G sdkfz234.ext:46
                       and sdkfz234_1.ext:35]; the nose and the driver plate stay 30. Nothing is summed.
                       The two vol files are byte-equal copies; no other def reads them; the wrecks have
                       their own copies, untouched. Not run [T] -> T-71.
                       Left: the glacis triangles were picked by angle and place [I]; the rear slot still
                       shares the 10 of the hull rear with the superstructure rear; no mantlet volume.
                  77.7 Ho-Ri casemate front now 200 from MACE (was read 75; the old own figure said
                       180 / 150): keep 200 / 180 and 150.
                       OWNER 2026-11-30: "77.7 suggest another source value". Nothing changed. The japan2
                       job was resumed 16:58 to look up other source figures (War Thunder wiki Ho-Ri
                       Production / Prototype, every MACE front volume). STAYS OPEN until the owner picks.
                       Job back 17:14, nothing changed. Candidates for the casemate front:
                       - [M] 200: MACE body3 front and barrel3 front (in force now). MACE hull front 120
                         (body1, body2). MACE body5 225 has no comment: read as the gun mantlet [I].
                       - [H1] 125: Takizawa (Ho-Ri page), "maximum armour", no plate named. A forum essay
                         on the Ho-Ri II gives 125 for the superstructure front, calculated, no document.
                       - [W] last backup: production page hull 120 / 75 / 35, turret 225; prototype page
                         hull 75 / 55 / 35, turret 150.
                       No source that could be read gives the Ho-Ri plate by plate (likely in Tomczyk,
                       Japanese Armor vol. 5, and Hara and Eimori 1978: not readable here).
                       Claude pick: 125 on both defs (the only figure that is not from a game).
                       OWNER 2026-11-30 17:14: "do whatever you think is best wit the hori". Decision:
                       casemate front 200 -> 125 [H1 Takizawa] on both defs, hull front 120 and the
                       mantlet stay. Job follow3 started 17:17.
                       BUILT, back 17:27: ho-ri.def (body4 front) and ho-ri_1.def (body5 front) 200 -> 125
                       [H1 Takizawa, "maximum armour 125", no plate named]. Hull front 120 and mantlet 250
                       as they were. CLOSED unless a plate-by-plate source turns up.
                  77.8 SS-Ki: re-tag its volumes so the MACE figures (sides 8, front and rear 25, roof
                       10) can be set: yes / leave it at 25 / 10 all round.
                       OWNER 2026-11-30: "77.8 yes". Handed to the resumed japan2 job 16:58 (folder ss-d).
                       BUILT, back 17:14 (checked by Claude: defs CRLF, braces, dated comments with the
                       quote, no apostrophes; the six .vol files count as binary in git). The model read
                       its volumes from the game; six re-tagged copies are now in the mod folder ss-d
                       (body, body1 to body4, engine; sizes unchanged 338 / 364 / 520 / 416 / 416 / 468;
                       every triangle tagged by its outward normal; the game files untouched). ss-d.def
                       and ss-ki_body.inc: area armour 25 / 15 -> 0, sides 8, fronts 25, superstructure and
                       sponson rears 25, roofs and floors 10, inner faces 0.1 [M ss_ki.ext]. Riveted hull:
                       no cast mark. Sheet before 15 / 20 / 25, after 8 / 10 / 25. Not run [T].
                       Left: the engine box rear reads 8 (MACE gives its engine volumes no rear line).
                       Asked as 77.11.
                  77.9 Ke-Nu turret front now 32 (its own MACE file); the same turret on the Chi-Ha
                       reads 25 from the Chi-Ha file: leave each on its own file / one figure.
                       OWNER 2026-11-30: "77.9 adjust both to 32". Handed to the resumed japan2 job 16:58
                       (chi-ha57 turret front 25 -> 32; the Shinhoto turret is another turret, untouched).
                       BUILT, back 17:14: chi-ha57.def turret front 25 -> 32 [M ke_nu.ext:87-93]. No other
                       def carries that turret. CLOSED.
                  77.10 Crusader AA II turret: owner said "75.3 lower", but Gates of Hell and the War
                       Thunder wiki both say 51 and no lower source was found: keep 50.8 / a figure
                       from the owner (unsourced candidates about 20 or about 14).
                       OWNER 2026-11-30: "77.10 51 then". CLOSED: the turret stays at 50.8 (2 inch, the
                       51 of both sources, rounded). No file change (Claude reading: 50.8 is that 51).
                  77.11 SS-Ki engine box rear reads 8 (the side figure): MACE names 25 only for the
                       superstructure and sponson rears: keep 8 / 25.
                       Read as answered by "77.1 keep" (see 77.1): the engine box rear stays 8.
            T-70  SS-Ki after the split: the tank loads with the six volume copies from the mod folder;
                  side hits read 8, front and rear 25, roof 10; no face left without a figure.
            T-71  Puma and 234/1 after the glacis re-tag: a hit on the sloped strip between the nose and
                  the driver plate reads 15, the nose and the driver plate 30, both side walls 8.
            N-58  Shrapnel plan 2 (plan only): notes/robz-shrapnel-design.md section 11. One way for flat
                  and lobbed fire: a stream of short-lived probes from the shell's tail, the probe that
                  lands with the shell gives the fall line, the ball cone is laid back along it.
            T-63  Fourth canister build in the game: no spin; are 6 cm balls seen; does the round cloud
                  read as a ball swarm; where do the robz_ring_kill_row lines put the kills.
            T-64  Emission radius 0 on the stock exe (mowas_2): the 0 / 0 guard is read in the AS64
                  source only. Sign of a fault: no rings at all.
            T-65  zis3.def line 98: volume "body1" names an empty bone, the engine leaves the volume
                  out. Not looked at yet (main mod data).
            L-18  The ring chance has steps of 0.05. With the taper the chance past the range end stops
                  at about 1.2 x the range end (76 mm: farthest lane row 110 m), not at 1.5 x. A rarer
                  chance out to 1.5 x needs finer ring codes in human.inc. Asked as Set 73.3.
                  CLOSED 2026-11-30 by N-60 (owner: "73.3 rarer").
            L-19  The ball cloud is round and has one size per carrier; the far cloud (76 mm: 11.9 m
                  across) appears around the muzzle at the shot. A model cannot grow in flight (L-13).
            N-59  Shrapnel plan 2, steps 1 and 2 built 2026-11-30 (owner: "build the shrapnel plan"), in
                  the test range sub-mod only: build/shrapnel_v2.js (run after canister_v2.js). The lane
                  ZiS-3 fires it with its shrapnel round; a slow lob round "bullet76 rus robz_shr_lob"
                  (20 in the gun) shows the steep case. The T-34 of the lane keeps stage 1. Step 3 (main
                  mod, eight rounds, new pack) waits for the owner's go.
            N-62  OWNER 2026-11-30 17:14: "Deploy the sharpnel test with the 122 and 76 indirect and
                  direct". Job shr3 started 17:17 (brief E:/arsenal-tmp/wave6/SHRAPNEL3.md): third
                  build, sub-mod only, build/shrapnel_v3.js after shrapnel_v2.js: 76 mm indirect, 122 mm
                  M-30 direct and indirect with a 122 mm shrapnel test round (the main mod has none),
                  target rows, alerts, design note 11.9. Claude checks it, then copies the sub-mod to
                  the game (the owner asked for the deploy).
                  The owner restarted the editor 17:11: it runs the canister fifth build and shrapnel
                  plan 2 (copied 16:47). The third build needs one more restart after the copy.
                  OWNER 17:20: "use whatever the historical large shrapnel rounds were that we added
                  and or discussed prior". Sent to the job: the 122 mm round is the Sh-460 of design
                  note 4.3 (478 balls, R 230 [R ww2data]); the Japanese 105 mm round of the main mod
                  goes on the range too if it fits beside the four cases.
                  BUILT (build/shrapnel_v3.js, shrapnel_lib.js; shrapnel_v2.js changed), design note
                  11.9. Checked by Claude: 22 game files differ from the game copy, all shrapnel, guns
                  or the mission; every canister file is byte-equal to the game copy (fifth build);
                  braces and CRLF fine. COPIED to the game 17:46 (loose). NEEDS AN EDITOR RESTART by the
                  owner. Not fired [T] -> T-72.
                  Why plan 2 never burst in the owner's test [V code, read by the job, two places
                  checked by Claude]: the tail's life timer calls an effect named "delete"
                  (eParticleGeneratorEntity.cpp:108-112) and the probe had no {on "delete"}; and
                  {on ground_hit} needs more than 2.5 m/s into the ground (eBodySimulator.cpp:470),
                  which a flat probe does not have. Fix in every probe: {on "delete"}, the burst on
                  {on grounded on} (first touch at any speed), a guard against a second burst (new
                  alert robz_shrapnel2_probe_second_burst). Only 2 probes: the shell flew 50 to
                  100 ms [I].
                  Five cases on the range (each gun has its crew at start):
                  - 76d  lane ZiS-3, gun mode, "bullet76 rus shrapnel", T-34 lane rows 20 to 185 m.
                  - 76i  ZiS-3 no. 2 at x -165 y -155, arty mode, 30 x "bullet76 rus robz_sh354 art",
                         10 rows 120 to 345 m, every 25 m.
                  - 122i M-30 no. 1 at x -200 y 70, howitzer mode, 20 x "bullet122 rus robz_sh460",
                         10 rows 150 to 375 m, every 25 m.
                  - 122d M-30 no. 2 at x -200 y 20, direct mode, the same round, 12 rows 20 to 185 m.
                  - 105d Type 91 at x -150 y -70, direct mode, 20 x "bullet105 jap shrapnel", 12 rows
                         20 to 185 m.
                  122 mm Sh-460: 478 balls [H1], cone half-angle 9 degrees [K], zone end 120 m (365
                  real m x 0.33) [I], burst point 16.5 m back [I]. 76 and 105 mm: cone of 11.8 (260
                  balls, 8 degrees); the 105 ball count is [I]. No burst nearer than 16.6 m (L-20).
                  The lob round stays until 76i and 122i were fired.
                  Owner decides after firing: 122 cone angle and zone, the burst distance for the
                  howitzers, the 105 ball count, when the lob round goes.
            T-72  Third shrapnel build: per shot one probe_landed or probe_contact line, then
                  pointer_spawn and ball_kill / ring_kill_row lines with lane, row and distance; the
                  alerts probe_not_deleted and probe_second_burst stay silent. Also: do the gun boxes
                  hold the added rounds; do the ZiS-3 in arty mode and the M-30 reach the far rows;
                  does a far sphere (radius up to 14.5 m) reach a man of the next lane.
            N-63  OWNER 17:19, after firing the fifth canister build (editor restarted 17:11): "cannister
                  rounds are still spinning and the fx bullets stop rendering after some distance in the
                  test that was deployed prior to this message". 17:24: "I think each canister needs to
                  have its subsegement despanws to be smaller relative to its whole size so one check
                  doesnt delete a ton of pieces".
                  Log of that test [V game.log]: 85 lines robz_ring_kill_row; rows 1 to 11 (20 to 95 m)
                  in every burst, rows 12 to 17 now and then, 13 kills on rows 18 to 23 (147 to 185 m,
                  past 1.5 x: which gun fired them is not known, the lane T-34 still fires stage 1
                  shrapnel through the same kill handler). Shrapnel plan 2: 2 probe_spawn lines and 2
                  alerts robz_shrapnel2_probe_not_deleted, no probe_landed: no burst (given to job shr3).
                  Read in the code by Claude: the ball cloud is the carrier's own model, so it turns
                  with the body and goes at once when the carrier is deleted (near carrier 0.43 s,
                  about 24 m). The push with emission radius 0 goes through the centre of mass
                  (eBodySimulator.cpp:381-401, CRigidBody.cpp:703-716): the turn is NOT explained by the
                  launch; a contact with the own gun or the ground is the candidate, not proven.
                  T-63 FAILED on spin (fourth build fix did not work).
                  PLAN, sixth build (brief E:/arsenal-tmp/wave6/CANLOOK.md), started after job shr3 is
                  back (one writer in the sub-mod at a time): the two carriers become invisible kill
                  logic; the look is single 6 cm balls emitted by the tail in the real cone, each with
                  its own speed and life, so they spread by themselves and vanish a few at a time.
            N-64  OWNER 2026-11-30: "we are trying to keep cannister not crazy computational expensive
                  so idk how you plan that." Then: "dont build anything with the canister, just think
                  hard about where we are and what we should be doing".
                  The single-ball plan of N-63 (200 bodies per shot) is WITHDRAWN. Nothing was started.
                  NO canister build until the owner says so.
                  Where the canister stands (Claude, 17:39):
                  - The study (robz-canister-study.md, design C) set 8 to 10 rings per shot and the
                    balls as a plain particle effect with no game cost. The test builds drifted: 23
                    rings in two layers = 43 blasts per shot, two carriers, and since the fourth build
                    122 or 200 ball meshes on each carrier. Each step answered one remark; nobody
                    re-counted the cost. The cost was never measured in the game (E-07 is [T]).
                  - Kill logic works on rows 1 to 11 [V log]. The kills at 147 to 185 m cannot be
                    pinned on the canister: the lane T-34 shrapnel uses the same handler and print.
                  - The spin cause is not proven. With sprite balls it does not matter.
                  - Read in the code by Claude [V code]: a plain particle Generator makes sprites, not
                    entities; each sprite has its own life and keeps flying after the tail and shell
                    are gone (eParticle.cpp Init / Destroy; eParticleGenerator.cpp:100-170); the cone
                    is filled with the disk law; cost per sprite per step is one add (eParticleMover
                    .cpp:65-131). Brief ready, NOT started: E:/arsenal-tmp/wave6/CANLOOK.md.
                  Proposed order, each step only on the owner's word (asked as Set 79):
                  1  Measure before building: a volley of 10 guns on the range, frame time read.
                  2  Cut the rings to a budget (about 12 to 15 blasts per shot: one layer per ring,
                     far rings every second or third step, stop soon after the range end).
                  3  Balls as sprites (no entity), two or three counts side by side on the range so
                     one editor restart answers the look question.
                  4  Tell the canister kills from the shrapnel kills in the test print.
                  5  Only then: 45 mm, the main mod, a new pack.
            N-65  OWNER 2026-11-30: "Keep canister as it is. Drop the balls but keep the dust fx. Then
                  think of a high level on how to implement canister in the engine code efficiently to
                  where it works and looks good without deploying it. Think deep on that. As well as a
                  way to test and verify the looks, functionality, and performance impact yourself."
                  Set 79 is answered by this: no cost test, no ring cut, no sprite balls for now.
                  BUILT, sixth canister build (build/canister_v2.js, SHOW_BALLS false, RING_LOOK true),
                  copied to the game 17:51, NEEDS AN EDITOR RESTART (the same one as the shrapnel build):
                  - the four carriers carry no ball meshes: bare bone basis (/properties/piece.ext), as
                    in the second build. The four cloud .mdl files stay in the sub-mod, unused (deleting
                    them needs the owner's yes).
                  - the dust was OFF since the third build (RING_LOOK false). It is on again: each ring
                    spawns its dirt-kick effect (43 spawn lines in dummy.inc, 37 and 76 mm together).
                  - checked: the 415 blastwave lines of dummy.inc are unchanged (times, radii, codes);
                    4 comment lines changed; second build run changes nothing; all 7 effect files
                    named exist; script lint 8 findings as before.
                  Engine design and self-test plan: notes/robz-as64-engine-ideas.md, section
                  "Canister in the engine". No engine code written (owner rule).
            T-73  Set 78 in the game: the 13 defs load, log clean; M11/39 turret front 30, sides and
                  rear 14; Crusader AA II turret sides 14; Turan III turret front 75; Turan bellies 14;
                  Nimrod front 13; 149/40 deck and 90/53 belly 6.
            T-74  Canister sixth build: no balls seen; dirt kicks at every ring along the shot; kills as
                  in the fifth build.
            N-66  Engine canister design WRITTEN 2026-11-30 (robz-as64-engine-ideas.md, idea 17 and section
                  "Canister in the engine", C1 to C7). In short: one cone query per shot, a drawn ball
                  count per target, each counted ball flown as a normal bullet, 8 to 12 background balls,
                  picture-only strikes; about 15 to 50 bullets per shot against 43 blasts. Test plan in
                  four stages (A offline mathematics, B function in the game from the log, C performance
                  by a quant timer and wall clock, D looks by screenshots at fixed times).
                  Not built, not run. Open for the owner: run stage A (node only, no engine work)? Measure
                  today's ring cost by wall clock (needs the yes to start a game)?
            N-67  OWNER 2026-11-30: "How could we do all the real abll count without engine changes
                  without lagging the game?" Answer given (nothing built):
                  - Flying every real ball as a thing that can hit is not possible in data. Data has
                    three ways to throw something: a gun fires at most ONE bullet per update
                    (eWeaponShooterBullet.cpp:91 and :211 [V code]), so a burst of 122 takes seconds, not
                    one moment; the entity generator throws physics objects (tested, withdrawn: cost,
                    they pass through men); plain particles are free but hit nothing.
                  - So the real count is split: in the NUMBERS (each ring's kill chance already stands
                    for the real expected hits, study 12.4) and in the PICTURE (one plain particle
                    effect with the true count, 549 / 137 / 122 sprites; brief
                    E:/arsenal-tmp/wave6/CANLOOK.md, not started).
                  - Lag: the cost is the 43 blasts per 76 mm shot, never measured. Proposed: measure
                    once, then merge rings toward the study's 8 to 10 if it shows.
            N-68  OWNER 2026-11-30: "Can't we just use this trailing effect that we already have for the
                  real balls?" then "Okay do the sprites. Would there be a way to precalculate where they
                  would hit cheaply to spawn fx?"
                  BUILT, seventh canister build (build/canister_v2.js, SPRITES, SPR, RING_DUST), copied
                  to the game 18:17, NEEDS AN EDITOR RESTART. Not run [T] -> T-75.
                  - The shell tail (canister_tail_37 / _76.def) throws the real ball count as sprite
                    particles besides the two carriers: 122 (37 mm), 549 (76 mm). No entity, no script,
                    no damage. Five lobes side by side make the flat pattern: 37 mm lobes of 2.0 deg
                    half-angle at -4, -2, 0, 2, 4 deg; 76 mm 2.65 deg at -5.3 to 5.3 deg. Speed
                    150 +- 15 m/s, air drag 2 s as the carriers, gravity 9.81, life up to the time the
                    fastest ball needs to the pattern end (37: 0.44-0.88 s, 76: 0.57-1.13 s).
                  - Answer to the precalculation question [V code]: none is needed. Each sprite looks
                    up the ground height under it every step (eParticleMover.cpp:67-108), stops on
                    contact and turns into its own dust puff there (stage collided, flag
                    killparticle, eParticleVisualizer.cpp:73-86). The ball is drawn as a streak along
                    its flight (flag trace, eParticleManager.cpp:844). Terrain and water only: a
                    sprite does not see walls, vehicles or men. The key {objects} would take the height
                    from the sight grid instead (walls, houses [I]); not used, not tried.
                  - FOUND AND FIXED: the ring dirt kicks were 20 times too tight. The emit radius is in
                    engine units, 20 per metre (eParticleGenerator.cpp:118-133, :226), and the ten
                    canister_balls_<class>.def files had it in metres: all dust of a 9 m ring sat within
                    0.45 m. Now in units.
                  - Ring dirt kicks are OFF on the 37 mm (so the sprite puffs are seen alone) and ON on
                    the 76 mm (owner's "keep the dust fx"); one switch per calibre.
                  - Checked: second build run changes nothing; 13 files changed (2 tails, 10 dust
                    files, dummy.inc); the 415 blastwave lines are unchanged; braces and CRLF fine;
                    275 of 275 files equal in the game copy.
                  - CORRECTION: per shot the 76 mm has 20 rings and 36 blasts, the 37 mm 23 rings and
                    41 blasts (build log). "43 blasts per 76 mm shot" in N-64 to N-67 was the ring count
                    of both calibres together.
                  - Guesses to tune after firing [T]: streak sprite ($/particle/rock) and its size, puff
                    sprite and size, whether the first-step jitter strings the balls out ahead of the
                    muzzle (the generator moves each start point by its speed plus the owner's speed x a
                    random part of one step), whether a low particle setting thins the cloud.
            T-75  Canister seventh build: 37 mm: a flat fan of streaks from the muzzle, dust puffs where
                  the lower balls land (about 25 to 70 m), no ring dust. 76 mm: the same plus ring dirt
                  kicks spread over each ring. Log clean (no unknown key in canister_tail_*.def). Kills
                  as in the fifth build.
            N-69  OWNER 2026-11-30: "check the last hit in the log, canister still killing from far away",
                  then "stop the sharpnel run because cannister is now broken", "doing nothing at short
                  range". Also asked, NOT built (stopped by the owner): "Make sure you update the shrapnel
                  shells as well and add blood effects from the hits on soldier and other relevant fx
                  hit". Blood plan when it is wanted again: in human.inc canister_kill (rings and shrapnel
                  balls both end there), before the damage, {if not dead}: bloodspark_small03, blood_hit,
                  1 in 5 head_splat, 15 in 100 helmet off, as a rifle strike in process_bullet_hit.
                  WRONG TURN BY CLAUDE, UNDONE: from the code (eParticleGeneratorEntity.cpp:123 push =
                  mass x speed / 0.05; eEntityAPI.cpp:254 x 0.02; CRigidBody.cpp:951-954 speed += push /
                  mass) Claude read 1 of an entity generator {speed} as 20 m/s and divided the carrier,
                  probe and fuze tail speeds by 20 (copied to the game 18:41). The owner's test showed
                  the opposite: nothing at short range, and each shot's kills came from the middle
                  outward (rows 10,10,10,12,11,11,10,11,12,09,13; rows 04,04,07,07,05,08,03) = a carrier
                  that hardly moves. In the builds before, kills ran outward in flight order (02,01,02,
                  03,04,06,08 ...). So in the game 1 of {speed} is about 1 m/s, as first modelled; the
                  factor 20 of the code reading is cancelled somewhere not found (the body mass is the
                  open suspect) [T beats code reading]. Everything restored from the backup
                  E:/arsenal-tmp/wave6/subbak_181 (build scripts and resource) and copied to the game
                  18:46: the test range is the seventh build again, 275 of 275 files equal. The wrong
                  scripts are kept in E:/arsenal-tmp/wave6/wrong_181 for reference only.
                  SECOND SLIP, also undone by the same restore: canister_test.js and fuze_test.js were
                  rerun; they are older than the F-long handler, the grid include and the 2026-11-29 tail
                  fixes and wrote those away. RULE: never rerun those two; the chain is canister_v2,
                  lane76, shrapnel_v2, shrapnel_v3.
                  WHAT THE LOGS DO SHOW (18:26 and 18:44 to 18:46, 76 mm lane, 5 men per row):
                  - the place where a shot's pattern BEGINS changes from shot to shot: at the muzzle
                    (rows 01-12), near 30 m (rows 03-20), near 165 m (rows 21-23 only, with 64 men alive
                    nearer), near 95 m, near 65 m; in the slow build near 0, 50, 95, 120 m.
                  - so the far kills are a pattern that starts far out, not chances that are too high.
                    The chance cuts of the fourth and fifth build could not help.
                  - NOT FOUND: why the start moves. Read and ruled out: the tail is made when the shell
                    starts (eBullet.cpp:330-346), its generator ticks every game step (eParticleView.cpp:
                    151-176), no start delay in the generator. Open suspects [I]: the start is the aim
                    point, not the muzzle (carriers born or stopped where the shell ends); the game speed
                    (the 18:44 run was at about 3.3 x: 33 s of game per 10 s); the camera.
                  - a single robz_shrapnel2_ball_kill line appears inside canister bursts (twice): most
                    likely a man in the 1 cm falloff edge of a ring whose energy drops into the shrapnel
                    band [I]. Harmless, one extra roll.
                  Also read [V code], kept for later: outside multiplayer one game step is one picture
                  long, not 50 ms (base/eMainThread.cpp:233-252); a flying "grenade" body that crosses
                  an object it collides with is put back in front of it without an event
                  (eBodySimulator.cpp:249-281); a body is held to 250 m/s (eRigidBody.cpp:47-54).
            Q-93  Set 84, asked 2026-11-30:
                  84.1 Where does the fan of ball streaks begin on a shot that kills far: at the muzzle,
                       or out in the field near the target? (The streaks come from the same tail at the
                       same moment as the carriers.)
                  84.2 Were the shots that began far aimed at far men, and was the game speed changed
                       while firing?
                  84.3 Build a marker so the log shows where each carrier is born (one harmless ring at
                       birth that makes the lane men in it print their row)? Claude: yes.
                  84.4 Blood on ring and ball kills: build it now on the restored build? Claude: yes,
                       it does not touch the flight.
            T-76  After a mission reload the test range must behave as at 18:26 again (kills start
                  near the muzzle on a shot aimed short). If not, say so: then the restore failed.
                  (Overtaken by N-70: the ninth build went in at 19:03 before a test of the restore.)
            N-70  OWNER 2026-11-30, after Set 84: "hard stop them at 1.5x range. Then keep working on the
                  armor updates". Set 84 itself not answered.
                  BUILT, ninth canister build, test range only (build/canister_v2.js section 5c), copied
                  to the game 19:03, 275 of 275 files equal. Not run [T] -> T-77.
                  - The pattern already ends at 1.5 x range by design (last ring 142.5 m on the 76 mm,
                    117.5 m on the 37 mm). It ended past that because it BEGAN up to 165 m out (N-69).
                  - The carriers are born where the shell is when its tail effect first runs. Read in
                    the code [V code]: the tail is shown at launch (eBullet.cpp:339-346), nothing shows it
                    again later (only explicit calls raise the show change, eView.h:87-93, :187), the
                    entity generator emits on its first tick when its wait counter is zero
                    (eParticleGeneratorEntity.cpp:60-65; the counter is zeroed in AS64, eTime.h:124, and is
                    never set by Restart or CopyInstance). So in the code as read there is no wait, yet
                    the game shows one of up to about 1.1 s. NOT explained. An emitter that stands
                    still (every stock use) would never show it.
                  - So the shell now crawls: canister block of 37mm_m3 and 76mm_f34: {speed 5} (was 150)
                    and {gravity 0.001667} (was 1.5 from the range macro; 1.5 x (5 / 150) squared keeps
                    the same flight line, so the gun should aim as before). The same wait now puts the
                    carriers at most about 5 m out. Two files changed, nothing else (rings, chances,
                    carrier speeds, sprites untouched). Backup of the state before:
                    E:/arsenal-tmp/wave6/subbak_182 (the 18:17 seventh build).
                  - Side effects to watch [T]: the harmless, unseen shell takes about 20 s to cross the
                    range; the gunner leads moving men by the flight time, so aim at moving targets may
                    be off; a wait longer than 1.1 s (earlier a dud, the shell had landed) now gives a
                    late pattern from near the muzzle instead.
                  - If the pattern still begins far out, the wait is not the cause and the carriers
                    themselves jump: then the next step is the marker of 84.3.
            T-77  Canister ninth build (reload the mission): every shot's kills begin in rows 01 to 03 and
                  run outward; no ring kill print past row 17 (142.5 m) on the 76 mm lane, whatever the
                  aim point, camera or game speed. The gun still aims at the men it is told to hit.
            WAVE 19 STARTED 19:05 (armour split, guns and soft vehicles; Opus 5.5 medium, 10 jobs; brief
                  E:/arsenal-tmp/wave19/splits/BRIEF19.md; records <group>.records.md beside it).
                  Usage before: weekly all models 100 %, Fable 87 % (no stop line).
                  cannon: gerguns (18 folders), gerflak (9), sovguns (15), usguns (10), ukguns (13),
                  italhunguns (13), japguns (9). car: axiscars (20), alliedsoft (15). follow4: Sd.Kfz. 8
                  flak soft parts 15 -> 5, Turan III turret rear re-tag, Puma mantlet volume.
                  Rule for these: source order G, M, H, W; a part with no source stays and is listed;
                  soft vehicles take the Gates of Hell figure of the same vehicle or family only.
                  ALL 10 JOBS STOPPED on the weekly limit within minutes (2026-11-30); no game file was
                  changed. RESUMED 2026-12-03 15:17 after the reset (weekly 0 %), same jobs, same brief.
                  OWNER 2026-12-03: "Why is our lethal blast radius seems so much smaller to some things I
                  read online?" Answered from the blast spec (5.1, 12.2): online figures are mostly the
                  casualty or danger radius of fragments; the mod kill ring follows the measured lethal
                  area (105 mm 12.6 m, 155 mm 18 m, M67 5 m) and distances past 45 m are scaled 1 to 6.
                  RESULT italhunguns (back 2026-12-03, checked by Claude: CRLF, dated lines, own folders
                  only): Resita shield 4 -> 6 [H] (two 6 mm plates, 20 mm gap), Solothurn mount body
                  10 -> 6 [M], Cannone 75/27 shield 4 confirmed [H1]. No source: both 20 mm AA guns, 149/40,
                  210, 90/53, Skoda mountain gun, 44M launcher, Brixia, two MG stands.
                  Set 85, OWNER 2026-12-03: "85.1 use actual" (no Gates of Hell class value on gun bodies
                  and stands without a source: real part figures only, else unchanged and listed; holds
                  for every gun job); "85.2 double" (Resita: second thin plate per shield face, model
                  edit, sent back to the job); "85.3 yes" (remove the dead shield_front line in
                  cannone9053.def, sent back to the job).
                  Started 2026-12-03: blast knock down job, test range only (E:/arsenal-tmp/wave20/knock,
                  build/knockdown_v1.js), owner: "Integrate the knock down chance from blast we factored
                  in. It can become a universal knock down, specific or both. Also see if percentage of
                  variable health current health vs max can be used to cause knock down."
                  RESULT follow4 (2026-12-03, files checked by Claude: CRLF, dated comments, no
                  apostrophes, vol sizes unchanged; not run in the game [T]):
                  - np_sdkfz8_flak: engine bonnet 15 -> 5 [G]; frame "body" and rear platform "body2"
                    15 -> 14.5 [G] (Gates of Hell gives 5 only for the bonnet, not these two).
                  - Turan III and veteran: turret rear wall re-tagged left -> rear in turret1.vol and
                    turret2.vol; reads rear 25, sides 35, front 75. No def figure changed.
                  - Puma (sdkfz234, sdkfz234_ger2, gun.vol): mantlet done by re-tag instead of a thin
                    box (the cast shape is already in gun.vol; a box would add in series): cone and
                    collar 10 -> 40.3, nose face 10 -> 80.6 [G cast factor 0.8063], inner back 0.1,
                    barrel stays 10. Triangle split picked by normal and place [I].
                  - Puma rear slot item closed: Gates of Hell hull rear is 10, same as ours.
                  GUN JOBS AND 85.1 (2026-12-03 15:33): usguns, ukguns and japguns came back having put
                  the Gates of Hell (or MACE) CLASS carriage figure 6 / 8 on body and top carriage
                  volumes. Owner 85.1 "use actual" rules that out. Sent back to undo that part only
                  (body, top carriage, trails, legs back to the before values); per-gun shield and
                  barrel figures stay. The same rule went to gerflak, sovguns and gerguns. gerguns had
                  ended with no records and no changed def: restarted.
                  Kept for now, owner to rule (Set 86): wheels 14 or 10 -> 0.5 (Gates of Hell wheel
                  macro, also a class figure) and barrels 7 -> 15 to 30 (per-gun Gates of Hell figure;
                  there the barrel is no obstacle, here it is a solid volume).
                  RESULT italhunguns follow-up (2026-12-03 15:35, files checked by Claude; not run [T]):
                  - 85.2 "double": resita.mdl (read by resita.def and elite_resita.def) got three thin
                    boxes shieldb, shield1b, shield2b on bone shield, each 0.12 units (6 mm) thick,
                    0.86 units behind its front plate (the 20 mm gap); both defs give them 6 mm.
                    A front hit now meets 6 then 6.
                  - 85.3 "yes": the dead volume "shield_front" block in cannone9053.def is one
                    comment line now. Backup of the state before: italhunguns/orig2.
                  RESULT axiscars (2026-12-03, files checked by Claude: CRLF, no apostrophes; not run [T]):
                  - car/np_sdkfz251_1 is an armoured Sd.Kfz. 251 with the same vol files as the btr
                    copy: the wave 18 figures were carried over line for line [G] (hull 15 -> sides and
                    rear 8, nose 14.5, driver plate 10, MG shield 15 -> 8). armorview refused these
                    six defs (gap L-22): checked by text only.
                  - car/moto/moto.inc: body and engine 1 -> 1.5 [G]; all six motorcycles share it.
                  - Unchanged, reference exists (owner, Set 86): Opel Blitz group, Kfz. 15, Kuebelwagen,
                    Schwimmwagen read body 4, engine 6 from properties/car.ext (owner answer 59.1 b);
                    Gates of Hell gives 1.5 to 2.
                  - Unchanged, no reference: Italian, Hungarian and Japanese trucks, the gun truck
                    shields and turrets (3ro, fiataa35, isuzutx40_aa: 10 to 15), np_sdkfz8 tractor.
                  RESULT gerflak (2026-12-03 15:36, 11 files, checked by Claude: CRLF, comments, own
                  folders; not run [T]). The class macro line is written out as an armor block so the
                  barrel and the top carriage can differ; thresholds and durability unchanged.
                  - 2 cm Flak 38 (3 defs): barrel 7 -> 15, shield 4 -> 4.5, wheels 14 -> 0.5 [G].
                  - Flakvierling 38 (2): shield 4 -> 5, wheels 14 -> 0.5 [G]; no barrel volume.
                  - 3.7 cm Flak 36 (2): barrel 7 -> 20, wheels 14 -> 0.5 [G]; no shield volume.
                  - 8.8 cm (flak18, flak18a, flak36a_vet, flak36a_body.inc): barrel 7 -> 30, flak18
                    shield 4 -> 10, flak36a shield 10 kept, wheels 14 -> 0.5 [G].
                  - 85.1 applied by the job itself: top carriage 7 and carriage 10 unchanged, listed.
                  - Unchanged: MG stands (body 3, owner 59.6 a); mg34_tower shield (no source).
                  - 10 of 12 after sheets were not redrawn after the take-back (armorview needs about
                    2 min per def); the def text is checked instead.
            Q-94  Set 86, asked 2026-12-03, OWNER ANSWERS the same day:
                  86.1 gun wheels 0.5 mm: "yes, some tires were puncture resistant, which I assume is
                       what that represents". Kept.
                  86.2 barrels 15 to 30 mm from each gun in Gates of Hell: "keep".
                  86.3 np_sdkfz8_flak frame and platform 14.5: "keep".
                  86.4 Type 96 150 mm shield: "4" (MACE figure, was 10).
                  86.5 Type 89 15 cm shield 8 mm [M] on the GPF model: "give it". Sent to the usguns
                       job: thin box, the GPF itself must not gain a shield; no visible plate mesh.
                  86.6 German trucks and cars, body 4 / engine 6 (car.ext, 59.1 b) against Gates of
                       Hell 1.5 to 2: "give accurate numbers where possible and ask about unknowns".
                       Sent to axiscars (apply [G] per def, car.ext untouched) and alliedsoft.
                  RESULT japguns (2026-12-03 15:38, 5 defs, checked by Claude: CRLF, comments, own
                  folders; not run [T]). All figures [M] (Gates of Hell has no Japanese guns). The
                  class macro is written out; gun area 0 so barrel and cradle read their own value.
                  - Type 90 75 mm, Type 91 105 mm: barrel 7 -> 30, shield 4 confirmed, wheels 14 -> 10.
                  - Type 96 150 mm: barrel 7 -> 30, shield 10 -> 4 (owner 86.4 "4"), wheels 14 -> 10.
                  - Type 2 20 mm and its stand (figures of the Type 98 AA, same family): barrel
                    7 -> 20; tyres 14 -> 0.5 on the wheeled one. No shield volume in the models.
                  - 85.1 applied: bodies back to 10 or 5, trails back to 0; type4_200mm (2 defs) and
                    type_97_150mm are byte-equal to before again.
                  - No reference at all: type41_mountaingun, type4_75mm (2 defs).
                  - Seen, not changed: trails (standl, standr) read 0 on t90, t91, type96, type4_75mm
                    and the t90 mount reads 0, because properties/cannon_armor.ext has no stand area.
                  - To check in game.log [T]: the written-out block with gun area 0 loads cleanly.
            N-71  BLAST KNOCK DOWN v1, test range only (2026-12-03, build/knockdown_v1.js, run AFTER the
                  chain canister_v2, lane76, shrapnel_v2, shrapnel_v3; only human.inc changes; backup
                  E:/arsenal-tmp/wave20/knock/orig). Owner: "Integrate the knock down chance from blast we
                  factored in. It can become a universal knock down, specific or both. Also see if
                  percentage of variable health current health vs max can be used to cause knock down."
                  Checked by Claude: second run changes nothing, diff against the backup is human.inc
                  only. Not run in the game [T] -> T-78. Copied to the game 15:39.
                  - Universal: a man spared by the kill roll rolls once per burst by how far he is
                    between the sure-kill core and the end of the chance zone (x): 0.80, 0.60, 0.45,
                    0.30, 0.20, 0.10 in steps of 0.05 up to x 0.30; lying: half. 76 mm about 4.4 to
                    7.2 m, 105 mm about 7.5 to 11.8 m (Q-86 figures: 4 and 8.5 m).
                  - Specific: hand grenades none (their Q-86 reach lies inside the kill core). Shells
                    of 150 mm and up: a man spared farther out who is still reached by a strong layer
                    rolls 0.50 or 0.30 (152 mm to about 18 m, 203 mm to about 26 m).
                  - Health: no script condition reads health [V code eIA_If.cpp]. Used instead: a
                    probe {health_damage_count 40} whose killed slot runs at 40 HP or less, then -40
                    gives it back. Read by Claude [V code]: SetHealth does not kill by itself
                    (eActorVitality.cpp:340-352), death comes only from the killed slot, which here is
                    our own event (eIA_Actor.cpp:189-245). A man at 40 HP or less gets a failed roll
                    once more. This is an absolute figure, not a percent (base man 100 HP). Side
                    effect: his morale drops for about 10 s, the firer gains morale.
                  - Down = the existing knock_down handler, 9 to 15 s, weapon kept.
                  - Weak points: small rounds overstated (37 mm to about 3.4 m, Q-86 0.6 m; the handler
                    cannot tell the round); the Q-86 figures are [I], no source check; the heavy rule
                    needs the weak layer to arrive before the strong one in the same tick [I];
                    build/blast_f/fcheck.js compares a brace count and would now report a difference.
            T-78  Knock down v1 (reload the mission): 76 / 105 mm HE near men: ROBZ-TEST robz_knockdown
                  lines, men down at about 4 to 12 m and up again after 9 to 15 s; 152 / 203 mm: heavy
                  lines out to about 18 / 26 m; hand grenades: no lines; no ROBZ-ALERT robz_kd_ line.
                  RESULT usguns (2026-12-03 15:41, 17 defs in 9 folders, checked by Claude: CRLF,
                  comments, own folders; not run [T]). One armor block after the class macro line in
                  each def (settings of the same name merge, DMG-23). All [G] unless marked.
                  body / top carriage unchanged everywhere (10 / 7, owner 85.1).
                  - 155gpf: barrel 7 -> 30, steel wheels 14 -> 10.
                  - type_89 [M]: barrel 7 -> 30, wheels 14 -> 0.5.
                  - 155mm_mle1917: barrel 30, shield 10 -> 4, steel wheels 10.
                  - longtom_155mm, m115 (and vet): barrel 30, wheels 0.5.
                  - m114 (and vet): barrel 30, shields 10 -> 5, wheels 0.5.
                  - m2a1l (and vet): barrel 30, shield 4 -> 5 (one plate figure, spaced in GoH), wheels 0.5.
                  - m3cannon: barrel 20, shield 4 -> 4.5, wheels 10 -> 0.5.
                  - m8_howitzer: barrel 30, wheels 10 -> 0.5.
                  - maxson (and fix): shield 4 -> 5, wheels 0.5.
                  - np_m5cannon (and _43): barrel 30, wheels 0.5, turret1-3 (the shield plates) 7 -> 8.
                  - Unchanged: browning_stan (body 3, owner 59.6 a; shield 4 no source); trails read 0.
                  - 86.5 "give it" NOT BUILT: the MACE Type 89 model has no shield volume at all (its
                    def names one the model lacks), so there is no shape or place to follow. The owner
                    must name a shape source; then: own model copy for the Type 89 plus one 8 mm box.
                  RESULT ukguns (2026-12-03 15:41, 18 defs, checked by Claude: CRLF, comments, own
                  folders; not run [T]). The class macro line is written out as an armor block. All
                  [G]. Top carriage 7 and carriage 10 unchanged everywhere (owner 85.1), Oerlikon legs 7.
                  barrel / shield / wheels, before 7 / 4 or 10 / 14 or 10:
                  - 2 pdr (qf2, qf2_40): 20 / 5 / 0.5.        - 6 pdr (qf6, _42, _43): 25 / 8 / 0.5.
                  - m1_57mm (US, on the qf6 model): 30 / 8 / 0.5.  - 17 pdr (2 defs): 25 / 8 / 0.5.
                  - 25 pdr (2 defs): 30 / 8 / 0.5.            - bl45: 30 / no volume / 0.5.
                  - bl6, bl72: 30 / no volume / 14 kept (no figure).  - bofors 40 mm: 20 / none / 0.5.
                  - 37mm_bofors (Finnish 37 PstK/36): 20, wheels 0.5; its turret volume holds the
                    shield and reads 5.               - land_mattress: frame 6 (per-gun figure), 0.5.
                  - oerlikon: 15 / 4 kept (no figure) / 0.5.   - vickers 3.7 in AA: 30 / none / 0.5.
                  - Unchanged: vickers_mgun (body 3, owner 59.6 a; shield 4 no source).
                  - 17 pdr: one shield volume, one plate figure 8 (two plates in Gates of Hell).
                  RESULT gerguns (2026-12-03 15:44, 26 of 28 defs, checked by Claude: CRLF, comments,
                  own folders; not run [T]). One override line per area after the class macro. No
                  model edits. Carriage and top carriage unchanged (85.1) except where a per-gun
                  figure exists (Moerser 18, 17 cm K 18, Karl).
                  - pak36 (3): shield 5 -> 4.5, barrel 7 -> 20, wheels 10 -> 0.5 [G].
                  - pak38 (3), pak40 (2), np_pak40: barrel 25, wheels 14 -> 0.5 [G]; shield stays 8.
                  - pak43 (2) [G Pak 43/41]: barrel 30, wheels 0.5; shield reads 10 already.
                  - pak44 [M]: barrel 30, wheels 0.5.   - raketenwerfer [M]: tube 20, wheels 0.5.
                  - pak47 (really the Japanese Type 1 47 mm) [M]: barrel 20, shield 4 -> 4.5, wheels 0.5.
                  - 75mm_leig18 [G]: barrel 20, wheels 0.5.
                  - 15_cm_sig33 [G]: barrel 30, shield 4 -> 8, solid wheels 14 -> 10.
                  - lefh18 (2) [G]: barrel 30, shield 4 -> 10, wheels 10.  - sfh18 (2): barrel 30, wheels 10.
                  - morser18, 17cm_kanone [G per gun]: barrel 50, carriage 10 -> 25, wheels 10.
                  - nebelwerfer41 (2), nebelwerfer42 [G]: tubes 7 -> 6, wheels 0.5.
                  - karlthor [G]: body 30/20/10 -> 15 all round, engine 40 -> 15, gun 30 -> 50.
                  - No reference: pak57 (Japanese 57 mm), swg41. No shield volume: leig18,
                    raketenwerfer; pak44 turret1/turret2 may be the shield, not settled.
                  - Open (Set 88): pak38 / pak40 shield 8 on one volume; the real shield is two 4 mm
                    plates with a gap and the old 59.7 a comment calls 8 the sum.
                  RESULT axiscars follow-up, owner 86.6 (2026-12-03 15:46, 11 defs, checked by Claude:
                  CRLF, comments, own folders; not run [T]). Armour lines at the end of each def, so
                  the areas of properties/car.ext are overridden per vehicle; car.ext untouched. [G].
                  - Opel Blitz group (7): body and bed 4 -> 2, cab 1.5 -> 2, engine 6 -> 1.5, wheels
                    2 -> 0.5, fuel tank 1 -> 2; blitz3_6eng windows 2 -> 0.1.
                  - kfz15_gun: body 4 -> 2, engine 6 -> 1.5, wheels 0.5, fuel 2.
                  - kubel_mgun (2): body 4 -> 1.5, engine 6 -> 1.5, wheels 0.5, fuel 2.
                  - schwimmwagen: body 4 -> 1.5, engine 6 -> 1.5, wheels 0.5.
                  - The "area limit 3" = pierce threshold 3 of the body and engine areas in car.ext
                    (wheel 1) [V code eGameEntityArmor.cpp:143-168, 201-213, read by the job, not by
                    Claude]: a plate at or under the threshold wears 0.5 x thickness / durability per
                    hit. So the thinner trucks WEAR SLOWER per hit (2 mm body 1.7 % against 6.7 % at
                    4 mm; wheels 2.5 % against 20 %). Passing through to crew and cargo does not
                    depend on it. Side effect to watch [T]; a fix would be in car.ext (shared).
                  - Questions to the owner (Set 89): gun truck shields and turrets, np_sdkfz8 tractor,
                    other nations trucks as a family, guzzi-sa500, blitz3_6eng inventory box 8.
                  RESULT sovguns (2026-12-03 15:48, 25 defs in 13 folders, checked by Claude: CRLF,
                  comments, own folders; not run [T]). One armor block per def. No class carriage
                  figure reached the mod (85.1). [G] unless marked.
                  - ZiS-2, ZiS-3 (6 defs): shield 4.5 -> 8 (replaces the 59.7 a figure [I]), barrel
                    7 -> 25, wheels 14 -> 0.5.
                  - M-37, M-42, M-42 guard: shield 4.5 / 7 kept (agrees), barrel 20, wheels 10 -> 0.5.
                  - M-43: shield 4 -> 4.5, barrel 20, wheels 0.5.   - 61-K: barrel 20, wheels 0.5.
                  - BS-3 and guard: shield 10 -> 8, barrel 30, wheels 0.5.
                  - D-1 [M]: shield 10 kept, barrel 30, wheels 0.5.
                  - M-30, M-30 41: shield 4 -> 10, barrel 30, wheels 0.5.
                  - 52-K (3): barrel 30, wheels 0.5; shield 4 kept (no reference shield).
                  - ML-20: barrel 30, wheels 0.5; shield 8 set but the model has no shield volume.
                  - B-4: shields 7 -> 8, barrel 25 -> 30, tracks 20 kept.   - Br-5: barrel 25 -> 30.
                  - Maxim shield 4 -> 6; DS-39 stand shield 4 -> 6; DShK stand shield 4 -> 8 (one
                    plate figure for two 8 mm volumes in Gates of Hell), solid wheels 14 -> 10.
                  - Unchanged: 76mm_m1909 (no reference), dshk_zenit, degtyarev_stan_fix, MG bodies.
                  ALL TEN WAVE 19 JOBS HAVE REPORTED except alliedsoft (still running at 15:48).
                  RESULT alliedsoft (2026-12-03 15:51, 25 defs, checked by Claude: CRLF, comments, own
                  folders; not run [T]). car.ext areas override the own body, cab, engine and wheel
                  values (so the old own values never applied). Per-def blocks under owner 86.6:
                  - Bedford (4), GMC (4), ZiS-5 (4), GAZ-AAA 4M: body 4 -> 2, cab 1.5 -> 2, engine 6 -> 1.5.
                  - GAZ-67B, Willys (7): body 1.5, engine 1.5.  - BM-13, BM-31, BM-8-48: 2.5 / 2.5 / 1.5.
                  - Dodge WC-55: body 2, engine 1.5, shield 5 -> 6.35, barrel 5 -> 20 [G].
                  - Canvas covers 0.3 -> 0.5; rocket rails 6 or 10 -> 2; GAZ-AAA 4M mount 8 -> 6;
                    Willys .50 and bazooka shields 8 -> 6 [M].
                  - Unchanged: k50_tractor (no reference). Seen, shared files not touched: car.ext
                    pattern "shiel2*" is a typo for "shield2*"; willys50.mdl and willysat.mdl have a
                    volume named "sheild4" that reads 0.
                  - Follow-up sent 15:51: wheels to the Gates of Hell figure (0.5), fuel tanks, as the
                    Axis job did.
                  WAVE 19: all ten jobs reported. CHANGES.md topic and BALANCE.md 0zzs written 15:51.
                  alliedsoft follow-up back 15:57 (checked): wheels 2 -> 0.5 in all 25 defs, fuel tank
                  1 -> 2 in 17 defs. WAVE 19 CLOSED 2026-12-03 15:57. Usage after: weekly all models
                  3 %, Fable 2 %. Open: Sets 87, 88, 89; main mod not packed; armorview gap L-22.
            Q-95  Sets 87, 88, 89, asked 2026-12-03, OWNER ANSWERS the same day (plus: "Check a source
                  for knockdown" and "Are there more entities to check their armor is the right values
                  and setup right?"):
                  87.1 health check with its morale drop: "keep".   87.2 knock down 9 to 15 s: "keep".
                  87.3 small rounds overstated: "look for a way".
                  87.4 Type 89 shield with no shape: "drop it then". Closed, nothing built.
                  88.1 Pak 38 / Pak 40 shield: "two" (two 4 mm plates with the gap, as the Resita).
                  89.1 Italian, Hungarian, Japanese trucks: "give them opel" (written as 89.4).
                  89.2 gun truck shields: "look for a source".      89.3 np_sdkfz8 tractor: "blitz numbers".
                  89.4 guzzi motorcycle: "bmw numbers".
                  89.5 "Inventory box should be thickness of whatever it would contain that is
                       explosive. In this case crates of tnt and ammo".
                  89.6 K-50 tractor: "look up".                     89.7 spelling faults: "yes".
                  WAVE 20 STARTED 2026-12-03 (follow-ups to these answers, Opus 5.5 medium): knock
                  down source check and round split (test range), Pak 38 / 40 plates, Axis soft
                  follow-up, Allied soft follow-up, survey of entities not yet checked.
                  RESULT alliedsoft, wave 20 (2026-12-03 16:21, diffs read by Claude; not run [T]):
                  - 89.7 "yes": properties/car.ext pattern "shiel2*" -> "shield2*" (only np_willys50
                    and np_willysat have such volumes; they read 6 before and after). Volume
                    "sheild4" -> "shield4" in willys50.mdl and willysat.mdl: reads 6 [M], was 0.
                    To check in game.log [T]: both models load with the comment on the Volume line.
                  - 89.6 "look up": k50_tractor is the Hanomag K 50 crawler tractor (1933-1943). No
                    sheet or plate figure found (two searches, a tractor lexicon, one page that only
                    returned errors). Unchanged: body 3, engine 3, tracks 15. Still open.
                  RESULT gerguns, wave 20, owner 88.1 "two" (2026-12-03 16:23, 6 defs and 3 models,
                  checked by Claude: CRLF, comments, own folders; not run [T]):
                  - pak40.mdl (pak40, pak40_ger2) and the np_pak40 copy: box shieldb 25 mm behind the
                    shield face, box shield1b behind the lower apron, 4 mm each.
                  - pak38.mdl (3 defs): centre box shieldb, wing boxes shieldbl and shieldbr, apron
                    box shield1b, 4 mm each. Wings are trapezoids drawn as rectangles: small overhang
                    or gap at the outer corners possible.
                  - All six defs: shield area 8 -> 4 (one plate per volume). Gap 25 mm: Pak 38 [H]
                    (two 4 mm plates about 1 inch apart); Pak 40 as given in the brief.
                  - Open (Set 90): the apron was doubled too; the source names the apron apart from
                    the two plates, so it may be one plate. Backups: gerguns/orig2.
            N-72  KNOCK DOWN v2, test range only (build/knockdown_v2.js, run after knockdown_v1.js; a rerun
                  of fbuild.js drops the markers, then run v1 and v2 again). Copied to the game 16:31,
                  275 of 275 files equal. Not run [T] -> T-79. Backup: E:/arsenal-tmp/wave20/knock/orig2.
                  SMALL ROUNDS (owner 87.3 "look for a way"): the blast event cannot read the round, and
                  all gun stuff has the same tags. So each 20 to 57 mm round (40 ammo files: ammo tag
                  size_minimum, and ptr_fg) carries a marker blast layer of energy 0.000005 out to the
                  ladder end, listed before the ladder; the ladder line became {damage add blastwave}.
                  In human.inc blast_f an event of 0.00001 or less calls robz_kd_mark: tag robz_kd_small
                  for 0.05 s; robz_kd_roll then makes no band roll and no far mark.
                  Open [T]: marker and ladder must reach a man in the same tick, marker first [I]; a
                  man behind another man may miss the marker (then the v1 band applies); a big shell
                  within 0.05 s of a small one at the same man loses its roll.
                  Stale comment left: human.inc line 978 "the round cannot be read here".
                  SOURCE CHECK (owner: "Check a source for knockdown"), job reading, figures [H1, I]:
                  - JRC119310 (EU JRC 2020, Table 3; 1971 Lovelace dummy tests): by impulse of the
                    DYNAMIC pressure: no blowdown 8.8 Pa s, 50 % blowdown 58 Pa s, 1 % serious injury
                    379 Pa s. Wikipedia Overpressure: standing man blown away at 25 psi. Rule of thumb
                    "1 to 2 psi knocks personnel down" (nuclear era, long blast) [weak].
                  - Metres, surface burst, TNT 0.1 / 0.7 / 2 / 7 / 25 / 100 kg (Kinney-Graham, computed
                    in E:/arsenal-tmp/wave20/knock/work/kd_src.js, not checked by Claude):
                      Q-86 band now        1.1 / 3.9 / 7.9 / 18  / 32  / 51
                      50 % blowdown        0.6 / 1.7 / 2.8 / 5.1 / 9.1 / 17
                      no blowdown          1.5 / 3.6 / 5.8 / 10  / 18  / 33
                      1 to 2 psi rule      2 to 4 times FARTHER than Q-86
                    So Q-86 is 1.8 to 3.5 times too far by the dummy tests, too short by the psi rule.
                    Fit to the tests: 50 % at 1.7 x W^0.5 m, none past 4.2 x W^0.45 m (standing man).
                    That is 76 mm about 1.4 m, 105 mm 2.4 m, 152 mm 3.5 m at 50 %.
                  - Nothing public found for "lying about half" or the blast kill radius 1.3 W^(1/3).
                    Three sites refused automated reading; not worked around.
                  knockdown_v1.js NOT changed: owner decides (91.1).
            T-79  Knock down v2: a 20 to 57 mm shell near men prints ROBZ-TEST robz_kd_small and knocks
                  nobody down; 75 mm and up still knock down as v1; no ROBZ-ALERT robz_kd_mark_late.
            Q-96  Set 90 (asked 16:06): 90.1 K-50 tractor keep 3/3/15 or Blitz figures; 90.2 Pak 38/40
                  lower apron single 4 mm or keep doubled.
                  Set 91 (asked 16:35): 91.1 knock down distances: shrink to the dummy test figures
                  (about 2.5 times shorter), or keep; 91.2 small rounds: no knock down at all, or a
                  top band very close in; 91.3 mark 50/60 mm mortars and rifle grenades as small too.
                  RESULT axiscars, wave 20 (Set 89 answers), checked 16:37: files CRLF, dated comments,
                  no apostrophes, own folders only. Not run [T]. Script and backups:
                  E:/arsenal-tmp/wave19/splits/axiscars (apply3.js, orig3, sheets before3 / after3).
                  - "give them opel" [G family Opel Blitz]: body and bed 4 -> 2, cab 1.5 -> 2, engine
                    6 -> 1.5, wheels 2 -> 0.5, fuel 1 -> 2, where the model has the volume. Defs: 3ro,
                    as423, botond x2, fiat35 x6 (fiat35_eng from body 15, cab 3, wheels 5), fiat626 x3,
                    fiataa35, isuzutx40 x3 and _aa, _eng, _mort. Tarps, guns, turrets not touched.
                  - "blitz numbers" np_sdkfz8 (np_sdkfz8_body.inc): body 8 -> 2, engine 10 -> 1.5,
                    wheels 5 -> 0.5. Tracks 20 kept, unsourced.
                  - "bmw numbers" guzzi-sa500.inc: body and engine 1 -> 1.5.
                  - blitz3_6eng inventory box 8 -> 1: the figure of the mod's own wooden ammunition
                    crates (ammo_box_ger_inf.def:12, properties/box.ext:6). No TNT crate entity found.
                  - "look for a source": 3ro shield 8 mm, one source (blog citing Pignato 2010) [H1],
                    War Thunder wiki 7 [W]: not applied. fiataa35, isuzutx40_aa guns: nothing found.
                  - FAULT FOUND, not fixed: 3ro.def names "sheld" and "gun_rot", the model has "shield"
                    and "gunrot": shield and gun mount read 0, not the 15 the def meant.
                  Set 92 (asked 16:40): 92.1 3ro: fix the two names and give the shield 8?
                  92.2 fiataa35 and isuzutx40_aa guns and turrets 10 to 15, no source: keep?
                  92.3 np_sdkfz8 tracks 20: keep?
                  SURVEY (owner: "Are there more entities to check their armor is the right values and
                  setup right?"), read only, tool readings [I]. Scripts and output:
                  E:/arsenal-tmp/wave20/survey (scan.js, scan2.js, an2.js, an_221.txt). Yes, more:
                  - Never split: pz4h/pz4j.def, pz4j_vet.def, pz5g/pz5a.def (class areas still; T-48).
                  - Never looked at: mortars 17 defs (class macro only), marine/lcvp (own 20 hidden
                    under a 55 area), mg_tripods 22 defs (only body 10 -> 3 done), wrecks (682 defs,
                    24 with own armour), fortifications 7, beton 25, wood bunkers 118, vietnam static
                    objects about 320, equipment 29 with a thickness, humans (all from human.ext; no
                    helmet value found).
                  - Cannon folders with no source or held: 23 (list in the survey report).
                  - Setup faults, sample of 211 of 636 defs (times about 3 for all):
                    1. volume named in the def, missing from the model: 52 defs (is1, m3,
                       universal_carrier, m10 / achilles, is2_guard_44, chi-ha47, zis2, lcvp ...).
                    2. misspelled: m26e4.def and m26e4_ace.def "sheild5" (model: shield5); 3ro "sheld";
                       challenger_a30.mdl bone "sheildl3".
                    3. model volume that reads 0: 58 defs (standl / standr on 25 cannons, tripod parts,
                       car glass, mantlet on pzkpfw38t_aufk and wirbelwind, mantled on pz4j_vet).
                    4. own thickness hidden by a class area: 112 defs, 89 of them split defs (old
                       lines left, meant); real cases lcvp, Brixia45 gun, steyr_rso tracks, two MG
                       stands.
                  - Suggested waves: (1) quick fixes about 9 defs; (2) trails, stands, tripod parts
                    about 47, needs an owner rule; (3) owner-held about 25; (4) no-reference guns and
                    cars by historical sources about 20; (5) dead volume clean-up 50 to 150;
                    (6) mortars and lcvp 18; (7) static objects about 100, owner call.
                  WAVE 20 CLOSED 2026-12-03 16:47 (Pak double plates, car.ext and sheild4 spelling,
                  axiscars Set 89, knock down v2, survey). CHANGES.md and BALANCE.md 0zzt written.
                  Main mod not packed. Set 93 asked (next waves).
            Q-97  OWNER 2026-12-03 (about 17:08), answers:
                  Knock down: "I would use the 1-2 psi rule and make an equivalent to the energy. It
                  should only apply to those running or injured. Those standing take it at 3/4. Those in
                  cover, crouching, laying, or otherwise take it at 1/3 range. This more universal system
                  should handle the small rounds better?" -> v3 job started (test range, knockdown_v3.js).
                  Claude answer to the question: no, not by itself: the psi rule is 2 to 4 times FARTHER
                  than now (0.1 kg: 4.5 to 7.6 m running), so small rounds get worse; the v2 marker stays
                  ON behind one switch until the owner has seen the table (Set 94).
                  92.1 "as suggested" (3ro names fixed, shield 8). 92.2 "opel": READ AS mount and turret
                  platform parts of fiataa35 and isuzutx40_aa take Opel body 2, barrels kept [reading by
                  Claude, told to the owner]. 92.3 "move to track standard" (np_sdkfz8 tracks take the
                  figure of the split German halftracks). 93.1 "get all the entities done, don't stop".
                  93.2 "old carriage" (trails, stands, legs that read 0 -> 7). 93.3 "included" (bunkers,
                  fortifications, static objects). Not answered: 90.1, 90.2, 91.2, 91.3.
            WAVE 21 STARTED 17:08 (all remaining entities; Opus 5.5 medium, 16 jobs + knock down v3;
                  brief E:/arsenal-tmp/wave21/BRIEF21.md; records E:/arsenal-tmp/wave21/<group>.records.md).
                  Usage before: weekly all models 4 %, Fable 3 %.
                  heavy (tank_heavy), medA (tank_medium digits, a-m), medB (tank_medium n-z, incl. the
                  pz4j, pz4j_vet, pz5a split), light (tank_light), btr (btr + marine/lcvp), car (car +
                  92.x), canA (cannon digits, a-m), canB (cannon n-z), tripods, mortars, wrecks (all x
                  folders), fort (construction, omaha, beton), wood (new_entity/wood), vietA (_vietnam
                  construction), vietB (rest of _vietnam, camo, fence, other, para_01, flora), equip
                  (inventory, equipment, service; soldiers and helmets read only).
            N-73  KNOCK DOWN v3, test range only (build/knockdown_v3.js, after v1 and v2). Copied to the
                  game 17:13, 275 of 275 equal. Not run [T] -> T-80. Backup E:/arsenal-tmp/wave21/knock/orig3.
                  - Edges: 2 psi at 9.7 x W^(1/3) m, 1 psi at 16.4 x W^(1/3) m (Kinney-Graham [I]), turned
                    into a share x of the ladder, E = 0.006 x (1 - x). The handler cannot tell the round,
                    so ONE table for all rounds: median x of the rounds with 0.5 kg filler or more.
                    Running x 0.37 to 0.79; standing 0.20 to 0.53; other core edge to 0.09.
                  - Chance 0.80 inside 2 psi, then 0.60 0.45 0.30 0.20 0.10 in five steps to 1 psi.
                    Posture scales range only; "lying halves the chance" of v1 is gone.
                  - Ranges m (inner-outer): 75 mm run 8.3-14.4, stand 5.9-10.7, other 3.0-4.3;
                    105 mm 13.5-22.6 / 9.8-17.0 / 5.4-7.4; 152 mm 18.8-29.9 / 14.3-23.0 / 9.0-11.3;
                    203 mm 24.0-37.5 / 18.5-29.1 / 12.1-15.0.
                  - Classes: lying or swimming = other (checked first, so a lying injured man is 1/3);
                    velocity 9 (over 9 km/h) = running; tag human_bleeding or the 40 HP probe = injured,
                    full range; all else = standing. CROUCHING AND COVER CANNOT BE READ by a script
                    condition (job reading of eIA_If.cpp): such men count as standing; cover still
                    cuts the blast energy itself.
                  - Small rounds: switch SMALL_ROUNDS_USE_MARKER, default true (20 to 57 mm: none).
                    Off, the table gives 37 mm running 3.8-6.2 m, standing 2.8-4.7; 57 mm running
                    5.3-9.4; 20 mm 1.0-1.3.
                  - Dropped: v1 heavy far band (stub with alert), low health second roll.
                  - Open [T]: whether velocity reads a running man; the health probe (morale drop)
                    now reaches every man who is not moving and not bleeding.
            T-80  Knock down v3: ROBZ-TEST robz_knockdown lines name the class (running, injured,
                  standing, lying or other); running men fall farther out than standing, lying men
                  only close in; no ROBZ-ALERT robz_kd_heavy_stale.
                  Set 94 (asked 17:15): 94.1 small rounds block on or off; 94.2 running threshold 9 km/h;
                  94.3 lying injured man 1/3 or full; 94.4 crouching / cover men as standing, or 1/3 for
                  every man not moving.
            N-74  OWNER 2026-12-03 on Set 94: "remove the small block"; "adjust to the running speed
                  actual. Add a halfway point. For those walking between running and walking"; 94.3 "as
                  built"; 94.4 "keep them as standing. What would you change the cover and lying bonus
                  too? Would this conflict with both knockdowns and shrapnel zones using different scales?"
                  BUILT in knockdown_v3.js (second pass), copied to the game 17:30, 275 of 275 equal.
                  Not run [T]; T-80 holds, now with class walking. Backup E:/arsenal-tmp/wave21/knock/orig4.
                  - Small round block off (SMALL_ROUNDS_USE_MARKER false). The 40 v2 marker files stay,
                    unused: they still add a second blast event and camera shake per shot and can print
                    robz_kd_mark_late. CLEAN-UP OWED: take the markers out again (not done, not asked).
                  - Running: over 10 km/h (slowest run 10.5, human.ext:98). Walking: over 5 km/h (sneak
                    5.5, walk 7), 7/8 range (x 0.27 to 0.66). Order: lying or swimming, running,
                    bleeding, low health probe, walking, standing.
                  - Ranges m, running / walking / standing / lying: 37 mm 3.8-6.2 / 3.2-5.5 / 2.8-4.7 /
                    1.6-2.2; 57 mm 5.3-9.4 / 4.4-8.1 / 3.7-6.9 / 1.8-2.7; 75 mm 8.3-14.4 / 6.9-12.5 /
                    5.9-10.7 / 3.0-4.3; 105 mm 13.5-22.6 / 11.3-19.8 / 9.8-17.0 / 5.4-7.4; 152 mm
                    18.8-29.9 / 16.1-26.4 / 14.3-23.0 / 9.0-11.3.
                  - FRAGMENT SIDE (job reading): the scripts apply NO posture or cover factor in the F
                    ladder (blast_f 918-925, rungs 1022-1060), canister_ring or shrapnel_ring. Lying and
                    cover act only through the engine: terrain in the line drops the hit, objects in
                    the line absorb energy (edamageblastwave.cpp:152-159, 174-194). So a lying man in
                    the open is killed by fragments at the same chance as a standing one, while his
                    knock down range is 1/3. Asked as Set 95.
                  RESULT vietA (wave 21), checked 17:35: 227 files, CRLF, comments, own folder only.
                  Not run [T]. Records E:/arsenal-tmp/wave21/vietA.records.md.
                  - HOW WALLS READ (job reading [I]): defs on construction.inc / building.inc get body*
                    and roof* by ray cast: path length in the volume x material steelEquivalent x 1000.
                    Wood 0.01 here (10 cm wood = 1 mm); Gates of Hell wood 0.05, concrete 0.15, steel
                    0.35. Own mm lines on such volumes are never read (176 defs got a comment saying so).
                  - Thatched roofs, 51 defs: wood -> material straw (0.001) [G]: 14 cm reads 0.14 mm.
                  - Setup: roofhold8_hm1 roof1 -> roof, dead roof2 and base_hs1 fire0 lines -> comments.
                  - Kept unsourced: 22 volumes with steel or concrete material in 17 interset defs.
                  - Would need shared files: set/material.set (wood 0.01 vs 0.05), construction_generic.inc.
                  - armorview does not model ray cast thickness (tool gap, add to L-22).
                  RESULT equip (wave 21), checked 17:37: 52 files, CRLF, comments, own folders only.
                  Not run [T]. Records E:/arsenal-tmp/wave21/equip.records.md.
                  - [G]: spades x6 10 -> 1; crate_uk_mortar 10 -> 1; box_drop 4 -> 1; body_armor item
                    5 -> 1; zhayaobao 1 -> 4; flamethrower tanks 1 -> 2; auto-cannon ammo 2 -> 5;
                    magazines 2 -> 4 / 5 / 10 (drum and stick 10 is not a real figure; applied under
                    "Assume goh is right", asked 96.5). [M]: lunge_mine 1 -> 4, mab_38a magazine 4.
                  - Setup: native shields volume "armor" -> "body"; five grenade defs named body1/body2
                    the models lack (body read 0, now 1); kasapanos box 0 -> 4; 12 mine defs own body 2
                    hidden by area 20 -> comment.
                  - SOLDIERS, read only: no skin or helmet def carries armour. Protection = the holder
                    in human.ext switched on by an item tagged "armor": RobZ head 70, body 75 (legs
                    too), HeatDamping 0.6; vanilla 30 / 32; Gates of Hell 20 / 25, body only. Human
                    volume thickness RobZ 4 / 3 / 2.5, Gates of Hell 2. human.inc: a head hit with a
                    helmet still runs a scripted kill at 0.7 to 0.95, so a helmet saves 5 to 30 %.
                    Faults [I]: ammo tags pistol / smg / rifle / mgun do not exist, so the first four
                    branches of the head kill may never fire; Romanian helmet set built from a field
                    cap (no protection); beret_commando and cap_jap_touka protect as helmets;
                    helmet_paratrooper_w has no armour tag; body_armor_fj and _br not tagged armor.
                  Set 96 (asked 17:40): 96.1 wood 0.05 as Gates of Hell (all wood 5 times harder);
                  96.2 dzot concrete or wood; 96.3 helmet and vest tag faults: fix; 96.4 soldier absorb
                  70 / 75 keep or toward Gates of Hell; 96.5 magazines 10 keep or back to 2.
            Q-98  OWNER 2026-12-03 (about 17:45) on Set 96:
                  96.1 "What is the real factor? Should we just use actual thickness and then approximate
                  it's really thickness based on material? So that we don't have walls thinner or thicker
                  than they probably should be?" -> read-only job "materials" started: real factors per
                  material, side-by-side table, wall thickness check of about 15 objects
                  (E:/arsenal-tmp/wave21/materials.records.md). Nothing changed until the owner sees it.
                  96.2 "contingent on the above". 96.3 (typed 96.43) "fix" -> equip follow-up: head sets
                  and body armour sets in set/stuff. 96.4 "what does that mesn" -> explained in chat,
                  still open. 96.5 "real values" -> equip follow-up: magazines to real sheet figures.
                  "List those 4 still open" -> listed: 90.1, 90.2, 95.1, 95.2.
            Q-99  OWNER 2026-12-03 (about 17:47): "Also make sure all the properties, tags, and components
                  and all their relevant scripting makes sense." -> two audit jobs added to wave 21:
                  props (writes only resource/properties: map of armour macros, areas, patterns; dead,
                  overlapping, misspelled; fixes plain faults only, no new areas or figures; settles the
                  car.ext thin plate wear claim by code) and iascripts (writes only
                  resource/set/interaction_entity: names the damage scripts test against defs, models,
                  class files; linter run; plain faults only, blast handlers and figures untouched).
                  Records E:/arsenal-tmp/wave21/props.records.md, iascripts.records.md.
            Q-100 OWNER 2026-12-03 (about 17:50): 90.1 "opel" (K-50 tractor, sent to the car job);
                  90.2 "single" (Pak 38 / 40 lower apron one 4 mm plate, sent to the canB job);
                  95.2 "remove them" (v2 marker files, sent to the knock down job);
                  95.1 "I thought the fragments were determined by blast energy which has decreased by
                  being laid down?" -> the owner is RIGHT, see N-75.
            N-75  CORRECTION of N-74 "fragment side has no posture factor". Read by Claude [V code]:
                  edamageblastwave.cpp:368-389 GetShieldFactor gives every human target a factor, and
                  :177 uses it as GetDamageAt(factor x distance): the man counts as that much FARTHER
                  from the burst. Values from set/difficulty/difficulty_generic.inc:17-21 of the mod:
                  in cover on the protected side 1.50 (checked first); lying and waiting for the burst
                  1.75; in cover, waiting 2.00; on the knees 1.15; lying 1.25; standing 1.00.
                  The ladder energy the scripts read already has this in it, so fragment kill chance
                  AND knock down both drop for lying, kneeling and covered men. The scripts add none.
                  CONSEQUENCE: knock down v3 counts lying twice (script 1/3 range on top of 1.25:
                  about 0.27 of the running range), and kneeling men are already at 1 / 1.15 = 0.87 of
                  standing, covered men at 0.67, without any script. Asked as Set 97.
                  RESULT equip follow-up (96.3 "fix", 96.5 "real values"), checked 17:53: CRLF, comments,
                  own folders (entity/inventory, set/stuff/head). Not run [T].
                  - Magazines, all 47: PPSh stick 1 [H1], PPSh drum 1 [H], Thompson drum 0.8 [H1], Sten
                    0.9 [H1]; other box magazines 0.9 and drums / pans 0.8 by like type; clips 0.9 (no
                    clip figure found). No 10 left.
                  - Head sets: Romanian helmet and helmet_paratrooper_w now on the helmet pattern
                    (armour on; the para helmet only by its texture [I]); beret_commando, cap_jap_touka,
                    helmet_ita_tank (padded leather) armour off; NEW file warden_furcap overrides the
                    base game set that gave a fur cap armour.
                  - body_armor_fj / _br: webbing by their texture, not armour: unchanged.
                  - Unclear, left: snlf_tropical (armour on, may be cork), helmet_rus_para_goggles,
                    helmet_ita_para.
                  MARKERS REMOVED (95.2 "remove them"): knockdown_v2.js now only takes the v2 marker out;
                  40 ammo files byte-equal to before v2; human.inc 2719 lines, no robz_kd_mark; v3 has no
                  switch any more. Build order v1, v2, v3. Copied to the game 17:55, 275 of 275 equal.
            N-76  OWNER 2026-12-03 (about 18:02): 97.1 "one scale"; 97.2 "do a deep think based on
                  everything we are trying to accomplish with the blast rework".
                  REASONING BY CLAUDE [I], not sourced figure by figure:
                  - The engine factor multiplies the DISTANCE, so every blast effect reaches a man out
                    to 1 / factor of its range: one number moves fragment kills, knock down and rings
                    together. That is the "range" scale the owner asked for.
                  - Fragments: hits go with the area a man shows x fragment density, density falls with
                    distance squared, so equal risk range goes with the square root of the area. Lying
                    shows about 1/5 (head on) to 1/3 (side on) of a standing man: range 0.45 to 0.58,
                    factor 1.7 to 2.2. Kneeling about 0.6 of the area: range 0.77, factor 1.3.
                  - Knock down: the push goes with drag area over mass; a lying man shows about a
                    quarter and the push falls steeply with distance: range about 0.55. Same band, so
                    ONE factor serves both; no need for a separate knock down scale for posture.
                  - Cover on the protected side: a man below a wall or in a hole is out of the flat
                    fragment spray except close in: factor 2.5 (range 0.40); objects in the line absorb
                    more on top, as before.
                  - Braced lying (dived for a grenade) a little better than lying: 2.4. "Cover braced"
                    is a man at cover with the burst on the WRONG side: crouched tight, 1.6 (was 2.0,
                    which was more than real cover at 1.5: not logical).
                  PROPOSED AND BEING BUILT in the test range only (copy of difficulty_generic.inc):
                    kneeling 1.15 -> 1.30; lying 1.25 -> 2.00; lying braced 1.75 -> 2.40;
                    cover 1.50 -> 2.50; cover braced 2.00 -> 1.60; standing 1.00.
                  Script side keeps only movement and health: running or injured full, walking 7/8,
                  still 3/4; the lying 1/3 class goes. Knock down then reaches a still lying man to
                  0.75 / 2.0 = 0.375 of the running range, a still man in cover to 0.30, kneeling 0.58.
                  OPEN [T]: rings of canister and shrapnel go through the same factor: a lying man at
                  the far end of a pattern may be out of it (pattern ends at 1.5 x range; for him at
                  0.75 x). Whether level files or multiplayer override the five keys: job checks.
                  OWNER 2026-12-03 about 18:00: 98.1 "lookup" (three unclear helmets: sent to the equip
                  job, sources then set).
                  RESULT canB (cannon n-z), checked 18:02: 58 defs + 3 models, CRLF, comments, own
                  folders. Not run [T]. After sheet by the tool NOT done yet (follow-up sent).
                  Records E:/arsenal-tmp/wave21/canB.records.md.
                  - Stands, trails, legs 0 -> 7 (93.2): 116 lines in 49 defs (own volume lines).
                  - Dead names fixed, 58 lines in 31 defs: wheelright/left -> wheelr/wheell (pak36, qf2,
                    qf6, Scotti, skoda, type4_200mm); body1 -> body with body2 made a comment (zis2,
                    zis3, qf17, resita); nebelwerfer41 body2 -> body; wheel lines on models without
                    wheels made comments (solothurn_hun, type_97_150mm).
                  - Own lines hidden by an area made comments, 28 lines in 9 defs (np_52k, pak43, pak44,
                    oerlikon, vickers, type41).
                  - Pak 38 / 40 lower apron single again (90.2 "single"): shield1b box out of 3 models
                    (comment left), line out of 6 defs. Upper shield stays 4 + 4.
                  - Sources: Type 41 shield 3 mm [H1] against present 7: kept, asked. Skoda M15 shield
                    4.2 [H] but the model has no shield volume. Nothing found for obice14940, obice210,
                    Scotti, type4_75mm, type4_200mm, type_97_150mm, vickers_mgun, swg41, pak57.
                  - Follow-up sent: tyres 0.5 (86.1) on pak57, resita, obice, Scotti, skoda,
                    type4_200mm where a class wheel area 14 / 10 hides it.
                  - Open: t90_75m mount 0; pak44 gun_rot tagged turret but read in the gun area [T].
                  RESULT wood (new_entity/wood), checked 18:05: 64 files, CRLF, comments, own folder.
                  Not run [T]. Records E:/arsenal-tmp/wave21/wood.records.md.
                  - 61 log bunker defs (baza walls and roofs, bun forts, jap bunkers, trench boxes,
                    tunnels): armor_heavy -> armor_medium + frag_grenade_protection [G earth_pillbox:
                    log and earth pillbox on medium, 57 mm HE breaks it]. The class sets blast
                    threshold, durability and pierce calibre; the wall figure itself is ray cast
                    (walls 0.15 to 0.79 m = 1.5 to 7.9 mm at wood 0.01). BIG PLAY CHANGE, asked 100.1.
                  - Barricade beams kept on heavy (no like object). 15 trench defs with own flat
                    figures (50, 20) kept, unsourced. trench_box_04 names body, model has no volume:
                    line made a comment.
                  - One source for wood: 2 ft of solid wood stops small arms at 100 yd [H1], about
                    0.015 to 0.02, between RobZ 0.01 and Gates of Hell 0.05.
                  - NOTE: the PC ran out of memory during this wave (35 node processes, 2.9 GB free of
                    16 at 18:05); armour tool sheets were slow or failed, many checks are by text.
                  RESULT vietB (rest of _vietnam, camo, fence, other, para_01, flora), checked 18:06:
                  55 files, CRLF, comments, own folders. Not run [T].
                  Records E:/arsenal-tmp/wave21/vietB.records.md.
                  - Thin things now read their own thickness instead of ray cast [G convention]:
                    baskets, cot (1), camo nets over trenches (up to 40 -> 0.01), wire coils (about
                    50 -> 4), wire stakes (about 10 -> 4), fence post 1 -> 4.
                  - Hay bales 20 -> 0 with material straw [G]. Two flags had no material (read up to
                    about 1250 mm): now wood. Tree boles 3 -> 10 on 8 defs [G tree.inc]; about 70 other
                    trees still 3 through properties/tree.inc (shared, not changed).
                  - Setup: dead names 9, zero trunk 1, missing materials 5, dead own lines 54.
                  - Would need shared files: tree.inc bole 10; construction_generic.inc (armor_fabric
                    and armor_fence_wood on volume thickness); material.set (steel 0.1 here against
                    0.35; sand, ground, rock, ice, flesh have NO figure and read 1.0).
                  RESULT canB follow-up, checked 18:12: tyres 0.5 (owner 86.1) by own wheel line on
                  pak57, resita x2, obice14940, obice210, Scotti 22 (obice x2 tyre type inferred).
                  Kept as not tyres: skoda 75 mm mountain gun 14 (wooden wheels, steel rims, no source
                  fetched [I]), type4_200mm x2 10 (wooden wheels [H1]), type96_150mm 10 [M solid wheel].
                  The armour tool after sheet was still running at hand-back (PC memory): stands 7,
                  renamed volumes, tyres 0.5 and shield1b removal are checked by text only [T].
            N-77  RESULT materials (read only, nothing changed), 18:08. Answer to owner 96.1.
                  Records E:/arsenal-tmp/wave21/materials.records.md, measurements in materials/.
                  - The engine already works by real thickness: mm of steel = path length inside the
                    wall volume x steelEquivalent x 1000 (eGameEntityArmor.cpp:116 [V code]). Two
                    things decide: the factor per material and how thick the wall volume is modelled.
                  - BIGGEST FAULT: a material with no factor, or a volume with no material, reads 1.0
                    (eGameEntityMaterial.cpp:45). RobZ has no factor for sand, ice, rock, ground:
                    dot_sandbags reads 336 to 388 mm, vanilla sandbag2 390 to 530, bags_big 1311.
                  - Factors RobZ / Gates of Hell / proposed from sources (FM 5-103, USMC engineer
                    manual, FM 3-06.11; one factor has to serve bullets and shells):
                      wood       0.01  / 0.05  / 0.015 [H]
                      concrete   0.1   / 0.15  / 0.07  [H] (brick houses use it too)
                      sand       none  / 0.15  / 0.03  [H]
                      ground     none  / 0.05  / 0.02  [H]
                      rock       none  / 0.1   / 0.06  [H]
                      straw      0.001 / 0.001 / 0.003 [I]
                      ice        none  / 0.05  / 0.02  [I]
                      steel      0.1   / 0.35  / about 0.3 while volumes are thicker than the plate
                                 [I]; 0.64 at true plate thickness [H1]
                      fabric, glass, misc: none / 0.001, 0.001, 0.01 / the same [G]
                  - Walls plainly wrong as modelled (model boxes): too thin: bun_1_fort logs 0.15 to
                    0.19 m, Japanese bunker walls 0.51 to 0.60 m wood with no sand fill, log bunker
                    roofs 0.30 m (source: 3 ft of logs against 75 mm HE), house_ru3room01 walls 0.15 m,
                    mud house 0.25 m as concrete. Too thick: house_wood122 0.39 to 0.49 m. Wrong
                    material: Vietnamese dzot is concrete for a log and earth bunker (owner 96.2).
                  - Not verified: vanilla only sampled (about 110 defs); mesh volumes not measured;
                    whether trench.inc sand defs are ray cast; penetration figures one source each.
            Q-101 Set 100, asked 2026-12-03 (wood and static objects):
                  100.1 61 log bunkers: keep medium + grenade protection [G] or back to heavy?
                  100.2 hay bales 20 -> 0: keep or back to 20?
                  100.3 tree.inc bole 3 -> 10 for all trees?
                  100.4 trench cells own flat 50 / 20, unsourced: keep?
            Q-102 Set 101, asked 2026-12-03 (materials):
                  101.1 take the proposed factor table into set/material.set?
                  101.2 steel 0.1 -> 0.3?
                  101.3 fix wrong wall thickness by changing the material or class on the def (no
                        model edits), starting with the list above?
                  RESULT equip helmet lookup (owner 98.1 "lookup"), 3 files in set/stuff/head, CRLF,
                  comments, not run [T]. Records equip.records.md "Follow-up 2".
                  - snlf_tropical: armour on -> off. Navy landing force sun helmet, cork under cloth
                    [H, two dealer pages, no museum record].
                  - helmet_rus_para_goggles: armour on -> off. Soft cloth or leather flying helmet by
                    its texture [H1 on who wore it].
                  - helmet_ita_para: stays armour on. M1941/42 paratrooper steel helmet [H].
            N-78  ONE POSTURE SCALE BUILT (owner 97.1 "one scale"), test range only.
                  Copied to the game 18:13, 276 of 276 files equal.
                  Not run [T] -> T-81. Backup E:/arsenal-tmp/wave21/knock/orig6.
                  - New build/posture_v1.js (last in the chain, after knockdown_v3.js): copies the main
                    mod set/difficulty/difficulty_generic.inc into the test range with 5 lines
                    changed: blast_squat 1.15 -> 1.30, blast_crawl 1.25 -> 2.00, blast_crawl_prepared
                    1.75 -> 2.40, blast_cover 1.50 -> 2.50, blast_cover_prepared 2.00 -> 1.60.
                  - knockdown_v3.js: the lying class (1/3 range) and handler robz_kd_b_other removed.
                    Classes left: running (over 10 km/h) or injured = full range, walking (over 5) =
                    7/8, still = 3/4. Posture now comes only from the engine factor. human.inc 2713
                    lines. Reruns of v1, v2, v3, posture say nothing to change.
                  - Knock down ranges, 2 psi edge / 1 psi edge in m: 75 mm running 8.3/14.4, walking
                    6.9/12.5, standing 5.9/10.7, kneeling 4.5/8.2, lying 2.9/5.3, cover 2.4/4.3.
                    105 mm running 13.5/22.6, standing 9.8/17.0, lying 4.9/8.5, cover 3.9/6.8.
                  - Reach [V code]: all five stock difficulty files include difficulty_generic.inc;
                    multiplayer always uses multiplayer.dl (eSceneDifficulty.cpp:200-204). In the
                    editor and single player the factors fall back to 1 when no difficulty level is
                    set [I]: TEST WITH A DIFFICULTY SELECTED. Map folders not searched for own files.
                  - Canister and shrapnel rings go through the same factor [V code:
                    edamageblastwave.cpp:282, :177]: a ring of radius R reaches a man with factor f
                    only inside R / f, catch area 1 / f squared: lying 25 % (main mod now 64 %),
                    kneeling 59 %, cover 16 %. The kill roll once caught is unchanged.
                  - RISK [I]: shrapnel ball rings sit 1 m up with radius at most about 1.3 m. If the
                    distance is 3D, a lying man (factor 2) is out of reach of nearly every ball ring.
            T-81  One posture scale (reload the mission, difficulty selected): knock down on standing,
                  kneeling, lying men at the ranges of N-78; lying men under canister die about a
                  quarter as often as standing; do shrapnel balls still kill lying men at all?
                  RESULT canA (cannon folders 0-9 and a-m), checked: 66 files (64 defs, 2 incs),
                  CRLF, comments, own folders. Armour tool ran on 24 of 77 defs without error; the
                  other 53 by text only (PC memory). Not run [T]. Records canA.records.md.
                  - Trails, stands, legs 0 -> 7 (owner 93.2) by own setting lines: stand* on the field
                    guns and howitzers, pivot_back on bl72, longtom, m115 [I trail end], stan* and
                    lafet* on the light flak and DShK mounts.
                  - Sourced: 76mm_m1909 family shield 4 -> 3.5 [H, one direct source and the sister
                    gun]; m1909 and cannone7527 wheels 14 -> 10 [G solid wheel]; 20mm_breda and
                    cannone9053 tyres -> 0.5 (86.1, pneumatic [I]).
                  - Setup: 31 dead lines in 18 defs (wheelright/left renamed to the model names on 8
                    files, so they are now repairable wheel components [T]); 37 defs with hidden own
                    lines made comments.
                  - Unsourced, kept as read: Brixia45 gun 7, body 10; MG stands owner area 3;
                    mg34_tower shield class 4; cannone9053 turret and gun 7; 44m body 10, shield 4;
                    155mm_mle1917 limber 0; inventory boxes 0.
                  - Test: spawn 20mm_breda, 2cm_flak38, k61, 76mm_m1909, dshk_zenit, Brixia45,
                    mg42_stan, longtom, morser18; no volume or setting errors in game.log; trails
                    take 7; wheels break and repair.
                  RESULT iascripts (damage scripts against tags and parts, owner "Also make sure all
                  the properties, tags, and components and all their relevant scripting makes
                  sense."), checked: 2 fixes in set/interaction_entity, CRLF, comments, alerts
                  in robz-script-alerts.md. Not run [T]. Records iascripts.records.md.
                  - FIXED tank.inc:660: the vertical drive roll destroyed turret_drive; now destroys
                    vertical_drive. In play: that 0.4 roll no longer kills turret traverse.
                  - FIXED tank/general_scripts_defines.inc:1399: gun_drive (a part nothing has) ->
                    vertical_drive. In play: the 0.5 breech fire roll now really breaks elevation.
                  - RISK: the vertical_drive bone block is inside (mod not "mp"); in multiplayer the
                    alert robz_vertical_drive_no_part may print on every such roll [T].
                  - Found, not fixed (owner or later job):
                    flags tested, never set: car.inc cabine_teared, engine_teared (dead branches).
                    ammo tags tested, on no ammo: highvel_small (tank.inc:1191, small fast rounds get
                    no spall class), assault_rifle, bolt_r280, smg, big shell extra, plasma, size4.
                    volumes no script names: shieldb (8 defs), shieldbl/br, shield1b/2b, mantlet1
                    (16 defs), mantlet3, stand variants, gun wheels wheell1-4/wheelr1-4, fuelbox,
                    fuel1/2, turret_repair; cut_shield_part leaves out shieldl7, l9, l10, r10.
                    a mantlet tagged turret never reaches the mantlet branches (by design?).
                    body and feet hits: ammo with two tags (13x96, hmgun 7-7_rifle) is rolled twice.
                    6_5mm ammo misses the 6-5_rifle helmet branch (gets 500 every time).
                    on guns a pierce through a shield falls through to crew harm.
                  - Helmet hit, human.inc 280-316: pistol calibres and 30_carbine 0.7 to 0.8 chance
                    of 400; 7-92_kurz, 6-5_rifle 0.85 of 500; rifle and MG 0.95 of 500; all else and
                    no helmet 500 every time.
                  - ialint: 6 findings, same before and after. Flag table 120 of 128.
                  RESULT light (tank_light, 64 defs), checked: 40 files, CRLF, comments, own
                  folder. All 64 defs went through the armour tool. Not run [T]. Records
                  light.records.md.
                  - Values: L35Lf, l335, l335c mantlet 0 -> 14 [W, the front plate the mount sits in];
                    pzkpfw38t_aufk mantlet 0 -> 30 [G sdkfz234_1]; chi-ha57 cover1/2 0 -> 10 (def said
                    cover01/02, renamed); marder_3h side shields 15 -> 10 [G marder3m, no H in Gates
                    of Hell]; second shieldl1 block renamed shieldr1.
                  - Retag only: 35 Japanese [I] lines in 9 files -> [M] (side 25, rear 20, glacis 9/12,
                    deck 6, turret 25).
                  - Setup: 70 dead lines in 20 files, 50 hidden own lines in 29 files made comments.
                  - Unsourced, kept: Japanese engine wall 10; ha-go/ke-nu deck underside 6; lvt4 plates
                    and tracks 15; toldi1 7 to 13; mud guards 4 (grille, marder_3m); grille
                    superstructure 10; pz2l turret front 30; t70 glacis 35; matilda turret ring 60;
                    ss-d/ss-ki forks 0; nimrod and m15_contraereo class only.
                  - Outside its folder: Wirbelwind mantlet reads 0 (tank_medium/welberwind).
                  - Owner (Set 103): shinhoto turret front 25 [I] or 57 [M chi_ha_kai]; 38t aufk hull
                    Ausf M or G; marder_3h shields 10 accepted?
                  RESULT mortars (17 defs), checked: 17 files, CRLF, comments, own folder.
                  Armour tool sheets before and after for all 17. Not run [T]. Records
                  mortars.records.md.
                  - No source gives tube wall, base plate or bipod: Gates of Hell and MACE carry only
                    a class figure (not used, owner 85.1); one web search found no thickness. Tube and
                    base plate stay at the class 5 that reads in game, unsourced.
                  - pm_38 and sgrw_42 (and vet): tyres 10 -> 0.5 [G, owner 86.1], carriage telega
                    0 -> 7 (owner 93.2). ml_3_inch_mk_ii, sgrw_34 (and vet): bipod legs and column
                    0 -> 7. 5_cm_granatwerfer_36: tube volume is spelt goon in the model and read 0;
                    now 5 by an own value (model not renamed).
                  - Setup: 26 dead wheel lines in 13 defs made comments; 10 defs had own 15 on body
                    and gun hidden by the class 5: the 15 is now a comment (old raise against rifles).
                  - Shared files that would need a change: properties/cannon_armor.ext armor_mortar
                    has w(10) (0.5 there would cover every user); properties/cannon.ext names parts
                    no mortar has (harmless).
                  RESULT tripods (mg_tripods, 22 defs, 3 incs), checked: 19 files, CRLF,
                  comments, own folder. Armour tool sheets before and after for all 22. Not run [T].
                  Records tripods.records.md.
                  - Legs, supports, trails 0 -> 7 (owner 93.2): Bren tripod, browning_30cal,
                    browning_m2hb, M1919A4, M2HB, MG34/MG42 Lafette (7 defs), Maxim trail, ZB-53 and
                    BESA stands.
                  - Shields 4 -> 6 [G]: DS-39, Maxim 1910/30, SG-43. Ammo boxes 0 -> 2 [G]: Vickers
                    Mk I / Mk IV, DS-39, Maxim, SG-43. Maxim wheels stay 10 [G solid wheel].
                  - Type 92, Type 92 mohpa, Type 1: body area 3 -> 5 [M Type 92 HMG legs]; the centre
                    post takes 5 too (one area). Type 1 uses the Type 92 tripod model.
                  - SG-43 mgun1/2 0 -> 7 (the gun figure other MGs keep, no source).
                  - Setup: dead names 8, zero volumes 50, hidden own lines 21.
                  - Unsourced, kept: body 3 (owner 59.6 a), turret 7, gun 7, Bren cover and belt 0.
                  - Owner (Set 104): tripod legs read 3 on Vickers and DS-39 (volumes named body1-3)
                    and 7 on every other tripod: one figure for all?
                  RESULT heavy (tank_heavy), checked: 46 files (45 defs, pz6bh_body.inc), CRLF,
                  comments, own folder. Armour tool before and after on 47 defs: 86 dead rows gone,
                  8 rows changed, no other mm change. Not run [T]. Records heavy.records.md.
                  - Value: is122 and is122_guard barrel1-4 (outer fuel tanks [I]) 2 -> 5 [G is2_43].
                  - Dead names made comments: is1/is2 families, kv1, kv85, m26, m26e4 (sheild5 was a
                    misspelling; commented, not renamed: shield5 has its own 80 [G]), Tiger family
                    turret1/2, Churchill AVRE and Crocodile mantlet 110 (no mantlet in the model).
                    kv1_41: name(body) -> name(body1).
                  - Hidden own lines made comments where the own value differs from what reads:
                    about 150 lines (Tiger family 50, isu 24, is2 18, pz6bh 14, others).
                  - Zero volumes: none that are plates (holes, highlights, ram kept 0).
                  - Unsourced, kept: 239 figure lines in 60 defs (was 385), list in
                    heavy/src_after.txt. Main: engine area figures, Churchill struts 38.1/10, m26 zip
                    boxes 6, is122 armorf 10, tools_box 5, wings 4, isu body4 75, ho-ri mantlet 250.
                  - WARNING: this job ran 16 tool processes at once, used up the paging file and then
                    stopped about 20 node processes by name; that may have stopped other jobs' tool
                    runs (explains missing after sheets of canA, canB).
                  - Owner (Set 105): inner faces read the area value (60/82/100) on is2/isu rear,
                    pz6e body2/3, pz6bh body3 front; ho-ri mantlet 250 against MACE body5 225 and
                    barrel3 front 200; is122 barrel1-4 are the fuel tanks?
                  RESULT wrecks (x folders), checked: 233 defs, 1099 volume blocks, CRLF,
                  comments. Not run [T]. Records wrecks.records.md.
                  - How a wreck gets armour [V code]: on death set_skeleton "_xx" swaps in the wreck
                    def volumes with their own thickness; the LIVING class areas stay
                    (eEntityAPI.cpp:88-135). A wreck face reads the living area figure if an area
                    covers the volume name and side, else the wreck own figure, else 0.
                  - FINDING: the armour split zeroed living area slots, so wrecks with no own lines
                    read 0 there: about 182 of 410 vehicle wrecks read low (kv1s_42_xx hull 0 against
                    living 75).
                  - 24 defs with own lines: every volume takes the six figures the living def reads
                    (m2halftrack tracks 10 -> 20, hull 8 -> 6.35/12.7; ab41 9 -> 15; pz6h turret1
                    front 0 -> 130; matildamk1 body 0 -> 60 to 65; Italian SPG tops 20-30 -> 6-15).
                  - 209 defs without own lines: own figures written only where a face read under
                    0.66 x the living figure: 996 volumes, 201 mapped by face direction [I].
                  - Setup: 13 dead lines, 4 misspellings (as423_xx wheels), 37 hidden lines.
                  - Check: the after death reading matches the target on 1099 of 1099 volumes (same
                    armour library, not the full tool, for the 209).
                  - Kept: debris volumes with no living volume 0 (988); 12 fortification wrecks 50;
                    50 nation and _ai wrecks with no living def of the same name not changed.
                  - If a living area slot is zeroed again later, untouched wrecks drop to 0 again.
                  - WARNING: this job also stopped 26 armour tool processes by command line, some of
                    other jobs (mortars, tripods, fence).
                  - Test: destroy kv1s_42, pz6h, M2 halftrack; shoot the wrecks with a light AT gun
                    and a rifle; shells stop at the living hull figures; read game.log.
                  - Owner (Set 106): 50 nation and _ai wrecks take the base vehicle figures?
                  RESULT props (armour class files in resource/properties against every def and
                  model), checked: 1 line fixed (car1.ext "shiel2*" -> "shield2*", no value
                  changes), CRLF. Not run [T]. Records props.records.md; scan output in props/.
                  - Scan: 15443 defs (RobZ over vanilla), 5462 get armour areas. Matching rule
                    [V code]: first area in order whose pattern fits the volume name wins
                    (eGameEntityArmor.cpp:477-487); an area with no volumes covers all; patterns are
                    case sensitive, volume names lowercased.
                  - Hidden areas: car.ext body_back wins 0 volumes (63 hidden by body*);
                    tank_unarmed top level body1-5 hide 931; vanilla moto.ext engine 7.
                  - Dead patterns: cannon_ammo_box.ext "*shield*" (18 defs), spawner.ext (4 defs),
                    armor_jagdpanzer body6 and turret (2 defs). 21 macros no def calls; three files
                    no def includes: tank_addon.ext, tank_multyturret.ext, airborne_mp.ext.
                  - Volumes no area catches: tank 2755 (internal_components, vertical_drive, cupola
                    46, mantlet 39), cannon 168 (standl/standr 47 each), car 357 (fuel 52, glass 50+,
                    shield 18), armoured car 502 (turret2 and up 12: pattern "turret" is exact),
                    buildings 5960 (window 1428, floor 575).
                  - armor_mantlet names component "mantlet" in 209 defs, 41 defs define it. Tag
                    noDestroyedView is read by nothing. car shield threshold 5 against plate 7 reads
                    odd. armor_btr engine threshold koef 20: pierce hits never wear it.
                  - THIN PLATE WEAR (handed over earlier), confirmed [V code :157-158, :201-213, :268]:
                    wear per hit = T / durability for a passing shot, half that at or under the
                    threshold; durability is a fixed number, so thin plates wear SLOWER: body 4 mm
                    6.7 % per hit, 2 mm 1.7 %. Fix offered, not applied: durability as {pierce
                    {koef K}} (= K x T, :270), wear 1 / K whatever the thickness; K that keep the
                    4 mm body of today: body 15, wheel 5, engine 12.5, cabin 10. Touches 67 car defs.
                  - Owner (Set 107): the wear fix; body_back before body (63 volumes); armor_btr
                    "turret" -> "turret*" (12 volumes); areas for car fuel, glass, shields and
                    building windows, floors; the three unused files.
                  RESULT car (72 defs), checked: 59 files, CRLF, comments, own folder. Sheets
                  before and after compared; 6 np_sdkfz251_1 defs by text only (tool gap). Not run
                  [T]. Records car.records.md.
                  - 3ro (owner 92.1): shield 0 -> 8 [H1], gun mount 0 -> 15; def names sheld, gun_rot,
                    cabin corrected to the model names.
                  - fiataa35, isuzutx40_aa (owner 92.2 "opel"): mount and turret platform parts -> 2
                    (were 10 to 15, one 0); barrels keep 15 (86.2). MACE has 20 for the isuzu barrel.
                  - k50_tractor (owner 90.1 "opel"): body 3 -> 2, engine 3 -> 1.5, tracks 15 -> 20.
                  - np_sdkfz8 (owner 92.3): already reads the track standard 20; comment only.
                  - np_bm31 cab shield 0 -> 6 [G bm31_12]. np_sdkfz251_16 flame shields 0 -> 8 [I].
                  - Engineer trucks, inventory box -> 1 (crate rule of blitz3_6eng): bedford_eng (2),
                    gmc_eng (8), zis5eng (3), isuzutx40_eng (0.2), fiat35_eng (0.2).
                  - Setup: 28 dead lines, 3 misspellings, 168 hidden own figures taken out. 44 of the
                    changed defs read exactly as before.
                  - Reads 0, no source: as423 turret and gun, 3ro gun_stand, fiat35 detail1/2, guns of
                    bm13, np_bm31, isuzutx40_mort, gazaaa4m shield. Glass 0 kept.
                  - Owner (Set 108): as423 turret/gun and 3ro gun_stand 0; gazaaa4m shield 0;
                    isuzutx40_aa barrel 15 or 20 [M].
                  RESULT medB (tank_medium n to z, 81 defs), checked: 50 text files CRLF, 1
                  model file (pz4j__body1.vol, 8 bytes re-tagged, read only by pz4j.mdl), comments.
                  Armour library re-read all 52 changed defs; no picture sheets (tool out of memory).
                  Not run [T]. Records medB.records.md.
                  - pz4j, pz4j_vet split [G panzer4j]: hull was 80/30/20/26 on every part; now nose
                    80, glacis 20, side 30, rear 20, belly 10, driver plate 80, roof 12. Turret top
                    10 -> 16, skirts 10 -> 5, mantlet volume "mantled" 0 -> 50 (plate behind it [I]).
                  - pz5a [G panzer5a]: glacis 85 -> 80, lower glacis 82 -> 80, lower nose 62 -> 60,
                    roof, deck, belly 17/25 -> 16, turret roof 17 -> 16, mantlet 110 -> 94.7 (cast
                    100 x 0.9466), skirts 8 -> 5.
                  - Setup: 72 dead lines in 25 defs (pz4h shieldl61 -> shieldl6; t34 family dead
                    turret2 to turret5 blocks; su122 body4, body5, mantlet1); 191 hidden own lines
                    in 47 files made comments; read values unchanged.
                  - Reads 0, kept: ostwind, ostwind_ger2, welberwind "mantlet" (the flak gun cradle,
                    no Gates of Hell volume); su122 zipl1 (spares box).
                  - Unsourced, kept: pz5a rear step face 40; engine area figures.
                  - Owner (Set 109): flak tank gun cradles 0 -> 7 as other carriages (93.2)?
                  RESULT fort (construction, omaha, new_entity/beton; 71 defs), checked: 49
                  defs changed, CRLF, comments, own folders. Sheets before and after for the 12 defs
                  with armour changes; the rest by text. Not run [T]. Records fort.records.md.
                  - 45 ray cast defs now carry one comment block: the own mm line is never read, the
                    wall reads path x material factor x 1000, with the modelled range.
                  - beton: bunker walls 0.24 to 0.79 m = 24 to 79 mm, kept ([H1] TM-E 30-451: early
                    Westwall pillboxes 0.3 to 0.6 m, standard 2 m). Five concrete roofs were material
                    wood by props (0.69 m read 7 mm): now {material "concrete"} on the volume, about
                    69 mm [I, from the shared concrete texture]. Doors 6, shutters 5 kept.
                  - eg_omaha2 150 -> 80 [G hedgehog]; names cower* -> cover*. belgian_gate: ray cast
                    steel 5 to 42 mm -> own 80 [G belgian_gate]. crate8_art/_inf box 0 -> 3 [G crate4].
                    Dead names fixed on fence2000_4, fence2000_col2_cr, bunker_01_m.
                  - Unsourced, kept: dot_pz_door_l 50; concretetrencht00-08 own 20 material wood;
                    tents fabric 0.2; palatka_radio_tent is wood ray cast; concretetrencht03 body14
                    reads 0 (missing from the def).
                  - Shared files (not touched), same as N-77: material.set sand none, steel 0.1;
                    trench.inc has no armour area; construction_generic.inc covers only body*/roof*
                    (Gates of Hell also box*, wire*, wood*, door*).
                  RESULT btr (btr folder and marine/lcvp, 87 defs), checked: 55 files, CRLF, comments,
                  own folders. 38 after sheets; about 20 defs by text only (tool does not find them).
                  Not run [T]. Records btr.records.md.
                  - sdkfz7_2 [G]: cab 8 -> 14.5 (top 6 -> 8), bonnet and bed 3 -> 4, mantlet 7 -> 4.5,
                    side shields 10 -> 4.5, mount 10 -> 8, engine 2 -> 4.
                  - sdkfz4 [G panzerwerfer42]: engine 10 -> 8, launcher top and bottom 6 -> 10.
                  - sdkfz7 (Opel rule, no Gates of Hell figure): body 8/6 -> 2, engine 2 -> 1.5.
                  - steyr_rso (Opel rule): body 6 -> 2, back 5 -> 2, cab 3 -> 2, engine 10 -> 1.5,
                    fuel 1 -> 2; tracks stay 20 (owner 59.5).
                  - lcvp: sides 20 (read 55) -> 6.35, ramp 10 -> 6.35 [H, 1/4 in STS, two sources].
                  - Zero volumes given a figure: fuel 2 [G] on ab41, lancia; gun barrels [G] humber
                    20, staghound and _e1 20, staghound_mk3 25, np_234_3 25, np_250_9 20; np_250_9
                    turret1 10 [G]; np_250_1 MG shield 8 [G]; wanze shieldl3 5 [M]; np_t15 (M3 GMC)
                    shield front 15.9 [H], wings, sides, top 6.35 [H1], stand 7 (93.2).
                  - Setup: 105 dead lines in 42 files. np_t15: tags and component turret moved from
                    the dead turret block to turret0-6: test that the gun turns [T].
                  - Reads 0, no source: ab41 gun, detail1/2; staghound_e1 gun2; type93scout MG
                    shields; np_t15 cradle. Unsourced kept: lcvp rear 20, sdkfz7_2 frame 8/6, sdkfz4
                    boxes 6, ba11 sides and turret (fronts 13 [H1]), all zgkw303f values (held).
                  - Shared file: properties/armoredcar.ext wheel area 5; Gates of Hell 10 for
                    armoured cars (solid) and 0.5 for soft vehicles.
                  - Check refuel in game where a fuel volume line became a comment [T].
                  RESULT medA (tank_medium 0-9 and a-m, 88 defs), checked 18:35: 62 files, CRLF,
                  comments, own folders. Armour tool before and after on all 72 changed defs: every
                  volume slot reads the same. Not run [T]. Records medA.records.md.
                  - No main figure changed (all defs were split by earlier waves).
                  - Dead names made comments: 89 (turret4-7 on achilles, m10, m36; turret1/2 across
                    the Sherman family; archer body6/7; hetzer body1; m7 shield1-4; others).
                  - challenger_a30.mdl bone "sheildl3" renamed "shieldl3": the skirt script could
                    never cut the left front skirt plate before [T]. kblitz volume "turre" line made
                    a comment. m4a3m family hatch openings declared as holes.
                  - Hidden own figures made comments: 91.
                  - Unsourced, kept: stowage bins (archer, cromwell, comet, crusader), shields 5 on
                    achilles, m10, m36, hetzer skirts 5 to 10, m19 turret 13, m4a3m MG shield 15,
                    class engine and gun figures on grant_m3, hetzer, jagdpanther, jagdpanzer_iv_l48.
                  - Owner (Set 110): kblitz turret class 30 no source; jagdpanther engine deck inner
                    face reads 80 (as 105.1); Calliope tubes 25 (old own 40), neither sourced.
                  NOTE on times: the "checked" lines of canA, iascripts, light, mortars, tripods,
                  heavy, wrecks, props, car, medB, fort carried times written without reading the
                  clock; removed. All were checked between 18:13 and 18:35 on 2026-12-03.
                  WAVE 21 CLOSED 18:36: all 20 jobs handed back (16 entity groups, knock, materials,
                  props, iascripts). Usage after: weekly all models 11 %, Fable 5 % (no stop line).
                  Nothing run in the game; main mod not packed; nothing committed. CHANGES.md and
                  BALANCE.md (0zzu) updated. Open sets: 100 to 110, plus 96.4, 99.1, 99.2.
                  Shared file pass still to do after the owner answers: set/material.set,
                  properties/cannon_armor.ext (mortar tyres, stand area), properties/car.ext (wear,
                  body_back order), properties/armoredcar.ext, properties/tree.inc,
                  properties/construction_generic.inc.
            N-79  OWNER 2026-12-03, answers to Sets 100 to 110 (numbers as typed; reading in brackets):
                  "100.1 keep and fix" / "100.2 shouldn't it be straw over?" (bales read through the
                  straw material, not flat 0) / "100.3 yes" / "100.4 figur it out" / "101.1 all" /
                  "101.2 yes" / "101.3 yes, list all changes here that you plan to make" /
                  "102.2 yes" (= 102.1) / "102.3 tag" (= 102.2) / "102.3 remove after verifying they
                  are really dead when robz loads on top of vanilla" / "103.1 mace" / "103.2 M" /
                  "103.3 yes" / "104.1 check realistic figure" / "105.1 why is there 2nd plates"
                  (question, answered in chat, not built) / "105.2 keep" / "105.3 accept" /
                  "106.1 yes" / "106.2 list" / "107.1 yes" / "107.2 I don't understand" /
                  "107.3 I don't understand" (both explained in chat, not built) / "106.4 yes all"
                  (= 107.4) / "107.5 do it" / "107.6 check when loaded onto vanilla remove if still
                  unneeded" / "108.1 estimate" / "108.2 yes" / "108.3 keep" / "109.1 lookup" /
                  "109.2 yes" / "109.3 fabric, also fabric seems too high?" / "110.1 yes" /
                  "110.2 yes" (= list the solid wheel cars first) / "110.3 yes" / "110.4 source or
                  estimate if not possible" / "110.5 yes".
                  Still open: 96.4, 99.1, 99.2, 105.1, 107.2, 107.3.
            WAVE 22 STARTED 18:38 (Opus 5.5 medium, 6 jobs; brief E:/arsenal-tmp/wave22/BRIEF22.md).
                  Usage before: weekly all models 11 %, Fable 5 %.
                  static (material.set, tree.inc, construction_generic.inc, trench.inc, wall fixes,
                  bales, tents), scripts (102.x), classes (107.1, 107.4, 107.6, mortar tyres), tanks
                  (103.x, 109.1, 110.3, 110.4), softmg (104.1, 108.x, 110.5, 110.2 list), wrecks
                  (106.1, 106.2 list).
                  RESULT wrecks, wave 22 (owner "106.1 yes", "106.2 list"), checked 18:50: 12 wreck
                  defs, CRLF, comments. Not run [T]. Records E:/arsenal-tmp/wave22/wrecks.records.md.
                  - 106.1: 51 volume blocks 0 -> base living figures on np_sdkfz250_11,
                    churchill_mk_vii_77hv, six m4a3 / m36b1 _new, pz4e_hun, pz4f_hun, np_pak40_hun,
                    303_bren_tripod_aa. 36 more already read right. Left: sturmpz1_xx, t-38_xx (no
                    base named). None of these 50 names has a living def, so they only matter if
                    such units are added [I].
                  - 106.2: list E:/arsenal-tmp/wave22/wrecks/direction_mapped.md, 201 rows on 128
                    wreck defs. Least trusted: m26_pershing_vet_xx body3; m4a3e2_jumbo_76_vet_xx
                    body1; chi-to_2_xx body1, body2, turret; m5a1_eng_xx body1 (looks flipped);
                    brummbar_early_xx body1; stug3g_ace_xx, stug3g_vet_xx, stuh42_vet_xx body1; then
                    turan3 (2) body1, pz5d body1/2.
                  - Found: np_pak40_xx reads standr 0 against the living 7 (living def got the stand
                    after the wave 21 run). Wrecks of chi-ha, pzkpfw38t_aufk, jagdpanther need a
                    re-run after wave 22. Doubled same-name volume block after an include: the engine
                    merge is untested [T].
            N-80  OWNER 2026-12-03: "107.1 okay fix it based on described" (wear fix, already in the
                  classes job) / "107.2 fix" / "107.3 those other turrets may not actually be the
                  turret, so they will need to be looked up" / "105.1 fix". Passed to the running
                  jobs: classes builds 107.2 and looks up the 12 volumes of 107.3 (no pattern
                  change); tanks applies the inner face fix to is2/isu, pz6e, pz6bh.
            Q-103 Set 111, asked 2026-12-03 (wrecks): 111.1 fix the dozen suspect direction rows by
                  hand? 111.2 Pak 40 wreck right stand 7? 111.3 sturmpz1_xx, t-38_xx leave?
                  RESULT softmg, wave 22, checked 18:53: 27 files in car, btr, mg_tripods, CRLF,
                  comments. One sheet per changed def. Not run [T]. Records
                  E:/arsenal-tmp/wave22/softmg.records.md.
                  - 108.1 estimates [E]: as423 cradle box 0 -> 7, gun 0 -> 20 (as pak47 [M]); 3ro
                    pedestal 0 -> 7; fiat35 (6) and fiataa35 detail1/2 are spare wheels 0 -> 0.5;
                    isuzutx40_mort tube 0 -> 5. bm13 and np_bm31 rails already carry 2 [G] (the
                    sheet shows 0 only because the def switches bullets off on them).
                  - 110.5: type93scout MG shields 0 -> 6 [G]; ab41 gun 0 -> 20 [G], spare wheels
                    0 -> 0.5 [E]; staghound_e1 rocket rails 0 -> 2 [E]; np_t15 cradle 0 -> 7 [E].
                  - 104.1: ONE tripod leg figure 5 [E] (a tube leg = two thin walls; MACE Type 92
                    legs 5 [M] is the only game figure; no manual read, the search was refused).
                    7 -> 5 on Bren, M1919A4, M2HB, both Browning mounts, ZB-53, BESA, 7 Lafette defs;
                    3 -> 5 on Vickers Mk I / Mk IV and DS-39 legs (body area set 0 so own figures
                    count; frame keeps 3). Type 92 already 5. Maxim and SG-43 have trails, not legs.
                  - 108.2 NOT changed: the gazaaa4m "shield" volume is an old sideboard box, its mesh
                    is commented out and the def clears its ables; the real 4M mount had no shield.
                  - RISK: the classes job areas (stand*, shield*, fuel*) could hide these own
                    figures; re-check the sheets after that job.
                  - Owner (Set 112): legs 5 confirmed? Tubular trails and mortar bipods are 7 by the
                    old carriage rule: bring to 5 too?
            RESULT scripts, wave 22 (checked 19:03; 40 files show changed in set/interaction_entity and
                  set/stuff, all CRLF, no apostrophes in added comments; not run [T]).
                  Records E:/arsenal-tmp/wave22/scripts.records.md.
                  - 102.1 helmet chain: 6_5mm branch added (rand 0.85, c(500), as 6-5_rifle [I]).
                  - 102.1 double roll: body bleed, body damage, foot1l, foot1r now hmgun ELSE 7-7_rifle
                    (13x96 carries both tags). No figure changed.
                  - 102.1 cut_shield_part: shieldr10, shieldl7, shieldl9, shieldl10 added to on break.
                  - 102.1 unnamed volumes: mantlet1 counts as mantlet unless the def tags it gun (l335,
                    l335c, l35lf; ho-ri_1 keeps gun). tank.inc and safeties/safety_pool.inc.
                    cannon.inc: wheell1-4, wheelr1-4, standl1/2, standr1/2, stand_back, stand_front do
                    nothing on pierce; standl1/l2, standr1/r2 tear like standl, standr.
                  - 102.2 tag highvel_small on 7 rounds: bullet75 gerl.apcbc, gerp.apcbc, japl.aphe, aphe2,
                    aphe3; bullet76 us.apcbc, us3inch.apcbc. Rule [I]: shell_medium AP with filler, every
                    gun at 773 m/s or more.
                  - 102.3 removed as dead over vanilla (kept as comments): car.inc cabine_teared and
                    engine_teared; human.inc assault_rifle, bolt_r280; generic.inc plasma, size4;
                    dummy.inc big shell extra. smg kept (40 weapons carry it).
                  - Alerts: robz_human_two_bullet_classes, robz_dead_tag_returned,
                    robz_shield_part_unlisted, robz_mantlet1_tagged_body, robz_stand_link_twice
                    (run-time tag stand_link_torn, no new flag).
                  - Owner to decide (Set 113): highvel_small on 17pdr / 77 mm (AP without filler) and on
                    bullet75.ger.apcbc (740 to 750 m/s); stand_left1 / stand_right1; Hit: Shield report
                    list lacks r9, r10, l9, l10; 13x96 dead roll blood spawns twice (looks only).
                  - Outside the job: interaction_terrain/effects still has plasma branches.
            RESULT static, wave 22 (checked 19:03; material.set, tree.inc, construction_generic.inc and
                  99 defs, CRLF; not run [T]). Records E:/arsenal-tmp/wave22/static.records.md (187 lines).
                  - material.set steelEquivalent: steel 0.1 -> 0.3, concrete 0.1 -> 0.07, wood 0.01 ->
                    0.015, straw 0.001 -> 0.003, sand 1.0 -> 0.03, ground 1.0 -> 0.02, rock 1.0 -> 0.06,
                    ice 1.0 -> 0.02. New: fabric 0.001, glass 0.001, misc 0.01 (no volume uses them yet).
                  - tree.inc bole 3 -> 10. construction_generic.inc: box*, wire*, wood*, door*, floor*
                    ray cast; new window area own 0.01 (was 0.2) [E].
                  - 60 log bunker defs read own figures: earth-backed walls 20, roofs 15 (20 from 1.0 m),
                    Japanese walls 27, roofs 23, tunnel_jap 20/15 [E]/[H].
                  - dzot body1-11 material ground: 35-431 -> 7-86 mm. Hay bales through straw 2.5-5.1 mm.
                    Tents 0.01. Trench cells ardenn_trench_01-07 50 -> 20. concretetrencht00-08 own 30
                    concrete. bush_nor_06/07 1925 -> 39 mm. dot_pz_door_l ray cast steel 44 mm.
                  - Side effects: brick house wall 30 -> 21, bunker_01_b 76 -> 53, sandbags 336-650 ->
                    10-20, steel door 6 -> 18, wooden house 4-5 -> 6-7, ru3room 15 -> 10.5 mm.
                  - Listed, not changed (Set 113): hollow _vietnam objects read too thick at steel 0.3
                    (kastrulya 140, kazan 222, kreslo 84-108, interset* 23-213 mm), belgian_gate_x
                    14-187 mm, corps1 406 mm; vanilla-only defs bags_big (1311 mm, no material),
                    house_ru3room01, a_house_301, house_wood122; dzot class armor_heavy.
                  - Edge found by the main session [V code]: wear only adds up on a material that has
                    wound blocks (eGameEntityWound.cpp:154). straw, ice, rock, ground, fabric, glass,
                    misc have none: a dzot on ground, bales and tents never wear down, only one blow
                    that breaks them alone counts.
            N-81  OWNER 19:03 2026-12-03: "What models are missing an x model so that they can be
                  destroyed by the durability system. Also is does the durability system have issues or
                  edge cases compared to realisitc". Lookup job started (read only, list in
                  E:/arsenal-tmp/wave22/nowreck/list.md). Read in the code [V code]:
                  - No wreck entity: SetSkeleton logs "SetSkeleton() failed" and returns
                    (eEntityAPI.cpp:91-95); the living model stays, the death script goes on.
                  - Wear per shot = max((E - thr) x T / (T - thr), 0.5 x T) / durability, counted from
                    the threshold up, also when the shot did not go through (eGameEntityArmor.cpp:158,
                    :211). Broken when wear reaches what is left (:162). Blast: E / durability (:206).
                  - Wear is kept per spot within the material damage radius on the same part, or per
                    volume with whole_wound (eGameEntityWound.cpp:272-300). Wear never thins the plate
                    for bullets: remaining thickness is read only by blast (edamageblastwave.cpp:339).
                  - Ray cast walls take durability from a rough size (smallest half side of a box, cube
                    root of volume), not the real path (:96-102).
            N-82  OWNER 19:04 2026-12-03: "Also change in rule. Gun barrel thicknesses should be sourced or
                  approximated." Replaces 86.2 (barrels kept). Survey job started, read only: what every
                  barrel volume reads now and a proposed figure (wall, not diameter); records
                  E:/arsenal-tmp/wave22/barrels.records.md. Applied after the class and tank jobs end
                  (same files).
            RESULT classes, wave 22 (checked 19:06; car.ext, car1.ext, cannon_armor.ext changed, CRLF, no
                  apostrophes; 3 files removed; not run [T]). Records E:/arsenal-tmp/wave22/classes.records.md,
                  row list classes/changes.txt (835 volume rows changed).
                  - 107.1 car.ext pierce durability value -> koef: body 15, engine 12.5, wheel 5, cabin 10.
                    Wear per piercing hit: body 2 mm 1.67 -> 3.3 %, wheel 0.5 mm 2.5 -> 10 % (a tyre
                    breaks in 10 rifle hits, was 40), engine 2 mm 1.33 -> 4 %, cabin 1.5 mm 10 -> 10 %.
                  - 107.2 body_back before body, thickness 2 [G]: 63 bodyback volumes read its settings
                    (threshold 3 -> 1, no calibre gate, durability fixed 50); 5 volumes 4 -> 2.
                  - 107.4 new areas, placed last: fuel* 2 [G] (10 volumes 1 -> 2); glass*, window*,
                    windshield* 0.1 [G] (33 volumes 0 -> 0.1, 5 blitz windows 2 -> 0.1); shiel2 5;
                    cannon stand area 7 (11 volumes 0 -> 7; pak44 standl/standr 10 -> 7).
                  - 86.1 armor_mortar wheels w(10) -> w(0.5) (only type4_200mm and its elite copy).
                  - 107.3 no turret* area: the 12 volumes are ring mounts (m20, m8), a gun post (250_9),
                    Flak 38 shield wings (251_17), shield plates and cradle (np_t15); all read own figures.
                  - 107.6 removed (not in vanilla, included by nothing): properties/tank_addon.ext,
                    tank_multyturret.ext, airborne_mp.ext. Copies: E:/arsenal-tmp/wave22/classes/removed.
                  - 110.2 tyre list: combat or run-flat M2/M3/M16 halftracks, M3 scout car, Sd.Kfz. 234,
                    BA-64; unconfirmed BA-11, Daimler; solid then pneumatic Lancia 1ZM; solid unconfirmed
                    Type 93; no source 13 others.
                  - The softmg own figures of this wave still read as written (job scan).
                  - Owner to decide (Set 114): threshold koef 0.75 on body and engine; body_back koef 25
                    with calibre 12 gate; car1.ext (fiat35_eng) body durability and gate; pak44 trails
                    10 or 7; Type 4 20 cm wheels 10 or 0.5.
            RESULT nowreck (read only, checked 19:07; list E:/arsenal-tmp/wave22/nowreck/list.md, 129 rows).
                  - 792 living entities checked; 129 have no wreck entity of their own name, 70 of them on
                    a buy card line. Every vehicle, gun and ammo box needs name + _xx (prop vehicle,
                    vehicle.inc); car.inc _x is never reached (no def has prop dead_vehicle); trench
                    props need _x (fortify.inc).
                  - Per folder (all / on a card): tank_medium 16/14, tank_heavy 6/3, tank_light 6/6, btr
                    12/8, car 6/6, cannon 22/9, mg_tripods 5/4, mortars 1/1, ammo_box 18/18, off_map 1/1,
                    airdrop 3/0, marine 9/0, airborne 1/0, train 1/0, fortify 22/0.
                  - Most are variant defs (_ss, _hungarian, _single, _vet, _elite) beside a base unit
                    whose wreck exists; the engine adds the suffix to the def name, so the base wreck is
                    not used. Not run in game [T]. Fix asked in Set 115.
            RESULT tanks, wave 22 (checked 19:10; 31 files, CRLF, dated comments; not run [T]).
                  Records E:/arsenal-tmp/wave22/tanks.records.md, sheets tanks/sheets/compare.txt.
                  - 103.1 Chi-Ha 47 and 120 turret front 25 [I] -> 57 [M] (well above historical 25-33).
                  - 103.2 38(t) Aufklaerer hull as Ausf. M [G]: superstructure front 50 -> 15, sides 30 ->
                    15, nose 50 -> 15, lower rear 8 -> 10, glacis 12 -> 10, engine (8 15 15 10) -> (6 15 6 8).
                  - 109.1 Ostwind (2) and Wirbelwind mantlet 0 -> 7 (towed flak cradle figure).
                  - 110.3 Jagdpanther x3 body3 front (inner face) 80 -> 0.1.
                  - 105.1 inner faces -> 0.1, outer faces unchanged: IS-2 x6 body2 rear; ISU-122 x4 and
                    ISU-152 x2 body2, body5 rear; Tiger x5 body2 rear, body3 front and rear; King Tiger
                    x3 body2 rear, body3 front. Picked by geometry (face 100 % covered by another volume).
                  - 110.4 Calliope tubes 25 -> 2 [E]. kblitz ball turret 30 -> 20 [H], housing 25 -> 30 [H];
                    which volume is ball and which housing is read from the model shape [I].
                  - Listed, not changed: mixed faces (is2 body2 top, isu body4 front and rear, pz6e body1
                    front 88 % inner, pz6e body3 top, pz6bh body2 top, body bottoms).
            WAVE 22 CLOSED 19:10 (6 jobs: wrecks, softmg, scripts, static, classes, tanks). CHANGES.md and
                  BALANCE.md 0zzv written. Nothing run in game, main mod not packed, nothing committed.
                  Still running: barrel survey (N-82). Started: wreck re-run for the vehicles changed here.
            RESULT barrel survey (read only, back 19:13; records E:/arsenal-tmp/wave22/barrels.records.md,
                  plan E:/arsenal-tmp/wave22/barrels/plan.tsv). Nothing changed.
                  - 658 living defs read; 538 barrel volumes, 71 cradles (gun_rot*) on the same area.
                  - Now: 337 read a class area (armor_medium 25, armor_light 15, spa_light 25, heavy 30,
                    mortar 5); the cannon class gives the gun area the turret figure (7, mortars 5; 45
                    volumes); 132 read an own gun setting; 68 an own volume line; 1 reads 0.
                  - Proposal: [G] where Gates of Hell has the vehicle or gun (388 volumes, 118 would
                    change); else [E] wall at mid length by calibre c: rifle MG 5, heavy MG 9,
                    autocannon and small AT 0.35 c, high velocity 0.30 c, medium velocity 0.25 c,
                    howitzers 0.20 c, mortars 0.08 c (133 volumes, 127 would change). No [M], no [H]
                    (no published outer diameters found). The fractions are not checked on a real barrel.
                  - Gates of Hell uses steps (15, 20, 25, 30, 50), not walls: 20 mm gun 15 against a
                    real wall near 7; 203 mm 30 against near 40.
                  - Scripts: a pierced tank gun rolls pierce_gun_main (bullets 0; AT rifle and 20 mm only
                    on light tanks and armoured cars; shells 0.5 to 1.0) to break or destroy the gun; on
                    towed guns an AT rifle pierce always breaks it, an AP shell destroys 15 %. A broken
                    gun AREA has no branch; HE on the face does nothing to the gun.
            Q-104 Set 117 asked 19:13: 117.1 Gates of Hell steps or wall formula; 117.2 where to write;
                  117.3 cradles; 117.4 other-version figures; 117.5 rockets and flame projectors kept.
            RESULT wreck re-run after wave 22 (checked 19:18; 27 wreck defs, 55 volumes; not run [T]).
                  Records E:/arsenal-tmp/wave22/wrecks2.records.md, sheets wrecks2/sheets.
                  - IS-2 wrecks x5 body2 rear 60 -> 0.1; ISU-122 x3 and ISU-152 guard body5 rear 60 -> 0.1
                    (inner on the wreck too). ISU body2 rear and pz6e_ace_xx body2 rear are outer on the
                    wreck: kept.
                  - Tripod wreck legs 7 -> 5 (8 defs); ds39_xx legs 0 -> 5, frame 0 -> 3; Vickers frames
                    0 -> 3.
                  - as423_xx, 3ro_xx, fiataa35_xx, ab41_xx, staghound_e1_xx, np_t15_xx, qf17_43_xx brought
                    to the living figures.
                  - Game-only wrecks (no mod copy) read 0 on most hull and turret faces under the split:
                    chi-ha47_xx, chi-ha120_xx, ostwind_xx, ostwind_ger2_xx, welberwind_xx, m4a3c_xx,
                    is2_xx, isu122_xx, isu152_xx, type93scout_xx; some faces on pz6e, pz6e_ger2,
                    veteran_tiger, pz6bh, pz6bh_ger2 wrecks. Wave 21 swept mod files only: other split
                    vehicles with a game-only wreck likely read the same. List wrecks2/vanilla.txt.
            Q-105 Set 118 asked 19:18: 118.1 mod copies of game-only wrecks; 118.2 faces inner on the wreck
                  only; 118.3 pz6e_ace_xx turret1/2 at 0.
            N-83  OWNER 19:25 2026-12-03: "No put the aufk back to its old armor values, it didn't use the m".
                  DONE 19:25: pzkpfw38t_aufk.def restored from the copy of before the tank job (superstructure
                  front 50, sides 30, nose 50, lower rear 8, glacis 12, engine t(8 15 15 10)), plus one
                  dated comment. 103.2 is withdrawn. It has no wreck def, so no wreck follows. Not run [T].
            N-84  OWNER 19:26 2026-12-03: "You can adjust it just use that heavier armored model as a reference".
                  Read as: the Aufklaerer hull follows the heavier 38(t) Ausf G of Gates of Hell (pz38t_g.ext).
                  The restored def already does (split of 2026-11-29): no figure changed, comment added.
            N-85  OWNER 19:28 2026-12-03, after the answer that wrecks inherit areas but not own volume figures:
                  "Okay copy the x files over and adjust them as needed then". Read as 118.1 yes: base game
                  wreck defs that read low or 0 under the split get a mod copy at the same path with the
                  living figures. Job started 19:28 (records E:/arsenal-tmp/wave22/wrecks3.records.md).
            N-86  OWNER 19:41 2026-12-03 (answers 117.1): "Look at actual real measurements only for barrel
                  thicknesses and then devise a scale from that. Then check the scale makes sense".
                  So: no Gates of Hell steps for barrels. Research job started 19:41 (measured outer
                  diameters and tube weights only; records E:/arsenal-tmp/wave22/barrels2.records.md).
                  Nothing applied until the scale is checked and shown to the owner.
            RESULT barrel scale (research only, back 20:05; records E:/arsenal-tmp/wave22/barrels2.records.md,
                  data barrels2/data.tsv with sources, scale barrels2/scale.tsv 192 rows). Nothing changed.
                  - 37 barrels with measured numbers, ALL from published tube weight and length (mean wall
                    of a steel tube); no published outer diameter was found anywhere. 26 in the fit, 5 held
                    out, 6 weak. Breech share taken off where the weight includes it: 20 % sliding block,
                    5 % screw breech [I] (measured on 3 guns, 15-24 %).
                  - Mean wall = k x calibre: rifle MG 8.5 mm fixed; heavy MG 1.19; guns 20-57 mm 0.74;
                    high velocity 75 mm up 0.63; medium velocity 0.49; howitzers 0.46; mortars 0.085.
                  - Checks: hold-out 4 of 5 within 15 % (QF 3.7 in AA -30 %); hoop stress under yield with
                    margin 1.5-2.4 on three guns (pressure alone needs only 0.15-0.25 c at the chamber);
                    mod guns jump: Tiger 88 mm 30 -> 55, Sherman 75 mm -> 35, IS-2 122 mm 30 -> 75, Pak 36
                    20 -> 27, 20 mm -> 15, MG 34 -> 8.5, DShK 7 -> 15, 81 mm mortar 5 -> 7, sFH 18 30 -> 70.
                  - Weak: the mean overstates the exposed barrel (thick at the chamber, thin at the
                    muzzle); mid length is about 0.6-0.8 x the mean [I], not measured. Few barrels for MGs,
                    20 mm and mortars; no howitzer over 105 mm; no German, Japanese or Soviet tube weight.
                  - In play: AT rifles and 20 mm still pierce MG and 20 mm barrels, no longer barrels of
                    37 mm and larger guns.
            Q-106 Set 119 asked 20:05: 119.1 mean wall as measured or mean x 0.7; 119.2 apply.
            RESULT wreck job 3, base-game-only wrecks (checked 20:13; 149 new wreck defs, CRLF; not run [T]).
                  Records E:/arsenal-tmp/wave22/wrecks3.records.md (246 rows), sheets wrecks3/sheets.
                  - 658 living defs: 325 wreck in the mod, 87 no wreck anywhere, 246 wreck only in the base
                    game; of those 88 read fine, 9 nothing to compare, 149 read low (148 with faces at 0)
                    and were copied (def only, same path): btr 29, cannon 9, marine 1, tank_heavy 24,
                    tank_light 28, tank_medium 58. 682 volume blocks written with the living figures.
                  - [I]: 289 volumes mapped by face direction, 31 faces took the plate of that direction.
                  - 338 faces are inner joints on the living vehicle but outer on the wreck: left as they
                    read (322 at 0, 16 at 8-13), list wrecks3/listed.txt. Asked in Set 120.
                  - 728 debris volumes with no living volume stay. The copies override the base defs.
            N-87  OWNER 20:51 2026-12-03: "Can we just copy the living model into the x and xx and keep the old
                  meshes without breaking the meshes, textures, or animations?" Answered: yes for the hit
                  volumes (they hang on bones by name, apart from meshes and .anm); risks: bones missing
                  on the wreck, crushed wreck shapes, torn parts. A no-volume wreck would keep the living
                  volumes by itself (eEntityAPI.cpp, CopyFrom only when the wreck has volumes) [T].
                  OWNER: "Copy them". Job started 20:51: living volumes into the wreck models, meshes kept
                  (records E:/arsenal-tmp/wave22/wrecks4.records.md). Overtakes 118.2, 118.3, 120.1 and the
                  direction-mapped rows of Set 111 where a wreck gets the living volumes.
            RESULT wreck job 4, living volumes into wreck models (checked 21:11; not run [T]).
                  Records E:/arsenal-tmp/wave22/wrecks4.records.md; lists wrecks4/left.txt, drops.txt,
                  overhang.txt. Undo: node E:/arsenal-tmp/wave22/wrecks4/restore.js --write.
                  - 340 wreck .mdl now hold the living hit volumes (167 mod files changed, 173 copied from
                    the base game to the same path), for 454 living vehicles. 374 wreck defs written (298
                    changed, 76 copied). 1567 .vol files added, none overwritten.
                  - Volumes: 2667 replaced, 2069 added, 6 re-hung on a parent bone, 829 dropped (790 on
                    parts the wreck lacks), 1419 wreck-only kept. Text outside the volume blocks of every
                    .mdl is byte for byte the original; meshes, textures, .anm untouched.
                  - check.js: 340 groups, 0 bad (bones and .vol exist, shapes equal the living ones, every
                    side reads as the living vehicle after death). Model check tools as before (expcheck
                    91 -> 93, both warnings already in the source models).
                  - Left alone, 70 wreck models (117 living vehicles): 30 main bone rotated or crushed
                    (pak40, pz1b, jagdpanther, bt7 family, isu152 ...), 10 shared wreck model, 9 same def
                    name in several folders, 9 no body bone, 6 turret or gun bone missing, 6 plain Entity
                    wrecks (the game keeps the living volumes there). They keep the figures written by
                    the earlier wreck jobs.
                  - Risks [T]: 30 volumes reach past the wreck mesh (jagdtiger gun 66 units past the broken
                    barrel; chi-ri, zis30, ho-ri, qf17, vickers guns about 20); utility volumes now on
                    wrecks (inventory, crew, fuel, ram, sticky, hole_*, zip*).
            Q-107 Set 121 asked 21:11: 121.1 utility volumes on wrecks; 121.2 gun volumes past broken barrels;
                  121.3 the 70 left wrecks; 121.4 pack and test.
            N-88  OWNER 21:46 2026-12-03, answers (after an app restart; armorview L-22 tool job running):
                  119.1 "pick" (mean x 0.7). 119.2 "yes". 121.1 "yes". 121.2 "keep the old gun volumes and
                  adjust their thickness then". 121.4 "no" (no pack yet). 115.1 "they should all have
                  wrecks by borrowing from another model no? SS, vet, and elite all work this way.
                  Hungarian may still need to be grabbed from mowas2 valor". 115.2 "yes". 115.3 "Update
                  them based on sources and if not possible approximation". 121.3 "keep". 111.1 "fix
                  those". 111.2 "yes". 111.3 "remove". 112.1 "yes". 112.2 "yes". 114.1 "look it up".
                  114.5 "0.5". 114.6 "yes and apprxoimate others". 116.1 "whats the source, link it".
                  116.2 "I dont understand". 99.1 "source". 99.2 "yes". 96.4 "what is realistic and what
                  does it mean in a practical sense". 114.2 "no". 114.3 "yes". 113.2 "no, but spalling
                  needs to better divided into the total shell energies at their max range". 113.1 "yes
                  for all". 113.3 "yes". 113.4 "yes". Not answered: 114.4, 118.2, 118.3 (the last two are
                  overtaken by wreck job 4). Then: "commit and push".
                  Main session readings (mine, not the owner): 115.1 = make the missing variant wreck defs
                  point at the base unit wreck model; nothing is copied from the Valour mod (folder
                  "# v a l o u r" is installed) without a fresh yes, Hungarian Tiger and Panther borrow
                  the German wreck first. 115.3 = non-buyable units get a borrowed or approximated wreck
                  too. 111.3 = remove the sturmpz1_xx and t-38_xx wreck defs if nothing uses them.
            WAVE 23 PLAN (two writers never share files): 1 barrels (living defs, scale x 0.7, own gun
                  lines, cradles 7); 2 wrecks5 (wreck folders: utility volumes out, old gun volumes back
                  with the barrel thickness, 111.1, 111.2, 111.3); 3 variant wrecks (new wreck defs
                  only; ammo box and non-buyable list); 4 static2 (material wound blocks, hollow props 2,
                  three base object copies, car.ext body_back rule 114.3); 5 lookups, read only (Pak 44
                  trails, tyres, Type 41 shield, Chi-Ha source links, soldier absorb 96.4, spall by shell
                  energy at max range 113.2); applied after job 1 (same defs): mortar bipods 5, Type 90
                  mount 7, tyres.
            WAVE 23 STARTED 21:50 2026-12-03 (usage before: weekly 14 %, Fable 7 %). Baseline commit
                  124b22318 (pushed). Brief E:/arsenal-tmp/wave23/BRIEF23.md. Five jobs, Opus 5.5 medium:
                  - barrels: living defs in entity/-vehicle, barrel = measured mean wall x 0.7, cradles 7.
                  - wrecks5: existing wreck files; utility volumes out, old gun volumes back with the
                    barrel figure, direction rows, np_pak40_xx stand, sturmpz1_xx / t-38_xx removal.
                  - variantwrecks: new wreck defs only, borrowed from the base unit; Valour only reported.
                  - static2: wound blocks for materials without them, hollow props 2, three base-game
                    def copies, car.ext body_back rule.
                  - lookups (read only): Pak 44 trails, tyres, Type 41 shield, Chi-Ha 57 source,
                    soldier absorb 70 or 75, spall classes by shell energy at max range.
                  Also running: armorview gap L-22 tool job (C:/dev/as64/src/tools/armorview).
            N-89  OWNER 21:54 2026-12-03: "115.1 only as a backup, and you can break this rule only here" and
                  "114.4 bring it in line".
                  - 115.1: wreck files may be copied from the Valour mod ONLY for units with no usable
                    wreck in the mod or base game, after borrowing from a same-hull unit failed. The
                    no-copy rule for other mods holds everywhere else. Passed to the variantwrecks job;
                    list of copies in E:/arsenal-tmp/wave23/variantwrecks/valour_copies.md.
                  - 114.4: Fiat truck class file follows car.ext (areas, wear koefs, calibre gate).
                    Passed to the static2 job.
            N-90  OWNER 22:01 2026-12-03: "batch commit and push"; "Are all non wreck entities updated then?";
                  "you can drop the chi ha 120 source check"; "Sweep the base game objects that are not
                  already updated by the mod".
                  - Commit and push: each wave 23 job as its own batch once checked (my reading).
                  - 116.1 Chi-Ha source check dropped; turret front 57 [M] stays. Lookups job told.
                  - Sweep job started (read only): base-game static objects with no mod copy, readings
                    under the mod material table; lists in E:/arsenal-tmp/wave23/sweep/ (all.tsv,
                    wrong.tsv). Fixes only after the owner sees the list.
            RESULT barrels, wave 23 (checked 22:08; 438 living defs, CRLF, no apostrophes in added
                  comments; committed and pushed as 8ef7271c9; not run [T]).
                  Records E:/arsenal-tmp/wave23/barrels.records.md, table barrels/final.tsv (609 rows).
                  - Barrel = measured mean wall x 0.7 [E on the 0.7]: 495 changed (hv 179, small 131,
                    how 93, mv 66, mortar 15, rifle MG 7, heavy MG 4), 16 already right.
                  - Cradles 7: 55 changed, 16 already 7. Kept: 26 rocket volumes, 1 flame projector.
                  - Examples: Tiger 30 -> 39, Panther 30 -> 33, Pak 40 25 -> 33, Sherman 75 25 -> 26,
                    IS 122 30 -> 54, ISU-152 30 -> 52, Pak 36 20 -> 19, Flak 38 15 -> 10, DShK 7 -> 11,
                    Maxim 7 -> 6, sFH 18 30 -> 48.
                  - Form: 143 defs one own gun area line; 256 defs gun area 0 plus own volume lines
                    (barrel N, cradle 7, breech kept); sdkfz234 Gun volume: barrel faces 26, Saukopf
                    faces kept. Reader proof: 550 readings changed, all barrel or cradle; 269 mantlet
                    and 212 breech volumes unchanged.
                  - Open: wreck barrel figures follow in job wrecks5.
            RESULT lookups, wave 23 (read only, checked 22:08). Records E:/arsenal-tmp/wave23/
                  lookups.records.md, plan lookups/plan.tsv (184 rows), lookups/ap_energy.tsv.
                  - 114.1 Pak 44 trails: no published figure; estimate 10 [E] (beam strength).
                  - 114.6 tyres: combat group 2: [H] M2, M3 family, M16, M3A1 scout, Sd.Kfz. 234;
                    [H1] BA-64; [I] M4 half-track, M8, M20, Staghound, Daimler II, Humber, BA-11.
                    Others 0.5. A 2 tyre breaks after about 6 hits against 48 unless wheel
                    durability rises: 96 keeps 48 hits, 240 about five times that.
                  - 99.1 Type 41 shield 3 [H1]; like guns agree (Type 94 1/8 in, Type 92 4 mm).
                  - 116.1 dropped by the owner; 57 = 25 + 32 mantlet [I], stays.
                  - 96.4 absorb: damage = max(damage x energy share - absorb, 0), only with an item
                    tagged armor. Rifle, MG, pistol damage 15 to 35: 70 and 75 both block all; they
                    differ only for the HMG (75 damage: 5 through at 70, 0 at 75). Head script still
                    kills a helmeted man 95 % (rifle, MG), 70 % (pistol). Real helmet about 30 to 32.
                  - 113.2 spall by energy at max range (MJ): under 0.5 none; 0.5-1.25 highvel_small;
                    1.25-2.4 highvel_medium; 2.4-4 highvel_big; 4 up highvel_verybig. 104 AP rounds:
                    44 stay none, 13 keep their tag, 47 change. Drag model simplified [I].
                  Apply job started 22:08: bipods 7 -> 5, Type 90 mount 7, Type 41 shield 3, Pak 44
                  trails 10 [E], tyres (2 with durability 96 [E]), spall tags per the table.
            Q-108 (Set 122, asked 22:08): 122.1 cradles around the barrel root on Elefant, StuG III F,
                  BT-5: 7 (now) or the barrel figure. 122.2 combat tyre toughness: 96 (same hits as
                  before, now) or 240. 122.3 helmet and vest absorb: keep 70 / 75 or real 30 / 32.
            RESULT static2, wave 23 (checked 22:10; 37 files, CRLF, no apostrophes in added comments;
                  committed and pushed as cd9260124; not run [T]).
                  Records E:/arsenal-tmp/wave23/static2.records.md.
                  - 113.1 material.set: durability, damage radius and wound blocks added, all [E]:
                    straw 20 / 1.0, ice 5 / 1.5, rock 10 / 1.5, ground 15 / 1.5, fabric 20 / 1.0,
                    glass 1 / 0.5, misc 10 / 1.0. Water and steelball left (no wall uses them).
                  - 114.3 car.ext body_back: calibre 12 gate, durability value 50 -> koef 25.
                  - 114.4 car1.ext (only fiat35_eng) in line with car.ext: body 4 gate 12 koef 15,
                    body_back 2, engine 6 thr 3 koef 12.5, wheel 2 koef 5, cabin 1.5 koef 10. Body
                    wear per passing hit 50 % any calibre -> 3.3 % from calibre 12.
                  - 113.3 hollow props: 17 defs (interset sets, kastrulya, kazan, kreslo) steel
                    parts own 2 [E], were 22.8 to 213.5 mm.
                  - 113.4 base-game copies: house_ru3room01 7 part defs (brick: walls own
                    max(21, reading), timber roofs 1, doors 1); a_house_301 10 part defs through
                    ground: walls 14-18 -> 3.9-5.1 mm. bags_big not copied (already sand, 39 mm;
                    the earlier no-material note was wrong). house_wood122 not copied (in line).
                  - Left for the owner (Q-109): sand has no durability block; a_house_301add;
                    hr3r entr0 / entr1 own 100 outside any area; hr3r_tube roofs; proposals for
                    belgian_gate_x, corps1 (406 mm), bunker_win_02, budda statues.
            RESULT variantwrecks, wave 23 (checked 22:12; 96 new files: 73 defs CRLF with dated header,
                  23 model files from Valour; committed and pushed; not run [T]).
                  Records E:/arsenal-tmp/wave23/variantwrecks.records.md.
                  - Recheck of the 129: none had a wreck under any name. 18 ammo boxes, 5 meant to
                    have none, 106 truly missing: 73 now have a wreck, 33 still do not.
                  - Defs: btr 13, cannon 16, car 5, mg_tripods 5, mortars 1, tank_heavy 6, tank_light
                    5, tank_medium 14, marine 2, train 1, fortify _x 5. Def in the base wreck folder
                    pointing at the base wreck model, figures = what the living def reads.
                  - Corrections: pz3_m_ss -> pz3n_xx/pz3_m_xx.mdl; bredam31 wreck def is 21_xx;
                    solothurn_hun has solothurn_s18_100_hun_xx; crane_rail1 -> crane_rail_xx.mdl;
                    pzkpfw38t_aufk -> pz38t_b_xx (38(t) B turret on the wreck [I]).
                  - Valour copies (owner N-89, backup only): skoda_75mm_gebirgskanone 16 files,
                    4_2_inch_mortar_m_2 7 files (from 107mm_m_2_xx). List in
                    E:/arsenal-tmp/wave23/variantwrecks/valour_copies.md. Hungarian Tiger and
                    Turan borrow pz6e_xx and turan1_xx (Valour has exact ones, not copied).
                  - Still no wreck: kblitz; 7 vanilla gun pieces; ships bk1124_k, s100_k, u-boat,
                    ya5_k, destroyer_k, adn_destroyer, lci(l); 18 fortify pieces.
                  - Ammo boxes (crate7.mdl, no wreck anywhere): candidates crate_x, crate1_x to
                    crate5_x (base entourage/x), trench_box_01_x to 04_x (mod). Nothing created.
                  - Q-110 (Set 124): Valour exact wrecks for pz6e_hun, pz6e_hun_vet, turan1_44 or
                    keep borrowed; ships own _x model after a test; which crate wreck for the boxes.
            RESULT wrecks5, wave 23 (checked 22:18; 950 files in wreck x folders: 399 defs and 260 mdl
                  changed, 289 .vol and 2 defs deleted; CRLF, braces balance, no apostrophes in added
                  comments; committed and pushed; not run [T]).
                  Records E:/arsenal-tmp/wave23/wrecks5.records.md; restore wrecks5/restore.js
                  (dry run unless --write).
                  - 121.1: 1215 utility volumes added by wreck job 4 removed from 260 models
                    (inventory, inbody, hole_*, ram, highlights_mto, zip*, inturret, crew, sticky,
                    turret_repair, fuel, incasemate, touch); 694 def blocks and 289 unused .vol gone.
                    Utility volumes the original wreck had stay.
                  - 121.2: 125 gun volumes back to the original wreck shape; 182 already matched; 40
                    exist only as living copies, kept. 475 volumes in 440 wreck defs read the barrel
                    figure of barrels/final.tsv [E]. sdkfz234 Saukopf faces kept.
                  - 111.1 [I]: 28 defs on left wrecks corrected by geometry (np_sdkfz251 family,
                    pz1b, jagdpanther top 40 -> 25, t34_2_ger and t34_3_43 bottom 0.1 -> 20, turan3
                    front 0.1 -> 75).
                  - 111.2: np_pak40_xx standr 0 -> 7 (no standl in the wreck model).
                  - 111.3: sturmpz1_xx.def, t-38_xx.def removed (copies in wrecks5/removed/).
                  - Faults made and fixed inside the job: line breaks in 278 defs, a gun block in
                    the wrong place in 7 defs, NaN in 2 defs. Final check 0 FAIL.
                  - Left: 9 plain Entity wreck defs with no own volumes; 77 final.tsv volumes not in
                    their wreck model.
                  - Q-111 (Set 125): delete the now unused sturmpz1_x and t-38 folder assets;
                    map/multi/5v5_narva/01.mi places Entity t-38 twice, which has no def (old).
            RESULT apply, wave 23 (checked 22:22; 93 files: 45 living defs, armoredcar.ext, 47 ammo
                  files; CRLF, no apostrophes in added comments; committed and pushed; not run [T]).
                  Records E:/arsenal-tmp/wave23/apply.records.md.
                  - 112.2 mortar bipods 7 -> 5 [E]: ml_3_inch_mk_ii, sgrw_34, sgrw_34_vet (9 volumes).
                    pm_38 wheeled carriage counts as a trail, stays 7.
                  - 99.2 t90_75m mount 0 -> 7. 99.1 Type 41 shield 7 -> 3 [H1] (it read 7 from the
                    turret area, not 3 as the notes said). 114.1 pak44 standl / standr 7 -> 10 [E].
                  - 114.6 tyres: found that armoredcar.ext:172 still gave every armoured car tyre 5
                    (82 defs, 272 volumes); wave 22 reached only car.ext. Now class line 0.5; 158
                    volumes in 39 defs read 2 with wheel pierce durability 96 [E]; 114 volumes in 43
                    defs read 0.5. Hits to break about 48 either way; the old 5 broke in 3 to 5.
                  - 113.2 spall tags by energy at max range: 47 AP rounds: 24 none -> small, 10 none
                    -> medium, 3 none -> big, 4 small -> medium, 3 medium -> big, 3 big -> verybig.
                    Tags read only by tank_light / tank_medium / tank_heavy.inc and tank.inc. The
                    tag blocks add crew-kill and ammo-fire chances on hits that do not go through.
                  - Reader proof: 286 readings changed, all named above; no barrel, mantlet, breech.
                  - Open: Type 4 75 mm (2 defs) and Type 41 wheels read 14 from the cannon class.
            RESULT sweep, wave 23 (read only, received 22:27). Records E:/arsenal-tmp/wave23/
                  sweep.records.md; lists sweep/all.tsv, wrong.tsv, groups.tsv, worst.txt, vols.tsv.
                  - 8859 base-game defs without a mod copy in construction, flora, landscape; 4758
                    real map objects: 914 no hit volume, 4339 in line, 411 out of line (393 used on
                    maps), 8 in hand. Debris pieces (3485) not judged.
                  - Groups: B steel sheet / hollow read as solid steel 163 (own 3, girders 10 [E]);
                    F volume with no thickness reads 0, 82; G thin masonry under 5 mm, 51 (own 14);
                    D solid concrete blocks over 150 mm, 34; W vehicle wrecks as map objects, 29;
                    FW wall* volumes read 0, 23 (class fix in construction_generic.inc, no copies);
                    F2 fire / smoke helper volumes 22 (harmless); FR rocks read 0, 9; D2 bunker
                    concrete over 300 mm, 4; C hollow wood 3; A 1; E 1.
                  - 371 objects would need a mod def copy. Worst: ue_concrete 1387 mm, ship_part2
                    1237, bridge_rw_part1-3 1181. Nothing changed. Q-112 (Set 127): apply or not.
            N-91  OWNER 22:27 2026-12-03 (answers to Sets 122 to 125 and new orders), in the owner words:
                  "dont worry about 96.4 then"; "122.2 whatever you think is realistic, maybe keep a
                  script to cause shot tires by classes to go damaged and then from damaged after a
                  period of time. Also maybe a script that stops vehicles from moving if an
                  appreciable number of tires are damaged."; "122.1 whatever is more ccurate";
                  "122.3 refer to 96.4 answer"; "123.1 yes as you think is fit"; "123.2 yes and fix
                  it"; "123.3 yes fix them"; "Aufk adjust the wrecked model with the turret and
                  update its texture to match"; "Same with kugel"; "Leave a note for the ships and
                  gun pieces, but they can be ignored"; "Assign relevant broken models into them, if
                  none are present then just flatten them like how the trenches in the trench script
                  do. They also need appropriate realistic damange handling. Speaking of should the
                  trench script use the normal durability system? pros and cons?"; "124.1 does it
                  look similar, send me images from the gui"; "124.2 borrowed"; "124.3 drop as
                  said"; "125.1 delete"; "125.2 delete"; "Also batch generate recon stylized map
                  previews and apply them to all the related areas via the gui".
                  - Absorb stays 70 / 75 (96.4, 122.3 closed).
                  - NOTE, ignored by owner order: 7 ships (bk1124_k, s100_k, u-boat, ya5_k,
                    destroyer_k, adn_destroyer, lci(l)) and 7 vanilla gun pieces (u-boat 20mm and
                    88mm, ju52 mg1 and mg2, mk10, sg_small, svarka_move) have no wreck. Left so.
                  - Hungarian Tiger and Turan keep the borrowed wrecks (124.2).
            WAVE 23 SECOND ROUND STARTED 22:27 (usage before: weekly 16 %, Fable 8 %). Jobs:
                  - tyres: combat tyre durability 96 -> 240, tyre deflation and immobilise scripts,
                    cradles on elefant, stug3f, bt5 by geometry.
                  - wreckmodels: own wreck models for pzkpfw38t_aufk and kblitz (wreck hull, living
                    turret, burnt texture); delete sturmpz1_x and t-38 leftovers; narva t-38 out.
                  - static3: sand durability block, a_house_301add, belgian gate, corps1,
                    bunker_win_02, budda statues, hr3r leftovers.
                  - fortify: broken models or flatten for 18 fortification pieces, damage handling,
                    facts for the trench script against the wear system.
                  - gui: crate wreck pictures for the ammo boxes; recon style map previews, batch,
                    applied through the GUI.
            N-92  OWNER 22:30 2026-12-03: "There is a bug within the engine code to where vehicles with
                  damaged wheels go super fast in reverse. What is the cause of this" and "Fix set 126
                  and 127".
                  - Cause [V code], game/entity/eChassisVehicle.cpp:1088-1094 (UpdateThrottle): the
                    normal cap is min(mass ratio, gear ratio) x max speed, so reverse is held by the
                    rear gear (car.ext RearGears 0.35). On a wheeled chassis (state flag 2, set in
                    eChassisWheel.cpp:45) with a movement limit below fast (m_crewMode < 2) the cap is
                    replaced by m_walkSpeed (slow 0.45 x max, normal 0.67 x max, :550-552) and the
                    lower bound is minus that same cap. The gear ratio is dropped, so reverse may reach
                    0.45 or 0.67 x max instead of 0.35, at start acceleration / 0.35 (:1073).
                  - Trigger in the mod: car.inc check_work_mover sets movement_limit normal on one
                    broken wheel and slow on two. Tracked vehicles are not affected (flag 2 cleared).
                  - Engine fix (idea only, no engine work for RobZ now): cap = min(gear speed, walk
                    speed) on :1090. Data side: the tyres job was told and looks for a route that
                    holds in reverse.
                  - Set 126 job gunwheels started: gun carriage wheels by wheel type.
                  - Set 127 job sweepfix started: def copies for the out of line base-game objects,
                    wall* class line.
            RESULT armorview L-22 (tool job, checked 22:34; C:/dev/as64/src/tools, not committed).
                  - armordata.js took the LAST extension line of a def as the model; a crew.ext line
                    after the .mdl line lost the model ("No entity named"). Fixed: the .mdl wins.
                  - armorview: --mod may be the mod root or its resource folder; ray cast areas are
                    drawn (path x steelEquivalent x 1000, min / typical / max, wear size).
                  - Tests: armorview 83 checks 0 failed, armorsim PASS (run by the main session).
                    test-all --changed: other suites fail (breedmove, carddesc, check, fix, gui, ide,
                    structgen, testplan); the job says they failed before its change; not looked at.
                  - Consequence: 25 living defs (ba64, m2 / m4 half-tracks, np_m15a1, np_m5, np_t15,
                    np_t19, np_t48*, np_sdkfz251_*, sdkfz4, type93scout, lcvp) were skipped by the
                    reader proofs of the barrels and apply jobs. The tyres job rechecks them.
            RESULT gui, wave 23 second round (22:34): NOT DONE. The GUI was not running and gui_start
                  is refused without ARSENAL_ALLOW_LAUNCH=1; not worked around. The owner starts it
                  (node tools/gui/gui.js --port 47811), then the job runs again.
                  - Ammo crate sizes (E:/arsenal-tmp/wave23/gui/crates/sizes.txt): crate7 0.80 x 1.59
                    x 0.68 m; closest wreck crate_one_x 0.67 x 1.08 x 0.38 m; crate3_x, crate4_x
                    about twice the size. trench_box_0N_x wrecks do not exist (tr_box holds trench
                    wall pieces): that candidate is withdrawn.
                  - Recon previews: per map preview.dds (lobby, loading), preview_small.dds (list),
                    minimap.dds, header.dds (not checked in game). 193 map folders; 146 have a
                    preview, 150 a minimap (would be overwritten). No multi-map batch on the page:
                    one export per map. Q-113: recon on minimaps too, or menu pictures only.
            RESULT static3, wave 23 second round (checked 22:40; 11 files, CRLF; committed and pushed
                  as 2db3ceeae; not run [T]). Records E:/arsenal-tmp/wave23/static3.records.md.
                  - 123.1 material.set sand: durability pierce 50, blast 1 [E]. A passing hit wears
                    2 % of the spot (was: one .50 or 20 mm hit broke it). Reaches only sand volumes
                    whose armour area sets no durability (the landscape trench_ family today).
                    construction.inc sandbags keep armor_medium (pierce 350, blast 15, calibre 12).
                  - 123.2 a_house_301add: 301add_w1, 301add_w2 copied, ground: 29-174 -> 8.4-49.6 mm.
                  - 123.3: belgian_gate_x own 10 [E] (was 13.8-187 ray cast); corps1 body 405.8 -> 3
                    [E]; bunker_win_02 shutter 50 -> 15 [E]; budda_1, budda_2, budda_head material
                    rock (232 -> 199 mm at most); hr3r_c01 entr0 / entr1 own 100 -> 1; hr3r_tube
                    copied, roof volumes 85-215 -> 1, chimney 34.3 kept.
                  - Q-114 (Set 128): construction class sandbags on the sand rate, yes or no.
            N-93  OWNER 22:40 2026-12-03: "gui is up"; "Minimaps need to be updated too, but not recon. Just
                  match the vanilla ones style via the gui"; "drop flesh to 1mm".
                  - GUI job resumed: crate pictures; recon style on preview.dds and
                    preview_small.dds; minimap.dds in the base game minimap style; header.dds out.
                  - material.set flesh: steelEquivalent 0.001 added (was none = engine 1.0, 1000 mm
                    per metre by ray cast); now 1 mm per metre [E]. Main session edit, not run [T].
            RESULT gunwheels, wave 23 second round, Set 126 (checked 22:45; 48 files, +77 -21 lines, CRLF,
                  no apostrophes; not run [T]). Records E:/arsenal-tmp/wave23/gunwheels.records.md,
                  table gunwheels/table.tsv (121 defs), originals gunwheels/orig/.
                  - Cause [V code]: the gun wheel area had a thickness and no durability, so one hit
                    that could harm a wheel wore half or all of it (0.5 mm tyre: 1 rifle hit).
                  - cannon_armor.ext: wheel area durability pierce koef 10 [E]; class wheel figure
                    light 10 -> 0.5, medium and heavy 14 -> 0.5 (pneumatic, 100 of 121 defs).
                    30 defs with an own armour block got the same koef 10 line.
                  - Own lines by type [E]: full steel 6 (155gpf, 155mm_mle1917); steel disc with
                    solid rubber 4 (sIG 33, leFH 18 x2, Moerser 18, 17 cm K18, sFH 18 x2, Type 90,
                    Type 96); wooden spoked 1 (76 mm M1909 x3, Cannone 75/27, Type 91, Type 41);
                    steel cart wheel 3 (DShK mount, cannon/maxim, maxim_1910_30, SG-43);
                    pneumatic 0.5 (BL 6 inch, BL 7.2 inch, Type 4 75 mm x2, 44M, sWG 41).
                  - Hits to break head-on: pneumatic rifle 10, MG AP 20, DShK 10 (was 1 / 2 / 1);
                    disc 4 rifle 10 at 0 m, 20 at 62 m, none at 125 m; full steel 6 rifle 10 at 0 m.
                  - Note: sFH 18, leFH 18 and others go from 10 [G] to 4 [E]: the type figure
                    replaces the Gates of Hell solid wheel figure (owner order: by wheel type).
                  - Limit [V code]: wear per hit is capped, an AP shell wears a wheel like a rifle
                    ball; blast durability = thickness, so former 10 / 14 wheels break easier to blast.
                  - cannon.inc unchanged (main script does nothing on a wheel hit; bs3 tears wheels).
                  - Q-115 (Set 129): Pak 38 / Pak 40 and the Soviet sponge tyre guns stay 0.5 or go
                    to disc 4; type_89 0.5 against 155gpf 6 (same model); type4_200mm, Type 91,
                    Type 96 low confidence.
                  - Test: gun tyre about 10 rifle hits; sFH 18 wheel unharmed by rifles past 70 m.
            N-94  OWNER 22:52 2026-12-03, Set 129: "129.1 What would be more realisitic for bullet penetration
                  and blast handling"; "129.2 the model is just a stand in"; "129.3 likely true".
                  - 129.1 answered: solid rubber (Pak 38, Pak 40) and sponge filled GK tyres cannot go
                    flat, so disc 4 is closer than pneumatic 0.5 for bullets and for blast. Not
                    changed yet: waits for the owner go-ahead (about 27 defs, one line each).
                  - 129.2: type_89 keeps 0.5 [M]; the shared 155 GPF model is a stand in. Closed.
                  - 129.3: Type 91, Type 96, type4_200mm stay as set. Closed.
            RESULT tyres, wave 23 second round, 122.1 and 122.2 (checked 22:54; 49 files, +640 -71 lines,
                  CRLF, braces balance, no apostrophes; ialint same before and after; not run [T]).
                  Records E:/arsenal-tmp/wave23/tyres.records.md, originals tyres/orig/.
                  - car.inc tyre script (wheeled, wheeled_6, wheeled_8 + new vehicle block). A bullet,
                    fragment or 20 mm pass = a hole; other shells tear the wheel off as before.
                    Ordinary tyre: 1 hole, flat after 5-19 s, shredded after about 60 s of driving
                    over 5 km/h. Combat tyre (tag robz_tyre_combat, 39 defs): flat on the 3rd hole
                    after 60-180 s, shredded after about 10 min. Solid (tag robz_tyre_solid, on no
                    def yet): never. Flat = broken (field repair); shredded = destroyed. All [E].
                  - Movement: 4 wheels 1 down slower, 2 stop; 6 wheels 2 / 3; 8 wheels 3 / 5;
                    half-track any tyre down slower. Slower = movement_limit slow.
                  - Combat tyre pierce durability 96 -> 240 (about 120 hits, was 48).
                  - Cradles 122.1: elefant, elefant_ger2 gun_rot1 7 -> 123.3 [G] (mantlet collar);
                    stug3f, stug3f_8 gunrot 7 -> 47 [I] (barrel root); bt5 gun_rot 7 -> 13.
                  - The 25 defs the old reader skipped: np_m15a1 gun 0 -> 19; np_t15 gun 10 -> 24;
                    np_t19 gun 10 -> 34; np_t48 x3 gun -> 29; np_sdkfz251_10 x2 gun 0 -> 19;
                    np_sdkfz251_9 gun 10 -> 24 [E]; type93scout gun 10 -> 6; gun_rot 7 on the
                    np_t ones. All wheels on the 25 read as intended. Risk from N-92 closed.
                  - Alerts: robz_tyre_unknown_wheel, robz_tyre_two_classes, robz_tyre_tags_left.
                  - Open: reverse on a flat runs at the class slow speed (engine cap, no data fix);
                    15 six-wheel trucks run the 4-wheel rule and Csaba 39M the 8-wheel rule (props);
                    wheel_teared never reset (old); mover tag on wheels may stop a car on 1 flat
                    [T]; moto chassis unverified [T].
                  - Tests: jeep tyre flat under 20 s, second flat stops, repair restores; shred
                    after 1 min; M8 third hole; half-track front flat; no ROBZ-ALERT in the log.
            RESULT fortify, wave 23 second round (checked 22:56; 60 files: 18 changed, 8 base copies, 34 new
                  _x def and mdl; CRLF, braces balance, no apostrophes; ialint same; not run [T]).
                  Records E:/arsenal-tmp/wave23/fortify.records.md, originals fortify/orig/.
                  - Found [V code]: 14 of the 17 pieces had no volume, so no blast reached them and
                    they could never break (only bur_01-03 had one). The list holds 17, not 18.
                  - Blast sensors on the living models (box on the root bone, thickness 0.00002,
                    blast only, shields nothing): trench_ground_001-005, ardenn_trench_baza_bun_01,
                    jap_bunker_land x4, ditch_tank x3, bonfire. Ditch and bonfire copied from base.
                  - No same-shape broken model exists anywhere: all 17 flattened like the RobZ
                    trench _x (living mesh, root z 0.3, root bone renamed, no volumes, no obstacle).
                  - fortify.inc tiers [E], ring-energy guard kept: trench_bunker (jap floors) one
                    122 mm up, two 105 mm or six 75 mm, 57 mm and lighter nothing; trench_ditch four
                    122-152 mm or two 203 mm; trench_fragile (bonfire) any shell or grenade;
                    bur_01-03 trench_weak (one 105 mm class); trench_ground and bun_01 default
                    (75 mm 11, 105 mm 4, 122-152 mm 2, 203 mm 1).
                  - AP and APCR give energy 0 on these (only the 1.2 secondary blast, below every
                    tier); 105 mm HEAT counts as one 105 mm HE step; bullets nothing.
                  - Alerts: robz_trench_hit_after_break, robz_trench_kind_clash.
                  - Trench script against engine wear: keep the tag counter for earth pieces (wear
                    needs a thick volume that would shield the men inside; tuning sits in the shared
                    material.set; ring guard and tiers would be redone; untested on static pieces).
                    Engine wear already serves walls and roofs.
                  - Q-116 (Set 130): bur_01-03 have two living defs in one layer (flora/new and
                    new_entity/fence); which one loads is not determined (limits ENG-04).
                  - Open: vanilla-shape trench _x models that keep their root bone (trench_tank_x)
                    keep their volumes after break; the alert will name them; fix = rename root bone.
                  - Tests: shell each kind with the counts above; no SetSkeleton() failed; guns and
                    men do not sink on a flattened jap floor; tanks cross a flattened ditch.
            N-95  OWNER 22:58 2026-12-03: "shredded can be repaired, only when it fully broken can it not.";
                  "130 do as you think". Main session edits, 4 files, CRLF, braces balance; not run [T].
                  - car.inc robz_tyre_run: a shredded tyre no longer destroys the wheel part. It
                    stays broken with tag robz_tyre_shred_<wheel> (field repair fixes it and drops
                    the tag); the run-flat checks stop once shredded. Destroyed only when the wheel
                    is torn off (shell, wear break). Shredded now differs from flat only by the
                    report text "Flat tyre shredded"; a further effect would be an owner choice.
                  - Set 130 closed: flora/new/bur_01-03 defs now read the same as the
                    new_entity/fence ones (trench_weak, breaks to bur_0N_x). Lost on the flora
                    copy: props hedge_bump and construction, collider construction, TerrainType
                    no_pass. Models, mesh and volume files were already the same. Originals in
                    E:/arsenal-tmp/wave23/shred/. Test [T]: vehicles and men against a bur piece.
            RESULT sweepfix, wave 23 second round, Set 127 (checked 23:01; 371 new def copies of base game
                  defs at the same paths + 1 class line; CRLF, braces balance, 1930 dated lines, no
                  apostrophes; not run [T]). Records E:/arsenal-tmp/wave23/sweepfix.records.md, list
                  sweepfix/written.txt, originals sweepfix/orig/.
                  - Copied per group (in wrong.tsv / copied): B 163/163, G 51/51, D 34/29, D2 4/4,
                    F 82/81, W 29/29, FW 23/5, FR 9/9, C 3/3, A 1/1, E 1/1, F2 22/4.
                    Skipped: dot_trench_bunker01 (bunker name).
                  - construction_generic.inc: volumes wall* added to the armor_construction body
                    area (base game objects only). Monastery broken walls and fences 0 -> 23-74 mm;
                    rstag_main walls 0 -> 138 / 69; fountain_part3 30 -> 48; wall_kolumn 50 -> 56.
                    dot_trench_wall01-04 material ground, 22-27 mm.
                  - Biggest changes (mm): ue_concrete 1387 -> 42; ship_part2 1237 -> 12;
                    bridge_rw_part1-3 1181 -> 10; coil_box1 966 -> 6; water_tankage 897 -> 6;
                    tradevan_dead2 880 -> 3; tramway_b 829 -> 3; cargo_steel, cargo_explosive
                    826 -> 3; cooling_tower 821 -> 6. Rocks (rock08, r_side_piece1-7,
                    stone_landslip) 0 -> 1000.
                  - Kept on purpose: solid blocks (damb, brb_river01, canal_wall1_c3, border_corner,
                    border_wall, siegessaule2 body20 318); the 22 F2 fire and smoke helpers; house
                    106 roof planes and ferry_winch 7; trailer thresholds 300; 43 own figures capped
                    at 100 (cs01_main, rstag_main towers); stronghold_tower001-004 140.
                  - Assumed [I]: tank wreck figures from the living tank defs per side; m4a3vc
                    wreck on the m4a4_firefly hull; wreck models face like the living tanks.
                  - Later: addition_corner1 lamp named wall* reads 22 mm; the 43 capped figures.
                  - Tests: rifle and MG through barrels, pipes, containers; pz4_dead front stops a
                    light AT gun, side does not; monastery walls stop rifles; no Incorrect
                    thickness lines for the fixed volumes (the F2 helpers still log them).
            RESULT wreckmodels, wave 23 second round (checked 23:03; 70 new files, 141 deleted; new text
                  files CRLF, braces balance; pictures seen by the main session; not run [T]).
                  Records E:/arsenal-tmp/wave23/wreckmodels.records.md, removed files with sha1 in
                  wreckmodels/removed/, pictures in wreckmodels/img/.
                  - tank_light/x/pzkpfw38t_aufk_xx/: own wreck model, 38(t) B wreck hull + the living
                    Aufklaerer turret; volumes wreck part3-5 and wheels + living body, engine,
                    turret, mantlet, gun, tracks. Old def of that name in pzkpfw38t_b_xx removed.
                  - tank_medium/x/kblitz_xx/: own wreck model, Pz IV J wreck hull (skirts bone out) +
                    living ball turret and guns; turret height on the ring inferred [I].
                  - Burnt turret sheets made from the living sheets by a colour fit taken from the
                    game living-to-wreck sheet pairs (DXT1 with mips). Hull uses the existing burnt
                    sheets by path.
                  - Figures = living readings: aufk gun 10, kblitz gun1 / gun2 16 [E].
                  - 125.1 done ("125.1 delete"): sturmpz1_x, sturmpz1_xx, t-38_x, t-38_xx removed
                    (140 files); nothing in the mod or base game names them. Possibly unused now:
                    interface structure t-38, unit icons, t-38_bp/_sp, spanzer1_sp textures.
                  - 125.2 NOT done: map/multi/5v5_narva/01.mi names both t-38 in trigger
                    introcharge (mids 238 line 47174, mids 392 line 47415) and in crew Links, Tags,
                    Inventory, Brain blocks. Q-117 (Set 131): rename both to a living tank, or
                    remove all ten places and the two crews. 01.mi has LF line ends.
                  - Tests: kill an Aufklaerer and a Kugelblitz: own turret on the wreck, burnt, no
                    pink; ball flush on the deck; no SetSkeleton, volume or mesh errors.
            N-96  OWNER 23:13 2026-12-03: "Rocks should not be 1000 they need to be the accurate thicknesses";
                  "131 do 1".
                  - Rocks: found that 36 rock and stone objects read an own 1000, 500 or 50 through
                    the base game big_stone.inc (concrete), and the sweepfix job set nine more to
                    1000 to match. Job rocks started: every natural rock reads the real path
                    through material rock (0.06 per metre) by ray cast. Usage before: 20 % / 12 %.
                  - Set 131 closed: map/multi/5v5_narva/01.mi, the two t-38 entities (0xb02b MID
                    238, 0xe01e MID 392) are now t26; crews, links and the intro trigger kept.
                    Main session edit, bytes kept, braces balance; not run [T]. Original in
                    E:/arsenal-tmp/wave23/narva/. Test: start Narva, the intro tanks move, no
                    entity error in game.log.
            RESULT rocks, wave 23 second round (checked 23:23; 24 files: 9 changed, 15 new; CRLF, braces
                  balance, no apostrophes; volume defaultmaterial keyword seen in the engine,
                  eGameEntitySerialize.cpp:390-397 [V code]; not run [T]).
                  Records E:/arsenal-tmp/wave23/rocks.records.md, sheet rocks/sheet.tsv.
                  - properties/big_stone.inc (new mod copy, 36 base defs include it): volume
                    defaultmaterial rock and a ray cast body area over rock* and body*; its own
                    1000 figures are now 20 (read only if a trace fails).
                  - Readings (mm, path x 60 per metre): rock01-08 1000 -> 19-286; r_side_piece1-7
                    1000 -> 12-117; stone1-12 500 -> 75-349; stone_af1d-f, stone_c1big, c3big,
                    c3bigest, c4big 1000 -> 51-231; stone_gr1-7 50 -> 47-177; small breakable
                    stones 30 concrete -> 23-76; their debris 0 -> 11-47; stone_landslip 1000 / 200
                    -> 41-659 (support volumes keep own 2: breaking them starts the slide).
                  - The 1000 the sweepfix job set on rock08, r_side_piece1-7, stone_landslip is gone.
                  - Left: broken_wall_stones, cobble1, mine_coal boards, mine_cave (man-made, ray
                    cast already); cobble2, cobble3, stone_af1g, rails have no hit volume;
                    x/cobble1-3_x debris still reads 0.
                  - Q-118 (Set 132): cobble debris concrete or rock; mine_cave rock or concrete;
                    natural rock keeps wear (pierce 10) or not.
                  - Not checked: torn-off landslip pieces; map paks that include big_stone.inc.
                  - Tests: rifle and MG stopped by rock01, stone5, a stone_gr edge; 75 mm AP passes
                    a 1 m edge, not the middle; landslip support still starts the slide; no
                    Unknown material in game.log.
            N-97  OWNER 23:26 2026-12-03, Set 132: "132.1 keep"; "132.2 rock and fix"; "132.3 rock". Closed.
                  4 new def copies (checked: CRLF, braces balance, no apostrophes; not run [T]).
                  - 132.1: rock keeps its wear blocks, nothing changed.
                  - 132.2: x/cobble1_x, cobble2_x, cobble3_x: default material rock + ray cast body
                    area; readings 0 -> 11-31, 19-84, 17-41 mm.
                  - 132.3: mine_coal/mine_cave: default material rock (props concrete kept for
                    scripts and effects); 135-404 -> 115-346 mm.
                  - Test: rifle fire stopped by cobble debris; no Unknown material in game.log.
            N-98  OWNER 23:27 2026-12-03: "128 yes"; "yes to the disc". Two jobs started (usage before
                  20 % / 12 %):
                  - sandbags: construction class sandbags go onto the sand material wear rate
                    (pierce 50, blast 1); thickness readings stay. Closes Q-114.
                  - gunwheels follow-up: Pak 38, Pak 40 and the Soviet guns on sponge filled GK
                    tyres get the disc wheel figure 4 (they cannot go flat). Closes 129.1.
            RESULT gunwheels follow-up, "yes to the disc" (checked 23:30; 26 defs, +52 -26 lines, CRLF, no
                  apostrophes; not run [T]). List E:/arsenal-tmp/wave23/gunwheels/written2.txt.
                  - Wheel 0.5 -> 4, steel disc with solid or sponge filled tyre: Pak 38 x3, Pak 40
                    x2, np_pak40 [I]; ZiS-2 x2, ZiS-3 x4, 53-K, M-42 x2, m43, ML-20, BS-3 x2, D-1,
                    52-K x3, 61-K [I]; M-30 x2 [H1]. 64 wheel volumes; koef 10 unchanged.
                  - Weakest cases: 52-K, 61-K, BS-3 (by gun family only), Pak 38 (forum photos).
                  - Test: rifle fire at a Pak 40 or ZiS-3 wheel past 70 m leaves it intact.
            N-99  OWNER 23:30 2026-12-03: "Anything else with the entity fixing in any direction?"; "Does the
                  blast rework handle the full scale of a hardy vet 5 guy and the regular guy well?"
                  Answered from the notes and code readings, nothing changed:
                  - Rework (test range): a kill roll kills outright (health_damage 100000) whatever
                    the pool; the loss of a spared man is a flat figure sized on the 150 HP man
                    (150 x chance). So a 100 HP man can die from a spared roll above about 0.67,
                    and a 450 HP hardy veteran soaks about three near misses. Asked as Set 133:
                    make the spared loss a share of the man own health.
                  - Main mod (not reworked): flat 300 / 250 / 200 steps, cliff near 330 HP (F4 in
                    robz-blast-units.md); a player-controlled hardy level 5 veteran is past it.
            N-100 OWNER 23:33 2026-12-03, Set 133: "Keep flat". Closed: in the blast rework the health loss of a
                  spared man stays the flat figure sized on the 150 HP man; no share of own health.
            RESULT sandbags, Set 128 "128 yes" (checked 23:33; 12 defs: 11 new base copies, 1 changed; CRLF,
                  braces balance, no apostrophes; value 0 = not set seen in eGameEntityArmor.cpp:267
                  [V code]; not run [T]). Records E:/arsenal-tmp/wave23/sandbags.records.md.
                  - One line per def after the include: armor setting body durability pierce value
                    0, blast value 0. Settings of one name merge; 0 falls back to thickness x
                    material (sand pierce 50, blast 1). Threshold, calibre 12, readings unchanged.
                  - Objects: bags1, bags2, bags_big, bags_big2, sack_1, sack_3, dot_sack_mg03_ruin,
                    mg04_ruin, mg05_ruin, sandbag2, sandbag2_round, dot_sandbags.
                  - Hits to break one spot, before -> after: rifle never (calibre gate 12);
                    .50 2-9 -> 5 for every size (24 % a hit, not the 2 % the static3 note said:
                    the ray path is about twice the half size the engine uses for wear);
                    20 mm 1 -> 1 (a weapon threshold of 1 breaks a ray cast spot in one hit);
                    75 mm HE direct 1 -> 1; near miss 3 -> thin sacks 1, bags_big 4.
                  - Left: sandbag, sandbag3, sandbag_woodbeam x4 take armor_sandbag (90 / 100, own
                    figures); on the sand rate they would be far tougher (1000 against 90).
                    dot_sandbags body1-5 are .vol shapes, hit counts not worked out.
                  - Test: rifles leave the bags whole; about 5 HMG hits on one spot break it; no
                    unexpected token in the armor block of these defs in game.log.
            N-101 OWNER 23:39 2026-12-03: "was the penetration safety updated to all of this as well? Should
                  it be merged into standard durability?" Read by the main session [V files], not run [T]:
                  - Pierce counter (tank/safeties/penetration_safety.inc + damage_counter.inc, last changed
                    2026-11-29): on pierce only, by shell class (23 classes) and part (body, turret,
                    engine); adds points to the N_dam count; the count ends in cumulative_damage_knockout
                    (crew out, dead after 7 s). It reads no armour figure. It follows every armour change by
                    itself, since the engine decides the pierce from the plates of today. Nothing to update.
                  - Wear pool (safety_pool.inc + safety_rungs.inc): reads the unit rung tags sgf_<mm> /
                    sgr_<mm>. Counted folder by folder in entity/-vehicle: 0 defs carry one. Every vehicle
                    runs on the class fallback (armoured car 16, light 20, medium 50, heavy 90 mm front),
                    medians of the armour of 2026-11-29. NOT updated to waves 19-23. Package W13
                    (safetygen --write of the unit tags) was never run. The mantlet1 fix of wave 22 is in.
                  - Merge into engine wear (durability), main session view [I]:
                    for: one system, real plate per hit spot, sides and roof read, no tags, no table.
                    against: engine wear is kept per spot (hits apart do not add up), it only breaks that
                    volume (a script must still turn a broken hull into crew out), a blow under the
                    threshold adds nothing, no steps for graded effects, shell class (filler or not) is
                    not seen by it, and a broken plate lets every later round through.
                    Pick: keep both scripts; give the pool real figures by running safetygen on the armour
                    of today (preview, then write the tags). Set 134 asks.
            STATE GUI job, wave 23 (23:39): crate pictures made (E:/arsenal-tmp/wave23/gui/crates,
                  sheet shown to the owner; sizes.txt). Map pictures: batch.js through the running GUI,
                  recon preview.dds + preview_small.dds, about 3 min a map, 18 of 186 done at 23:39
                  (batch-done.txt); the job ended its turn with the batch still running. The first 18 maps
                  are committed; the rest when the batch ends. minimap.dds not written yet [check the log].
            OWNER 23:47 2026-12-03: "135, crate_x is the only one that looks good" and "134.1 run it".
                  - 135: job cratewreck started (18 ammo boxes leave the base game crate_x debris, brought
                    down to about the box footprint since crate_x is 6.07 x 6.03 x 1.79 m; today the end
                    event deletes the box). Result to be added.
                  - 134.1: preview run, nothing written (E:/arsenal-tmp/wave23/safetygen/plan.tsv, plan.out,
                    units.txt). 387 units; front rung equal to the class figure 50, thinner 239, thicker 98.
                    Findings: 6 units with no rear face (bt7_35, bt7_35k, bt7_37_0, bt7_37_1, matildamk1,
                    tacam_t60), sdkfz7 and steyr_rso at 2 mm (rung 5), 66 units 20 % off their rung.
                    FLAW: the tool takes the most common figure over the hull volumes. Since the armour
                    passes the small thin hull volumes carry real figures, so 56 units read wrong: IS-2
                    family hull front 20, M4A3 family and Jumbo 10, M10 / M36 / Achilles 5-10, Comet 10,
                    Crusader 9, sdkfz251 front 4 rear 8, m5a1 and P40 turret front, open turrets.
                    Not written for that reason. Tool job started (tools/safetygen: main plate = the
                    volume with the largest area toward the face; no apostrophe in the generated table;
                    --note for the dated owner comment on each tag line). New preview after it.
            N-102 OWNER 00:00 2026-12-04: "GoH has a selection box that scales to the actual size of the unit,
                  can we bring that over and implement it? Plan". Read by the main session [V files]:
                  - Gates of Hell does it in data, not in the engine: properties/selection/vehicle*.inc,
                    a ground DecalView with a corner bracket sprite in four shapes (small, normal, big,
                    elongated) and three states (selectable, selected, active); each unit def includes
                    one with its own scale, set by hand (churchill: vehicle_big.inc scale(0.9)).
                  - RobZ today: base game selection/vehicle.inc, one square scale per def; 57 of 59 heavy
                    tank defs carry the same 1.2. The base game also has vehicle_elongate.inc with
                    separate scalex / scaley, so length and width can be set apart without engine work.
                  - Plan (data + tool, no engine change), Set 136 asks:
                    1 own bracket sprite (drawn here, no Gates of Hell file copied) in the mod selection
                      folder; 2 one include taking sx / sy; 3 a tool reads each unit model size box and
                      writes sx / sy = length and width x one constant into the def include line;
                      4 one test in game on 3 units to fix the constant and the turn of the sprite;
                      5 write all vehicle and gun defs, dated owner comment; humans stay as they are.
                  - Open [T]: sprite units against metres, whether the hover state shows in this game,
                    how a new .ebm is made (else the base .ebm is kept and only its texture replaced).
            RESULT cratewreck, wave 23 (checked 00:02 2026-12-04; 26 new files + cannon.inc; CRLF, braces
                  balance; not run [T]). Records E:/arsenal-tmp/wave23/cratewreck.records.md.
                  - Owner "135, crate_x is the only one that looks good": a destroyed ammo box turns into the
                    crate_x debris instead of being deleted. New folder entity/-vehicle/ammo_box/wreck:
                    crate_x_ammo.mdl (base crate_x, root bone scaled 0.26 in its Matrix34), 4 meshes and
                    3 materials copied from the base game, 18 defs ammo_box_<side>_<role>_xx.
                  - Wreck size 1.58 x 1.57 x 0.46 m (box 0.80 x 1.59 x 0.68, crate_x 6.07 x 6.03 x 1.79).
                  - cannon.inc ammo_box block: end sets tag destroyed and set_skeleton "_xx" sync (was
                    delete); the four callers of end only run without the tag destroyed.
                    Alert robz_ammo_box_end_twice.
                  - Found [V code]: the box has prop vehicle, so vehicle.inc _explosion already tried the
                    "_xx" swap and failed in the log; the resupply zone stops on tag destroyed
                    (eSupplyZoneExtender.cpp:150); set_skeleton keeps the living scale (eEntity.cpp:201-213),
                    so the scale sits in the model.
                  - Open [T]: scaled bone draws right; debris is square where the box is long; does the
                    wreck still count as a unit of its player or take passengers; death animation and
                    cut_parts calls on a model without those bones (log lines?).
            RESULT safetygen fix (tools repo, checked 00:05 2026-12-04; tool test 40 passed; mod not written).
                  - New rule plate_pick "largest": rays at each face through the volume shapes, the figure
                    covering the largest area wins (was: the most common figure). open_turret "skip" [I]:
                    a turret more than half open, or a hull roof more than 0.3 open, sets no half (27
                    units). No apostrophe in the generated table. write --note puts a comment on each line.
                  - Second preview E:/arsenal-tmp/wave23/safetygen2 (plan.tsv): 387 units, 174 tag pairs
                    differ from the first preview. Front rung against the class figure: same 72, thinner
                    206, thicker 109. is2 94.7 / 60, m4a3_75 44.3 / 38.1, jumbo 101.6 / 38.1,
                    m10 44.1 / 19, sdkfz251_1 14.5 / 8, m5a1 28.5 / 25.4; pz6e, pz5g, kv1 unchanged.
                  - Still odd: pzkpfw756 front 20.7 (thin body5 / body6 in front of the 75 mm plate),
                    churchill_avre front 38.1 rear 50.8 (pannier fronts outweigh the 76.2 nose). Thin
                    for real: m7, hummel, nashorn, sdkfz138_1, m19, crusaderaa1.
                  - No rear face on body volumes (rear plate sits on the volume engine): bt7_35, bt7_35k,
                    bt7_37_0, bt7_37_1, matildamk1, bt42. They get no sgr tag: class fallback.
                  - Found [I]: side labels in many .vol files sit off their axis (p40 and m3grant turret
                    fronts labelled right); rough scan 628 of 1817 hull and turret .vol files. The def
                    front figure is then not what a frontal shot meets. Needs a check in game.
                  - Write waits for the owner (Set 137) and for the selection box job (same defs).
            OWNER 00:05 2026-12-04: "do 1-5 and implement it. I believe it also affects the pathfinding."
                  - Job selbox started: tool tools/selbox, own bracket sprite in size classes, front mark,
                    hull footprint, minimum size, check sheets, then the def lines. Result to be added.
                  - Pathfinding [V code]: the mark is only a sprite view (eActor.cpp:450-510,
                    m_selectionMark); path size comes from the pather profile (PatherID, pather.set
                    Radius). The box changes nothing there. Per-unit path width would be a separate job.
            N-103 OWNER 00:23 2026-12-04: "yes do sizing path width per unit". Today one radius per class in
                  set/pather.set (tank, tank.light, armored 2.25 m; vehicle.large, cannon.large 2;
                  vehicle.small, cannon.small 1.5; cannon.carried 1), unit key PatherID.
                  Job pathsize started, first stage read only for the mod (the selection box job is
                  writing the same defs): engine read (what Radius does, cost of more profiles, name
                  keyed uses, risks of smaller and larger radii), a ladder of radius classes, tool
                  tools/pathsize, preview in E:/arsenal-tmp/wave23/pathsize/plan. Write after the owner
                  sees the preview. Result to be added.
            RESULT selbox, wave 23 (checked 00:37 2026-12-04; 591 files, commit b57ba163d; not run [T]).
                  Records E:/arsenal-tmp/wave23/selbox.records.md; sheets for all 648 units in
                  E:/arsenal-tmp/wave23/selbox/sheets. Tool tools/selbox (test 42 checks pass).
                  - Own mark: corner brackets + front triangle, line about 0.18 m, 12 size classes (11
                    used), 28 new files properties/selection/robz_selbox_*. Nothing from Gates of Hell.
                  - Box = hull footprint + 2 x (0.4 m + 4 %), at least 1.8 x 1.8 m; fore / aft centre
                    shift written, side shift only reported. pz4g: hull 5.85 x 2.81, box 7.12 x 3.83 m.
                  - Written: tank_medium 169, cannon 140, btr 86, car 68, tank_heavy 64, tank_light 64,
                    mg_tripods 22, ammo_box 18, mortars 16, marine 1. Skipped: airdrop 3, off_map 1,
                    type_97_150mm (no selection include), car np_sdkfz251_1/_10/_16/_1w and mortars
                    type94 (another copy wins in the game).
                  - Base files copied into the mod: properties/cannon_mgun.ext, cannon_mgun_1.ext (the
                    mg stands take their mark from them).
                  - [I] constant: metres = texture px x PreScale x scale / 20 (eSprite.cpp:466-512,
                    eDecalView.cpp:313-318); PreTurn 90 puts the top row of the picture at the front.
                  - Test [T]: pz4g (fit, triangle forward), pak40 or 15_cm_sig33 (gun box, linked
                    arrow), 303_bren_tripod or an ammo box (minimum size, shift sign).
                  - Owed: MCP tool module and skill entry for selbox (row in tools-mod).
            RESULT safety tags, owner "137.1 do" (written 00:37 2026-12-04, commit add31cf97; not run [T]).
                  - safetygen write: 381 vehicle defs carry {tag "sgf_<mm> sgr_<mm>"} with a dated
                    comment; safety_rungs.inc regenerated (comment lines only differ). check: table up
                    to date, 381 of 387 with a line. The class fallback in safety_pool.inc now only
                    serves the 6 units with no rear face on the hull (bt7_35, bt7_35k, bt7_37_0,
                    bt7_37_1, bt42, matildamk1: rear plate on the volume engine) and unknown units.
                  - Fixed by exception in tools/safetygen/rules/robz.seed.inc: pzkpfw756 75 / 70,
                    churchill_avre 76.2 / 50.8. sdkfz7 and steyr_rso (2 mm) sit on rung 5.
                  - Open: side labels off their axis in many .vol files [I]; open turret thresholds [I];
                    tools repo changes (safetygen, selbox) not committed.
            RESULT pathsize preview, N-103 (00:47 2026-12-04; mod not written). Tool tools/pathsize (test
                  36 pass). Records E:/arsenal-tmp/wave23/pathsize.records.md, plan in pathsize/plan and
                  pathsize/plan-grow225.
                  - Radius [V code]: metres x 20; capsule around the path leg (ePathCost.cpp:116-125);
                    two units conflict within radius A + radius B (eEntityRegistry.cpp:20-33,264); also
                    the stuck search, the end test, door and hook reach (eOrderBind.cpp:300-309).
                  - More profiles cost close to nothing (local grid per search; network only for
                    soldiers). Limit 255, today 22, plan adds 23, appended at the END of pather.set so
                    no id moves (the id is in the multiplayer sync check, eActorSerialize.cpp:94).
                  - RISK: obstacles.reg lists a cost per pather name; a profile it does not list is
                    BLOCKED by that obstacle (ePP_Types.cpp:320,446-488). The tool copies each new
                    profile next to its base there. Old saves and replays may not play back the same [I].
                  - RobZ today: 2.0 m on every ground profile (vanilla tanks 2.25).
                  - Scheme: radius = half hull width + 0.5 m, up to the next 0.25, floor 1.0, never
                    above 2.0 unless --grow. 658 defs: shrink 334, stay 313, grow 0, left alone 5,
                    skipped 6. 336 files would change. 82 tanks wider than 3.0 m want 2.25 to 2.75.
                    Willys 1.25, ZiS-5 1.75, sdkfz251 1.75, T-60 1.75, Pz IV H 2.0, Tiger 2.0 (wants
                    2.5), Pak 36 1.5, Goliath 1.0.
                  - Long hulls turning in place sweep 3 to 4 m: no radius covers that, today or after.
                  - Set 138 asks: clearance 0.5, floor 1.0, grow the 82 wide tanks to 2.25 or not.
            OWNER 2026-12-04 (written 00:59), four messages:
                  - "bren tripod is off center but otherwise looks good": the side shift (-0.32 m) was only
                    reported, not written. selbox job resumed: write the side shift for every unit, check
                    the fore / aft shift on stands and guns. Result to be added.
                  - N-104 "check that all entities have the correct obstacle sizes (the ones used only for
                    pathfinding)" and "Make sure they dont block entities from walking up to them in
                    direct control though. I believe I did something for this with the trenches."
                    Job obscheck started (read only; tool tools/obscheck; lists in
                    E:/arsenal-tmp/wave23/obscheck). Read [V files]: trench pieces carry obstacleid
                    trench_wall (properties/trench.inc); set/registry/obstacles.reg gives it human 22,
                    guns 100, armored and tank.light 1000, cars -1. Rule for the check: never grow an
                    obstacle past the solid footprint; things men must reach get a class / cost fix,
                    not a size fix. Open [T]: whether an obstacle stops a directly controlled soldier.
                  - N-105 "Also all non human or flora entities are only to have a max speed. Slow,
                    Normal, Fast can be dropped. Make it their historical max speeds." Today: Locomotion
                    MaxSpeed + chassis {speed {Normal} {Slow}} (pz4h 27 where the tank did about 38
                    km/h). Jobs started, mod read only: speedmech (engine read of MaxSpeed and the
                    modes, survey.tsv, tool tools/speedset) and six sourcing jobs (tank_light,
                    tank_medium a-m and n-z, tank_heavy, btr + car, the rest) writing
                    E:/arsenal-tmp/wave23/speed/<job>.tsv with tags [H] / [H1] / [G] / [W] / [E].
                    Write after the owner sees the plan. Results to be added.
            RESULT selbox side shift (checked 01:10 2026-12-04; 76 paths, CRLF; not run [T]). Owner: "bren
                  tripod is off center but otherwise looks good".
                  - Cause: every MG stand read one class line in cannon_mgun.ext (joint footprint of 33
                    defs, no shift); side shifts were only reported, never written.
                  - Side shift now written as PreShiftY from 0.05 m up (new robz_selbox_decal_xy.inc,
                    _vehicle_xy.inc, _cannon_xy.inc). Sign from the engine code [I].
                  - 39 MG stand defs get an own line above the .ext include (first view with the tag
                    wins [T]); 41 more defs through 34 changed lines. .ext lines kept: dshk_stan,
                    svarka_move, mg1_ju52, mg2_ju52 (base only) read them.
                  - Side shift on 48 defs: car 16, tank_light 11, cannon 8, mg_tripods 6, tank_medium 5,
                    btr 2. Largest: guzzi-sa500 -0.34 m, 303_bren_tripod -0.32 m, ds39_degtyaryov 0.30.
                  - Test: 303_bren_tripod (centred, own line wins), guzzi-sa500 (sign), bt7a.
                  Records E:/arsenal-tmp/wave23/selbox.records.md, originals selbox/orig2.
            N-106 OWNER 01:10 2026-12-04, speed rule answers: "bt tanks, tracked" / "su 76 governed" / "m3
                  most sources" / "m18 which sources for each" / "Dash not sustained".
                  - Rule: the dash (absolute) maximum, not the sustained figure (M26 48, Tiger II 41.5).
                  - BT tanks: speed on tracks (52), not on wheels (72).
                  - SU-76M: governed figure 30, not the design 45.
                  - M3 Stuart: the figure most sources give, 58 (TM 9-726 gives 50 on a smooth road).
                  - M18: sources listed for the owner, figure not decided: 89 Wikipedia, historyofwar.org
                    (55 mph); 80 GlobalMilitary; 72 a War Thunder article. Open.
                  - Open: Tiger I 45 without governor or 38 with it (from November 1943); early
                    Panther A 55 before the governor against 46. The SU-76 answer points at the
                    governed figure where a governor was fitted [I]; to be asked with the plan.
                  - Medium tanks back (169 defs, read only): mod figures sit at about 0.67 to 0.74 of
                    historical (Pz IV H 27/38, T-34 36/54); only m9053 and sig33b get slower.
            N-107 OWNER 01:15 2026-12-04: "Surely you can find an official source for the hellcat."
                  Found: TM 9-2800, Standard Military Motor Vehicles, War Department, 1 September 1943,
                  entry CARRIAGE, MOTOR, 76-MM GUN, T70 (the M18 before it was standardised), pages
                  70-71: maximum allowable speed 55 mph; cruising speed by gear 16 / 34 / 55; engine
                  R975-C1 governed at 2,400 rpm. Read on archive.org (item TM9-2800). 55 mph = 89 km/h.
                  Not found online: TM 9-755 (25 April 1945). Secondary pages give 50 mph (afvdatabase,
                  no reference tied to the line) and 60 mph. M18 = 89 [H, official]. Closes the M18
                  point of N-106.
            N-108 OWNER 01:15 2026-12-04: "the motorcycles would previously crash into eachother, especially
                  when a bunch spawned. Is this fixed or will that require an engine change?"
                  Not fixed: no work was done on it. Known [V notes]: vehicles avoid each other only by
                  yielding (brake, wait, re-check 0.3 s) on a look-ahead track; equal priority, the
                  higher uid yields (modweb/movement/orders.md). moto.inc: mass 200, MaxSpeed 45,
                  props turn_over and explosion_throw_crew, profile moto radius 2.0, priority 2.
                  Higher historical speeds (85 to 105) make it worse unless braking keeps up [I].
                  Read-only job started: cause, spawn spacing, data fix options
                  (E:/arsenal-tmp/wave23/moto.records.md). Nothing written.
            N-109 OWNER 01:15 2026-12-04: "We also need various offroad speeds and hill climb speeds to make
                  adjustments to the pather there". Read-only job started: what the Terrain and Height
                  rows of set/pather.set do (route cost or real speed), which data levers set off-road
                  and slope speed, today in the mod, Gates of Hell shape as reference, proposal
                  (E:/arsenal-tmp/wave23/terrain.records.md). Off-road figures already collected by
                  the speed lookups for part of the units. Nothing written.
                  Usage read 01:15: 25 % weekly all models, 17 % Fable.
            N-110 OWNER 01:19 2026-12-04: "go with 55 then for the hellcat. Make the bikes not explode when
                  touching eachother, or way too easily in general".
                  - M18 = 55 mph = 89 km/h, decided (source N-107). Written with the speed plan.
                  - Bikes: the running read-only job (N-108) now also finds what makes a motorcycle
                    explode on contact and in general, and hands back an exact change plan that sits
                    only on the motorcycles. Real fire and hits still destroy them; contact between
                    bikes bumps or blocks. The main session writes it after the hand-back. Not done.
            RESULT bikes (written 01:24 2026-12-04; set/interaction_entity/moto.inc only, CRLF, braces
                  158/158; not run [T]). Owner: "Make the bikes not explode when touching eachother, or
                  way too easily in general". Records E:/arsenal-tmp/wave23/moto.records.md.
                  - Cause [V code]: the base game bike script (same in RobZ) treated ANY vehicle touching
                    a bike at over 5 km/h as a crash: part broken, body touch = explosion, riders thrown
                    with a 50 % death chance each. Other bikes count as vehicle. The contact script runs
                    before the bump test (eGameEntityPhysics.cpp:432-449). Not made worse by RobZ.
                  - on contact now: bike against bike breaks nothing; tank or train crushes as before;
                    any other vehicle breaks the touched part from 20 km/h, no explosion; concrete and
                    steel unchanged (test_heavy_contact: 20 breaks, 30 explodes).
                  - on break_armor now: a blast explodes the bike only from energy 3 (the car figure);
                    weaker blasts break the part. Was: any blast.
                  - Reads moto.inc: hd, m72, r12, r12_34, r12_ger2, type97, guzzi-sa500 (+ wrecks). No
                    other vehicle.
                  - Alert robz_moto_contact_class. No new flag (crush existed).
                  - Spawn [V code]: a group is placed by bounding sphere with zero clearance
                    (mp_player.cpp:237-247), so bikes start nearly touching; path radius has no part
                    in it. Look-ahead 2.9 s grows with speed and covers braking [I]; parked bikes are
                    seen only 5 m ahead (engine).
                  - Not done, lower rank: colliders.set moto blocking row; keep BrakeTime 2 when speeds
                    go up. Engine only: tracks for parked units, spawn clearance.
                  - Doubt [T]: vehicle.inc:2 reads {on "_explosion"F, a stray F since the first RobZ
                    commit, not in the base game; effect on crew throw-off unknown. Not touched.
                  - Test: 5 or more bikes from one card moved together; two bike columns crossing; a
                    kubelwagen into a bike at 15 and 30 km/h; tank over a bike (still destroyed); HE
                    and grenade near a bike; game.log for ROBZ-ALERT.
            RESULT obstacle check (read only, back 01:25 2026-12-04; tool tools/obscheck, 14 tests pass;
                  nothing written, not run [T]). Records E:/arsenal-tmp/wave23/obscheck.records.md,
                  lists obscheck/all.tsv, base.tsv, by-code/, sheets.
                  - Direct control, soldier [V code]: each step is tested with a 0.3 m capsule against
                    the raw obstacle shapes (eChassisFoot.cpp:752-797, ePathCost.cpp:111-133). An
                    impassable cost stops him 0.3 m off the obstacle edge; a finite cost lets him walk
                    on. flag_human plays no part there. Vehicle [I]: no path test, physical collision.
                  - Trenches: trench.inc gives obstacleid trench_wall, human cost 22: men walk in, by
                    order and in direct control. 37 trench entities use it. 36 trench-class entities
                    (tank ditches trench_tank* among them) use unbreakable / building /
                    small_building at human -1: a man stops at their walls. 35 have no id.
                  - Rule kept: never grow an obstacle past the solid footprint. 251 rows (dc_hurt)
                    hold a man off past the object today: shrink to the footprint. Where a man must
                    get closer than the solid edge: class or cost, not size.
                  - Mod findings 1970: TOO_SMALL 1045 (mostly false [I]: berms, travel meshes, tree
                    crowns, open + closed gate zones), TOO_BIG 271, NONE 207, WRECK_DIFF 189,
                    OFF_CENTRE 86, ROTATED 54, WRECK_KEPT 44, ID_MISSING 34, WRECK_LOST 28,
                    NO_ROTATE 10, ON_PASSABLE 2. Base-only entities: 4853 findings.
                  - Sure [V]: wreck models with only crew and inventory volumes get a tiny obstacle
                    (pz6e_x 1.76 x 1.71 m against 6.2 x 3.6 living; sdkfz251_d_x); 17 rows under 0.3.
                  - Too big by class: buildings 30 (median 0.69 m, worst 301_c4 5.23), ruins 10,
                    fences 5 (lock_gate 6.48 [I] both gate zones), fortify 1 (4.15), wrecks 212
                    (median 0.02 m). Crates: none too big.
                  - Owner to decide (Set 140) before any write.
            RESULT speed mechanics (read only, back 01:25; tool tools/speedset, 46 checks pass).
                  Records E:/arsenal-tmp/wave23/speed/speedmech.records.md, survey.tsv 746 rows.
                  - MaxSpeed is km/h. With no speed block: Slow / Normal / Fast = 0.45 / 0.67 / 0.92 x
                    MaxSpeed [V] (eChassisVehicle.cpp:550-552). Plain move = Normal, run order = Fast,
                    alert = Slow (eActions.cpp:376-392). Ordered move = min(mode, MaxSpeed x terrain x
                    gear). Class .ext speed blocks have no effect (read before the def Locomotion).
                  - So "drop the modes" = plain move at 67 %, run at 92 %, direct control 100 % road /
                    75 % off road. Form "all" ({Normal M}{Fast M}) = every order at road speed. Today
                    346 of 474 tank / btr / car chassis have Slow = Normal = Max.
                  - 9 railway and 5 water chassis have no Locomotion: without a speed block 5/10/20.
                  - Follows by hand: car.inc movement_limit lines (flat tyre), gun loco macros
                    (cannon_armor.ext:91-290, 123 cannon + 80 carrier chassis), 15 defs with top gear
                    under 1, damage limits tied to the modes, reverse cap bug on wheels.
                  - Pather ground 0.75 is per profile, not per unit (see N-109).
            RESULT speed lookups, all six back (01:25; read only): light 64 defs, heavy 64, medium 169,
                  carriers and cars 158, other 257 (172 mod, 85 base only). Merge job started
                  (E:/arsenal-tmp/wave23/speed/merge.records.md): one list, owner answers applied,
                  dry-run plan per form, no write.
                  - Other: planes 95 today against 265 to 703 real (flight value, map crossing [T]);
                    locomotive 20 -> 80; crew-moved guns go down (carried MG and mortar 15 against
                    3 to 5 by hand, Pak 40 8 against 1 to 2). A gun MaxSpeed is the crew-push speed;
                    towing speed belongs to the tractor. Fauna: cow, chicken.
            RESULT off-road and hill speed (N-109; read only, back 01:26 2026-12-04; nothing written, not
                  run [T]). Records E:/arsenal-tmp/wave23/terrain.records.md, terrain/profiles.tsv,
                  levers.tsv, defs.tsv, climb.tsv.
                  - Terrain numbers of a pather profile are route cost AND real speed [V code]
                    (eChassis.cpp:151-159, eChassisVehicle.cpp:198): speed = K x MaxSpeed, K clamped to
                    0..1 (road 1.5 acts as 1). Under 1e-5 = blocked. An ordered move runs at the lower
                    of the mode speed and K x MaxSpeed.
                  - Only 9 fixed ground types (eTerritoryTypes.cpp:349-357). Snow, mud, sand, grass are
                    surface materials with no speed effect. Off-road speed = ONE "ground" K per
                    profile; swamp and shallow_water are the only other land types.
                  - The mod row "snow" 0.6 is an unknown name: the engine puts it on type undef, so
                    undef cells pass at 0.6 (log line "unknown terrain_pp type - snow" expected [T]).
                  - Height table = route cost only, never speed (ePathCost.cpp:341). Slot = slope / 6
                    deg; -1 blocks route planning. Mod tank profiles allow routes up to 51 deg (base
                    game blocks from 27).
                  - Slope speed is physics: MaxSpeed, StartTime, StopTime, Gears, MaxSlope. Pull falls
                    by 1 - (tilt / MaxSlope)^2. No mod def sets MaxSlope: engine default 30 deg, stall
                    near 28. So the AI may plan routes over 30 to 51 deg that a tank cannot drive [T].
                    With the long StartTimes (tank median 35 s) top gear holds only 0.5 to 2 deg; on
                    real hills tanks fall to about 0.3 of MaxSpeed.
                  - Levers (data): pather.set per profile ground / swamp / shallow_water K and Height
                    rows; PatherID per def; Locomotion StartTime, StopTime, Gears, MaxSlope, FallSlope.
                  - Engine only: speed per surface material, new ground types, another slope curve,
                    mass-based climbing.
                  - Gates of Hell (reference, own scales): per-model profiles (tiger ground 0.55, t34
                    0.60, panther 0.67), StartTime from power to weight, MaxSlope 75 for all.
                  - Proposal: (1) ground K per mobility class = cross-country / road speed; sourced
                    medians light 0.55, medium 0.46 to 0.54, heavy 0.44, cars and half-tracks 0.40;
                    (2) MaxSlope per class from real gradeability (tanks 30 to 35 deg, trucks 25 to
                    30) and the first -1 Height slot at that angle; (3) StartTime from power to weight
                    and Gears for hill speed. Off-road figure sourced for 282 of 712 rows.
                  - Ties to the path width job (Set 138): both add pather profiles (8 bit id, in the
                    multiplayer sync check). One profile set must carry both width and mobility
                    class; do not write Set 138 before this is decided.
            N-111 OWNER 01:29 2026-12-04: "Make the vehicle crash more realistic and universal".
                  Write job started (records E:/arsenal-tmp/wave23/crash.records.md): one shared contact
                  rule for every vehicle family in place of the per-family patchwork (moto.inc,
                  car.inc, tank.inc, cannon.inc, test_heavy_contact). Design targets given [E]:
                  outcome by closing speed and weight class; no explosion from contact; nothing under
                  about 10 km/h; part breaks at medium speed; crew of open light vehicles hurt or
                  thrown at high speed, never a sure kill; tank over a light vehicle still crushes;
                  walls and steel objects on the same ladder; weapon hits and blasts untouched.
                  Results: to be added. Not checked, not committed yet.
            RESULT speed merge (read only, back 01:32 2026-12-04; nothing written, speedset in preview
                  only). E:/arsenal-tmp/wave23/speed/merge/: merged.tsv (731 rows), plan-input.tsv,
                  conflicts.md, summary.md, plan-drop, plan-top, plan-all. Records merge.records.md.
                  - Status: 438 ready, 17 open, 19 no figure, 257 scope open (guns, planes, boats,
                    trains, fauna). Tank / btr / car defs 474: [H] 301, [H1] 106, [E] 48, none 19.
                  - No figure (19, base-game-only defs): sdkfz232, 11 cars (kubel, dodge, gaz67,
                    horch, willysat ...), black_prince, centurion, is3, zsu37, bishop, pz3m x 2.
                  - Owner answers applied: M3 Lee 39, SU-76M 30, M3 Stuart 58, M18 89, BT on tracks
                    (52; bt42 53 and bt7a 50 keep their own track figure).
                  - Open (17 defs): Tiger I x 8 (45 / 38), M10 and Achilles x 5 (48 / 51), Ostwind and
                    Wirbelwind x 3 (38 / 40), early Panther A (55 / 46).
                  - Dry run: 428 or 429 planned per form, 9 refused (6 bikes share moto.inc:57, 3
                    Churchills share churchill_mk_vii.inc; need different figures), lvt4 water by
                    hand. 424 defs go up, 6 same, 8 down (k50 18 -> 7, sig33b 30 -> 20, Goliath 18 ->
                    11.5, su76 x 2 36 -> 30, m9053 x 2 29 -> 25, steyr_rso 20 -> 17).
                  - Example pz4h at 38, road / off road: form drop plain move 25.5 / 25.5, run 35 /
                    28.5; form all 38 / 28.5 for every order. Direct control 38 / 28.5 either way.
                  - By hand (summary.md section 5): car.inc movement_limit 25 lines; gun loco macros
                    cannon_armor.ext:93-284; vehicle.ext:46 live for trains and boats; 15 defs with
                    top gear under 1; 8 defs with a second (mod "mp") MaxSpeed; 43 defs with the
                    chassis in a *_body.inc.
                  - Waiting on the owner: Set 139 (form, guns, planes, governor units).
            N-112 OWNER 01:35 2026-12-04: "139.3 and 139.4 leave them for now" / "139.5 govener" / "140.2
                  also make sure everything has the correct obstacle id" / "Can we give each individual
                  vehicle (you can group them if they are the same) its own for each of theses
                  scenarios?"
                  - 139.3: towed and carried guns keep their speeds for now. 139.4: planes, boats,
                    trains, animals left for now.
                  - 139.5: governed figures: Tiger I 38, early Panther A 46.
                  - 139.1 / 139.2 (speed form) NOT answered yet: asked again. No speed written.
                  - Main session picks, owner may overrule: M10 and Achilles both 48, Ostwind and
                    Wirbelwind both 38 (the figure more sources give for the hull).
                  - 140.2 (includes 140.1) + obstacle ids for everything: write job started (records
                    E:/arsenal-tmp/wave23/obsfix.records.md). Limits given: never bigger than the solid
                    footprint; existing obstacle classes only; no rows added to obstacles.reg or
                    pather.set; a tank ditch must stay an obstacle for tanks (listed for the owner
                    where the trench class would let a vehicle through).
                  - Set 141 answered as per vehicle, grouped where the same (141.2). Yes [I]: slope
                    limit, acceleration and gears sit in each def (no limit). Off-road factor and
                    slope route rows sit in path profiles (256 at most, shared with path width):
                    vehicles with the same width class and the same rounded factor share one.
                    Count of profiles needed: after the lookups.
                  - Four read-only lookups started (brief E:/arsenal-tmp/wave23/mob/BRIEF-MOB.md):
                    per vehicle cross-country speed, gradient, power, weight, ground pressure or
                    drive layout, fording. Outputs mob/mob_*.tsv.
                  - Path width (Set 138) stays unwritten until the profile set is planned as one.
                  Usage before this wave: 25 % weekly all models, 17 % Fable (read 01:20).
            N-113 OWNER 01:36 2026-12-04: "no govenor if known to not have one at that time, otherwise
                  govenor. This is a firm rule" / "M10 and achilles 48" / "Ostwind and Wirblewind 38".
                  FIRM RULE for top speeds: the governed figure, unless that variant is known to have
                  had no governor at its time. Applied to the 17 open defs (main session reading [I]):
                  - pz6h (Tiger I early, Ausf H1): 45, before the governor of November 1943.
                  - pz6e, pz6e_ger2, pz6e_hun, pz6e_hun_vet, pz6e_hungarian, pz6e_ace, veteran_tiger
                    (Tiger I Ausf E): 38.
                  - pz5a (Panther A): 46. pz5d (Panther D, 1943) stays 55; pz5g 46.
                  - M10 and Achilles (5 defs): 48. Ostwind and Wirbelwind (3 defs): 38.
                  - Governor named with one figure only (Crusader AA 43, Pz III E/F 40, Bedford 65,
                    Panther G 46, Churchill Kangaroo): the governed figure, as the rule says.
                  All 17 are ready now: 455 ready in all. Still open: the speed form (139.1 / 139.2)
                  and 19 base-only defs without a figure. The write also waits for the obstacle job,
                  which is writing into the same def files.
            N-114 OWNER 01:38 2026-12-04: "139.1 full speed". Speed form decided: one speed line setting
                  Normal and Fast to the maximum (speedset form all); every order reaches full road
                  speed. Preparation job started (read only, E:/arsenal-tmp/wave23/speed/final/):
                  the 19 units without a figure, the governor rule checked on every row, final
                  plan input, exact hand-edit list (shared speed lines, mp speed lines, gears under 1,
                  flat tyre lines). The write follows after the obstacle job is checked and committed
                  (same def files) and after the crash job for car.inc. Nothing written yet.
            N-115 OWNER 01:42 2026-12-04: "Are there entities missing on crush effect that probably should
                  have them, be generous with allowing things to pass since its binary."
                  Read-only survey started (records E:/arsenal-tmp/wave23/crush.records.md): how
                  crushing works in the engine and whether it is really yes or no, every map object
                  of the mod and the base game with what can crush it today, the list of things that
                  block a vehicle but should give way (generous), the reverse cases, and a fix plan.
                  No write: the obstacle job is in the same def files. Answer: to be added.
            N-116 OWNER 01:43 2026-12-04: "batch split up all the ger from ger_ss buys into their own groups
                  and folders". Found: set/multiplayer/units/ger/squads_40..44.set hold side(ger) and
                  side(ger_ss) cards mixed; SS vehicles already sit in units/ger_ss/. Write job
                  started (records E:/arsenal-tmp/wave23/ssplit.records.md): SS cards move byte for
                  byte into units/ger_ss/squads_*.set, labelled sections per group, includes added,
                  order per side kept, proof that the card set is identical. Layout only: no
                  group(), button(), tags, cost or name changed; shared in-game group values come
                  back as a question. Results: to be added. Not checked, not committed yet.
            RESULT crash rule (N-111; checked 01:46 2026-12-04: 7 files in set/interaction_entity, CRLF,
                  braces and parentheses balanced, lint 0 findings; not run [T]). Owner: "Make the
                  vehicle crash more realistic and universal". Records
                  E:/arsenal-tmp/wave23/crash.records.md, originals crash/orig.
                  - New robz_crash.inc (defines only, included by entity.set); moto.inc, car.inc,
                    tank.inc, railway.inc call its tables; vehicle.inc sets a 10 s spawn grace (tag
                    robz_crash_grace, no flag) so a group spawned touching starts unharmed.
                  - Class ladder: moto < car < truck (from 2500 kg own mass) < armoured car or
                    halftrack < light < medium < heavy tank < train. Class from props: scripts
                    cannot read the mass of the striker (engine).
                  - Closing speed (min_speed): up to 20 km/h nothing; 20 to 40 a touched wheel or
                    track breaks when the striker is as heavy or heavier (bike: any part); over 40
                    any touched part breaks, one class lighter breaks a wheel or track only; bike
                    rider and crew of an open car (under 1500 kg) thrown, death chance 0.25 / 0.15.
                    Tank against tank: a touched track only, over 40. Figures [E].
                  - Crush (striker over 10 km/h toward it; was 5): train over everything up to an
                    armoured car; tank over bike, car, truck; armoured car over a bike. No blast.
                  - Never an explosion or fire from contact. Bike against bike breaks nothing.
                    Concrete and steel constructions count as heavier than any vehicle.
                  - Before: car crushed by anything tagged tank (armoured cars too); tanks and
                    armoured cars took random engine / body / track breaks at 12 to 30 km/h; the
                    fuel cistern exploded at any touch (shots still explode it); bike exploded on a
                    wall at 30 (test_heavy_contact, now a stub with an alert).
                  - Unchanged: guns, ammo boxes, MG stands (cannon.inc: destroyed by a touching tank
                    at any speed, no grace), grenades, planes, colliders.set, all weapon hits.
                  - Alerts: robz_crash_armored_with_class, robz_crash_tank_unclassed,
                    robz_crash_vehicle_unclassed, robz_crash_car_heavy_self,
                    robz_crash_old_heavy_contact. robz_moto_contact_class is gone with the old code.
                  - Owner to decide (Set 142): guns and ammo boxes on the same rule (a gun spawned
                    touching a tank of its group may be crushed at once today). Notes: Opel Blitz
                    family has mass 2000 in the defs, so it counts as a closed car; m4a3m and ss-d
                    carry both heavy and medium props (both tables run, same figures).
                  - Test: bike and jeep groups spawned touching drive off unharmed; bike into bike
                    at full speed; jeep at 60 into a jeep (parts on both, crews thrown, no blast);
                    medium tank at 8 and 15 km/h into a parked jeep (push, then crush); halftrack at
                    30 (bike crushed, jeep not); two medium tanks head-on; bike at 50 into a
                    concrete wall; bump the fuel cistern, then shoot it; game.log for robz_crash.
            N-117 OWNER 01:47 2026-12-04: "batch integrate the following mods and make a credit.md file. You
                  can ignore the no copy rule for theses": get over it - sdt (S.P.E.C.T.R. Development
                  Team, Workshop 3350800928; 48 def, 48 mdl, 1 set), cover snipe re-animation (robz)
                  v1.2 (Workshop 1872838348; one pak), leaning animation replacement (Workshop
                  2077563544; 4 anm, animation from the Cold War mod). The no-copy rule is lifted for
                  these three only. Write job started (records
                  E:/arsenal-tmp/wave23/integrate.records.md): new files copied, files RobZ already
                  holds merged by change (RobZ kept on conflict, listed), entity files that exist are
                  left as pending merges while the obstacle job runs, credit.md at the repo root.
                  Results: to be added. Not checked, not committed yet.
            N-118 OWNER 01:50 2026-12-04: "All cannons and towed guns should all get their own realistic
                  crash rules. Describe them to me before implementing". Answers Set 142 (guns on the
                  crash rule: yes, with their own rules). NOTHING WRITTEN: the rules were described to
                  the owner as Set 143 and wait for a yes. State today (cannon.inc, read): any tank
                  touching a gun body at any speed destroys it with the explosion call (block cannon,
                  line 421); cannon_small also by armoured cars; cars and trucks never harm a gun; a
                  vehicle struck by a gun uses the row "other" of robz_crash.inc. Proposal: five gun
                  weight classes by real travelling weight, set as tags on each gun def (88 cannon, 12
                  mortar, 11 tripod folders), rows by striker class in robz_crash.inc, no blast from
                  contact, speeds 10 / 20 / 40 km/h as the vehicle rule. Figures are estimates [E].
                  MOBILITY LOOKUPS, results in E:/arsenal-tmp/wave23/mob (read-only jobs, nothing
                  written to the mod): mob_medium_b.tsv done; mob_medium_a.tsv 89 defs, 48 vehicles
                  (off-road [H] 38, [H1] 35, [E] 14, blank 2; Chi-To has no figure; ratios 0.36 Hetzer
                  to 0.71 M19); mob_btr_car.tsv 170 defs, about 75 vehicles (off-road [H] 29, [H1] 64,
                  [E] 27, blank 50; 31 vehicles without an off-road speed; US half-tracks 0.19, crawler
                  tractors 1.00). Doubts are in each records file (percent or degrees in one source,
                  US off-road speeds from one database). Light and heavy tanks still running. The
                  profile plan (width, off-road, slope as one set) follows when all four are in.
            N-119 RESULT 01:53 2026-12-04, owner: "batch split up all the ger from ger_ss buys into their
                  own groups and folders". DONE in the files, checked (no side(ger_ss) card left in
                  ger/squads_40..44.set, no side(ger) card in the new files, CRLF, proof 40 of 40),
                  NOT RUN IN THE GAME [T]. 116 SS squad and single soldier cards moved byte for byte
                  into new set/multiplayer/units/ger_ss/squads_40..44.set (2, 22, 26, 27, 39 cards);
                  units_41, 42, 43, 44-45 and 45 include the new file before ger_ss/vehicles. 13 old
                  commented s(ger) lines moved out of ger_ss/vehicles_43 and 45 and
                  ger2/vehicles_all into the German files. No price, group, button, tag or name
                  changed; order per side unchanged. Records E:/arsenal-tmp/wave23/ssplit.records.md.
                  OPEN: group names (squad_3, soldier_1 ...) are the same on both sides; cooldowns are
                  kept per player in the engine, so renaming changes nothing in play: owner to say if
                  wanted anyway. squads_40 / vehicles_40 files are read by no unit list (as before).
                  Three tank crew breeds under set/breed/mp/ger use the skin ger_ss_tankman with
                  nation ger2 (listed only). TEST: Germany shows no SS infantry card, ger_ss shows all
                  of them in the old order, game.log has no include error.
            N-120 OWNER 01:54 2026-12-04: "More damage should probably be done in collisions no? Especially
                  when forced on by a tank. Things like a gun should get wrecked if its in the way,
                  although idk if guns collide right now". Answer given: guns do take contact today
                  (cannon.inc on contact: a tank touching the body destroys the gun at any speed) [V
                  script]. Set 143 is replaced by Set 144, a harder version: a tank that keeps
                  driving wrecks what is in its way from 5 km/h (guns up to its own weight class,
                  cars, trucks, bikes), more part damage between vehicles of like weight, the
                  striker pays too. NOTHING WRITTEN: waits for the owner yes (describe first, N-118).
            N-121 OWNER 01:56 2026-12-04 on Set 144 (harder collision rule): "Is that realistic, do some
                  deep research on this topic". Research started in four parts (tanks over guns, tanks
                  over vehicles, tank against tank, wheeled collisions and fire); notes and report go
                  to C:/dev/as64/src/plan/reports/collision. Set 144 stays unbuilt until the report
                  and the owner answer.
                  MOBILITY light and heavy tanks DONE (E:/arsenal-tmp/wave23/mob/mob_light_heavy.tsv):
                  132 defs, 81 vehicles; off-road [H] 51, [H1] 50, [E] 20, blank 11; no off-road for
                  ZiS-30, Goliath, LVT-4, Toldi I and II, Nimrod, Chi-Ri, Ho-Ri. Doubts: M26 off-road
                  18.5 or 8.4, L3/35 14 or 26, SU-152 19 or 30. All four mobility lookups are now in;
                  next is the one profile plan (width, off-road, slope).
                  SPEED FINAL INPUT DONE, preview only (E:/arsenal-tmp/wave23/speed/final): 474 rows,
                  form all: 446 planned, 16 base-only, 12 need hand edits (6 bikes, 3 Churchills,
                  gmc_fuel, horch, universal); 459 go up, 9 down, 6 same; tags [H] 303, [H1] 118, [E]
                  53. The 19 base-only defs have figures now (sdkfz232 85, dodge 89, gaz67 90, kubel
                  80, universal 48, black_prince 17.7, centurion 34.6, is3 37, bishop 24 ...). Under
                  the governor rule the job also set sturmtiger 40 to 37.5 and zsu37 45 to 30 (its
                  reading; owner may overrule). Not switched: Tiger II 41.5, Cromwell, M3 Stuart 58.
                  hand-edits.md lists the shared lines (moto.inc, churchill_mk_vii.inc), 13
                  multiplayer block lines, 15 defs with a top gear below 1. WRITE waits for the
                  obstacle job to be committed (same def files). Flat tyre finding: a flat caps at
                  0.45 x max, so the big rises make a flat Willys reverse at 47 km/h: to settle.
            N-122 RESULT 02:03 2026-12-04, collision research (N-121). Report sent to the owner:
                  C:/dev/as64/src/plan/reports/collision/reports/WW2 tank and gun collision realism.md
                  (notes beside it). Public evidence is thin: no WW2 source gives a speed, so 5, 20 and
                  40 km/h stay design estimates [E]. SUPPORTED: tanks of 20 t and up crushed light
                  anti-tank guns [H]; a tank of about 30 t drove completely over an 88 mm gun and
                  fought on (Burr citation 1945) [H1]; a tank never crushes a tank; a rammed tank loses
                  track or drive wheel; no explosion of fuel or ammunition from contact alone (TM
                  9-1900, 1942) [H]. CONTRADICTED in Set 144: light tank disabling a 2 to 8 t gun (about
                  equal weight); tank always losing a track over a gun or truck (make it a chance, 0.1
                  to 0.2); lighter tank losing gun or engine above 40 (use engine stall, crew stun,
                  push or overturn when half the weight or less); crew death 0.3 (closed cab 0.03 to
                  0.05, open vehicle and bike 0.1 to 0.2; gun crews scattered, only a man in the track
                  path at risk). SUGGESTED: gun rule by weight ratio (wreck at tank 6 x gun, disable
                  at 3 x, below that the tank is blocked). Revised rule put to the owner as Set 145.
                  NOTHING WRITTEN to the mod.
            N-123 RESULT 02:04 2026-12-04, three mods integrated (N-117). Checked in the files (99 paths
                  present, credit.md read), NOT RUN IN THE GAME [T]. credit.md is at the repo root.
                  GET OVER IT - SDT: 97 files added unchanged (42 def, 48 mdl, 2 ply, 2 mtl,
                  interface/action/climb1.set, cursor climb1.ebm, getover_middle_1.anm). Soldiers
                  climb fences, walls and crates: volume tags climb / climb1, tall walls become
                  boardable. One obstacle change only: dot_element_omaha07.mdl Obb2 extent 16.1 to 13.
                  getover_middle_1.anm also becomes the LCVP crew jump-out animation.
                  COVER SNIPE RE-ANIMATION: 10 blocks merged into
                  properties/animation/human/human_anm.ext (kneel instead of turning in cover, slower
                  fire animations, lean speed 1.2 to 1.6; five standing fire sequences commented out).
                  LEANING ANIMATION REPLACEMENT: RobZ already holds its 4 anm byte for byte; credit
                  only. No interaction script changed, no alert.
                  OPEN: (1) six RobZ defs still need the climb lines (fence2000_3, 3a, 4,
                  town_wall_cr2, cr3, box_metall2): E:/arsenal-tmp/wave23/integrate/pending-merges.md,
                  after the obstacle job is committed. (2) human.inc bolt-action lines wind
                  "cover_from_snipe_gun", which is now a squat pose: a soldier in standing cover may
                  drop into a squat after working the bolt; proposed fix: wind
                  "cover_from_snipe_gun_for_wind" (base game, old file). (3) human_fsm/stand.inc of
                  the cover mod not taken (never loaded in the original; new aim and recoil
                  behaviour): owner decision. (4) CHANGES.md entry with the wave close.
                  TEST: climb fence_wood_r1, box_wood2, fence_wall; LCVP unloading; cover kneel and
                  stand; bolt rifle in standing cover; leaning; two clients in multiplayer.
            N-124 RESULT 02:05 2026-12-04, crush survey, owner: "Are there entities missing on crush effect
                  that probably should have them, be generous with allowing things to pass since its
                  binary". READ-ONLY, nothing written. Records E:/arsenal-tmp/wave23/crush.records.md,
                  tables in crush/ (all.tsv 10393 defs, missing.tsv 56, reverse.tsv 395).
                  How it works [V code]: crush needs all three: collider lists the group, can_crush
                  (pather is a crusher and the obstacle has the crush flag, or its cost is not -1),
                  and an on contact block on the object that breaks it. Binary per obstacle class and
                  pather; mass and size play no part.
                  MISSING, 56 defs (36 base-only): 17 concrete fence pieces (armored_fence_h/h2/h3,
                  br_fence1-5), wood wire pieces, crates crate6/7/8 and kitchen (obstacle "tank"
                  blocks every class), 5 tents, about 20 small props. Fix: props + obstacle id; 36
                  base defs copied in, 20 mod defs edited.
                  REVERSE, 395 that pass but probably should not: wheeled vehicles drive through every
                  tree with no contact (colliders.set dropped tree contact for car, truck, armored);
                  light tanks fell trees of any size (flora.inc:69); cars break 191 concrete fences
                  and walls, half-tracks 52 more. Fix plan in the records (parts.inc, fence.inc,
                  shed.inc, colliders.set, big_tree prop on 90 defs). No engine change.
                  Put to the owner as Set 146. Doubt: armored_fence may be meant tank-proof.
            N-125 OWNER 02:06 2026-12-04 on Set 145: "145.1 all 4 / 145.2 your pick / 145.3 your pick /
                  145.4 your pick". So: the four research corrections are taken (light tank blocked
                  by a gun of about its own weight; track loss over a heavy gun or truck is a 0.15
                  chance; tank against tank = engine stall and stunned crew, lighter one pushed when
                  half the weight or less; crew death closed cab 0.05, open vehicle or bike 0.15, gun
                  crew scatters); guns by weight ratio (tank 6 x gun wrecks, 3 x disables, below that
                  the tank is blocked); armoured cars and half-tracks hit by a heavy tank are pushed
                  or overturned with wheels broken; wheeled 10 to 20 km/h = radiator on a front hit,
                  wheel on a side hit. Build job started. Speeds 5 / 20 / 40 stay estimates [E].
                  OBSTACLE JOB RESULT (140.1, 140.2, ids), checked (212 files present, endings kept,
                  brace balance unchanged against the commit before), NOT RUN IN THE GAME [T]:
                  174 wreck models got their own wreck obstacle sized to the hull, 22 flat wrecks
                  let men step over; properties/trench_new.inc now carries obstacleid trench_wall (91
                  defs); 7 trench cut entities lose the unbreakable override; Rotate added to bl45,
                  obice210, fence_gate_1m1, 022_corner2 and 4; archangel = construction, sugar_001/002
                  = nothing; 18 base files copied in. obscheck: ID_MISSING 34 to 2, TOO_BIG 271 to
                  113, dc_hurt rows 251 to 87. Records E:/arsenal-tmp/wave23/obsfix.records.md.
                  OPEN: trench_tank, _ls, _rs keep unbreakable while trench_tank_2 uses trench_wall
                  (owner); tank ditches use trench_wall with tank cost 0, so tanks cross them: a
                  ditch that stops tanks but lets men in needs a new obstacles.reg row (owner);
                  palm7_bush and vine_yard (base-only, on mod maps); container3, water_tankage,
                  river-wall_discharge; obscheck does not read {able} in a .mdl volume (tool fix).
            N-126 OWNER 02:08 2026-12-04 on Set 146.3: "The tree removal from cars, trucks, and armored
                  cars was intentional for pathfinding reasons". CLOSED: wheeled vehicles keep passing
                  through trees; no tree contact or tree cost is restored for them. 146.1, 146.2 and
                  146.4 (56 uncrushable objects, cars through concrete walls, light tanks and thick
                  trees) are still open with the owner.
                  JOBS STARTED after the obstacle commit (2694367f6): collision rule build with the
                  Set 145 answers (records E:/arsenal-tmp/wave23/crash2.records.md; owns
                  robz_crash.inc, cannon.inc, tank.inc, car.inc, railway.inc, gun defs), speed write
                  form all (speedwrite.records.md; owns vehicle defs, moto.inc speed lines), climb
                  merges for six defs and the bolt-action cover fix in human.inc
                  (integrate2.records.md). Results: to be added. Not checked, not committed yet.
            N-127 OWNER 02:10 2026-12-04 on Set 146: "146.1 crushable / 146.2 Add to the damage script, also
                  maybe increase some objects pather costs? / 146.3 answered / 146.4 your pick". So:
                  the 56 objects become crushable by tanks (armored_fence pieces by medium and heavy
                  tanks only, my pick stated in Set 146); cars and half-tracks keep breaking concrete
                  walls but take crash damage for it (wall row of robz_crash.inc; missing tags on the
                  wall defs are added); pather costs: a proposal table only, pather.set and
                  obstacles.reg are not written until the profile plan; thick trees need a medium or
                  heavy tank (146.4 my pick); wheeled vehicles and trees unchanged (N-126).
                  Write job started (records E:/arsenal-tmp/wave23/crushfix.records.md). Results: to
                  be added. Not checked, not committed yet.
            N-128 RESULT 02:13 2026-12-04, integration follow-up (N-123 open points 1 and 2). Checked in
                  the files, NOT RUN IN THE GAME [T]. (1) DONE: the six defs fence2000_3, 3a, 4,
                  town_wall_cr2, cr3, box_metall2 carry the climb feature (tags x attach, touch 1,
                  placer and boarder block of the source mod); RobZ thickness, _1vol lines and
                  obstacles kept. (2) CORRECTED, supersedes the squat risk in N-123: human.inc is NOT
                  changed. The 8 bolt-action lines return the soldier to the cover pose, and the
                  engine cover pose itself (pose_snipe_gun, human_anm.ext:31) is the same sequence,
                  now a kneel; winding the old standing file would stand him up while the engine
                  holds a kneel. If the standing pose is wanted back, change the blend in
                  human_anm.ext. credit.md updated. Old gap seen, not from this job:
                  town_wall_cr2_1 and cr3_1 are named in the defs but missing in the mdl (base too).
                  TEST: climb the six objects; bolt rifle in chest-high cover returns to the kneel
                  with no jump.
            N-129 OWNER 02:17 2026-12-04: "batch integrate just the non test lua scripts from here with
                  credit" (Workshop item 3756666257, "AI Spawn Improved for RobZ 1.30.x",
                  resource/script/multiplayer: bot.lua, bot.data.lua, flag_sectors.lua,
                  gun_ratings.lua; the tests folder and the rest of that mod are not taken). The
                  no-copy rule is lifted for these four files. Write job started (records
                  E:/arsenal-tmp/wave23/lua.records.md): compare with what RobZ loads now, copy or
                  merge, check unit names against the 1.31.0 buy sets and the calls against the AS64
                  bot API, credit.md section 4 with the licence. Results: to be added.
            N-130 RESULT 02:22 2026-12-04, vehicle speed write (owner "139.1 full speed"). Checked in the
                  files (449 paths present, CRLF, brace balance unchanged against the last commit, M18
                  reads 89), NOT RUN IN THE GAME [T]. 471 of 474 rows now read the planned top speed:
                  Normal = Fast = MaxSpeed, Slow 0.45 x, top gear 1. 446 defs by speedset; hand edits:
                  bikes and Churchills take the speed as an include argument (entity moto.inc and
                  churchill_mk_vii.inc use %maxspeed; a new def that includes them without
                  maxspeed(N) breaks), 13 multiplayer block lines, 14 defs with a top gear below 1,
                  fiat35_eng own Gears line. 16 base defs copied in from e2.pak and set (7 in buy
                  sets + 9 used by maps or lists); is3, pz3m, pz3m_ger2 left out (nothing uses them).
                  Slower now: steyr_rso 17, k50 7, sdkfz303 11.5, su76 and zsu37 30, m9053 25, sig33b
                  20. Table E:/arsenal-tmp/wave23/speedwrite/result.tsv.
                  OPEN: (1) flat tyre: a flat caps at Slow = 0.45 x top both ways (Willys 47 km/h);
                  script cannot cap at a fixed speed; option = {Slow 15} on the 160 wheeled defs, with
                  side effects (alerted move orders at 15; engine hit swerve above 13.5): Set 147.
                  (2) removing low top gears also removes slow-downs that may have been on purpose
                  (Hungarian Tigers, Finnish T-34). (3) m3_usa_single is named M5A1 (68) but shares
                  the 72 body. (4) copied base defs use base class files.
                  TEST: jeep 105, Tiger 38, M18 89, bike, half-track on a road; reverse; a flat;
                  multiplayer with l335, m1139, Wanze; game.log.
                  OWNER the same day: "You can drop the usage read rule": no usage reads or reports
                  around agent waves any more; the item is off the owed list.
            N-131 OWNER 02:23 2026-12-04 on the waiting list: "For those waiting / Use manual sources for
                  those conflicting / Govener was told to be the rule / What is the strau f / Tank pits
                  and such what do you mean / Drop the unused and leave".
                  (1) Source conflicts (off-road Panther A and G, T-34-76, Pz III; BT-42 and BT-7A; M26,
                  L3/35, SU-152, M10 gradient ...): the official manual figure wins wherever one
                  exists; applies to the profile plan. CLOSED as a rule.
                  (2) Governor: Sturmtiger 37.5 and ZSU-37 30 stay as written (N-130). CLOSED.
                  (3) Stray F and (4) tank pits: the owner asked what they are; explained in the
                  reply (vehicle.inc line 2 reads {on "_explosion"F, there since the first commit of
                  the mod; trench_tank / _ls / _rs are impassable while trench_tank_2_ls / _rs use the
                  trench class; ditch_tank pieces let tanks cross). Still open with the owner.
                  (5) Cover mod: the unused human_fsm/stand.inc is dropped for good; my reading of
                  "and leave": the kneeling cover pose stays as integrated and the SS group names
                  stay as they are. CLOSED unless the owner corrects the reading.
            N-132 AUDIT 02:29 2026-12-04, owner: "Where are we at with everything and is anything
                  unfinished or dropped by accident from this entire session besides canister/shrapnel?"
                  Full list: E:/arsenal-tmp/wave23/audit/session-audit.md. Dropped, now owed:
                  (a) minimaps in vanilla style (N-93; 186 maps, no minimap.dds changed yet);
                  (b) CHANGES.md and BALANCE.md entries for all of wave 23 (about 30 results);
                  (c) the "WAVE 23 CLOSED" line; (d) obscheck does not read {able} in a .mdl volume;
                  (e) wave 22 script leftovers (highvel_small on 17pdr / 77 mm rounds and
                  bullet75.ger.apcbc, stand_left1 / stand_right1, shield list lacks r9 r10 l9 l10,
                  13x96 round spawns blood twice, "Set 113" used for two lists);
                  (f) plasma branches in set/interaction_terrain/effects (20 lines);
                  (g) stray F in vehicle.inc line 2 (Set 148.1 open); (h) "%mgun" commander duck bug
                  at tank.inc:2183 (N-56); (i) typo shell_verybigfg in bullet114_fin.fg.ammo and six
                  tag-only knock-outs in tank.inc (N-44); (j) sdkfz7_2 body1.vol missing;
                  (k) pak38_ger2 name; (l) IS-2 body2 117.4 not checked against Gates of Hell;
                  (m) detail8 not on the no-shatter list. Also: 9 stale lines in these notes, three
                  towed gun speed lookups never recorded, tools repo work uncommitted.
                  BOT SCRIPT FOLDER: resource/script/multiplayer was emptied in the loose tree at
                  02:10:44 (folder time), before the lua job started: 248 tracked files show as
                  deleted (bot.maps.lua, bot.units.lua, 246 maps/*.lua); cause NOT found (no delete
                  command in the main session record; no job record names the folder). Nothing is
                  lost: all 250 files are in git HEAD and in the packed game copy. NOT restored yet:
                  the owner may have cleared the folder for the new bot; asked in Set 149.
                  LUA JOB (Workshop 3756666257, AI Spawn Improved, MIT, author marcohwlam): bot.lua
                  and bot.data.lua replaced, flag_sectors.lua and gun_ratings.lua added, credit.md
                  section 4 written. 38 unit names changed to 1.31.0 card names (m3_usa_seq ->
                  m3_seq(usa) is [I]); all 389 names exist as cards; riflemans2(axis_minor) has no
                  card. It REPLACES the RobZ bot (no shared code, only one bot.lua loads). bot.lua
                  prints USERPROFILE, USERNAME and other environment values to game.log and writes
                  aispawn_probe.txt into the game folder at each match start: left as is, asked in
                  Set 149. No income boost comes with the Lua. NOT committed until Set 149 is
                  answered. [T] nothing run in the game. Records: E:/arsenal-tmp/wave23/lua.records.md.
                  MAP PREVIEWS: batch still running (78 of 186 at 02:29, about 2 minutes a map);
                  1 failure: multi/4v4_ga'an (apostrophe in the map key refused by the tool).
                  118 preview files uncommitted until the batch ends.
            N-133 OWNER 02:30 2026-12-04: "147.1 leave it / Drop the f / 148?3 do this".
                  (1) Set 147 flat tyre: left as it is (a flat tyre caps the vehicle at its Slow
                  speed through movement_limit); no {Slow 15} on the wheeled defs. CLOSED.
                  (2) Set 148.1 stray F: removed from set/interaction_entity/vehicle.inc line 2, with
                  a dated comment. DONE, [T] not run in the game.
                  (3) Set 148.3 tank ditches: APPROVED. A new obstacle class that blocks tanks and
                  wheeled vehicles for ditch_tank, ditch_tank_side, ditch_tank_turn; to be built
                  with the ONE profile plan (set/pather.set, set/registry/obstacles.reg). NOT BUILT.
                  Still open: Set 148.2 (tank pits: both sets on the trench class) and Set 149.
            N-134 RESULT 02:37 2026-12-04 crush fix job (Set 146), 102 files (61 base copies), checked
                  (paths, CRLF, comments, brace delta 0) and committed. [T] not run in the game.
                  Records: E:/arsenal-tmp/wave23/crushfix.records.md, folder crushfix/.
                  (1) 146.1: 55 of the 56 objects crush now. armored_fence_h / h2 / h3 (12 pieces)
                  break for medium and heavy tanks only (small_hedgehog); tents, sheds, ovens, bowers,
                  tubes, flags, wire pieces, switches, br_fence1-5 and small props break for every
                  vehicle; reichstag_column, rock06, ruin_stuff for tanks and half-tracks. crate6/7/8
                  and kitchen are class construction, but their script still breaks them for tanks
                  only (open, with the gun crash job). eg2 (anti-tank hedgehog) left for the owner.
                  (2) 146.4: thick tree = trunk 0.50 m or more on the trunk volume; 36 trees got
                  props "big" (15 base, 21 mod); flora.inc block "tree big": medium and heavy tanks
                  fell them, light tanks are stopped. Thin trees and wheeled vehicles unchanged.
                  New alert robz_tree_big_tank_unclassed (row added to the alert list).
                  (3) 146.2: the crash wall row fires for 137 of 270 concrete rows; props
                  construction added to 10 defs; 109 miss it because of props "small". Proposal
                  (not built): crushfix/pending-crash.md, a fence row for small concrete and steel
                  and lower wall thresholds (car wheel at 10 km/h, any part at 25; truck 15 / 40;
                  armoured 20).
                  (4) Cost proposal (not built, goes into the ONE profile plan):
                  crushfix/cost-proposal.md. Construction for armoured cars and half-tracks 100 ->
                  250, small_building 250 -> 400; option 2 adds classes heavy_construction and
                  tree_big (about 240 base copies, needs the owner).
                  Side effects to watch: infantry lose cover at armored fences, tents, sheds; trucks
                  and cars plan through former small_building clutter; shells and fire can delete
                  props that now carry "fence"; door_switch and switcher can be crushed (mission
                  risk); light tanks still plan through thick trees (cost 300) and stop there.
            N-135 OWNER 02:38 2026-12-04: "148.2 was answered with .3 You keep breaking these questions
                  up into answers, stop that / 149.2 yes I did / 149.3 a".
                  (1) Set 148.2 tank pits: trench_tank, trench_tank_ls, trench_tank_rs changed from
                  ObstacleID "unbreakable" to "trench_wall" (as the trench_tank_2 pieces). DONE, [T].
                  (2) Set 149.2: the owner cleared script/multiplayer themself. My reading for 149.1:
                  the new bot (AI Spawn Improved) is THE bot of the main mod and the old RobZ bot
                  files (bot.maps.lua, bot.units.lua, 246 maps/*.lua) stay deleted; they remain in
                  git history (last commit holding them: 4f6168b11). Committed that way.
                  (3) Set 149.3 a: removed from the new bot.lua the printing of PWD, CD, USERPROFILE,
                  USERNAME, APPDATA, HOMEDRIVE, HOMEPATH, HOME to game.log, the log scan that printed
                  the profile path, and the write of aispawn_probe.txt. The map name lookup (reads
                  game.log through USERPROFILE, prints nothing of it) is kept: flag_sectors needs it.
                  Lua structure check: 0 findings. credit.md section 4 updated. [T] not run.
                  Open on the new bot: riflemans2(axis_minor) has no card; buy lists are mostly
                  1944-45 cards (41 to 43 presets may buy little, [I]); no AI income boost.
                  Rule for me: one question per matter; an answer to one number covers the linked
                  number. Do not list the other half as open.
            N-136 RESULT 02:39 2026-12-04 collision rule job (Set 145), 182 files, checked (paths,
                  CRLF, comments, brace delta 0) and committed. [T] not run in the game; every speed
                  and chance is [E]. Records and the 10 game tests: E:/arsenal-tmp/wave23/
                  crash2.records.md; owner table crash2/rule-table.md; weights crash2/gun_weights.tsv.
                  (1) Guns by weight class (180 defs: g0 46, g1 31, g2 40, g3 35, g4 16, fixed 12):
                  heavy tank wrecks g0-g3 and disables g4; medium wrecks g0-g2, disables g3; light
                  wrecks g0-g1, disables g2; trains wreck all. "Blocked" as built: nothing below 20
                  closing, a touched part from 20. Trucks, armoured cars, half-tracks wreck g0 from
                  5; g1 wheel above 20, any part above 40; g2 wheel above 40. Cars: any g0 part above
                  20, g1 wheel above 40. A towed gun takes nothing below 20. Guns get the 10 s
                  spawn grace. A wreck is quiet (no blast, smoke, cook-off); gun crews survive.
                  (2) Vehicles: tanks crush bikes, cars, trucks from 5 (light tank disables trucks);
                  armoured cars lose wheels and the touched part and are pushed. Tank on tank: track
                  from 20, both stall 3 s above 40, two classes heavier breaks any part. Tank over a
                  truck or g2+ gun: track loss 0.15. Wheeled on wheeled: wheel or engine roll 0.3 at
                  10, parts at 20, wrecked above 40, crew death 0.05 closed / 0.15 open or bike.
                  Ammo boxes crushed quietly by truck or heavier above 5.
                  (3) Could not build: side hits (a contact only knows front or back half, so a
                  touched wheel breaks first, else the front half rolls the engine); no radiator
                  part (engine stands in); no stall action (chassis_work 0 for 3 s); push direction
                  unverified; a crushed bike still shows its own death smoke (moto.inc not touched);
                  203b4, 280br5, karlthor carry tank props: struck, they run the tank table and the
                  gun rule; as strikers they count as tanks.
                  (4) Weights near a class line or unsure: ML-20 7930 kg (g3), vz.38 590, M1943 600,
                  M2 4.2 mortar 151, M-42 / M1909 / Skoda M15 about 615-627 (g2); Flak 36 37 mm 2400
                  travel (g3); leFH 18 1985 combat. Identity unsure: swg41 (taken as NbW 41, 1130),
                  pak57, Obice 149/40, Type 4 75 mm. No figure [E]: Oerlikon field mount, 44M, MG
                  stands.
                  (5) New alerts, rows added: robz_gun_two_classes, robz_gun_unclassed,
                  robz_crash_gun_striker_unclassed, robz_crash_wreck_failed.
                  Still open from the crush job: crates and kitchen break for tanks only.
            N-137 OWNER 02:54 2026-12-04: "I moved the paratrooper sound to environment and now it gets
                  buffered out. How would you fix this?" then "Okay do the paradrop sound fixes. Make
                  sure it continues to loop. It should have the highest priority. It also needs to get
                  quieter as you go farther away but should be background quiet audible from any
                  distance". BUILT, [T] not run in the game:
                  (1) sound/vehicle/paraflight.wav moved to sound/environment/paradrop/ with a new
                  folder.set: {tag environment} {loudness "paradrop"} {volume 1.0}.
                  (2) sound/sound.set: new class {loudness "paradrop" 150 0 100}: full volume inside
                  150 m, half per doubling of distance, no cut-off (max 0), priority 100 (blast big
                  is 40).
                  (3) tank.inc: the three link_sound "flying_sound" lines point at
                  "environment/paradrop"; play_sound "flying_sound" 1 (loop) unchanged.
                  Engine facts [V code, gem/device/eDeviceSoundManager.cpp:313-400]: the ranking is
                  distance weight first (1 inside the folder min distance, halved per min distance
                  beyond), priority only between equal weights; a rejected loop stays pending and
                  restarts when a buffer frees; at most 3 copies of one file, and copies started
                  within 50 ms of each other are refused (a stick dropped together = one loop).
                  So the 150 m is what keeps it playing; priority 100 decides ties. It cannot be
                  made absolute in data: 4 or more environment sounds (fires, animals) nearer than
                  about a tenth of the drop distance would still push it out.
                  NOT changed: the buffer shares. Correction of my first answer: the
                  main_environment 10 row is NOT free; the engine reads it as the share of the
                  "other" group (every unknown or missing tag; it also follows the environment
                  volume slider, eDeviceSoundManager.cpp:543). The pool is fixed, so raising
                  environment means lowering effects (gunfire). Offered as a second step only if
                  the loop still drops in a test.
            N-138 OWNER 03:03 2026-12-04: "How does the actual loudness of the paratrooper effect compare
                  to other sounds across classes. You can move it out of environment if need be. It
                  just needs to be notable but not obnoxiuous". MEASURED, nothing changed.
                  Script E:/arsenal-tmp/wave23/psound/loud316.js, table mod_loud.tsv (403 mod sound
                  folders; average level in dB below full scale, loud part for shots and blasts).
                  File levels: paraflight.wav -20.7 (peak -8.1, 69 s loop), the quietest loop in the
                  mod; engine loops -9.9, fire -7.5, world/ambient -12.0, tracks -14.5 (x 0.85),
                  talk -16.3, gun shots -7.2 loud part, big blasts -2.1 loud part.
                  At the camera (file + folder volume + distance falloff from the class min distance):
                    distance     paradrop  engine  talk   gun shot  big blast
                    50 m         -20.7     -17.9   -16.3  -7.2      -2.1
                    150 m        -20.7     -27.4   -25.9  -15.2     -5.6
                    300 m        -26.7     -33.4   -31.9  -21.2     -11.6
                    600 m        -32.7     -39.4   off    -27.2     -17.7
                    1500 m       -40.7     -47.4   off    -35.2     -25.6
                  Reading: about 6 dB over an engine and 6 dB under a gun shot at the same distance
                  from 150 m out; up to 3 copies can stack (about +5 dB). My pick: leave volume 1.0
                  and the environment group; adjust {volume} in sound/environment/paradrop/folder.set
                  after hearing it (1.4 = +3 dB, 0.7 = -3 dB; no clipping below 2.5). [T] by ear.
                  Side find: vehicle/engine/folder.set names loudness "engine", which sound.set does
                  not define. Not looked at further.
                  DONE 18:32 2026-12-05 by N-253 (job issuefix): {loudness "engine" 20 0} added to
                  sound/sound.set, the values of "default".
            N-139 SURVEY 03:03 2026-12-04, owner: "are all open topped vehicles holed and suffer correct
                  damage from explosives landing in the holed?" and "the open top question was mostly
                  about explosives landing directly inside as a whole. Especially grenades and other
                  handheld explosives ... Research to see if any vehicle are missing the open top and
                  holes if they should". READ-ONLY, nothing changed. Files: E:/arsenal-tmp/wave23/
                  opentop.records.md, opentop/opentop.tsv, opentop/missing.tsv.
                  93 models were open topped in reality (81 fully, 11 partly, 1 unsure: m149).
                  Hole volume + "opened" marking: both 15, hole only 13, marking only 19, neither 46.
                  So 59 lack the marking (every half-track and scout car, the np 234/250/251 models,
                  M8 HMC, M19, Wirbelwind, LVT-4, Churchill Kangaroo, the car.inc copies) and 65 lack
                  the hole. A grenade is caught inside on 28 models (hole volume -> in_hole); 19 have
                  an open gap but no hole volume; 39 are mixed (some seats under a roof or a 0.1 mm
                  top); in 6 nothing lands inside (m15, sdkfz301wanze, m15_contraereo, tacam_t60,
                  zsu37, m9053). No model is marked open that was closed (ho-ni_3 borderline).
                  Mechanics [V code]: a timed grenade on in_hole is attached to the nearest crewman
                  whose seat has a bone and bursts on him (grenade.inc:21-24); seats without a bone
                  are untouchable. Contact grenades and molotovs burst on first contact. NO script
                  treats a burst inside differently from one beside the hull: the vehicle roll reads
                  the energy band only (safety_open.inc:39-40 "inside burst not built"); an inside
                  burst never rolls an ammunition fire; car.inc:131 has no open-top logic;
                  tank_armoredcar.inc:1609 contusion is commented out; a blast break of a 0.1 mm top
                  kills each seat at 50 % and destroys the vehicle (general_scripts_defines.inc:
                  1497-1512, [T]).
                  Proposal (NOT built, about 140 files): "opened" on about 70 defs; hole volumes with
                  the vol_body_hole_only macro and roofs over open crews removed; seat bones on open
                  seats; interior boxes tagged; an inside-burst rule (grenade tags its host on
                  in_hole, blast_hit runs the inside table; alerts robz_open_inside_no_host,
                  robz_open_inside_tag_stuck; host reach is [T]); armoured car contusion back on.
                  Unsure real status: m149, t15, sdkfz234 base, ss-d. Open-gap models traced by ray,
                  not in the game [T].
            N-140 OWNER 03:31 2026-12-04 on the open-top survey (N-139): "Do all of it for all". Five
                  jobs: scripts (otscript) and four model jobs (otbtr_a, otbtr_b, otlight, otmedium).
                  Contract between them: E:/arsenal-tmp/wave23/opentop2/contract.md (prop "opened" for
                  every vehicle block; interior volumes tag op_in; holed body over an open crew tag
                  op_bay). The owner also asked for a player summary (WHATS-NEW.md, being written).
                  SCRIPT JOB RESULT, 6 files, checked (CRLF, comments, brace delta 0) and committed;
                  [T] nothing run in the game. Records: E:/arsenal-tmp/wave23/otscript.records.md
                  (8 game tests).
                  (1) New tank/safeties/safety_open_inside.inc, block {"opened"}, included once at
                  the end of tank.inc: sets op_top for every class, runs the open-top roll for
                  vehicles with no class block (car/universal, sdkfz301wanze) and gives armoured
                  cars outside the tank block the handlers. car.inc not edited.
                  (2) Inside burst: grenades and molotovs through in_hole in grenade.inc (the vehicle
                  is the instigator there, [V code] not in game); shells and mortar bombs through
                  bullet_hit when the first volume struck is op_in, or op_bay on its top face (less
                  sure: a round bursting after it pierced a side plate is not caught). Effect: crew
                  stunned 3 s, 80 % one killed + one badly hurt, ammunition roll by load (no stowage
                  factor), a molotov inside starts a compartment fire half the time; the outside
                  roll gives nothing for the same burst.
                  (3) Blast break of a 0.1 mm top: on op_bay volumes the kill / destroy rows now need
                  blast energy over 4. (4) Armoured car contusion on again (tank_armoredcar.inc),
                  base-game rows; it had been off since the first commit, no reason in the files.
                  (5) Alerts, rows added: robz_open_inside_no_host, _tag_stuck, _no_seat, _dead.
                  Limits: car/universal and np_sdkfz8 have no ammunition-fire handlers (crew roll
                  only); the roll picks only seats gunner, charger, commander, driver, gunner2; an
                  outside burst within 6 s of a live grenade in the bay counts as inside; gap-only
                  models give no grenade mark until the model jobs add hole volumes.
            N-141 RESULT 03:37 2026-12-04 open-top build, job otlight (tank_light + Churchill Kangaroo):
                  38 files (18 .mdl, 19 .def, 1 include; 1 base copy zsu37.mdl), checked and
                  committed. [T] not run in the game. Records: E:/arsenal-tmp/wave23/otlight.records.md.
                  New hole volumes in 14 models; Ho-Ni I/II, Wespe, Marder III H tags only (they
                  already caught grenades). "opened" added to m15, m8, zsu37, kangaroo, lvt4 and
                  REMOVED from ho-ni_3 (Ho-Ni III taken as closed: fully enclosed casemate, [I]).
                  Seat bones: tacam_r2 seat01/02/03 -> seat1/2/3; zsu37 commander linkbone.
                  Left as is: lvt4 body not holed (the existing hole would open its sides to
                  bullets; a grenade stops on the body top); zsu37 commander sits under a real
                  10 mm plate; grenades rest on an interior box top on m15, m8, kangaroo, grille,
                  Marder III M; Wespe base hole bottom lies below the holed volumes ("falls out"
                  in the drop test, [T]). Seats left inside on purpose: all drivers, grille
                  gunner3, m18 commander, m15 commander (no bone), zis30 commander, marder_3h
                  charger, lvt4 commander. Deck riders untouched.
                  For the script side (open): the engine drops bullet hits on holed volumes inside
                  a hole span, so the shell path "op_bay top face" may never fire; m15 and kangaroo
                  crew boxes tagged op_in are 1 mm thick, so bullets can hit them.
            N-142 RESULT 03:45 2026-12-04 open-top build, job otbtr_a (non-German btr, car/universal,
                  car/k50_tractor): 44 files (27 def/inc, 17 mdl), no base copies, checked and
                  committed. [T] not run in the game. Records: E:/arsenal-tmp/wave23/otbtr_a.records.md.
                  "opened" added to 28 defs. 26 new hole volumes in 15 models; 14 volumes reshaped
                  (m16 hole_bod and sticky, m20 hole_tur, 5 universal carrier holes, the 6 M2/M3
                  family sticky boxes: were a lid 1.6 to 2.1 m over the troops, now on the floor
                  and holed). Seat bones added: gun carrier gunner2 -> seat01, universal carrier
                  gunner2 -> seat03. Grenades now rest at floor height (0.45 to 1.13 m).
                  Left with faults: m3, m3_eng, m3_usa keep the old holes (338 side leak rays on
                  body5); ho-ha keeps its old hole (44 front leak rays, no in_hole in the cab);
                  m16 101 rays through the lowest 0.15 m of the quad mount shield [I]; t48 61 rays
                  through the open shield back (by design) and 9 at its front top edge [I];
                  universal carrier 26 rays into the Bren box partition [I].
                  No bone, so no crew link: t19 commander; m2halftrack_2 gunner, gunner1, gunner2;
                  universal carrier gunner. No in_hole: m3a1 rear seats (fuel and ammo boxes),
                  m2_2 rear (canvas cover kept). Ha-To cab taken as enclosed [I]. Marking only:
                  car/universal and k50.
            N-143 RESULT 03:45 2026-12-04 open-top build, job otbtr_b (German btr, car/np_sdkfz*):
                  68 files (33 def, 4 body includes, 29 mdl, 2 crew.ext), no base copies, checked
                  and committed. [T] not run in the game. Records:
                  E:/arsenal-tmp/wave23/otbtr_b.records.md.
                  "opened" on 42 of 44 defs; the 2 Sd.Kfz. 234 base defs stay closed (the model is
                  the 234/2 Puma). 23 models in 14 layouts got a catch box "bay", its hole
                  "hole_bay" and an op_in floor box "bay_floor" (251 np, 251/9, 251/17, 250 np,
                  250/7, np 234/3, np 234/4, Sd.Kfz. 7, 7/2, 8, np 8.8 flak carrier, car np_sdkfz8,
                  Wanze). Only the roofs over the bay were opened. Already holed, now prop + floor
                  box + op_in: 234/3, 234/4, 250/1, 250/11, 251/1, Stuka.
                  Seat bones: 222 commander -> "charger" (crew.ext); 234/1 commander ->
                  "commander" (in the def); np 251/9 seat8 bone seat05 -> seat08.
                  op_bay NOT used by this job: on whole-hull volumes it would also count engine
                  deck and driver roof hits as inside. Script side must not rely on op_bay here.
                  Mesh-screened turrets (222, 223, 234/1, np 234/1, np 250/9): prop only, no hole,
                  as contract.md says. Open: owner may want holes there.
                  Left: np 234/1 commander and Wanze gunner2 have no bone; 250/7 engine volume made
                  holed [I]; two faces inside a hole let shots through (np 234/4 gun mount rear,
                  7/2 cab rear) [I]; older leaks unchanged (234/3 and 234/4 body3, sdkfz8
                  body2/3/4); np 250/10 driver has no roof in the model; np 250/1 rear MG gunner
                  stands just outside the bay. New floor boxes are bullet-only, thickness 1.
            N-144 RESULT 03:50 2026-12-04 open-top build, job otmedium (tank_medium, 17 models, 28 defs):
                  50 files (25 def / body includes, 14 mdl, 1 base copy crusaderaa1/crusader_40mm.mdl,
                  10 new binary .vol hole shapes), checked and committed. [T] not run in the game.
                  Records: E:/arsenal-tmp/wave23/otmedium.records.md.
                  "opened" added to m19 and welberwind. 15 new hole volumes (hole_ot_tur x8,
                  hole_ot_ring x5, archer hole_ot_hull and hole_ot_bay); 14 volumes made holed on
                  9 models; catch box ot_holed on the Crusader AA Mk I; the 0.1 mm or 20 mm tops
                  opened on m9053, m36b1, crusaderaa2 and the achilles / m10 / m36 ring plate.
                  Holes are boxes or shrunk copies of the holed volume: 0 wall faces inside a hole.
                  8 new floor boxes ot_floor tagged op_in (archer, hummel, nashorn, m12gmc,
                  sdkfz138_1, m7, m19, m9053).
                  Seat bones: loader "charger" link bone on achilles, m10, m36 (7 defs); Ostwind
                  rider bones seat01-04 copied from pz4h.mdl (same mod).
                  Ray test, 55 open seat columns: falling round counts as inside on 44 (was 0);
                  dropped grenade caught on 48. 9 columns stay outside (under a sloped turret wall,
                  m36b1 counterweight, m7 MG ring, turret rear over the engine box). M7 driver
                  left under the 0.1 mm top (not sure he sat in the open).
                  No bone, left inactive: m36b1 loader, m19 commander, both Crusader AA commanders
                  (now with job otbones, see N-145). m149 taken as Semovente 149/40: crew served
                  on the ground, no bay to hole [I]. m9053: rear gun platform open, front closed.
                  Confirmed by this job: hits on op_bay top faces inside a hole are dropped by the
                  engine, so the shell path of the inside burst rests on op_in volumes only.
            N-145 OWNER  03:50 2026-12-04 two answers on the open-top build:
                  Mesh-screened turrets (222, 223, 234/1 both, 250/9), holes or not: "no but blast
                  hits and fire to it should approximate the effect internally from the impact
                  there". Job otmesh running: no hole; burst or fire bottle on the mesh top counts
                  as inside.
                  Seats with no bone: "Add bones for the models missing them". Job otbones running
                  (all open vehicles except the five mesh turrets, which otmesh does).
            N-146 RESULT 04:07 2026-12-04 mesh turret tops, job otmesh (222, 223, 234/1, np 234/1,
                  np 250/9), owner: "no but blast hits and fire to it should approximate the effect
                  internally from the impact there". 12 files, no base copies, checked and
                  committed. [T] not run in the game. Records: E:/arsenal-tmp/wave23/otmesh.records.md.
                  Built: new volume mesh_cap in each model (2 cm box on the flat turret top, 2 cm
                  inside the edge, contact and blast only, tag op_mesh_cap); turret volume tagged
                  op_mesh_top (222, 223, 234/1) or op_mesh_front (np 234/1, np 250/9: the roof is
                  the front slot of turret.vol). No hole, no armour reshaped.
                  Detection (safety_open_inside.inc): grenades = first blast_hit of the vehicle
                  comes from op_mesh_cap (nearest volume to the burst, engine [V], game [T]);
                  shells, mortar bombs, rifle grenades = bullet_hit on the mesh face of the turret
                  (hit_side top or front); fire bottle = contact handler on the cap. All feed the
                  existing inside handlers. Numbers [E]: the A9.2 inside table as built (A9.6 has
                  no mesh figures): energy over 0.3, crew stun 3 s, 0.8 one killed + one badly
                  hurt, ammunition roll by load; fire bottle 0.5 compartment fire.
                  Alerts: robz_open_mesh_no_op_top, robz_open_mesh_weak, robz_open_mesh_cap_bullet.
                  Bone (owner: "Add bones for the models missing them"): np 234/1 commander, new
                  bone "commander" under the turret at 0.235, -0.32, 0.844 m [I]; crew.ext gives
                  him the gunner standing pose; may clip with the gunner [T].
                  Limits [I]: a grenade on the 2 cm edge or the narrow front of the np tops counts
                  as outside; np 250/9 turret.vol has three rear facets in the front slot (0.1 mm),
                  a shell there counts as on the mesh; AP hit on the mesh opens a 0.3 s window.
                  Plan row A9.6 ("no inside-burst case" for mesh tops) is out of date: to update.
            N-147 RESULT 04:13 2026-12-04 seat bones, job otbones, owner: "Add bones for the models
                  missing them". 13 files (7 mdl, 6 def), no base copies, checked and committed.
                  [T] not run in the game. Records: E:/arsenal-tmp/wave23/otbones.records.md.
                  7 seats now have a link bone: t19 commander (driver bone mirrored across the
                  cab); m15_contraereo commander (turret rear centre, one link with the layers
                  pose added); m36b1 loader; m19 commander; crusaderaa1 commander; crusaderaa2
                  commander; lvt4 commander (upright bone at the unused tilted "charger" bone).
                  Bones sit at the height of the neighbouring crew bones with the same pose (a
                  seat bone places the figure; chest height would make him float).
                  Ray test: all 7 from "inside, no bone" to active, grenade caught at each.
                  Left alone: m2_2 gunner, gunner1, gunner2 (standing MG pose under a canvas top
                  0.8 to 1.2 m high; grenades rest on the canvas; seated bones possible later, fit
                  by eye in game); universal carrier gunner and np 250/7 gunner1 (dead seats, no
                  door); Wanze gunner2 (macro seat the 2-man crew never had). Under armour or not
                  in a compartment: 251 commanders (5 defs), t20 gunner, zis30 commander, m9053
                  and m18 commanders, grille gunner3, marder_3h charger, m149 commander.
                  Engine finding [V code]: a seat whose link bone is named but missing from the
                  model is marked broken on the first model change and its occupant is freed
                  (ePlacer::BreakSeats from ePlacer::Update). Hits the 251 commander, the m2_2
                  gunners and the Wanze gunner2. OPEN: fix these three.
                  Open: m15 commander position misses the inside-burst box; m19 and crusaderaa1
                  commanders may clip the breech at low elevation [T].
            N-148 RESULT 04:23 2026-12-04 small-arms penetration batch check (job riflepen, read only),
                  owner: "batch check all rifle caliber penetrations", then "Correction all small
                  arms caliber penetration values". Nothing changed. Records:
                  E:/arsenal-tmp/wave23/riflepen.records.md; tables rounds.tsv (165 round groups),
                  pairs.tsv (312 weapon and ammo pairs), volumes.tsv (15467 volumes, 652 defs),
                  findings.tsv (806 rows) in E:/arsenal-tmp/wave23/riflepen/.
                  Scales [V]: table scale game m = (real - 10) x 62.5/490 (gun/.presets:88-90);
                  damage scale for AT rifles, Vickers .50, BESA 15, 20 mm AT rifles game m = 20 +
                  (real - 10) x 80/490 (.presets:84-85); range line game m = 45 + real/6. They
                  disagree: at what the player sees as 100 m ball has 3.0 mm, not 5.45. OPEN, owner.
                  Counts: rounds 60; soft part too thick 613 (three macro lines carry 299:
                  cannon_armor.ext:49, :24, :58; car.ext:156 body 4 stops pistols only); armour
                  too thin or open 64; open-top 58; scripts 11.
                  Top findings: (1) MG34 family, BESA, zb53, mg13_x2, mg42_inf AP belt reads the
                  ball table (5.45 / 4.2 / 3.0 against real S.m.K. 13 / 10 / 8 [H]); (2)
                  uber_browning .50 on the rifle ball table; (3) any small-arms engine pierce
                  breaks the engine on medium and heavy tanks (tank_medium.inc:46,
                  tank_heavy.inc:46 at 1.00; light 0.30, car 0.10); (4) one bullet row for 9 mm
                  to 15 mm: crew kill 0.20 per pierce whatever the round, ball gets 0.10 engine
                  fire; (5) m15_contraereo 40 of 538 rays pass the 25 mm turret walls (hole spans
                  the walls); (6) more open-top leaks: np_m15a1 turret sides, grille body5,
                  tacam_r2 hull, M8 HMC turret, sdkfz7_2 rear, archer, crusaderaa2, zis30; (7)
                  0.1 mm faces tagged body run the hull pierce rolls for a rifle ball into an
                  open bay; (8) S-18/100 +45 to +56 %, Vickers .50 +38 to +43 %, Solothurn 0 mm
                  from game 165, de_lisle on the rifle table, m12_shotgun pierces 8 mm, all
                  pistols on one 9 mm table; no AP round for 7.62x54R, .30-06, .303, 7.7, 7.5,
                  8x59. Fix proposal: 23 groups A1-E5 in the records; A1-A5 safe data fixes.
                  Not checked: real plate per model (6 mm assumed [I]), crew hits behind an open
                  plate [T], who carries which weapon. OPEN: owner to pick what to fix.
            N-149 NOTE   04:23 2026-12-04 owner: "the 231 armor was trolly before, has this been fixed. I
                  assume it was weird angles", and "it crashed when I tried to spawn it on the
                  newest as64 editor build".
                  Armour [V]: the packed game copy (entity.pak of 2026-11-30) still has the old
                  np_sdkfz231 def: body2 and body3 (most of the hull) with no block = 0 mm, turret
                  and engine slots turned (turret roof read 15, front 8). The loose tree has the
                  fix from commit 124b22318: nose and front plates 14.5, walls 8, roof and floor
                  5.5, inner faces 0.1 (armorview sheet read today). Not packed, not run [T].
                  Figures are from the Gates of Hell 8-Rad; this model is the 6-Rad. sdkfz232
                  (8-Rad, not on a buy card found) still has the old form: body3 and fuel 0 mm.
                  Crash [V log]: game.prev.log, editor v3.301.1x64 commit 230401f68-dirty,
                  EXCEPTION_ACCESS_VIOLATION write inside nvwgf2umx.dll (NVIDIA driver thread),
                  4 s after np_sdkfz234_1 loaded and as np_sdkfz231 loaded. 231 files unchanged in
                  the pack since 2026-11-30; its textures are 720x720 DXT1 like 2499 other files
                  that load. No data cause found; engine side, not looked into (no engine work
                  for RobZ for now). Dump: minidumps/2026.12.04_00.07_t61856_v3301600.crash.mdmp.
            N-150 RESULT 04:49 2026-12-04 open-top closing pass, job otfinal: 78 files, checked and
                  committed. [T] not run in the game. Records: E:/arsenal-tmp/wave23/otfinal.records.md.
                  Shell path test on 127 open defs (vertical, 60 and 45 degree rays, engine hole
                  rule): seat columns vertical 557/676 -> 613/676 inside; bay grid vertical
                  3011/4915 -> 3496/4915; no def got worse.
                  New floor boxes ot_floor (some ot_floor2): marder_3m, gun_carrier_3_inch, wasp,
                  ha-to, m2 / m4 halftrack, np_m5, np_t19, np_t48 (3 defs), np_m15a1, m3a1scout,
                  zis_30, t20. m16, m20: inbody tagged op_in. 251/1 and Stuka floor box raised to
                  0.925-0.965 m (bay grid 9/25 -> 20/25). m15_contraereo commander: no change.
                  Bullets on floor boxes: a pierce of the 1 mm box ran the generic pierce rule
                  (tank.inc:933-953) and could write "Destroyed beyond repair". All inside floor
                  boxes are now thickness 27 (strongest bullet 26 mm at the time). Side effect: AP
                  under 27 mm (20 mm at long range) stops on the floor. RECHECK the 27 after the
                  small-arms table job (safix). m15 and kangaroo crew boxes left thin on purpose.
                  Seats naming a missing bone, engine reading corrected [V code]: BreakSeats marks
                  the seat broken once at spawn; it cannot be boarded; nobody is thrown out.
                  Sweep of 674 defs: 157 such seats in 81 defs. Fixed: 251 commander (5 defs,
                  {LinkBone ""}: was dead, now a boardable hidden inside seat); m2halftrack_2
                  gunner, gunner1, gunner2 and Wanze gunner2 removed with {place remove}.
                  OPEN, owner: the other 148 dead seats on closed tanks and guns (gunner2 on about
                  33 closed tanks, deck rider seats on about 22 tanks, extra gun crew seats, MG
                  tripod seats, LCVP places); list with a proposed fix in the records.
                  Left: sloped bay edges on sdkfz250_1, 250_11, 234_3, 234_4 (need strip boxes);
                  nimrod round hole. Tool flaw: surveylib.js:101 ignores {LinkBone ""}.
            N-151 OWNER  04:49 2026-12-04 small arms, Set 150 answer "Rounds and scripts"; then: "Some
                  rounds I believe are named ap like the US 50 and SMK(H) on the veteran lafette.
                  Regardless you can add AP in the right amounts and place in lieu of other
                  stuff."; "Also scales should be based on lmg range scaling but have ap fall off
                  like now to prevent far shooting"; "So 170ish all pen goes to 0".
                  Job safix running: fix wrong round tables, split the tank bullet row by calibre
                  class (numbers [E], my proposal), add AP rounds replacing part of the ball load,
                  table distances by the LMG range scale, all tables to 0 at the common cut near
                  game 170.
            N-152 RESULT 05:02 2026-12-04 small-arms fixes, job safix: 350 files (10 new), checked and
                  committed. [T] not run in the game. Records: E:/arsenal-tmp/wave23/safix.records.md;
                  backups of every changed file in E:/arsenal-tmp/wave23/safix/orig/.
                  Rounds: 42 penetration tables rewritten, 33 new pattern blocks, all on the LMG
                  range scale game m = 45 + real/6 (real 10/100/300/500/690 m = game 46.7 / 61.7 /
                  95 / 128.3 / 160). Every round 0 mm from game 165 (owner: "So 170ish all pen
                  goes to 0"). Pistols: one table per cartridge (12 blocks). Fixed: S-18, Vickers
                  .50 (ball, AP, incendiary split), Solothurn, de_lisle, shotgun, sks, AT rifles,
                  carbines, Kurz guns. uber_browning: base game file copied to the same path, now
                  on the .50 tables.
                  New AP rounds: 9 .ap.ammo files (US, Soviet x2, British, Japanese x2, French,
                  Italian x2), names in ammo.inc. Loads [E]: 265 vehicle and tripod lines move
                  about 20 % to AP in whole blocks; 38 infantry breed lines get one AP belt of 100;
                  each line ends with a dated "was N" comment.
                  Scripts: bullet row in the 4 tank class files split into 6 calibre classes by
                  tags (sac_pis, sac_rb, sac_rap, sac_rinc, sac_hmg, sac_hinc); numbers [E] as
                  proposed in Set 150; AT rifle row engine 0.50, crew 0.25, fire 0.05; engine fire
                  call in tank.inc guarded. Alerts: robz_sa_tag_stale, robz_sa_bullet_shell,
                  robz_sa_class_unknown, robz_sa_row_missed.
                  Checks: 346 round rows, 0 more than 20 % off at 100/300/500 m, none rising with
                  distance, none above 0 at game 165; sdlx 0 errors; ialint same 9 findings.
                  NOT DONE: per-calibre rifle ball tables (all use sS); rifleman AP; AP in drums
                  and magazines; S.m.K.(H); by-year limits on rounds (Gates of Hell base); Suomi on
                  the Tokarev table (shares the ppsh magazine); em2 / em2_vet left.
                  OPEN: car.inc and moto.inc not split: engine break 0.10 for every bullet, and
                  any bullet tagged inc burns them, so the new B-32 rounds set cars on fire.
            N-153 OWNER  05:02 2026-12-04 floor boxes: "The floor should just be made to not interact
                  with bullets no? Why are we artificially raising thicknesses". TO DO: floor
                  boxes back to 1 mm; generic pierce rule (tank.inc) skips op_in floor boxes; only
                  the inside-burst rule reads them (shells are bullets in the engine, so the boxes
                  cannot ignore bullets outright). Replaces the "recheck the 27" item of N-150.
                  Dead seats (Set 151): "Are the gunner seats possibly used for something. Add
                  boarders to the rider seats. Add the lcvp seats. Keep the rest". Running: job
                  otseats (rider and LCVP bones), read-only check of the gunner2 seats.
            N-154 RESULT 05:22 2026-12-04 floor boxes thin and car bullet rule, job otfloor: 67 files
                  (1 new), checked and committed. [T] not run in the game. Records:
                  E:/arsenal-tmp/wave23/otfloor.records.md.
                  Thickness: 63 op_in floor or interior boxes in 60 files off 27: 32 bay_floor
                  back to 1, 12 older ot_floor back to 2, 19 boxes new in otfinal now 1.
                  Floor rule (safety_open_inside.inc, block "opened"): new {on pierce overload}: a
                  pierce on an op_in volume runs nothing, every other pierce runs as before
                  through {inherited} (engine: eBullet.cpp:876-911, eInteractionInfo.cpp:91-97).
                  The inside mark now skips solid shot (ap, apcr, apcbc, apc, apds, apbc): its
                  spall blast had set off the inside rule. np_sdkfz8_flak got an op_in guard.
                  Cars, owner: "Fix the cars as well": robz_sa_class defines moved from tank.inc to
                  new set/interaction_entity/robz_sa_class.inc (entity.set includes it before
                  car.inc). car.inc engine and fuel tank rows and moto.inc engine rows split by
                  calibre class plus an AT rifle row. Numbers [E], engine break / fire: pistol
                  0.03 / 0; rifle ball 0.10 / 0.10 on the fuel tank (kept); rifle AP 0.15 / 0;
                  rifle incendiary 0.10 / 0.10; heavy MG 0.30 / 0.05; heavy MG incendiary 0.30 /
                  0.20; AT rifle 0.50 / 0.10. Fuel tank fire for incendiary and AT rifle was 0.50.
                  Alerts: robz_open_floor_hull_tag, robz_open_floor_bullet_burst,
                  robz_sa_car_row_missed, robz_sa_moto_row_missed.
                  Open: comment in the 4 tank class files still says "robz_sa_class in tank.inc";
                  [I] which ammo file the .50 incendiary belt uses (hmgun.inc assumed).
            N-155 NOTE   05:22 2026-12-04 three read-only checks, nothing changed.
                  gunner2 seats (E:/arsenal-tmp/wave23/gunner2/): from macro gunner_visible
                  (tank_crew.ext:225) or crew_human_visible in the def; dead in the base game
                  too. No weapon on 31 of 35; the four m4a1 defs bind an empty mgun_aa place.
                  general_scripts_defines.inc:111 {if has_place "gunner2" {tags add "com_mode"}}
                  is true for a dead seat: jagdpanzer_iv hull MG and churchill_mk_v_cs coaxial MG
                  (both named "mgun") pause about 11 s after hits [I]. Crew panel counts the
                  seat. 138 {State "gunner2" {Broken}} lines in 60 map files, 2 mission links.
                  Removing the seat leaves visor "top" always on [I/T]. OPEN: Set 152.
                  Roof MGs by sources (E:/arsenal-tmp/wave23/roofmg/roof-mg.md): factory standard
                  only on M4A1 75 (.50, from 1942) and M4A1(76)W (from 1944); KV-1 1940/41 DT
                  mount seldom used; Churchill Lakeman Bren and Cromwell fits rare; none on
                  Pz IV D-G early, StuG III E, Jagdpanzer IV, KV-1S, Ho-Ni III. churchill_mk_vii
                  model has roof MG bones but no gun item. Def m4a3c is the Calliope.
                  AP issue by sources, owner: "No use actual sources for where so was given out",
                  "Ap*" (E:/arsenal-tmp/wave23/apissue/ap-issue.md): only the USA has documented
                  shares (TM 9-731B: tank .30 and .50 80 % AP, 20 % tracer; ground .30 4 AP : 1
                  tracer from July 1943; ground .50 80 % AP-type). Germany: S.m.K. about 8 % of
                  output, one 50-round drum per squad MG from 1941 (weak), S.m.K.(H) stopped
                  21 March 1942. USSR: DShK has no ball round. UK: BESA AP from late 1941.
                  TO DO (after otseats): replace the flat 20 % by the per-nation rule; shares
                  with no source stay small and tagged [E].
            N-156 RESULT 05:27 2026-12-04 rider and LCVP seat bones, job otseats, owner: "Add boarders
                  to the rider seats. Add the lcvp seats. Keep the rest". 18 files (16 mdl, 2 def),
                  no base copies, checked and committed. [T] not run in the game. Records:
                  E:/arsenal-tmp/wave23/otseats.records.md.
                  Sweep: rider seats naming a missing bone 65 -> 0; LCVP attachplace15-32 18 -> 0;
                  whole mod 153 -> 70 (the 70 are the kept ones: gunner2, gun extra seats, MG
                  tripod seats, single cases).
                  Models: humber, gaz67b, bm_8_24, ho-ni_3, m24, m5a1, t60, t70, grant_m3,
                  m3grant, stug3g, stug3g_ace, stuh42, kv2, kv-85, lcvp. The boarder skips a seat
                  whose door bone is missing, so door bones (emit3-6 or emit9-11) were added on 12
                  models too. t60.def and bm_8_24.def got the "armor" climb-and-sit animation
                  (from t70.def). Pose: kv2 seat03 turned outward; sibling bones where they exist
                  (stug3f, ho-ni1, gaz67 rear passenger).
                  No deck: humber riders on the side bins over the rear wheels; gaz67b riders on
                  the rear bench beside the MG gunner; bm_8_24 riders on the front track guards.
                  LCVP: place15-32 in the well deck, two inner rows at 0.42 m and a centre row,
                  attach volumes copied from place1 / place2.
                  [T] in game: riders sit on the surface and unload; barrel sweep over riders on
                  m24, m5a1, t70, kv85, m3grant, grant_m3; bm_8_24 launcher traverse; gaz67b
                  crowding at the MG; m24 boarding from the front doors; lcvp with 32 men.
            N-157 RESULT 05:40 2026-12-04 no fire from fuel tank hits, job nofuelfire, owner: "Fuel
                  tanks should themselves not cause a fire for now. Engine fires are fine"; Set 153
                  answer 2 (shells too: no hit on a fuel tank starts a fire by itself). 1 file,
                  car.inc, checked and committed. [T] not run in the game. Records:
                  E:/arsenal-tmp/wave23/nofuelfire.records.md.
                  car.inc block "car", pierce on volume fuel: all rows commented out with the old
                  value in the comment: rifle ball 0.10, rifle incendiary 0.10, heavy MG 0.05,
                  heavy MG incendiary 0.20, AT rifle 0.10, every other round (shells, 20 mm, HE,
                  HEAT) 0.50. Handler pierce_fuel kept; alert robz_pierce_fuel_called if anything
                  still calls it. A fuel tank hit on a car now does nothing.
                  Engine rows unchanged, engine break / engine fire: pistol 0.03 / 0; rifle ball
                  0.10 / 0; rifle AP 0.15 / 0; rifle incendiary 0.10 / 0.10; heavy MG 0.30 / 0.05;
                  heavy MG incendiary 0.30 / 0.20; AT rifle 0.50 / 0.10 [E]. Motorcycles have no
                  fuel volume handler. Tanks have no fuel tank volume.
                  Found, not changed: (1) tank.inc:376 hull pierce rolls 0.1 x the row fuel_leak
                  value and calls fuel_leak = fuel fire, sometimes explosion
                  (general_scripts_defines.inc:480-527); TO DO, same owner rule. (2)
                  railway.inc:304 cistern explodes on any fuel volume break (its only kill path).
                  (3) car.inc:984 fuel tanker trucks explode on blast energy 2+ (cargo rule). (4)
                  vehicle.inc:1147 engine fire spreads to fuel (0.3) and the fuel explosion
                  timers. (5) map fuel barrels, flamethrower packs.
                  BALANCE.md topic 0zzzk still says "engine fire values: see next entry": owed.
            N-158 OWNER  05:40 2026-12-04 "units that do not have meaningful amounts of explosives
                  like half tracks should not explode". Running: read-only survey
                  (E:/arsenal-tmp/wave23/noexplode/survey.md), then a build job.
            N-159 RESULT 06:10 2026-12-04 AP shares by sources, job apshare, owner: "No use actual
                  sources for where so was given out", "Ap*", "Gates and mace can be used as a
                  reference. Otherwise look for relevant equipment manuals from 44-45". 379 game
                  files (3 new), 408 load lines, BALANCE.md topic 0zzzm and CHANGES.md; checked and
                  committed. [T] not run in the game. Records:
                  E:/arsenal-tmp/wave23/apshare.records.md; sources apissue/ap-issue.md and
                  apissue2/ap-issue2.md (same folder); backups apshare/orig/.
                  Rule as built: USA .30 MGs 80 % from 1943 or no year, 13 % up to 1942 [H]; .50
                  80 % [H]; rifles, Johnson, BAR 15 % [H, USMC unit of fire] (new files
                  garand_clip.ap, bar_mag.ap, springfield_clip.ap). Germany vehicle MGs 40 % [H2 /
                  G]; tripods 10 % [E], 40 % for mg42_lafette_vet and zb53_stan; 32 elite MG kits
                  2 AP belts of 6 (ger_ss, fallschirm, gd_pzgren, pzgren, ost_fallschirm,
                  ost_pzgren); 14 line assistants one 50-round S.m.K. drum. Hungary, Romania:
                  German rule [E]. USSR 7.62 17 % [H2], DShK 90 %. UK, Japan, France, Finland back
                  to ball [G / M / pamphlet]. Italy 5 % [E].
                  Shared files where the rule is not per unit: m3stuart_e_body, grant_m3_body (US
                  13 % also on UK and Soviet variants); mg34 / mg42_lafette_body 10 % (SS variant
                  should be 40 %); m3_body (US and Soviet). Units with no year took the late value.
                  NOT DONE: drums, DP and Bren magazines (no AP file); dshk_zenit mixed belt kept;
                  name texts for the 3 new AP rounds (localization ammo.inc) OWED; 1943 US .50
                  "40 % AP + 40 % incendiary" read as 80 % of the type on the line. Unused AP
                  files kept: british303_belt.ap, type92_strip.ap, type97_mag.ap, reibel_belt.ap.
            N-160 OWNER  06:10 2026-12-04 explosions: Set 154 answer 1: the line is confirmed (counts:
                  shells 37 mm and up, mortar bombs, rockets, mines, demolition charges; does not
                  count: small arms, passengers grenades, 20-25 mm, flame fuel; fuel trucks burn;
                  towed guns only with a real shell load). Then: "Ammo trucks and crates can
                  explode too, assume always full for now, fairly large explosions." Job noexplode
                  running with both. It also removes the tank hull-pierce fuel leak fire roll
                  (tank.inc:376, N-157 item 1).
            N-161 RESULT 06:17 2026-12-04 no explosion without explosives, job noexplode, owner:
                  "units that do not have meaningful amounts of explosives like half tracks should
                  not explode"; "Ammo trucks and crates can explode too, assume always full for
                  now, fairly large explosions." 204 files (5 scripts, 199 defs), checked and
                  committed. [T] not run in the game. Records:
                  E:/arsenal-tmp/wave23/noexplode.records.md (27-path table, walk-throughs).
                  Gate at vehicle.inc on "explosion"; first decision kept as tag nx_ok (cook-off
                  empties the inventory before the late explosion). Always pass: boats, aircraft,
                  trains, ammo boxes, tag robz_he_stock. Live load: tanks over 37.5 / 45 / 54
                  (light / medium / heavy) [E]; tag robz_he_load over 37.5. Everything else burns
                  out: crew bails, wreck, mp_destroy; no blast, no turret toss, no crew throw.
                  Routed through the gate: pre_explosion, pre_cookoff_call, cookoff wrappers, the
                  turret pierce that called _explosion, 6 armoured car / light tank blast_hit rows.
                  Flame vehicles: fire only. Tank hull-pierce fuel leak roll off; engine fires
                  stay. Fuel trucks burn out with a fire.
                  Def tags: robz_he_load 167 (122 guns, 33 armoured cars and half-tracks, 11 cars,
                  1 gun carrier); robz_he_stock 31 (29 ammo and engineer trucks, 251/4, Goliath);
                  robz_ammo_box: crate8_art.
                  Blasts, existing values [E]: ammo, supply, engineer trucks c4 20 r0 10 r1 25
                  with train_die; ammo crates c4 15 + c4 2 r 20-30 with tank_die (= heavy tank
                  cook-off; medium tank cook-off is c4 10 + c4 2).
                  Alerts: robz_nx_burnout_on_ok, robz_nx_burnout_failed,
                  robz_nx_big_load_untagged, robz_nx_fuel_truck_exploded.
                  OPEN: (1) 30 tagged guns with a full load under 37.5 now burn out (Pak 36,
                  Pak 38, 45 mm, 2 pdr, 6 pdr, ZiS-2, 50 / 60 / 81 mm mortars). (2) a tagged
                  armoured car can pass on grenades alone [I]. (3) gmc_fuel carries 60 rockets,
                  45 mines, 35 grenades. (4) crate blast size. (5) burning ammo truck still has
                  the 50 % roll; emptied ammo truck still explodes; MG tripods and searchlights
                  burn out; Crocodile hit in the flame fuel burns out with shells aboard;
                  crate8_inf not tagged. BALANCE / CHANGES text: owed (in the records).
            N-162 RESULT 06:43 2026-12-04 explosion rule changes, job noexplode2, owner: "Crates should
                  be smaller. The equivalent of 5-6 rounds of 75he."; "Engineering trucks need not
                  explode"; "Small guns and mortars should not explode or burn out (how would they
                  they have no engine)". 9 files, checked and committed. [T] not run in the game.
                  Records: E:/arsenal-tmp/wave23/noexplode2.records.md. Closes N-161 open (1), (4).
                  Crate blast: one 75 mm HE round = fg_minimum 3.5 (bullet75.ger.fg.ammo:6) =
                  layers 4.025 / 1.2 / 0.1 (weapon.inc:33); 5.5 rounds = 22.1 / 6.6 / 0.55. New:
                  c4 22.1 r0 0.5 r1 0.5 + c4 6.6 r0 3 r1 12 (radii from existing blasts of nearest
                  energy; third layer left out). Was c4 15 r0 2.5 r1 10 + c4 2 r0 20 r1 30. [E].
                  Engineer trucks: robz_he_stock commented out in bedford_eng, blitz3_6eng,
                  blitz3_6eng_ger2, fiat35_eng, gmc_eng, isuzutx40_eng, zis5eng; they burn out.
                  Guns, mortars, MG tripods (prop cannon): below the gate cannon.inc runs
                  robz_crash_wreck (crew thrown off, no death chance; wreck; no blast, fire, smoke
                  or torn parts); _burn override refuses the vehicle burn on guns; fire bottle or
                  flamethrower still burns the crew, 5 s scorch. Guns over 37.5 still explode.
                  30 small guns and mortars now neither burn nor explode.
                  Alerts: robz_nx_gun_wreck_on_ok, robz_nx_gun_burn_called.
                  Open: override relies on cannon.inc loading after vehicle.inc [I]; vehicle.inc
                  header comment of the first build out of date. BALANCE / CHANGES text: owed.
            N-163 OWNER  06:43 2026-12-04 "Also make sure the piece tear script applies as much as
                  possible realistically and ubiformally"; "The tear is especially important in
                  'cannons' and whells". Running: read-only survey
                  (E:/arsenal-tmp/wave23/tear/survey.md), then a build job.
            N-164 RESULT 06:53 2026-12-04 map preview pictures, GUI map pictures page, recon style (grey
                  aerial print from the l4 render, flag circles drawn). 184 of 186 maps:
                  preview.dds 1920x1080 DXT1 (180 replaced a mod file), preview_small.dds 400x300
                  DXT1 (24 replaced). 334 files committed. [T] not seen in the game lobby.
                  Samples: E:/arsenal-tmp/wave23/gui/maps/sample/. Log: maps/batch-log.jsonl.
                  NOT DONE: multi/4v4_ga'an and "multi/6v6_transylvanian pass" (the page refuses
                  the apostrophe and the space in the map key: tool fix owed). Minimaps held: the
                  l4 render leaves out some roads (5v5_fields main paved road); pairs in
                  maps/sample_minimap/; owner to decide. header.dds not touched.
                  Tool undo copies in <mod>/.mapviz-backup/ (111 MB) now in .gitignore; they sit
                  outside resource/ so they stay out of the paks. Delete only on the owner's yes.
            N-165 RESULT 06:53 2026-12-04 tear survey done (E:/arsenal-tmp/wave23/tear/survey.md, 709
                  lines). Cannons 205 defs: full 23, partial 155, none 27. Wheeled 165: full 147,
                  partial 12, none 6. Found: one 75 mm HE near a gun throws the whole upper
                  carriage every time; AP through a tyre tears the wheel; 4-wheel cars stop on
                  one torn wheel, half-track front wheel stops it; tanks lose turrets to blasts
                  with no ammunition detonation; shield tear on 2 defs only (45 could).
                  Build job tear running with the survey section 5 tables and two picks of mine
                  (owner not asked yet, each built as one row easy to flip): (1) turret / upper
                  carriage thrown only on an ammunition or HE-load detonation, towed guns also on
                  blast over 9 at 0.3; (2) small gun or mortar: light parts fly only when a blast
                  killed it, bullets and solid shot swap to the wreck only. No model work: the
                  model gaps (44 gun wrecks without part bones, 49 shields on the turret bone, 62
                  skirt plates) get listed.
            N-166 RESULT 07:34 2026-12-04 one piece tear rule, job tear, owner: "make sure the piece
                  tear script applies as much as possible realistically and ubiformally"; "The
                  tear is especially important in 'cannons' and whells". 17 files (1 new:
                  set/interaction_entity/robz_tear.inc, 18 defines; cannon, car, moto, tank,
                  tank/general_scripts_defines, entity.set; 10 defs), checked and committed. [T]
                  not run in the game. Records: E:/arsenal-tmp/wave23/tear.records.md (table,
                  def lists, model gaps, 8 game checks); backups tear/orig/. All chances [E].
                  Guns, by blast energy E at the volume: shield on its own bone 0.5 at 2.5-6, 1.0
                  over 6; wheel flat at 1.5-2.5, tear 0.4 else flat at 2.5-6, tear 1.0 over 6;
                  trail legs 0.3 / 0.8; upper carriage 0.3 over 9 only. Solid shot: wheel flat,
                  legs 0.3 from 75 mm up, no carriage toss. Detonation death: carriage 0.5,
                  part1..6 0.5 each, wheels 0.25. Quiet wreck after a blast: part1..6 0.5; other
                  quiet wrecks swap the model only. Torn gun wheel: link1 cut, gun cannot move.
                  Wheels: shell through a tyre = flat; one tear_wheel for all wheel counts: 4
                  wheels stop on the 1st torn, 6 and 8 slow on the 1st and stop on the 2nd (8 was
                  the 3rd), half-track front wheel slows; explosion death each wheel 0.25 (moto
                  was 0.2); none on burn-out, crush, collision; car part rows got the crush guard.
                  Tanks: turret toss only on a detonation; removed pierce_turret__tear call, light
                  and light_turret bullet_hit rows, medium / heavy blast_hit rows; no part1..6 on
                  energy_overload; dead mp_destroy rows dropped.
                  My picks, owner not asked: (1) carriage / turret only on detonation, guns also
                  blast over 9; (2) small guns: parts fly only after a blast.
                  Differs from the survey: no-bone alert uses {if bone "B" visible}; prop wheeled
                  not added to 13 guns (it switches on the whole car wheel block), the gun blast
                  handler reads the wheel tag instead; obice210 tag robz_tear_no_wheel (flat only).
                  NOT DONE: k61_fix, flak38_wheeled_ger2, sg_small (base game defs only; a copy
                  into the mod needs the owner); pm_38, sgrw_42 (wheels ride the cart bone); 5
                  tagged defs have no wheel part; open-top blast tear of plates (survey 5c);
                  vehicle.inc header and 4 tank class comments. Model gaps, no model work: 44 gun
                  wrecks without part bones, 7 guns with no wreck model, 49 shields on the
                  carriage bone, 13 guns without stand volumes, 14 wheeled guns with no link1
                  bone, 6 mortars whose wheels have no volume.
                  Unsure: tags appended to a volume keep its armour area (check 155mm wheell2)
                  [I]; destroyed wheel count includes the wheel just destroyed [I];
                  energy_overload = tank kill with no load [I]; torn wheels may show again on the
                  wreck [T]; two empty {on bullet_hit} in tank.inc [T]; multiplayer sync of the
                  rand rows [T]. Batch check flagged car.inc raw braces 0 -> 3: comment lines
                  only, code braces 0 (wave6/brace338.js).
            N-167 OWNER  07:34 2026-12-04 "Write the new minimaps"; "You should probably do the minimaps
                  without shadow"; "Fix the the tools so those 2 can bandle" (map names with an
                  apostrophe or a space). Running: minimap batch without shadows (184 maps),
                  tool fix for the map name check; then pictures for the two maps.
            N-168 RESULT 14:58 2026-12-04 minimaps, owner: "Write the new minimaps"; "You should probably
                  do the minimaps without shadow". 184 of 184 minimap.dds written through the GUI
                  map pictures page from source l3 (top-down textured render without the light
                  and shadow pass; l4 adds the shadow), stored size and direction kept (south at
                  the top), DXT1. 180 replaced a mod file, 4 new (3v3_tobruk_outskirts,
                  4v4_kansas, 8v8_belarus_small, 8v8_steppetown). Committed. [T] not seen in game.
                  12 maps needed the size rounded to a multiple of 4 (2v2_docklands,
                  2v2_mamayev_kurgan, 3v3_sidi_abdel_rahman, 3v3_tramway, 4v4_creek,
                  4v4_kurchatov, 5v5_astrakhan, 5v5_astrakhan_remixed, 5v5_castle,
                  5v5_stalingrad_tractor_factory, 6v6_lublin, 6v6_vistula_river). 16 follow an old
                  file larger than the 2048 render and are upscaled.
                  RENDER GAPS: only 9 maps rendered clean. Across 184: texture modifier missing
                  117, object texture 106, model missing 90, uncovered 62, material missing 46,
                  texture missing 22, decal 5 + 6. Maps with a missing model or uncovered area may
                  lack buildings or roads on the minimap. Per map:
                  E:/arsenal-tmp/wave23/gui/maps/l3-mm-gaps.tsv. Samples:
                  maps/sample_minimap_written/. Undo copies: <mod>/.mapviz-backup/ (210 MB).
                  Open: 4v4_ga'an and "6v6_transylvanian pass" (previews and minimap), see N-169.
            N-169 RESULT 14:58 2026-12-04 map names with an apostrophe or a space, owner: "Fix the the
                  tools so those 2 can bandle". Tools repo C:/dev/as64/src, NOT committed. Cause:
                  tools/mapviz/jobs/cache.js MAP_RE allowed only letters, digits, _ . - ; same
                  in the page link parser (tools/gui/ext/mapviz/sub/shell.client.js). Now one
                  shared check in tools/mapviz/mapviz.js (any Windows folder name; path escapes,
                  drive letters, control characters, device names refused). Changed suites pass.
                  Missions, Game Modes and Bots pages still refuse the two maps (they write files
                  from the map name; own check owed).
                  The running GUI had to be restarted to load the fix. I stopped it (process on
                  port 47811, by id); the start was refused (launch guard). Owner to start it:
                  node tools/gui/gui.js --port 47811. Then: previews and minimap for the 2 maps.
            N-170 RESULT 17:43 2026-12-04 graphic, owner: "Create a graphic showing how the old robz
                  vehicle entities handled explosions and penetrations to how they do now. All
                  cases."; "old as in 1.30.10 robz". Page published and sent. Data:
                  E:/arsenal-tmp/wave23/oldnew/cases.json (202 cells, 17 classes: 187 changed, 12
                  unchanged, 3 not established). Old side = Workshop 1.30.10 gamelogic pak.
                  Found: tank engine hits started no fire in 1.30.10 already; AT rifle engine
                  fire 0.05 in the script, 0.10 in a header comment; armoured car blast row gap.
            N-171 RESULT 17:43 2026-12-04 split survey, owner: "batch you can split the shrapnel and
                  canister files into their own mod". Read only, nothing moved.
                  E:/arsenal-tmp/wave23/scsplit/survey.md + files.json (265 rows).
                  Origin: base game has no such round; 1.30.10 had only the plain 37 mm canister
                  (bullet37.canister.ammo, shell_canister_37 model, block in 37mm_m3, 37mm_l40);
                  the rest was added 2026-11-29/30. Main mod: 36 round files, 20 files named so
                  but not rounds (AP mine effect, ammo pack models; stay), 82 shared files with
                  lines for the rounds (18 guns, 48 unit defs, resupply_generic.inc, 4 texts,
                  ammo.set, range scale, 8 interaction files). Test range: 77 test files, 15
                  copies of main mod files, 7 build scripts (gridgen.js not in git).
                  Only the load lines (48 unit defs + resupply_generic.inc) must leave with the
                  rounds; a sub-mod has to replace those 49 files whole (goes stale as the defs
                  change: needs a generator with anchor checks). Rest should be inert [T].
                  Plans: 1 tests only move (0 main files change); 2 added rounds move, 37 mm
                  restored (32 leave, 49 edited); 3 every round moves (36 leave, 49 edited).
                  OPEN: owner choice (Set 158).
                  DEFECTS found: test range entity.set copy lacks the includes robz_crash.inc,
                  robz_sa_class.inc, robz_tear.inc (load error risk with the range enabled, [T]);
                  its dummy.inc / human.inc copies lack 154 / 58 main mod lines;
                  shell_canister_37.def line 7 still names "bullet37 canister" (no such ammo
                  file since the rename, N-39 c missed it); ZiS-3 and M1943 fillings still take
                  the canister item.
            N-172 RESULT 18:02 2026-12-04 split built, owner answer to Set 159: "1" (every round leaves
                  the main mod, incl. the old 37 mm canister). New sub-mod "robz shrapnel
                  canister" (Require the main mod): 36 round files moved (10 ammo, 11 tails, 11
                  carriers, 37 mm model 4), 49 whole copies of main mod files WITH the round
                  lines, written by build/gen_copies.js + round_lines.json (74 rows; rerun after
                  any main mod change to one of the 49; copies equal the old files byte for
                  byte). Main mod: round lines out of 48 unit defs, HE counts back; 26 rows out
                  of resupply_generic.inc (comments SC-S01..26). shell_canister_37.def now names
                  "bullet37 us canister". Test range: Require the new mod too; entity.set copy
                  got the includes robz_crash, robz_sa_class, robz_tear. BALANCE 0zzzq, CHANGES.
                  Records: E:/arsenal-tmp/wave23/scsplit/build.records.md, backups build/orig/.
                  [T] nothing run in game. [I] gun block tail names stay in 17 main mod gun
                  files (read as looked up only when a shell flies): check game.log for missing
                  fx at load. Inert in the main mod [T]: gun blocks, scale_canister, AI ammo
                  rules, name texts, carrier scripts, human.inc dispatcher, ring guards.
                  My pick, owner not asked: canister / shrapnel TEST files stay in the blast test
                  range (their build scripts may not be rerun). Open: ZiS-3 / M1943 filling can
                  take the canister item at a supply point when the new mod is on; test range
                  dummy.inc / human.inc copies behind the main mod; a release check that the 49
                  copies are fresh.
            N-173 OWNER  18:02 2026-12-04 "Make sure all the half-tracks are setup correctly. Also what is
                  the practical load gate Also make sure heat and ap rounds have a realistic ammo
                  load and scales with the he system well Also set blast loads thresholds and
                  sizes based on individual vehicles and their base loads". Running, read only:
                  half-track audit (E:/arsenal-tmp/wave23/halftrack/), load survey
                  (E:/arsenal-tmp/wave23/loadgate/). Builds follow.
            N-174 RESULT 18:30 2026-12-04 half-tracks, owner: "Make sure all the half-tracks are setup
                  correctly." Audit E:/arsenal-tmp/wave23/halftrack/audit.md: 56 defs, 448
                  checks, 158 findings, 22 fixes X01..X22. Fix build: 35 game files, records
                  halftrack/fix.records.md, backups fix/orig/. BALANCE 0zzzr. [T] not run in game.
                  DONE: front wheel part names on 14 Sd.Kfz. 251 defs and the Sd.Kfz. 7 (tyres
                  could never go flat or tear); 250/1 and 250/11 models: right tyre and all six
                  right road wheels were on left side part names; M3 GMC (np_t15) prop opened;
                  m3_usa_single lost robz_he_load; 251/16 prop flamer_tank; 251/9 second driver
                  place is the gunner; masses [H]: M2 8070, M3 8010, M15A1 9120, M5 8570, M3 GMC
                  9070, T19 8650, T48 8980, np 250/1 5800, Flak 18 Sfl 20000, Maultier 7100; M3
                  and M3 eng 68 -> 72 km/h; loads: T48 99, 251/9 52, M16 4600 + 400, T19 8 (HE 4,
                  WP 2, HEAT 2).
                  HELD: X04 four np_sdkfz251 names exist under btr/ and car/ with different
                  loads, which one loads is [T]; X06 / X07 / X22 class moves between car and tank
                  script families (np_sdkfz8, zgkw303f, sdkfz7, sdkfz7_2); masses with no solid
                  figure (m4halftrack, np 250/10 /7 /9, 251/1 Stuka 14580, m16 8600 against
                  8981); sdkfz7_2 load 1000 (sources 120 to 288); X17 small-arms wear tags differ
                  in the 250 / 251 families; X18 passengers on 7 old style defs may not be
                  targetable [T]; X19 Ho-Ha 8 mm all round; X20 Flak 18 platform 14.5 mm; X21
                  no fuel volume except Ho-Ha; np_t15 has no compartment volumes (model work).
                  Unsure: T19 8 rounds (GoH carries 13); M16 total counts the 400 in the guns.
            N-175 RESULT 18:30 2026-12-04 load survey (E:/arsenal-tmp/wave23/loadgate/survey.md,
                  loadcalc.js reruns it). Gate today: count = 8.39 x kg^0.49 per HE round; to
                  pass alone: 75 mm HE 8-9, 88 mm 4-5, 105-152 mm 3, AP 75-88 mm 14-20, APCR
                  38-55; every tank carries 1 dynamite = 21; gun tanks sit at a median 6.8 x the
                  gate and explode until about 87 % of the rounds are fired.
                  Running: job B1, AP / HEAT counts by real explosive on the HE scale through the
                  dead blast layer only. My pick: no negative layers (unproven), solid shot keeps
                  a listed remainder. Next: per-vehicle threshold max(2 kg, 0.15 x base filler)
                  and blast size from the live load in steps 2..160 kg, generated tags
                  robz_nxt_* / robz_nxr_*. My picks: dynamite left out of the base; Set 160
                  (owner asked, open): box mines / charges of gunless vehicles do not count.
            N-177 RESULT 19:06 2026-12-04 job B1 (AP / HEAT load counts, committed 3ba79edd9): AP macros
                  dead layer 0, 68 ammo files one generated dead layer on the HE scale, table
                  notes/robz-ammo-load-counts.md (153 rounds), generator
                  E:/arsenal-tmp/wave23/loadgate/b1/b1gen.js. No negative layers (my pick): solid
                  shot keeps 1.2, APCR 1.0 per round. Unsure: bullet50.gerl.heat taken as a
                  2.42 kg stick grenade type [E] (makes the Pak 38 explode); several HEAT
                  charges [E]; BR-471 and M82 bursters from memory; bullet155.us.aphe got a
                  damage block (new flash at impact). Not done: shrapnel rounds of the sub-mod.
                  Job C (N-176): my correction after the build: all 15 mortar defs
                  robz_nxt_never = quiet wreck (owner rule "small guns and mortars neither
                  explode nor burn out"); the 17-pdr (2 defs) and type4_75mm explode as
                  generated (not small, over 2 kg). Test range entity.set copy: include
                  robz_loadgate.inc added by me (wave6/trinc344.js).
                  OWNER on Set 160 (box mines, grenades, charges of gunless vehicles): "they
                  should have a slow cook off mode based on actual historical sources. Old robz
                  system had something like this but in general."; then "Handle propellants as
                  well". Running, read only: E:/arsenal-tmp/wave23/cookoff/survey.md (old
                  1.30.10 system, sources, design incl. a propellant figure per round driving
                  fire chance, burn and cook-off events). Build follows. Until then those
                  vehicles burn out (generator default --box-explosives=skip).
            N-178 RESULT 2026-12-04 job cookoff build 1 + Build 2 (slow cook-off and propellant), owner on
                  Set 160: "they should have a slow cook off mode based on actual historical sources. Old
                  robz system had something like this but in general."; then "Handle propellants as
                  well"; then (Build 2) "Yes, tanks too". Built: robz_cookoff.inc (hand-written) and
                  robz_cookoff_gen.inc (loadgate_gen.js), entity.set (+ test range copy), vehicle.inc,
                  cannon.inc, general_scripts_defines.inc, safety_fire.inc, safety_open_inside.inc; 411
                  defs tagged; 29 sub-mod copies regenerated; BALANCE 0zzzu. Burn-outs get single events
                  by kind for up to 6 min (1:10) and one late mass roll (0.25 / 0.10 / 0.05 by box class);
                  tanks above the gate keep the fast cook-off and get the same single events from the
                  250 s smoke step (no mass). Fire chance bands now from propellant (min_mass rows).
                  Unsure: min_mass = def mass + inventory (else alert robz_prop_mass_under_empty and the
                  base band) [T]; kit taken by the crew lowers the read propellant a little; sub-mod
                  copies carry more rounds than their tags (pb_over alert possible); rocket and mortar
                  propellant shares [E]; 45 defs (grenade half-tracks, MG and flame tanks) lose their
                  ammunition fire chance; engineer truck mass step 4 (20 kg), not the survey step 6;
                  named delays: one timer per delay action (engine eInteractionEntity.cpp AddTimer) [I].
                  Game tests: Sd.Kfz. 251/1 killed by HE (grenade pops 30-90 s, maybe a late blast);
                  engineer truck burning (mine burns, 1 in 4 a step-4 blast); Pz IV H ammunition fire
                  (fast cook-off as before, pops from about 250 s on); Pz IV H after 75 of 86 rounds
                  fired (burn-out with propellant flashes); Sd.Kfz. 234/1 (20 mm pops only); take items
                  from a burning half-track (robz_ck_box_looted once); game.log free of ROBZ-ALERT lines.
            N-179 RESULT 2026-12-04 review fixes, owner: "Launch a couple of negatively biased fable agents to see if
                  there are any errors in our systems from a high level." Three hostile reviews; every claimed fault was
                  read in the files first. BALANCE 0zzzv, alerts: notes/robz-script-alerts.md (review fixes). Nothing
                  run in game.
                  Held, fixed: A1 crew bail timer no longer re-enabled on a destroyed or exploded tank (gsd); A2 car and
                  motorcycle blast deaths with the gate shut get the quiet wreck (car.inc blast_body, moto.inc
                  break_armor); A3 tank hull fuel leak roll off again (tank.inc); A4 the 8 crew_emit knock-outs of
                  tank.inc and the pierce knock-out end in mp_destroy, a second pierce knock-out skips its body; A5
                  bullets never start the small-load fire (same behaviour, check made explicit); A6 Goliath one blast
                  (overload, was up to 3); A7 Sturmtiger old blast only without generated tags; A8 robz_nx_check reruns
                  the gate rows when nx_ok is missing; A9 crash keeps chassis_work only with a working engine; A10 _burn
                  end: ammo trucks and crates always explode; A11 robz_nx_burnout on a burned vehicle starts the flame
                  itself; A12 jam modifier cleared by a named delay and by jam_fix, no jam increase while js, ptrw
                  cleared on link_weapon; A13 armoured car turret toss only on an ammunition load tag; A14 para
                  crate8_inf tagged robz_ammo_box; A15 stale comments; B16 lcvp includes armor.inc; B17 generator reads
                  all 674 local defs (was 565 fielded), 156 defs rewritten; B18 item names in 7 defs, generator lists
                  unresolved and ambiguous names, --check fails on a new unresolved one; B19 filler kg table (22
                  rockets, bombs, launcher rounds, Goliath 75 kg, s.W.G. 41 50 kg); B20 rounds the engine counts as 0
                  left out of B; B21 blitz3_6eng_ger2 stray paren; B22 ff_diesel on 91 diesel defs. 14 sub-mod copies
                  asked, gen_copies.js wrote all 49 (29 changed). Test range entity.set include lines match the main
                  mod.
                  Did not hold: A6 flag part (the block sets its own flag); claimed counts (A4 said 3 sites, 8 found; A5
                  said 9 bullet rows, 6 found).
                  Answers changed: now explode np_sdkfz251_1w (btr and car), sdkfz251_1_stuka, nebelwerfer42, swg41,
                  np_sdkfz251_10, gmc_fuel (60 calliope rockets), 44m_buzoganyveto, np_m5cannon_43; now burn out
                  np_t48_en, np_t48_us, l335c, turan1_44 (the last 7 were not tagged before).
                  Open: 18 defs with an ambiguous item name (20 mm "zenite" read as .zenite.ap, mg_mauser as the belt)
                  [I]; filler kg tags E and I; m7518 diesel [I]; m5a1_eng overrides mp_destroy with explosion;
                  mp_destroy at 7 s may come while crew are still inside [T]; turret_destroyed and fuel_fire_2 (gsd) tag
                  destroyed without mp_destroy; fuel_leak handlers left in place, now unreachable; 44m_buzoganyveto (B 6
                  kg) explodes as a gun.
                  Game tests: Goliath killed once and twice; Stuka zu Fuss hit (explodes); a car killed by HE (quiet
                  wreck); T-34 engine hit (diesel fire rate); MG jam then fix; game.log free of the new ROBZ-ALERT
                  lines.
            N-180 RESULT 2026-12-04 review leftovers, owner: "Fix the proven faults". Each leftover of N-179 read in the
                  files first. BALANCE 0zzzv (leftovers), alerts: notes/robz-script-alerts.md (review leftovers).
                  Nothing run in game.
                  Held, fixed: 1 turret_destroyed and fuel_fire_2 (gsd) now call mp_destroy 1 s after the last crew_emit
                  (7 s, 13 s), alerts robz_turret_ko_crew_left and robz_fuel_fire_ko_crew_left; 4 tank_heavy.inc second
                  highvel_medium row was an exact copy (rolled twice), commented out; tank_light.inc shell_big fg rows
                  differ (1885 and 2030), left; 5 the two empty {on bullet_hit} in tank.inc commented out; 7 unit.reg
                  second copies of bedford_eng and crusaderaa1 commented out; 8 alert rows corrected: canister ring
                  band, fire fill (define not called), fire class reference, 7 line references.
                  Did not hold: 2 m5a1_eng mp_destroy override calls explosion, which goes through the gate in
                  vehicle.inc (robz_nx_check), so no explosion without a passing load; 3 mp_destroy kills no crew
                  (kill_crew commented out) and comes 1 s after the last emit.
                  Listed only: 6 dead include files (nothing includes them): human_backup.inc, human_full_test.inc,
                  tank/safeties/blast_safety.inc, contact_safety.inc, combat_capable_check_blast.inc,
                  damage_counter_blast_add1-10.inc; 7 type1hmg_stan_fix has two different blocks (last wins [I]:
                  mgun_stan); 9 fire band table, 98 defs under 40 % or over 160 % of the class reference
                  (E:\arsenal-tmp\wave23\review\left\fireband.md).
                  Open (owner): m5a1_eng override makes every knock-out of a loaded M5A1 engineer tank explode (over 2
                  kg) or burn out (under), now also from the knock-outs that call mp_destroy; comment it out as on m5a1?
                  fire band rule for vehicles far from their class; robz_fire_load_class_missing alert text still says
                  250; pb_a edge above pb_b in some propellant rows [I].
                  Game tests: turret knocked out (crew out, then wreck, no alert); engine fire (wreck after the crew);
                  heavy tank hit by medium high-velocity rounds (spall rate).
            N-184 RESULT 22:31 2026-12-04 bleeding and jamming against 1.30.10, owner: "Auto bleed stop
                  should happen after 10 seconds of not doing anything did any functionality change
                  completely or break from 1.30.10?"; "What about jamming did any functionality break or
                  change how it works completely?". Read-only comparison (scratch
                  E:/arsenal-tmp/wave23/bleedjam/), then one change by me: quiet time 6 -> 10 s
                  (human.inc {on "bleed_quiet_reset"}; CHANGES, BALANCE 0za, WHATS-NEW, test sheet).
                  [T] nothing run in the game.
                  BLEEDING: 1.30.10 had no auto stop (a player soldier bled until healed or dead; AI men
                  never bleed). The auto stop is new in 1.31 (bleedfix-20261128): still in any stance,
                  no own shot, no bullet or blast hit for the quiet time. Not resetting it: near misses,
                  reloading, grenade throws [I], fire from a seat [I]. Other deliberate changes: sign
                  at the hit, +7 HP at the start, ticks not pushed back by new hits, heal and vehicle
                  stop it at once, 13x96 round rolls once. Nothing broken found by reading. With 10 s
                  the tick at 10 s and the stop at 10 s meet: order [T], worst case 27 HP.
                  JAMMING: reworked on purpose (jamweapon-20261128): legs free, only the jammed gun
                  model blocked, clearing counts seconds standing still with that gun in hand (4-15,
                  mean 8.6). Chances unchanged. Differs in play: a man who keeps moving or holds
                  another gun never clears it (1.30.10: the clock freed him); AI men may stay jammed
                  longer [I][T]. Fix A12b of today is right (old line could never raise the rate) but
                  is a real change: a gun tagged jamre jams at about 0.006 per shot until its next
                  jam (7 to 9 times the base rate). Not yet written into BALANCE 0zc. A12c (ptrw) is
                  probably moot: AT rifles inherit tag rifle and can jam [I]. Nothing broken found.
            N-182 RESULT 2026-12-04 ricochet, owner: "Fix the auto ricochet angles to be more realistic?"
                  Scope change, owner: "leave the slope table alone for now". Built: ricochet side only.
                  BALANCE 0zzzx, notes/robz-slope-and-ricochet.md, records E:\arsenal-tmp\wave23\ricochet\.
                  Nothing run in game.
                  Engine [V]: no ricochet roll before the slope test; a failed shell bounces by the material chance
                  table keyed on the grazing angle; eff = ((1/cos - 1) x clamp(t/cal x OvermatchDamping(obliquity),
                  0.2, 1) + 1) x t, never above line of sight; OvermatchDamping and RicochetEnergyDamping can be set
                  per ammo block (after the default line).
                  Changed: steel, concrete, rock, ice, ground, water, wood chance tables; sand gets a ricochet block;
                  water velocityDumping 0.5; RicochetEnergyDamping in the 4 gun patterns plus apcr, hvap, apds blocks.
                  Not built (proposal): slope table; the engine is 8-41 % under the real slope curve at 30-70 deg
                  and cannot go above line of sight; 4 APCR / HVAP check plates pass in game, fail on the real curve
                  (Pak 38 APCR on T-34 glacis; 76 HVAP and 85 APCR on Panther glacis).
                  Found, not changed: no ammo carries the tag hvap (US HVAP rounds are pattern apcr), so the
                  {parameters "hvap"} block of 13 gun files (76mm_m5, 90mm_m3 ...) never matches and the HVAP round
                  may fire with the AP table [I] (check with armorsim or in game).
                  Open: bounce chance cannot differ by shell type or calibre (material table); heavy guns 122mm_a19s,
                  128mm_l61, 128mm_pak44 keep their own older energy table; steps of every table [I].
                  Game tests: AP at the Panther glacis (more shells end on the plate, fewer bounce); Panther lower
                  mantlet shot trap (bounced shell weaker); MG fire skipping off a road and off grass; AT shot at a
                  flat angle on snow (now skips); game.log free of "Invalid ricochet angle".
            N-183 RESULT 2026-12-04 MP buy prices, owner: "Some single buys do not have their price modifier in mp."
                  and "Ost front is missing their high tier price discount." Owner clarification
                  (2026-12-04): "ostfront is ger2". Records E:/arsenal-tmp/wave23/mpprice/; CHANGES, BALANCE 0zzzy.
                  [T] nothing run in the game. Cost = the cost(N) literal; presets do not scale it.
                  SINGLES: 6 cards lacked the single x1.15 their siblings carry (cost = bare member MP), all
                  unchanged since 1.30.10: axis_minor orita 13 -> 15, jap smgs2 11 -> 13, smgs2b 10 -> 13, rus
                  rifle_sa 13 -> 15, rus smgs2 12 -> 14, ger smgs2_40 1944-45 14 -> 16 (no sheet row: score 14 as
                  ger_ss twin; pricecalc model says 14) [I].
                  OST FRONT: ger2 elite squad factors were only in price_model.inc and 2 card_price lines (read
                  by no base exe): elites 207 -> 166 (x0.8), elites_para 374 -> 299 (x0.8), storm_mech_ost 182 ->
                  164 (x0.9 on card incl. add-on). Owner set 0.8 on 2026-11-28; the sheet said 0.9 for both.
                  Open: base of the ger2 factor is the old literal (the rus 0.88 form), not a score sum [I];
                  jap riflemans2b, rus riflemans2 (9) and jap riflemans2 1944-45 (11) left as they are; radiomen
                  and elite tankmen have no multiplier anywhere; rus 0.88 and sapper 1.2 scale modifiers are not in
                  their literals either (not touched, owner to say).
                  Game tests: buy panel prices of the 9 cards in 1944-45 and 1943 (rus); buy each once.
            N-185 RESULT 2026-12-04 anti-tank rifle loads, owner: "give sas 20,20 in all years name
                  a normal non specialist rifle man as an assistant." and
                  "Paramarines 20 in all years name a normal non specialist rifle man as an assistant."
                  Records E:/arsenal-tmp/wave23/atrload/; CHANGES, BALANCE 0zzzz. [T] nothing run in the game.
                  READING (main session): gunner carries 20 rounds; one ordinary rifleman of the squad, not a
                  specialist, keeps rifle and kit and is named the AT rifle assistant; SAS assistant carries 20
                  more, Paramarine assistant none. No man added, card cost unchanged.
                  DONE: SAS stormtroopers + stormtroopers_drop (eng 1943-45): eng_sas_at_rifle 15 -> 20, one of
                  2 eng_sas_rifle1 -> new eng_sas_at_rifle_assist (20). Paramarines (usa 43-45 list):
                  usa_paramarine_boys 15 -> 20, one of 3 usa_paramarineb -> new usa_paramarine_boys_asst (0).
                  LEFT ALONE: paramarines_drop (43-45 list; no AT rifle man in it), 1942 paramarines and
                  paramarines_drop (usa/squads_42.set; no AT rifle man), SAS PIAT and Bren cards (no AT rifle).
                  Owner to say if the drop and 1942 Paramarine cards should get a Boys gunner.
                  Open [T]: do 20 rounds plus kit fit each inventory (SAS assistant also has 56 Bren rounds);
                  ptr round weight and stamina; price comment rows of the two cards not re-run (cost fixed).
                  Game tests: buy each card, check both names in the unit panel and 20 rounds in the inventories.
            N-181 RESULT 2026-12-04 speeds at 2/3, gears and slopes, owner: "Move vehicle speeds to 2/3 of
                  real, except goliath can be 1:1 of real. Add their historical gear ratios and slope modifiers
                  and limits as well". Records E:/arsenal-tmp/wave23/speed23/; CHANGES, BALANCE 0zzzw, notes/
                  robz-gearboxes-and-slopes.md. [T] nothing run in the game.
                  DONE: MaxSpeed = real x 2/3 on 471 defs (Goliath 1:1), modes Normal = Fast = Max, Slow 0.45;
                  robz_crash.inc bands x 2/3; Gears, RearGears, MaxSlope, StartTime, StopTime on 450 defs (85
                  gearbox families, 70 of them [E]); sub-mod copies regenerated, loadgate check ok.
                  ENGINE (eChassisVehicle.cpp): max 5 gears; a gear is a share of MaxSpeed, not torque; one
                  StopTime for rolling and coasting; pull zero at MaxSlope; no converter, no stepless drive.
                  OPEN: 90 defs short of MaxSlope by power (Turan / Zrinyi 22-26 of 45, Panhard Rom 24 of 45,
                  M24 18 of 31, M19 19 of 31, Goliath 19 of 30, Wanze 5.8 of 24 one gear); 21 defs without a
                  power figure kept StartTime / StopTime (isuzu tx40 family, fiat626, universal carrier, ab41
                  ...); Opel Blitz StartTime at the 120 s clamp; pather profiles (off-road, slope rows) not
                  written, proposal in the notes file; scripts with km/h figures left as they are (car.inc
                  debris and tyre shred, explosive, railway, cannon, human); multi-token include args
                  gears(0.4 0.68 1) assumed to pass as text [I] (bikes, Churchill).
                  Owner to say: research again the families short on climb; whether Slow should stay 0.45.
                  Game tests: Tiger and T-34 up a 20 deg hill (hold speed against the table); Opel Blitz
                  start (slow); bike reverse; Goliath speed; crash damage at the new bands; game.log clean.
            N-186 RESULT 2026-12-04 minor bleeding class, owner: "All damage over 10 should cause a new minor
                  bleeding class at 1/4 damage rate. Minor bleeding can worsen to major bleeding if the tag is
                  prompted multiple times. Both end the same way. They cannot stack. The blast zones
                  fragmentation percent chance should also chance bleeding based on the established realistic
                  amounts of receiving some shrapnel". Records E:/arsenal-tmp/wave23/minorbleed/; CHANGES,
                  BALANCE 0zzzza (0za updated), alerts. [T] nothing run in the game.
                  READING (main session): major as before; minor 2.5 HP / 5 s; minor on every hit over 10 that
                  does not start major; 3rd minor start -> major [E, tune in bleed_minor_again]; one timer;
                  both end in bleed_end; blast roll by zone, major per blast hit not above the old 10 %.
                  DONE: human.inc only. Minor from body rows, foot rows, wire 20, parts 40-120, hangfire 50,
                  blows over 10 (min_energy 10 = blow damage). Blast: near 0.45, mid 0.37, far 0.30, major
                  share 0.22 (bell law of robz-blast-curve-proposal.md 7.2 averaged per zone, 18 rounds).
                  ialint 26 = 26 findings, braces balanced, 5 alerts.
                  OPEN [I]: fragment wounds taken as over 10 damage; pierce damage on hands and lower feet
                  (foot2) cannot be read, no minor there; friendly fire off or cover chance can cancel damage
                  while minor still starts (as major did); debris rows deal damage twice (old macro quirk);
                  minor at full health may sit above the 95 % Heal gate; lock merges hits within 0.05 s;
                  old saves with the loop tag and no class end at the next tick (alert prints once).
                  Sub-mod robz blast test range has a stale human.inc: would need the same change, not done.
                  Owner to say: worsening count 3; major share 0.22; one shared zone table for all rounds.
                  Game tests: test sheet section 1 rows 13-20; game.log clean.
            N-186a OWNER 23:04 2026-12-04 "keep both for the wounds. Add spawns to the maps". Minor
                  bleeding: 3 minor starts to worsen and the 22 percent major share of fragment
                  wounds are confirmed by the owner (were [E], my estimates). Maps: 21 maps short
                  of spawn points (survey E:/arsenal-tmp/wave23/spawns/report.md); job spawnfix
                  running, result will be N-189.
            N-188 RESULT 2026-12-04 buy card prices from the ;{price} lines (job priceimpl), owner: "no you edited the
                  wrong breed numbers. You are changing the commented line above which is the numbers soon to be
                  implemented. In fact just implement them and then put the old price as a comment. Keep the old comment
                  line but have a rule to keep it updated when actual prices change."
                  Records E:/arsenal-tmp/wave23/priceimpl.records.md, survey priceimpl/survey.md; CHANGES, BALANCE
                  0zzzzc. [T] nothing run in the game.
                  WRONG IN N-183: job mpprice changed 9 live costs by its own sums (x1.15, x0.8, x0.9 on the old
                  literal) and left the calculator lines above them unused; the owner meant those lines.
                  DONE: 604 card prices := comment {cost} in 48 unit lists (78202 -> 66486 over all armies, median -11);
                  "; 2026-12-04 was cost(N)" on each card; mpprice lines removed, its 9 cards noted with the price
                  before mpprice.
                  STALE, refreshed with the calculator first (30): members changed after the line (eng SAS stormtroopers
                  + drop, usa paramarines, jap riflemans_t96_4, type89mortarinfx2) or owner card rulings of 2026-11-28
                  came later (ger2 0.8 / 0.9, rus 0.88, sapper 1.2, rus sequence percents). eng
                  paratrooper_platoon_hero: comment refreshed, owner point cost 7 kept.
                  RULE: notes/robz-price-rule.md; build/pricecheck/pricecheck.js --sync then --check after any price,
                  load or member change; snapshot pricecheck.state.json. 13 priced cards had no line: added as {manual}
                  (jap elites_42_drop, riflemans_t96_5, riflemans_4/5, type89_section, type89mortarinfx3-5; rus
                  at_riflesv3-5; usa radioman_105/155 1942).
                  LEFT ALONE: soldiers.set soldier values (844 lines; live value is a shared level_N define, not one
                  number per line; pricecalc apply --set-prices could rewrite them: owner to say). 103 kept comment
                  lines differ from a fresh calculation (loads changed since 2026-11-19; implemented as they stood:
                  pricecheck --check --all lists them). Mirrors: bot.data.lua names cards without costs; none found.
                  Owner to look at: 120 cards fall by more than half (miners 150 -> 36-49, tank crews 70-130 -> 11-56,
                  light mortars 150-170 -> 49-54, vehicle crews 40 -> 16); rises devils_brigade 225 -> 435, snipers2 jap
                  40 -> 90; storm_mech_ost had no line: calculator 147 used.
                  Game tests: buy panel prices of a few cards per army (1942 and 1944-45), buy each once; game.log
                  clean.
            N-190 RESULT 23:10 2026-12-04 lobby map names (job mapnames), owner: "Adjust the localization name to
                  change the XvX in the left half of the name to the correct amounts as well." Records
                  Scope, owner: "you also need to do assault zones and frontlines for these".
                  MODES: one name key per folder for all modes (no per-mode key, LOC-24 [V]); combat, battle_zones
                  and frontline all checked; a_frontlines names 21 of 21 match; 3v3_sidi_abdel_rahman (frontline +
                  combat) 6P matches. No RobZ map has modes with different limits.
                  E:/arsenal-tmp/wave23/mapnames.records.md; CHANGES, BALANCE 0zzzze. [T] nothing run in the game.
                  HOW NAMES RESOLVE: key mission/multi/<folder>/name, nested a_frontlines/<folder> (LOC-24 [V] code);
                  texts in localization/mission.lng -> mission_multi/{vanilla,mod}/*.inc (include, LOC-21 [V] code).
                  One language in the mod (localization/). RobZ names: "<N>P <Q> <S> Name <XvX> (author)".
                  READING: the left size is <N>P (total players); set to the lobby limit. Right XvX kept.
                  DONE (mod/multi.inc, digits only, comment above each key):
                  3v3_russy_2 limit 4 (2v2): 6P -> 4P; 4v4_melting_pot 10 (5v5): 8P -> 10P;
                  6v6_russian_summer_3 14 (7v7): 12P -> 14P; 6v6_sainte_mere_eglise_2 16 (8v8): 12P -> 16P.
                  CHECKED, no change: other 184 <N>P names match; vanilla/multi.inc and a_frontlines.inc
                  names have no <N>P (right-hand 1x1 / XvX only, all match the limit except below).
                  MODES DIFFER (shared name, map.info mode used): base 8v8_facility, foothills, frostbite, market,
                  sands: battle_zones 3v3 (battle_zones.info), battle_zones_8x8 8v8; name "8x8" kept (vanilla part).
                  LISTED ONLY: 1v1_snowfields and a_frontlines/3v3_frontlinestemplate have a name but no map
                  folder; folder test has no name; 3 stray German vanilla mission.lng copies in map folders
                  2v2_heilshoop, 2v2_heilshoop_remix, 4v4_satsinsgerad (frontlines names only, spawnfix area).
                  Owner to say: right-hand green size on Melting Pot 4v4, Russian Summer 6v6, Sainte-Mere-Eglise
                  6v6 (below full 5v5 / 7v7 / 8v8 now): change too or keep as play-size marks?
                  Game tests: lobby list shows 4P / 10P / 14P / 16P on those maps (pack the mod first).
            N-188a OWNER 23:14 2026-12-04 "Things like miners, light mortars, and tankmen, radiomen, mine
                  disposals in the singlebuys are manually priced since they are specialist
                  equipment."; "Analayze why some squads got masssive price hikes". To do: put
                  the old hand price back on those specialist cards and mark their comment line
                  {manual} (after the Paramarine job, same unit lists); analysis job pricewhy
                  running (read only), report E:/arsenal-tmp/wave23/pricewhy/report.md.
                  Also from the owner today: "you also need to do assault zones and frontlines
                  for these" (map spawns and names: passed to both jobs).
                  OPEN, asked as Set 166: coloured size on the right of the names of Melting Pot,
                  Russian Summer, Sainte-Mere-Eglise reads below the lobby limit (my pick: keep).
            N-189 RESULT 23:17 2026-12-04 map spawn points (job spawnfix), owner: "Add spawns to the maps".
                  Scope, owner: "you also need to do assault zones and frontlines for these".
                  Size, owner: "Assault zones was the actual size reference you should have been using".
                  Records E:/arsenal-tmp/wave23/spawnfix.records.md; notes/robz-map-spawns.md, robz-map-sizes.tsv;
                  CHANGES, BALANCE 0zzzzd. [T] nothing run in the game.
                  RULE: slot n of team T needs map_point {team T} {order n} in each mode (frontline: b in every
                  retreat phase); size = Assault Zones (battle_zones) limit; RobZ modes all share map.info.
                  DONE, labels: 3v3_alexandria both modes (east group to b), 8v8_lombardy2 combat (b1-b8 team b),
                  4v4_stanlingrad_2 combat b5 -> b4, 6v6_bulge_remix2 bz b6 order 6, 6v6_pomorze combat a8 -> a3,
                  a7 -> a6, b7 -> b5, 8v8_warfare_2 bz a8 order 8, 5v5_factory phase 3 b33 / b35 orders 3 / 5.
                  DONE, 60 new points (18 files): from bz points of the same map (satsinsgerad, astrakhan x2, bulge
                  x4, kalinina, warfare_3, westland, warfare_2), bz moved by the team offset (country_fields,
                  moldova 2nd row; b = mirror of a; 144mid row on the centre side), line continued (tobruk,
                  warfare3_remix combat + bz). Comment line above each point (; legal in .mi, SDL lexer).
                  CHECK: checker 534 rows, none short; 207 RobZ maps: no mode below the bz size, <N>P all match.
                  OPEN [I]: placement checked for bounds, spacing and nearby entities only (no height or water
                  depth): astrakhan b5 by reeds, warfare_2 a7 by a railroad bridge (both used in bz already);
                  some copied points far from the combat group (warfare_3, westland, warfare_2).
                  Owner to say: Frontlines for the 20 maps (no file); Combat / Assault Zones for 5v5_factory.
                  Game tests: notes/robz-map-spawns.md (full lobbies, last slot first, game.log).
            N-192 RESULT 23:19 2026-12-04 owner: "increase pak43 and BS3 gun traverse from 0.0005 to 0.0007". Done in
                  pak43.def and bs3.def ({bone "turret"} speed), committed. [T] not run in the game.
                  pak43_vet.def and bs3_guard.def left: own values, not 0.0005.
            N-187 RESULT 2026-12-04 tow points (job towbone), owner: "Adjust the tow bones on vehicles so that
                  they never clip with anything they can tow by their limit". Records E:/arsenal-tmp/wave23/
                  towbone.records.md; survey E:/arsenal-tmp/wave23/towbone/survey.md; notes/robz-tow-points.md;
                  CHANGES, BALANCE 0zzzzb. [T] nothing run in the game.
                  ENGINE [V]: gun origin = link2 + dir x |link1|, dir clamped to 45 deg (3D) of the link2 x axis
                  (eChassisTrack.cpp:344-393); hook needs tags tractor / trailer, bones link2 / link1, 12 m, no
                  size check (eIC.cpp:459-538). Travel pose = last frame of close.anm.
                  LIMIT: heavy_tow tractors tow all; others all but collider cannon_heavy (dummy.inc tow_checker;
                  only bs3 / bs3_guard refuse in cannon.inc, the rest is intent [I]).
                  DONE: link2 moved straight back on 77 tractor models (worst clip + 0.1 m, 0.34 to 1.29 m);
                  link1 moved on d1 0.26, 61k 0.48, maxson 0.20, flak38_wheeled 0.15 m (eye inside own trail).
                  Allowed pairs clipping: 5958 -> 165 (straight 2986 -> 89), left only on base-game models.
                  BASE GAME, not copied (owner to say): dodge 0.50 m, gmc_cckw 0.60 m, universal 0.62 m needed.
                  OPEN: gun hitches not changed: m2a1l, np_m5cannon (one trail 0.48 / 0.42 m past the eye), m5
                  base model 0.52 m, type2_20mm eye 0.05 m high, type41_mountaingun no close.anm.
                  OPEN [I]: close.anm pose lifts trails ~10 deg; flat ground; 0.25 m hook zone and 0.1 m margin
                  [E]; steep hitches (2cm_flak38, churchill_kangaroo 1.56 m) approximate. Gap > 0.5 m behind
                  the body on many (m4a3m 1.0, 3ro 1.17); hook mesh not moved.
                  Game tests: M5, M2A1, ZiS-3 behind jeep, Bedford, M4A3M, Sd.Kfz.251, straight and sharp turn;
                  gap behind the hook; d1, 61k, maxson, flak38_wheeled hook up and sit right; game.log clean.
            N-191 RESULT 23:21 2026-12-04 Paramarine AT rifle in every squad (job paraboys), owner: "paramarines
                  have a guy with a boys at rifle", then "The assitant then becomes the at rifleman. He is
                  added to all squads. Another rifleman becomes an assistant."
                  Read (agreed): two plain riflemen per card become Boys gunner (20) + assistant; no man added.
                  Records E:/arsenal-tmp/wave23/paraboys.records.md; CHANGES, BALANCE 0zzzzf (+ note 0zzzz).
                  [T] nothing run in the game.
                  FOUND: atrload put the 43-45 assistant as member9 on a squad_8 card (reads member1-8): he never
                  spawned, card held 11. Now squad_9, 12 men as before atrload.
                  DONE: 43-45 paramarines (squad_9) 219 -> 237; 43-45 paramarines_drop usa_paramarineb 3 -> 1 +
                  gunner + asst (squad_9_vehicle) 263 -> 269; 1942 paramarines and _drop paramarineb 5 -> 3 + new
                  paramarine_boys + paramarine_boys_asst (squad_7 / squad_7_vehicle) 215 -> 220, 265 -> 270.
                  New breeds in breed/mp/usa (vet_6 rows in years_soldiers.set, names in human/usa.inc).
                  CHECK: pricecheck --sync then --check OK (only these 4 comment lines changed); braces 0/0;
                  every member resolves (breed file, one soldier row, name); men 12/11/12/12.
                  OPEN [T]: 1942 gunner name reuses "Paramarine AT Infantry" (usa_paramarine_boys text) rather
                  than "Paramarine AT Rifle"; inventory room for 20 ptr rounds; 1942 Boys gunner at vet_6.
                  Game tests: buy each of the 4 cards (1942 and 1944), count 12/11/12/12 men, gunner has the
                  Boys and 20 rounds, assistant named; game.log clean.
            N-193 RESULT 23:22 2026-12-04 owner: "adjust the vet values of those guns accordingly. Remove
                  alexandria from the map list". pak43_vet.def and bs3_guard.def turret speed
                  0.0008 -> 0.0011 (ratio 1.6 to the base gun kept; my reading of "accordingly").
                  3v3_alexandria: folder moved to removed-maps/ at the repo root (my choice over
                  deleting; not packed), name text commented out, filenames.txt line removed.
                  Committed. [T] not run in the game. The packed game copy still has the map
                  until the next pack.
            N-195 RESULT 23:33 2026-12-04 helmets and gear in the entity manager (job gearcheck), owner:
                  "Make sure 'gear' and 'helmets' are all properly setup and in the entity manager", narrowed:
                  "the helmets and gears only need to be all setup under a group in the entity manager".
                  Read: entity manager = set/entitymanager.set; an item joins the first stuff group whose tags
                  it holds [V eEntityManager.cpp FindGroup]. Group "equip" (head, body) is the existing one.
                  FOUND: 222 helmets/caps all in "equip"; 36 of 42 gear in "equip"; 6 in no group (body/garpun,
                  body/jelet_mac_gop_dark, packs/ita_pack1, ita_pack2, med_backpack, mg_backpack).
                  DONE: "equip" got {tag "itemin1hand armor"} and {tag "capacity keepEntity"}: catch exactly
                  those 6 (checked over all stuff files). Now 264 of 264 in "equip". [T] nothing run in game.
                  OPEN: 189 helmet/cap/gear entity folders under entity/inventory/-equipment have no set/stuff
                  item (art only, no group possible; list in notes/robz-gear-and-helmets.md); packs now
                  dissolve with dropped equipment past 10 [I], own group if they should stay longer.
                  Game test: drop 11+ helmets and a pack, oldest dissolves; game.log clean on load.
            N-194 RESULT 23:37 2026-12-04 small shovel 1x2 (job shovel), owner: "Change the small entrenching
                  shovel to be 1x2 in inventory and adjust its camera view so its in picture".
                  Item: stuff special/small_shovel (desc "Small shovel, infantry entrenching tool"); other
                  shovels (trench/tunnel/spider spade 4x2, entrenching_tool*, spade_inv_*) left as they were.
                  DONE: {size 1 2} (was no line = engine default 2 2 [V]); small_shovel.mdl preview "Stuff"
                  fov 16.3298 -> 19.3953 (horizontal fov [V]; 35x80 px picture shows 4.81 x 11.0 around the
                  2.95 x 9.84 shovel). 849 breeds carry one: 2 cells instead of 4, none loses room.
                  [T] nothing run in the game. OPEN: blade end up or down not checked; fov reading of the
                  horizontal angle not seen in game; old fov may have been made for a 1x3 slot [I].
                  Game test: open a rifleman inventory: shovel 1 wide 2 high, whole shovel in the picture
                  with a small margin; drag it; game.log clean.
            N-197 RESULT 23:37 2026-12-04 infantry bullets and the damage randomizer (job bullettags), owner: "Make
                  sure new infantry bullets are tagged properly for the damage randomizer".
                  Read [V code]: human.inc process_bullet_hit picks the roll row by the ammo tags (file name parts
                  + {tag} words, eIA_If.cpp:332, eInteractionInfo.cpp:36); no class tag = engine pierce only.
                  FOUND: 118 bullet ammo (109 loaded by a weapon); all 15 new or renamed since the import tagged
                  right (12 AP = ball calibre tag, 2 sniper HE clips rifle_fg, ptr_fg no row like ptr). 4 old
                  rounds in another calibre row: 7x57, zb_vz26_mag (7.92x57), bredasafat_belt, 7x56 (7.7x56).
                  DONE: those 4 tag lines -> 7-92_rifle / 7-7_rifle (body roll up 0.65 -> 0.7 / 0.675). No script
                  row or damage value changed. CHANGES, BALANCE 0zzzzl, records wave23/bullettags.records.md.
                  OPEN (owner): no roll for m12_shotgun, AT rifles, beam rifle; De Lisle fires rifle.ammo (full
                  rifle row for a .45); SKS 7.62x39 in 7-62_rifle (fits 7-92_kurz by energy, name differs);
                  rifle_fg has no foot / helmet / bleed line. robz blast test range keeps its stale human.inc.
                  [T] nothing run in the game. Game test: MG 13 / ZB vz.26 / Breda-SAFAT hits on men; log clean.
            N-198 RESULT 23:40 2026-12-04 specialist cards hand priced (job specprice), owner: "Things like
                  miners, light mortars, and tankmen, radiomen, mine disposals in the singlebuys are manually priced
                  since they are specialist equipment." DONE: 148 card lines back at the live price from before
                  5aef2c0e2: miners 40, tank crew 37, light mortar 20, 2-man sappers 19, vehicle crews 19, radiomen
                  13; sum 8620 -> 17065. Comment lines {manual} {calc N} by pricecheck --sync (it touched only
                  these cards); --check OK. Five more cards of these kinds were already manual. Owner, during the
                  job: "the radioman for devils uses the 60mm price for the radio." 1942 devils_brigade 435 -> 255
                  (11 men 235.38 + radio tier 60 = MP 20 [V]).
                  OPEN: owner to decide the candidates (snipers, AT launchers / rifles, flamers, engineer squads,
                  lunge mine); calculator rule for devils not changed (proposal in notes/robz-price-rule.md); the
                  1942 devils radioman still carries the 81 mm flare gun in game. [T] not run in the game.
                  Game tests: buy AT miners (150), tankmen (70), a light mortar (150), 1942 devils (255).
            N-196 RESULT 23:42 2026-12-04 last tow point clips (job towbase), owner: "Fix all the clips".
                  dodge, gmc_cckw, universal: models only in the base game. Their .mdl text files copied from
                  e2.pak into the mod at the same path (origin: base game files), only link2 changed + one dated
                  comment line. link2 back (clip + 0.1 m): dodge 0.50, gmc_cckw 0.60, universal 0.62 m.
                  Allowed pairs clipping 165 -> 0 (straight 89 -> 0); since towbone 5958 -> 0 of 11406. Beyond
                  the limit (info) 67 -> 28. Gun hitches (m2a1l, np_m5cannon, m5, type2_20mm, type41) not the
                  cause of any clip now: left. m5 not copied.
                  .mdl-only override: 419 mod .mdl files already load base game .ply beside them (e.g. car/gmc/
                  gmc.mdl since the import); engine registers files one by one [V TST-11]; works in game [I].
                  OPEN: closest clear pairs 0.01 m or less (sdkfz250 family, m20, m8grayhound with 75mm_leig18)
                  from towbone moves: clear, under the 0.1 m margin. [T] nothing run in the game.
                  Game tests: dodge, GMC CCKW, Universal carrier towing M30 / M2A1 / Pak 40, straight and a
                  sharp turn: no gun inside the body; model, wheels and textures look as before; log clean.
            N-199 RESULT 23:47 2026-12-04 map names, owner: "Update only the Q color code in all
                  multiplayer map localizations based on this list. Ignore the ones that are white";
                  "you can drop the S and its color code from all maps". File
                  localization/mission_multi/mod/multi.inc, 188 name lines: S part removed on all
                  188 (Alexandria comment line too); Q colour changed on 18, 76 listed ones were
                  already right. Colours: green 00ff0aff, yellow FFFF00, orange FFA500, red FF0000.
                  Matched by map name; the player count on the list differs from the file on 30
                  rows and was not used. List spelling read as: Hemerouille = Hemeroulle 1219,
                  Osfront = Ostfront. 50 maps are not on the list, Q colour kept. [T] not seen in
                  game. Script: E:/arsenal-tmp/wave6/qcol358.js. BALANCE 0zzzzn.
            N-200 RESULT 23:47 2026-12-04 axis minor AP / HEAT survey (job axisap, read only), owner:
                  "check the ap/heat shell performance values vs real adjusted to scale for all
                  axis minors weapons. See if they have any bugs". 28 guns, 36 rounds compared, 18
                  more than 10 % off, 22 bugs. Nothing changed. Lists:
                  E:/arsenal-tmp/wave23/axisap/bugs.tsv, weapons.tsv. Worst: 47/40 EP round fires
                  as AP (top-level lines overwrite the inherited cu block); Turan II 75 mm 41.M AP
                  has no table (about 132 mm, real about 60); Semovente 75/18 speed 792 (real about
                  450); 25 mm Hotchkiss AP 92; 90/53 vet built from the 88 mm KwK 43. Fixes wait
                  for the owner.
            N-201 OWNER  23:47 2026-12-04 "Japan also had sequence pricing discounts on its regular
                  infantry". Found: jap/squads_44-45.set rifle cards are sequences at 100 / 90 /
                  90 / 80 / 70 % (168, 151, 151, 135 or 130 by hand, 114); jap/squads_42-43.set has
                  one rifle card per type (163 planned, 160 live), no sequence. Price model plan:
                  sequence discounts stay and count as part of the side when sides are compared.
            N-202 RESULT 23:51 2026-12-04 action icons, owner: "Are all missing an icon. Plan out like an
                  expert how to make icons that match the exsisitng action icons. Scrape also needs
                  its own icon"; "build an MVP for one of the action buttons so I can examine it".
                  Built one: interface/scene/panel_control/throw_smoke_mass_00..03.tga (44 x 44, 32
                  bit, normal / hover / pressed / disabled). Used by throw_smoke_mass.set and both
                  auto_throw_smoke_mass files. Made by script E:/arsenal-tmp/wave6/icon361.js: the
                  tile is taken from base game button frames, the object is the base game smoke
                  grenade three times with a dark outline. [T] not seen in game (game copy is
                  packed). STILL MISSING: throw_smoke_mass_from_point, throw_smoke_mass_on_self,
                  call_84_smoke, tunnel, tree_line, scrape (now shows trench_low), enginetoggle;
                  hedgehog_big files are named hedgehog_big00.tga without the underscore, so the
                  game cannot find them (rename owed, owner to say).
            N-203 OWNER  23:51 2026-12-04 "Check the curve on all. Are you certain the italian 90mm is
                  correct?" Not certain: the 90/53 source gave no plate angle. Running: job
                  axiscurve, read only, all five table points of every axis minor gun against
                  sourced figures; results E:/arsenal-tmp/wave23/axiscurve/curves.tsv.
            N-204 RESULT 23:58 2026-12-04 smoke actions and panel, owner: "Adjust the auto scripts and add
                  them in to infantry bar. Then generate all the icons. Also move all the
                  fortifications into their own fortification sub tab instead of under the gear.
                  Needs its own icon"; "Adjust all the axis minors problems you found".
                  DONE [T]: interface/action "auto_throw_smoke_mass_on self.set" renamed to
                  auto_throw_smoke_mass_on_self.set (nothing referenced the old name), now effect
                  throw_smoke_on_self and button throw_smoke_mass_on_self (it was a plain copy of
                  the auto throw). set/panel_control/right_attack.set: auto_throw_smoke_mass and
                  auto_throw_smoke_mass_on_self added after the three squad smoke buttons.
                  scrape.set: button scrape (was trench_low). hedgehog_big00..03.tga renamed
                  hedgehog_big_00..03.tga (the game looks for the underscore). Hint texts added in
                  localization/dlg_ingame/mod/actionbar.inc for throw_smoke_mass,
                  throw_smoke_mass_from_point, throw_smoke_mass_on_self (from_point text [I]).
                  OPEN: (1) the attack group has 4 free cells for a soldier and now 5 squad smoke
                  buttons, all without a fixed cell: the last in file order
                  (auto_throw_smoke_mass_on_self) is hidden when all five are offered. (2) the two
                  auto actions are still the same as the hand ones (same target click, same
                  effect); what "auto" should do differently is not written anywhere. (3)
                  FORTIFICATION TAB NOT DONE: the engine loads three groups only (right_main,
                  right_attack, right_useitem; game/control/eGC_PanelCommand.cpp:289 [V code]);
                  gc_cp_browse_special exists but its group is never loaded and its picture is the
                  gear picture cp_use, hard coded (eGC_PanelState.cpp:1037). A fourth tab with its
                  own icon needs an AS64 engine change; owner rule today is no engine work for
                  RobZ. Asked. Icons: job icons running. Axis minor fixes: after job axiscurve.
            N-205 RESULT 00:07 2026-12-05 shared mission script, owner 2026-12-04: "Add an include mission script
                  file to all multiplayer maps and missions so that I can add stuff to all of them at once".
                  DONE [T]: new resource/map/_robz_all_missions.inc (comments only, so no change in play);
                  all 449 .mi of the mod (399 map/multi, 50 map/single) got a dated comment and
                  (include "/map/_robz_all_missions.inc") before the closing brace of {mission}, read last.
                  Proven in code [V]: include legal at the mission top level (eResource.cpp:22-30,
                  eSDLReader.cpp:292-298, 358-362), leading / = resource folder with mod overlay
                  (eResourceName.cpp:241-247), empty include legal, a second Helpers block adds to the
                  map own lists (eHelper.cpp:16-51), mp / coop names on while an MP mission loads
                  (mp_game.cpp:659-698). Base game tutorial 0.mi uses the same top level include [V data].
                  milint sample same before and after; INCLUDE_MISSING when the file is removed (control).
                  OPEN: (1) 136 base game .mi of maps the mod does not override do not have the line;
                  covering them means copying them into the mod (asked). (2) The map editor drops the line
                  on save and writes the shared text into that mission (eSceneManager.cpp:441-453 [V code]).
                  (3) Game test: one MP map per mode and one skirmish, game.log clean; a test trigger in the
                  shared file must print on two different maps. Repack map.pak first. Note:
                  notes/robz-all-maps-include.md.
            N-208 RESULT 00:07 2026-12-05 icons and fortification tab, owner: "Then generate all the
                  icons"; "Any alternative suggestions to the limits of grouping of icons without
                  engine changes?"; "Do 1, but heal, inject, mine in that order then the existing
                  actions in that group, then the remaining ones"; "Scrape should also be lower
                  than the other trenches and holes buttons". [T] not seen in the game.
                  ICONS (job icons, 28 files, 44 x 44, four frames each) in
                  interface/scene/panel_control: throw_smoke_mass_from_point,
                  throw_smoke_mass_on_self, call_84_smoke, tunnel, tree_line, scrape, enginetoggle.
                  Scripts: E:/arsenal-tmp/wave23/icons2/src/ (build.sh); sheets final_sheet.png,
                  final_1x.png. Weak spots: beige disabled frames faint (as the base game ones);
                  helmet marker reads as a helmet only when zoomed; on the green tile the pressed
                  frame turns the tunnel mouth red.
                  FORTIFICATION TAB without engine change: the item group (right_useitem.set) is
                  the fortification tab. Its tab picture cp_use_00..03.tga is new in the mod
                  (sandbags and wire) and hides the base game gears. Order: heal 0 0, injection
                  1 0, mine 2 0 fixed; then barbwire, hedgehog, barricade, trench_low, trench_deep,
                  trench_bighole, tunnel, scrape, tree_line, barbwire_actual, hedgehog_actual,
                  hedgehog_big; then put_dynamite, gc_cp_state_weapon, burn, mine_detection,
                  round_sandbag, plant, collect, drop, gc_cp_leave_unit; back 3 2 fixed. The rest
                  has no fixed cell and fills in that order (12 cells). Hover text browse_useitem
                  = "Fortifications and items". My reading of "that group" = this one page; owner
                  to say if heal, injection, mine were meant for another page. OPEN: put_dynamite,
                  weapon state, collect, drop, leave unit lost their fixed cells, so their place
                  moves with what the soldier carries, and they drop off the page when more than
                  about 8 fortification buttons show.
            N-206 RESULT 00:14 2026-12-05 auto smoke, owner: "Auto smoke is meant to auto deploy when hit or shot at."
                  DONE [T]: auto_throw_smoke_mass.set is now auto smoke ON: every selected man with a smoke
                  grenade readies one (take_item, then install deletes it from the hand), tag ladder
                  robz_auto_smoke, _2, _3 (max 3; a 4th goes off at his feet). human.inc: robz_auto_smoke_hit
                  called at the end of bullet_hit and of the blast_hit dispatcher; if readied, alive, not
                  knocked out, not in a vehicle and no robz_auto_smoke_cd (20 s [E]): one grenade off the
                  ladder, robz_auto_smoke_deploy 0.5 s (spread 0.3) later = the throw_smoke_on_self spawn.
                  auto_throw_smoke_mass_on_self off the bar (file kept); 4 smoke buttons in 4 free cells.
                  Button stem auto_throw_smoke_mass (own hint); its picture is missing (stub).
                  Proven in code [V]: {instant} runs on one unit only (FindOnlyUnit, eActions.cpp:2052);
                  apply_to_all sends the order to each man (eActions.cpp:2090); no item = take_item fails
                  (eOrderItem.cpp:129-136); install deletes the hand item (SetMarked, eScene.cpp:628-667);
                  a button has no ON look (eGC_PanelCommand.cpp:165-171); no script action or condition
                  reads or takes one inventory item; no near miss event.
                  OPEN: (1) "shot at" without a hit is not possible from data. (2) No OFF: a readied
                  grenade cannot go back. (3) picture auto_throw_smoke_mass_00..03.tga.
                  Game checks: E:/arsenal-tmp/wave23/autosmoke.records.md; alerts: notes/robz-script-alerts.md.
            N-209 RESULT 00:17 2026-12-05 shared mission script for base maps, owner: "IF the maps are
                  not patched out, so they are still playable. Then add them to the mod so we can do it".
                  DONE [T]: of the 136 base game .mi without the line, 133 are patched out by the mod 1.pat (109
                  battle_zones.mi / combat.mi deleted; 19 captureflag.mi + 5 battle_zones_8x8.mi lose their mode
                  file captureflag.set / battle_zones_8x8.set, so the lobby skips them, mp_card_map.cpp:263-270).
                  Playable and covered: the tutorial map/single/06_bonus/00_tutorial/0.mi, copied byte for byte from
                  map.pak with the 2 lines added; its 2 part files come via 0.mi. Verify: file minus 2 lines =
                  pak member, braces balance, 1 include, milint 0 findings (INCLUDE_MISSING without the shared file).
                  OPEN: (1) captureflag.set deleted, so the 17 captureflag.mi of the mod are not in the lobby either
                  [I code]; owner choice. (2) Game test: start the tutorial with the mod, game.log clean.
                  Records: E:/arsenal-tmp/wave23/miinclude2.records.md.
            N-210 RESULT 00:24 2026-12-05 auto smoke button picture (N-206 open item 3).
                  DONE [T]: auto_throw_smoke_mass_00..03.tga in resource/interface/scene/panel_control, 44x44
                  32 bit TGA type 2, descriptor 8, same as throw_smoke_mass_on_self. Look: on_self picture (3 grenades,
                  helmet with smoke) plus an amber "A" disc bottom left. Contact sheet beside the 3 sibling sets:
                  E:/arsenal-tmp/wave23/autosmokeicon_sheet.png. Scripts: E:/arsenal-tmp/wave23/autosmokeicon/src.
                  OPEN: game check, the button shows the picture in all 4 states.
            N-207 RESULT 00:24 2026-12-05 axis minor guns, owner: "Adjust all the axis minors problems you found".
                  DONE [T]: 18 gun files; 13 guns resolve to new AP tables or speeds (90/53 + vet, 75/18, 37/40, 47/40
                  AP speed and EP block, 75 mm 41.M + vet, 40 mm 42.M, Nimrod, Fin 37 mm Bofors, 25 mm SA 35, Scotti
                  + x4); dead blocks commented out; resolver diff: no other gun changed. Table: BALANCE.md 0zzzzq.
                  OPEN (held for the owner): (1) Resita AP/APCR curve and speed. (2) 40 mm 41.M/42.M AP curve and
                  speed 1010. (3) APCR rounds with no evidence: Hungarian 40 mm, Finnish 37 mm, 75 mm 41.M (vet APCR
                  now below AP). (4) 41.M vet speed 425 vs plain 475, HE 450 vs 570. (5) Breda/Scotti new curve,
                  20 mm Solothurn scale. (6) 75/27, 75/32, 75/34 (no roster). (7) 47/40 AP table, 47/40 HE 946.
                  (8) 76 mm ZiS-3 BR-350A/B and BR-354P: shared with the Soviet side. 75 mm 43.M speed 770.
                  (9) pd not changed (41.M pd 132). (10) crate/truck rows bullet75_ger (delete, duplicates),
                  bullet75_350r_ger and bullet76_ger (no such round). (11) 45 deg range shorter after the speed cuts
                  (47/40 AP x0.64, 75/18 x0.32, 41.M x0.40, 90/53 vet x0.75): gravity refit is an owner call.
                  (12) Game test: AS42, Semovente 75/18, Turan II, Semovente 90/53, Nimrod, Toldi IIa fire at armour.
                  Records: E:/arsenal-tmp/wave23/axisfix.records.md.
            N-212 RESULT 00:35 2026-12-05 41.M speed and gravity refit, owner: "Pick the real speed for the 41.m
                  and its vet"; owner rule: max range = scaled real 45 degree range, only gravity adjusted.
                  DONE [T]: 75mm_41m and _vet AP and HE 450 m/s [W] (medium; APCR held). Gravity refit of the 10
                  rounds whose speed changed (47/40 AP, EP; 41.M AP, HE; 41.M vet AP; 75/18 AP, EP, HE; 90/53 vet
                  AP, HE): gravity x (new / old speed)^2, 45 deg range kept as before the speed fixes. 5 files.
                  Resolver: only these 10 rounds changed; rangescale check counts unchanged. BALANCE.md 0zzzzs.
                  OPEN: (1) direct files have no 45 deg scale group: target = R45 before the fixes (54.3 way);
                  the barrage 1/30 scale would need gravity 65-250 (owner call). (2) 47/40 apbc block left at
                  gravity 1 (no round). (3) Game test: AS42, Semovente 75/18, Turan II and vet, Semovente 90/53
                  vet fire AP and HE at 100-250 m, shots land on target.
                  Records: E:/arsenal-tmp/wave23/axisgrav.records.md.
            N-213 RESULT 00:44 2026-12-05 Tree line matches the map trees, owner: "Trees / Add a copy /
                  Have a fall back in case it didnt spawn". DONE [T]: tree_attach_line picks per tree by terrain_fx
                  (ground under the line): 3 types per ground for grass, ground, snow, sand, road, country_road,
                  rock from a census of 227265 trees on 243 MP maps; other grounds keep tree_attach. 10 copies
                  robz_tree_<type> point at the original models; NONE has a sniper seat (models lack seat bones).
                  Fallback: no runtime check of a failed spawn is possible in data; build-time verify.js (PASS) +
                  final else tree_attach. Alert robz_tree_line_in_water. BALANCE.md 0zzzzt.
                  OPEN: (1) seat on matched trees needs new models with seat bones and ladder (owner call). (2) Ground-
                  only maps (29 of 186, some desert) get firs. (3) No season texture on spawned trees. (4) Game test:
                  put a tree line on grass, snow, sand, road and on a ground-only map: 5 trees of the table types
                  stand, no Resource not found in game.log; on shallow water or mud: tree_attach with a working seat.
                  Records: E:/arsenal-tmp/wave23/treematch.records.md.
            N-215 RESULT 00:56 2026-12-05 Buy Officers bell, owner: "Add to the all mission script one done a
                  dong song sound effect and a text popup to all players at 10 minutes and 40 minutes for them to "Buy
                  Officers"". DONE [T]: _robz_all_missions.inc holds robz_all_buy_officers_10 (600 s)
                  and _40 (2400 s) in (mod "mp" ...): sound push/ring (base alarm gong, no bell file exists)
                  twice 1 s apart + objective_progress text key mp/scene/robz_all_buy_officers "Buy Officers"
                  (dlg_mp/mod/mp/scene.inc), hidden after 20 s. Triggers run on every PC (eScene.cpp:487),
                  fixed delays, local sound and text only: no desync [V code].
                  OPEN: (1) Game test, 2 PCs, battle_zones + combat: both hear and see it at 10:00 and 40:00,
                  no out of sync, no Local string not found. (2) Gong loud enough (folder volume 0.5)?
                  (3) Frontline and captureflag count their preparation time in the 10 minutes. (4) The text box
                  shares its place with the combat no units countdown.
                  Records: E:/arsenal-tmp/wave23/officerbell.records.md.
            N-214 RESULT 01:01 2026-12-05 Auto smoke 20 mm floor + vehicle auto smoke, owner:
                  "Build the auto smoke out based on plan."
                  DONE [T]: (1) soldiers deploy on a blast only above 0.099 (20 mm HE floor 0.1); canister rings
                  no longer. (2) Near miss zone NOT built: no safe data path (grass rebuild, unguarded blast_hit
                  handlers, stats per strike), enemy only impossible. (3) Vehicles with launchers: robz_asv define
                  in the 4 launcher defines + robz_asv.inc (block vehicle, last include): pierce (not bullets),
                  shell hit by class (20 / 50 / 75 mm [E]), HEAT, blast above 3.6 / 5.135 / 12.4; 20 s cooldown;
                  button auto_smoke_vehicle ON/OFF at cell 2 2. BALANCE.md 0zzzzu.
                  OPEN: (1) Pictures auto_smoke_vehicle_00..03.tga owed. (2) np_sdkfz234 and m4a2_76w carry a
                  launcher define in tank.inc and new/tank_sounds.inc: one launch may spend two charges (old).
                  (3) Game test: see records. (4) Thresholds [E] for the owner to tune.
                  Records: E:/arsenal-tmp/wave23/autosmoke2.records.md.
            N-218 RESULT 01:05 2026-12-05 vehicle auto smoke button picture (N-214 open item 1:
                  pictures auto_smoke_vehicle_00..03.tga owed), owner: "Build the auto smoke out based on plan."
                  DONE [T]: auto_smoke_vehicle_00..03.tga in resource/interface/scene/panel_control =
                  smoke_launcher_00..03 (the manual launcher button, picture name of smoke_launcher.set) plus the
                  same amber "A" disc as auto_throw_smoke_mass (N-210): same drawing code, centre 9.0,34.4 radius
                  6.4, same state rules (hover brighter + glow, disabled grey at half strength). Each file keeps
                  its base layout: 44x44 32 bit TGA type 10 RLE, descriptor 8, TGA 2.0 extension area and footer
                  (offset moved). Badge pixels match the soldier button in states 0-2 (max 1 step).
                  Sheet: C:/dev/as64/src/plan/reports/robz-img/auto_smoke_vehicle_icon_sheet.png.
                  Scripts: E:/arsenal-tmp/wave23/asvicon.
                  OPEN: game check, the button shows the picture in all 4 states.
            N-216 RESULT 01:09 2026-12-05 tree line sniper seat, owner: "you can add the bones and ladder.
                  Its simple. Just infer from the one the script already uses". DONE [T]: the 10 robz_tree_<type>
                  copies (job treematch) each got robz_tree_<type>.mdl = original model + bones 1, door01,
                  node_ladder_bottom, node_ladder_top + Volume attach01 (tree_attach pattern, scaled per tree from
                  its bole/crown volumes and mesh height), and the attach01, placer and ladder boarder blocks of
                  tree_attach.def. Mesh and stir.anm by relative path to the original folder; the .mtl files copied
                  (engine reads a mesh material from the mdl folder, eMeshPart.cpp:152). Seat heights: BALANCE.md
                  0zzzzt. Checks: own verify PASS, treematch verify PASS, sdllint/defcheck/binhdr no new finding.
                  Records: E:/arsenal-tmp/wave23/treeseat.records.md.
                  OPEN: game check (sniper climbs and sits on each type, tree falls with a man in it); no ladder
                  mesh added (if tree_attach.ply draws one, the copies lack it [I]); palm1_a seat low: 2.0 m
                  (its fronds hang to 2.5 m).
            N-217 RESULT 01:20 2026-12-05 historical vehicle smoke launchers, owner: "do deep research into what
                  vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup.
                  Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke
                  launchers. Add bones as needed". DONE and WIRED [T]: launcher scale (real <= 30 m 1 to 1; to 110 m
                  30 + (r - 30) / 3; above 56.7 + (r - 110) / 5; never above the army light mortar): cups 45 [E] -> 35
                  m, NVW 40 [E] -> 33, 4-inch 35 [E] -> 32, 2-inch / M3 110 -> 57, Type 99 280 -> 91, rear drops 0.
                  New robz_smoke_launchers.inc (15 patterns + none, 118 fit blocks, included after vehicle.inc) and 30
                  fx robz_smoke_launch_*.def; 59 old calls in tank.inc / tank_sounds*.inc commented out (doubled
                  sdkfz234_ger2, m4a4_tulip, m4a2_76w and dead np_sdkfz234 gone); the 4 old defines RETIRED. 115 defs
                  fitted (68 had one): German rack / cups / StuG cups / NVW by date, Turan bins, Italian box, T-34-85
                  MDSh trail, Matilda and Daimler 4-inch, British 2-inch, US M3, Japanese Type 99. Removed: Zrinyi
                  I/II, M26 / M26E4. No bones needed (turret, body, existing side bones). Notes:
                  notes/robz-smoke-launchers.md; BALANCE.md 0zzzzv. OPEN: (1) game checks (notes section 6). (2)
                  Japanese range 280 real and 2 candles a tank [my pick]. (3) rear emitters left out (one button). (4)
                  Panther A keeps its cup meshes but gets the NVW. (5) ranges assume g 9.81, no drag: measure.
                  Records: E:/arsenal-tmp/wave23/launchers.records.md.
            N-211 RESULT 01:23 2026-12-05 own fire, owner: "Some units can shoot themselves like the dodge 37mm truck.
                  How would you fix this?" then "I think it can also hit like attached machine guns. Build the
                  checker and fix". Checker tools/selffire built (test PASS). Places hitting own men or props 313 ->
                  303. FIXED [T]: rear MG aim bone faced forward through its own rear gunner on 10 half-tracks
                  (np_sdkfz251_1, _late, _late_single, _4, _hun, _10, _9, _16, np_sdkfz250_1, _10): turned to the rear
                  by def bone lines, 251 elevation limits mirrored -15 10 [E]; np_bm31 elevation 0..48 -> 10..48 [H].
                  OPEN: (1) Dodge 37 mm not reproduced (bore clear, muzzle 0.3 m from the cab heads): check in game
                  with v_bulletPath; HE blast close by is the other suspect. (2) Riders on tanks in the turret path,
                  270 places: needs an AI hold-fire rule, not limits. (3) 25 gun and mortar crews: pose names not
                  resolved by the tool. (4) Dodge Vickers K names foresight5, missing in the model (cannot aim).
                  (5) game checks of all fixes. Notes: BALANCE.md 0zzzzr. Records:
                  E:/arsenal-tmp/wave23/selffire.records.md.
            N-211 FOLLOW-UP 02:10 2026-12-05 owner: "I think the dodge was hitting the attached machine gun", then
                  "It's probably the dispersion of the shell at max range. For the dodge".
                  Engine: a {LinkBone} weapon place spawns its gun as a separate entity (eWeaponPlace.cpp:319-334),
                  not the bullet owner, so other weapons hit it. Dodge: the 37 mm muzzle sits inside the Vickers K at
                  traverse 5..35 toward it and 2+ deg down (hit at 0 m). FIXED [T]: dodgewc55 gun_rot -10 15 -> -1 15
                  [H]/[E]. Spread: 37 mm worst cone 0.89 deg, reaches no one (not the cause). Withdrawn: Vickers K
                  foresight5 (it aims from its gun model). OPEN: (1) game check: 37 mm fired at full depression toward
                  the Vickers K side, before and after, with v_bulletPath. (2) other linked guns hit by own weapons:
                  ju-52 (mg34 on mgun2), lcvp (the two Brownings hit each other), list only. (3) 25 linked-gun places
                  now checked hit own men (MG stands, IS-2 / ISU-152 DShK riders, bt5, pzkpfw38t_aufk), list in
                  selffire2.records.md. (4) the spread cone reaches own men where the line does not on 12 units (KV-1S,
                  KV-2, KV-85, Grant, M4A4 75 mm, Panther smoke, Black Prince), list only. (5) gunaxis flags linked
                  guns GA_NO_AIM_BONE wrongly.
            N-223 RESULT 01:24 2026-12-05 Buy Officers clock (N-215 open item 3), owner: "Prep time only
                  matters if it pauses the unit buy list. Frontlines does not but the lobby settings for others
                  does." NO CHANGE NEEDED [V code]: the lobby Preparation time (battle_zones 0-180 s, default 20;
                  combat advanced 0-60 s, default 15) holds the whole game at its first update on every PC
                  (mp_gamecompetitive.cpp:248-261, mp_service_gameclient.cpp:172-180): no game time, no trigger
                  check, no buying, bots wait (eBotExports.cpp:48). The triggers delay on game time
                  (eQuantExecutor.cpp:72-82, eQuantControl.cpp:238-243, eScene.cpp:757-760), so 600 s / 2400 s
                  already count from when buying opens. Frontline (no such setting, 180 s phase is game time with
                  buying open) runs from the start, as wanted. No trigger-readable signal exists and none is needed:
                  no fallback, no alert. Only the comment in _robz_all_missions.inc changed.
                  OPEN: game check: battle_zones with Preparation time 180, bell at 10:00 after the countdown ends.
                  Records: E:/arsenal-tmp/wave23/officerclock.records.md.
            N-225 RESULT 01:35 2026-12-05 right-hand map name size (Set 166, N-188a), owner: "change it".
                  Size = Assault Zones (battle_zones) lobby limit, read fresh (map.info, no battle_zones.info) [V].
                  DONE (mod/multi.inc, green kept, comment above each key): 4v4_melting_pot 4v4 -> 5v5 (10),
                  6v6_russian_summer_3 6v6 -> 7v7 (14), 6v6_sainte_mere_eglise_2 6v6 -> 8v8 (16). One language,
                  one key per folder; stray map-folder mission.lng copies do not carry these names.
                  CONVENTION: green = equals the limit (119), red = below (82). LISTED, not changed: 82 red below,
                  7 green below (4v4_burnt, 5v5_astrakhan, 5v5_astrakhan_remixed, 4v4_kurchatov,
                  5v5_frozenriver_winterwar, 5v5_suburb_remixed, 6v6_rhein); 5 vanilla 8x8 names fit battle_zones_8x8.
                  Owner to say: fix only the 7 green ones (my pick) or all 89? Game check: lobby list [T].
                  Records: E:/arsenal-tmp/wave23/sizemark.records.md.
                  FOLLOW-UP 01:39, owner: "Fix the 7": green right-hand sizes set to the bz limit, green kept:
                  4v4_burnt 2v2 -> 4v4, 5v5_astrakhan 2v2 -> 5v5, 5v5_astrakhan_remixed 2v2 -> 5v5, 4v4_kurchatov
                  2v2 -> 4v4, 5v5_frozenriver_winterwar 3v3 -> 5v5, 5v5_suburb_remixed 3v3 -> 5v5, 6v6_rhein 4v4 ->
                  6v6. The 82 red marks stay. Game check: lobby list [T].
            N-219 RESULT 01:39 2026-12-05 ammunition fire rework, owner: "do the ammunition reload rework if it
                  still needs done" (plan of the answer to "Plan a rework of the ammo load system then based on what
                  you stated in 162 - 1. Extrapolate based on loads of various tanks causing more risk."). Was NOT
                  built: 3ba79edd9 / b703e44d3 / e45b6ee6c / fc1b3c84f / a9dfa831e built the load figure, gate, blast
                  steps and slow cook-off it rests on; every ammunition fire over the gate still ran the old
                  sequences (explosion in nearly every branch). BUILT [T]: one roll per ammunition fire
                  (safety_fire.inc robz_af_start), from the zone rule and from the old small-round / spall line
                  (pre_explosion / pre_cookoff_call route there when the gate is open); chance by the blast step of the
                  load aboard: s1 0.10, s2 0.15, s3 0.20, s4 0.25, s5 0.30, s6 0.35, s7 0.40 [E]; trucks and crates
                  always. Outcome tag af_det / af_burn. Detonation 10 to 90 s later (crew bails first), blast of the
                  step aboard then, turret thrown. Burn-out: fast cook-off at the hatches without explosion paths,
                  burnt hull at 11 s (turret on), slow tail at 250 s; vehicle.inc explosion (body renamed
                  robz_nx_explosion) does nothing on such a wreck. fb_e instant detonation 0.3 gone. Generator
                  column "det p" in robz-vehicle-load-gates.md (check ok, no def changed). 4 alerts robz_af_*.
                  OPEN: (1) OWNER: plan point 4, direct rack hit by a burster shell or HEAT jet doubles the chance
                  (cap 0.8): not built, my pick yes. (2) game checks: Pz IV H, T-34/85, Sherman, KV-2 x 20 ammo fires
                  each (expect about 0.25 / 0.25 / 0.25 / 0.35 detonations), half-empty tank, crew bails before the
                  blast, burnt hull keeps turret, slow tail at 250 s, MP sync. (3) _xx wreck skeleton on every tank.
                  BALANCE.md 0zzzzw. Records: E:/arsenal-tmp/wave23/ammorework.records.md.
                  FOLLOW-UP 02:00 2026-12-05 (job ammorework2), owner on open point (1): "Yes double it". BUILT [T]:
                  a pierce into an ammunition zone by a burster shell (pattern tags aphe*, ap / apbc / apc / apcbc
                  without a *_no_filler tag, fg) or a HEAT jet (heat_shell, cumulative, heat_*) tags af_rack
                  (safety_fire.inc robz_af_rack_mark); robz_af_roll then doubles the chance, cap 0.8: s1 0.20 .. s7
                  0.80, no step 0.50 [E]. Trucks, crates 1; solid shot, APCR / APDS, 20 mm, spall, the old small-round
                  line, engine fires: plain chance. Alert robz_af_rack_round_unknown. Generator column "rack p".
                  OPEN: (4) gap [I]: small solid AP without a no_filler tag (bullet40.eng.ap, bullet37.us.ap) counts
                  as bursting; (5) game check: direct HEAT / APHE hit on the rack of a Pz IV H x 20 (expect about
                  0.5), and an APCR hit (plain 0.25). (6) loadgate --check now fails on 3 files changed by other jobs
                  (turan1.def, turan1_44.def, robz_cookoff_gen.inc: not regenerated here, only the notes table).
            N-224 RESULT 01:39 2026-12-05 bleeding for the rounds with no damage roll (job bleedrows), owner:
                  "these are generally already lethal but they can get bleeding".
                  (Asked: add damage rows for the shotgun and the AT rifles?)
                  WHY [V code]: human.inc process_bullet_hit bleeds only inside the class rows (stuff <class
                  tag>); a round with no class tag gets the engine pierce only, so nothing called "bleeding" or
                  "bleed_minor". No script condition reads the damage after the pierce (bullet_hit value = hit
                  material, eBullet.cpp:818).
                  DONE: one step at the end of process_bullet_hit, man alive after the hit, any volume, one roll
                  per hit: ptr20 / ptr (all AT rifle rounds: ptr.ammo, ptr_fg.ammo) major 0.3 as hmgun; shotgun
                  (m12_shotgun) 0.15 as rifle; stab (bayonet melee, durability_melee.ammo) 0.15 as rifle; beam
                  (beam rifle) 0.05 as pistol; else minor. No damage row, no foot damage, damage unchanged.
                  Tags only, no flag (93 flag names). Alert robz_bleed_noroll_has_class (round also carries a
                  class tag, bleeding rolls twice).
                  OPEN: chances are [E] (owner to confirm); beam rifle hits are 20 HP at most and may fall under
                  10 at range (minor still starts) [I]; the bayonet does 5000 HP, a survivor is near impossible;
                  the alert costs up to 23 tag tests, only on hits by these rounds (over the one-test rule).
                  [T] nothing run in the game. Game test: PTRS and M12 hits on a player man who lives (far
                  range): bleeding report, robz_bleed lines in game.log, no ROBZ-ALERT. BALANCE 0zzzzz.
                  Records: E:/arsenal-tmp/wave23/bleedrows.records.md.
            N-222 RESULT 01:44 2026-12-05 axis minor held items (job axisfix2), owner: "Fix the Axis minor guns"
                  (after "check the ap/heat shell performance values vs real adjusted to scale for all axis minors
                  weapons. See if they have any bugs." and "Adjust all the axis minors problems you found").
                  DONE [T]: Resita + elite AP 1030 m/s, AP 175/160/142/126/112, APCR 195/170/144/121/102 at 1030;
                  40 mm 41.M 812 m/s 63/52/43/35/29, 42.M 800 m/s 62/51/42/34/28; Hungarian 40 mm APCR out (gun
                  blocks, turan1 + turan1_44 loads, special crate row); 41.M vet APCR block out, AP gravity 2.72
                  (worst roll top 312 -> 199.4 m); 43.M + vet AP 770 m/s; 20 mm Breda / Scotti 36/23/13/8/5 (4
                  files); unused 75/27, 75/32, 75/34 corrected and kept; resupply_generic.inc 13 bad rows fixed or
                  out. Gravity refits keep each 45 deg range. ZiS-3 not split (same rounds both sides).
                  OPEN: (1) OWNER: Turan I loads lose 5 APCR: refill as 5 AP? my pick no. (2) ZiS-3 BR-350 /
                  BR-354P curves (Soviet side). (3) 75/18, 75/32, 75/34 flat-gun worst rolls above the ceiling.
                  (4) game: Resita, Turan I / Toldi IIa, Zrinyi, Turan II vet, Breda / Scotti fire AP at 50-200 m
                  and hit; Turan I has no APCR button; Resita refills from the axis minor art crate.
                  BALANCE.md 0zzzzy. Records: E:/arsenal-tmp/wave23/axisfix2.records.md.
                  FOLLOW-UP 01:59, owner: "Set the veteran range to the standard veteran bonus" (answer to open item 4).
                  Bonus rule [V resolver, 50 vet / base pairs]: direct guns: aimed range +10 m (AP and HE), same
                  speed and gravity, so the same 45 deg range (75mm_pak40 200 / HE 180 -> 210 / 190, 76mm_zis3 190
                  -> 200, 85mm_52k 210 -> 220; guns at 250 stay 250; barrage files no bonus). DONE [T]:
                  75mm_41m_vet AP range 200, gravity 2.72 -> 1.44 (45 deg 14320 m = base); HE range 200 -> 190,
                  gravity 10 -> 6.23268 (3309 m = base). 2.72 ceiling fit undone: worst roll top 322.5 m, above
                  the 204.8 m ceiling (left as is; base 75mm_41m at the same gravity tops 43.6 m, the vet file
                  uses range_medium / accuracy_medium [I cause]). Records: E:/arsenal-tmp/wave23/axisfix3.
            N-220 RESULT 01:46 2026-12-05 price model changes (job pricemodel), owner: "Do the price model
                  changes. Also give me a table of the current updated model." (after "the radioman for devils uses the
                  60mm price for the radio", "Japan also had sequence pricing discounts on its regular infantry", the
                  specialists rule, and "yes adjust to the calculator if not specialists").
                  DONE [T]: price_model.inc + tools/pricecalc (rules, model, calc): 6 hand priced classes by card name
                  (153 cards untouched); radio priced by the calibre called ({call_in_breed} devils radio = 60 mm, MP
                  20); 20 anchors (one rifle squad per army / year at its hand price, factor 0.86 - 1.36); 15 % step
                  cap [E] = review list; panzerfaust per piece; spade 8 -> 2.5 [E]; transport add-on includes its
                  driver (4 cards); para drop 50 flat -> 20 % of the members [E]; ger2 stormtroopers in the 0.8 elite
                  class [I]. Japan 1942-43 rifle sequences 160/144/144/128/112 (8 new cards + desc texts), 44-45
                  163/147/147/130/114. 443 cards moved to the calculator price (113 over 15 %), pricecheck OK (769).
                  Big moves: rus 41-42 x1.36 (riflemans_41 90 -> 123), ger2 -16.7 %, eng -10.9 %, devils 256 / 247.
                  OPEN: (1) OWNER: keep the anchors at the pre-priceimpl hand prices (rus 41-42 up a third)? my
                  pick yes, review the 113 list. (2) plan step 7 price vs effect check not built. (3) game: buy
                  panels per army, Japan 42-43 sequence cycles, devils 256, game.log clean. Notes:
                  robz-price-model-current.md, robz-price-model-moves.md, robz-price-rule.md.
                  BALANCE.md 0zzzzx. Records: E:/arsenal-tmp/wave23/pricemodel.records.md.
            N-221 RESULT 01:47 2026-12-05 maps repainted, owner: "Repaint the maps" (after "does using the fx help
                  if its just ground?"). DONE [T]: per-cell material = map.net MAP1 table + 1 byte per cell
                  (eHeightmap.cpp:96-230) [V code]; writer round trip byte-identical on all 186 mod maps [V data].
                  Material read from the texture over each cell by the editor Texture Fill rule (eLE_Terrain.cpp,
                  textures.set; 96-99.7% agreement on painted maps). 26 of the 29 ground-only maps rewritten: only
                  ground cells whose texture says grass, sand or snow; types, heights, roads, water kept. Burnt x2
                  and Stalingrad tractor factory unchanged (dirt textures). Speed and pathing unchanged (speed reads
                  the type byte, eChassis.cpp:151) [V code]. Tree line now gives palms on the desert maps, snow firs
                  on the winter maps. Side effects: step sounds, impact FX, sand/snow physics, lying jam on sand
                  0.0045 / snow 0.0055 (mod rule, lobby option). Undo: E:/arsenal-tmp/wave23/repaint/orig.
                  OPEN: (1) more mostly-ground maps under the 95% line (gazala, advance2, arad x2, spaetburgunder):
                  same repaint? (2) grass still gives conifers (census). (3) rock/ice/road textures left ground.
                  (4) Game test: load each map (no unknown terrain_fx), sand/snow steps and FX, palms on desert,
                  2-PC MP no out of sync. All players need the same repacked paks.
                  Records: E:/arsenal-tmp/wave23/repaint.records.md.
                  FOLLOW-UP 01:56: open item (1) answered "Yes do the five other maps": 1v1_gazala (sand 1328300,
                  grass 76509 cells), 2v2_advance2 (grass 785784), 2v2_arad and 2v2_arad-somme (grass 1152892
                  each), 2v2_spaetburgunder (grass 861017) repainted by the same rule, checks, undo copies and
                  read-back. Tree line: palms on gazala sand, fir/pine_small/fir_small on the grass. Same side
                  effects and game checks as above. Records: E:/arsenal-tmp/wave23/repaint.records.md section 10.
            N-226 RESULT 02:03 2026-12-05 action texts (job actiontexts), owner: "Are all the actions have proper
                  descriptions now?" then "And are localized". DONE [T]: bar hint = actionbar/<button key>
                  (+ /req /action /usage), key = the {button} value, else the file name (eAction.cpp:346-351,
                  eGC_PanelCommand.cpp:186-223) [V code]. Every visible button has a localized name; none
                  hardcoded. The "missing" ones of the first check were file names, not keys (barbwire = trench_long,
                  hedgehog = trench_deep, *_actual = barbwire / hedgehog, commander_hatch = hatch). Written in
                  mod actionbar.inc: scrape (Shovel Scrape, own text), trench_low, smoke_launcher, tree_line, both
                  hedgehogs, auto smoke soldier and vehicle, browse_useitem usage; mod names re-cased; base copy of
                  browse_useitem taken out (was defined twice). Auto smoke messages moved to component/robz_* keys
                  (damage_report reads a key, ui_damage_report.cpp:168). English only: a non-English game shows
                  English (one table, mod file replaces the base #dlg_ingame.lng).
                  OPEN: (1) OWNER: delete the dead trench_deep entry of right_useitem.set (blank Button slot on the
                  fortification page)? my pick yes. (2) OWNER: English only, translations as a language patch mod?
                  my pick yes. (3) OWNER: launcher messages (95 texts, robz_smoke_launchers.inc) to keys after the
                  launcher job? my pick yes. (4) game: hover every button, auto smoke messages, game.log clean.
                  Records: E:/arsenal-tmp/wave23/actiontexts.records.md.
                  FOLLOW-UP 03:14 2026-12-05 owner "Yes" to (1) and (3): dead entry removed, launcher messages on keys
                  (job fortbtn, N-233).
            N-227 RESULT 02:07 2026-12-05 price model anchors dropped (job noanchor), owner: "No drop the an
                  hors. It all comes from the formula and a few set specialist price". DONE [T]: the 20 {anchor}
                  rows are out of price_model.inc and tools/pricecalc (rules.js, model.js, calc.js, pricecalc.js,
                  rules/robz.rules.inc; an {anchor} block now gives RULES_ / MODEL_ANCHOR_DROPPED). 451 of 532
                  calculator priced cards repriced to the formula ("2026-12-05 was cost(N) (noanchor ...)"); 153
                  hand priced cards, radios by calibre, devils 60 mm radio unchanged. Japan 42-43 sequence
                  163/147/147/131/114, 44-45 168/151/151/135/118. Anchor shift by army / year -26.6 % (rus 41-42)
                  to +16.4 % (eng 42-45), all -1.0 %. Against the hand prices before 2026-12-04: 221 of 494 over
                  15 % (63 up, 158 down), total -5.3 %. pricecheck --sync / --check OK (769); pricecalc test PASS.
                  OPEN: (1) OWNER: single AT launcher / AT rifle cards 50 - 68 % under their old hand prices: hand
                  price them? my pick no for now, check in game. (2) game: buy panels per army, Japan 42-43
                  sequence cycles, devils 255, game.log clean. Notes: robz-price-model-current.md, -moves.md,
                  robz-price-rule.md. BALANCE.md 0zzzzza. Records: E:/arsenal-tmp/wave23/noanchor.records.md.
            N-228 RESULT 02:11 2026-12-05 veteran and elite gun bonuses (job vetbonus), owner: "veteran and
                  elite artillery get zeroing bonuses and veteran and elite cannons get stealth bonuses. Make
                  sure those are all applied". DONE [T]: zeroing standard = {ZeroingAccuracy 1 1 0.9 0.85 0.75
                  0.7 0.65 0.65 0.65 0.6} (gun/.presets zeroing_us_vet, t4_20cm_elite.weapon:26, vet = elite);
                  stealth standard = vision_cannon_<size>_vet x0.90 / _elite x0.80. Zeroing: 17 units with an
                  artillery mode, 6 had it, 11 fixed in 10 weapon files (pdr25_vet, m149_vet, pm_38_vet,
                  sgrw_42_vet, sgrw_34_vet, bm_37_guard, arty modes of flak36a_vet, zis3_guard, su76_guard,
                  elite_resita, isu152_guard). Stealth: all 10 towed vet / guard / elite cannons had it. Guard =
                  vet tier. Range unchanged. 75mm_41m_vet not touched (tank gun, no bonus due).
                  OPEN: (1) OWNER: keep the zeroing bonus on the indirect modes of dual-role guns? my pick yes.
                  (2) OWNER: stealth for SP / tank vet guns (needs new vehicle vision terms)? my pick no.
                  (3) game: game.log clean for the 10 files; 10+ shots at one target tighten by shot 10; mortars
                  now tighten; max range unchanged; 2-PC MP no out of sync.
                  Notes: robz-vetaudit.md (last section). BALANCE.md 0zzzzzb.
                  Records: E:/arsenal-tmp/wave23/vetbonus.records.md.
            N-229 CLOSED 2026-12-05, UNDONE. Owner: "No undo that. Keep the direct fire guns on the scale they
            were on. Just note this for future theory." Gun files restored; rule kept in
            notes/robz-direct-gravity.md as theory only; nothing to test. The result below is the record.
            N-229 RESULT 02:33 2026-12-05 direct-fire gun gravity (job directgrav), owner: "Direct fire
                  guns should use the scaled max range where 250 equals 2km vs their actual full range scaled to
                  determine the amount of gravity needed. Only exception is there should be a cap like things like
                  the brumbar had so things can't hill camp". DONE [T]: 194 gun files of the rangescale groups
                  direct_hv (136) and direct_lowvel (58), 1191 lines appended (default {gravity} plus {parameters
                  "tag" {gravity}} per round speed, 31 of them for preset-set blocks in 14 vet / elite files):
                  gravity = speed^2 / (9.82 x R45), R45 = real max range x 0.125; capped at 1466 m = the Brummbar 45
                  deg range before (150mm_stuh43 speed 240 gravity 4; no explicit cap exists) on 84 files; raised on
                  17 files so the aimed range needs no more than the lowest elevation limit minus 1 deg; 93 on the
                  rule. Real ranges: 149 [H], 6 [I] twin guns, 39 [E] ((v / v ref)^1.5 from a sourced gun). Aimed
                  ranges, aa_autocannon (25), 125mm_ampulomet, 290mm_mortar and indirect modes unchanged. 75mm_41m
                  and 75mm_41m_vet included. rangescale check counts unchanged (535 ok, 61 exception, 4 off, 3
                  noreal); tools/rangescale/lib.js reads the nearest scale block per ammo (test 137 PASS).
                  OPEN: (1) OWNER: the cap = the old Brummbar 45 deg range, 1466 m (11.7 km real)? my pick yes. (2)
                  OWNER: AA guns and autocannons (aa_autocannon) under the same rule? my pick leave out. (3) OWNER:
                  keep the elevation floor (17 guns, mostly published ranges that look like effective ranges: 2-pdr,
                  PaK 38, 25 mm, QF 3-inch)? my pick keep. (4) game: shot drop at the aimed range for a low velocity
                  gun (Brummbar, KwK 37) and a high velocity gun (Pak 40, Flak 36): hits land, arc top 5 to 8 m;
                  reach from a 20 m hill (Pak 40 aimed at 200 m lands near 320 m, was 1400 m); elevation floor guns
                  still fire at their aimed range; AI duels do not hit near cover more; game.log clean.
                  Notes: robz-direct-gravity.md, robz-weapon-scales.md (last bullet). BALANCE.md 0zzzzzc.
                  Records: E:/arsenal-tmp/wave23/directgrav.records.md.
            N-230 RESULT 02:51 2026-12-05 ground painting of the MP maps (job paintaudit), owner: "Read through
                  the multiplayer maps to make sure they are painted right including under road stamps and bridge
                  entities. Remove any swamp. Gazala was done previously manually and had no pass added to help
                  with pathing. You don't add no pass but it's fx may need adjust and don't remove any of it".
                  DONE [T]: 205 of 207 map.net written (5v5_narva needed nothing, "test" not written), 76,403,888
                  material bytes: texture fill 65.2M (ground -> grass 40.1M, -> snow 10.5M, -> sand 5.5M, -> road
                  4.2M), under 115,650 road stamps 11.0M (road / country_road), 230 bridge decks on 81 maps 80,272
                  (bridge / bridge_wood; engine: a unit on a deck reads the cell under it, GetGroundType
                  game/eTerritoryTypes.cpp:267-280), shallow_water on dry land 69,627. Swamp gone: 15,349 swamp
                  material cells (hochgebirge) and 15,512 swamp type cells on 12 maps -> normal type. No-pass
                  2,254,266 before = after, same cells; the 31 repainted maps lost none; Gazala 71,774 = 71,774,
                  its fx on the block unchanged but 20 cells under a road stamp (sand -> country_road). Heights,
                  other types, other sections byte identical. Undo: E:/arsenal-tmp/wave23/paintaudit/orig.
                  OPEN: (1) OWNER: water type cells under bridge decks (15,549): keep water? my pick keep. (2) OWNER:
                  snow on winter textures and under winter stamps (12.0M): keep snow? my pick keep. (3) OWNER:
                  ground on fields (33.6M) and rock / ice (1.5M) textures: keep ground? my pick keep. (4) OWNER:
                  blended cells (9.1M) and road paint with no road texture or stamp (6.0M): keep? my pick keep.
                  (5) OWNER: hochgebirge marsh (100 x 85 m) now open ground / grass: fine as is? my pick yes.
                  (6) game: dust / track fx on roads, country roads, bridges; former swamp places (hochgebirge,
                  rice pond, heilshoop bank) cross with no deaths; Gazala pathing unchanged; game.log clean; all
                  players need the same packed build. Notes: robz-map-painting.md. BALANCE.md 0zzzzzd.
                  Records: E:/arsenal-tmp/wave23/paintaudit.records.md.
            N-231 RESULT 02:58 2026-12-05 machine gun ammunition resupply capped (job mgsupply), owner: "Adjust mg
                  ammo resupplies to 250 max". DONE [T]: resource/properties/resupply_generic.inc, the only resupply
                  table of the mod (trucks, ammo halftracks, Kangaroo, big and small boxes, crate8, para box). Row
                  = {item <ammo> <count> {max M}}: count per resupply period, max = total topped up to (soldier:
                  min(max, kit count); vehicle main gun: min(max, def stock); hull / coaxial MG: max itself;
                  eSupplyZoneExtender.cpp 364-432, 507-542 [V code]). Both capped at 250: no count was over 250
                  (largest 120); 124 max values 288 - 2900 -> 250, each line with a dated comment and the old max;
                  107 MG rows already at or under 250 unchanged. MG = light, general purpose, tripod, vehicle and
                  heavy MGs (12.7 to 15 mm: hmgun, dshk_belt, 13x96, bullet15), plus BAR and Johnson; calibre rows
                  8x56 / 8x59 counted as MG (8x56 also the FEG 35M rifle round). Rifle, SMG, pistol, stg, fg42, ptr,
                  20 mm and up untouched. Numbers in a table only: no script, no alert. Starting loads unchanged.
                  OPEN: (1) OWNER: the cap also holds vehicle hull and coaxial MGs to 250 per ammunition type (a
                  truck used to top them up to 1000 - 2900; M3 / M2 halftracks, SdKfz 251/1, Kangaroo start with
                  500 - 5000): keep it for vehicles too? my pick yes, as asked. (2) game: MG34 gunner at a box
                  stops at his kit count (max 250); Pz IV hull MG at truck_ammo_ger_art stops at 250; M4 .50 at
                  an M3 halftrack stops at 250 hmgun ap; Hungarian tank at truck_ammo_axm_art stops at 250 8x56;
                  game.log clean. Notes: robz-resupply.md (new). BALANCE.md 0zzzzze.
                  Records: E:/arsenal-tmp/wave23/mgsupply.records.md.
            N-233 RESULT 03:14 2026-12-05 blank fortification button, launcher messages (job fortbtn), owner: "why is
                  this dead, I thought we made this button from the gear key?" and "Yes". DONE [T]: (A) the blank cell
                  was the entry trench_deep of set/panel_control/right_useitem.set, from the imported mod (git "Start
                  (part 20/28)"); no trench_deep.set in any commit or in the base paks, the base item page never had
                  it. The mod authors made the deep foxhole from the base hedgehog action (hedgehog.set, button
                  trench_deep, entity eg -> dummy.inc trench_sit_2) as the long trench from barbwire.set (key
                  trench_long); spawner_trench_deep.def / _long.def are unused leftovers of that. The gear button is
                  the tab button gc_cp_browse_useitem (right_main.set 1 1; base picture cp_use = gears, replaced by
                  the fortification picture in N-208, hover "Fortifications And Items"); it works and lost nothing.
                  N-208 only reordered the page and carried the dead entry along. So a true dead duplicate of Deep
                  Foxhole: removed (dated comment in its place). uilint: PANEL_ITEM_UNKNOWN 1 -> 0 (21
                  WARN_ACTION_SET_MP_MISMATCH, same). (B) robz_smoke_launchers.inc: 152 damage_report lines ->
                  component/robz_sl_* (94 keys, texts unchanged, localization/dlg_ingame/mod/component.inc), the
                  no-auto-smoke line -> existing component/robz_asv_no_launcher; each line with a dated comment and
                  the old text. Only text-for-key swaps: no new alert. lnglint 0 -> 0; all 95 keys found once. OPEN:
                  (1) game: soldier selected, fortification tab: no empty cell, Deep Foxhole present and digs;
                  game.log no warning for right_useitem. (2) game: fire each launcher kind (cups, rear rack, bomb
                  thrower, candle, canister, empty, reloading, no launcher vehicle): same texts as before, no raw
                  "component/robz_sl_..." on screen. (3) unused spawner_trench_deep.def / spawner_trench_long.def left
                  as they are (data only, harmless). Records: E:/arsenal-tmp/wave23/fortbtn.records.md.
            N-232 RESULT 03:15 2026-12-05 gun hit volumes (job cannonvol), owner: "Also check that all cannons
                  have proper volume placement so that they die consistently". DONE [T]: 138 defs (121 cannon, 17
                  mortars; wrecks and MG stands left out) read with their models: volumes, tags, components,
                  rays from five sides. Rule: a gun dies by an HE blast that breaks a volume tagged body or turret
                  (quiet wreck for small guns), by a crash on body, or the body part breaking; AP on wheels and
                  legs does nothing, on gun breaks the gun, on anything else rolls crew deaths. Fixed: kill tags
                  on 9 defs (20mm_breda_1935 could not be wrecked at all; 2cm_flak38 x2, 2cm_flakvierling38 x2,
                  np_ml20, raketenwerfer, skoda_75mm_gebirgskanone, swg41); cannon.inc AP skip list: tag wheel
                  (89 guns) and 17 leg / outrigger / cart wheel names. No thickness changed, no BALANCE topic.
                  Listed: np_52k x3 zero-width body, 37mm_flak_36 x2 empty turret1 / turret2, solothurn_hun body
                  inside the gun box, 27 barrel volumes under 60 % of the barrel, cosmetic rows.
                  OPEN: (1) DONE 2026-12-05 owner "Yes fix solothurn", gun volume tagged body [T];
                  was: OWNER: solothurn_hun: also tag its gun volume body so a blast can wreck it (now the
                  gun only breaks)? my pick yes. (2) OWNER: a model job (after the launcher and self-fire jobs
                  are done with .mdl files) to rebuild the bad volumes: np_52k body, 37mm_flak_36 turret1 and
                  turret2, solothurn body, short barrel volumes? my pick yes. (3) game: HE beside the changed
                  guns from front, side, rear: quiet wreck, no explosion; AP through wheelleft / wheelright and
                  the fix 3 legs: no smoke, no crew deaths; AP through shield / carriage still kills crew; tank
                  ram on the flakvierling wrecks it; game.log clean; all players on the same build.
                  Notes: robz-gun-damage-volumes.md (new). Records: E:/arsenal-tmp/wave23/cannonvol.records.md.
            N-234 RESULT 03:18 2026-12-05 special rounds and smoke in resupply (job specialcrate), owner: "All
                  heat/apcr/hvap/smoke/incendiary are localized to special crates only for resupply correct?" -
                  it was not - then "Yes move them except smoke. All smoke goes to normal ammo but is half price".
                  DONE [T]: resupply_generic.inc. APCR / incendiary out of the ordinary lists (18 rows commented
                  out) and into box_ammo_<army>_special (6 rows): bullet28 apcr, nebel incendiary (ger),
                  bullet40lj apcr (eng), hmgun inc (us), bullet75 ger apcr, bullet85 rus apcr (axm). Gun HEAT was
                  already special-only. WP moved out of the us / eng / jap / rus special boxes (18 rows) into the
                  ordinary lists (58 rows; gun WP to art truck / halftrack / box, mortar WP where the mortar HE
                  is). Every smoke row (sm, wp) at half value, rounded up (value is read as an integer, default
                  1): 63 old rows repriced. WP counted as smoke (60 s smoke cloud, 0.5 s fire). sdllint 0
                  findings, braces balance, CRLF kept. Left alone: launcher and rifle grenade rounds
                  (panzershreck, bazooka incl. its HEAT and WP, m18recoilless, PIAT, type 4, rifle grenades,
                  m1garand_grenade wp). OPEN: (1) OWNER: the US WP launcher rounds (m1garand_grenade wp, bazooka
                  wp, m18recoilless wp) stay in the US special box at full value; move them to normal supply at
                  half value like the other WP? my pick yes. (2) OWNER: the 2.8 cm sPzB 41 AP round is its APCR,
                  now special-crate only; keep it so? my pick yes (owner rule). (3) game: a German tank with APCR
                  spent at truck_ammo_ger_art gets no APCR, at box_ammo_ger_special it does. (4) game: a US .50 at
                  a US truck refills hmgun and hmgun ap, not hmgun inc. (5) game: a 105 mm howitzer at
                  truck_ammo_us_art refills sm and WP, the zone limit drops by 5 per 105 sm round (was 10).
                  (6) game.log clean with every crate type. Notes: robz-resupply.md, BALANCE.md 0zzzzzg.
                  Records: E:/arsenal-tmp/wave23/specialcrate.records.md.
                  LATER 03:34 2026-12-05 (job spartcost): owner "White and yellow phosphorus go back to special
                  ammo". WP is special ammo again: the 18 special-box WP rows are live again at full value, the 58
                  half-price WP rows in the ordinary lists are commented out; sm smoke unchanged. Question (1)
                  closed: the US WP launcher rounds stay in the US special box (not moved). See N-237.
            N-235 RESULT 03:23 2026-12-05 blast wear pool for guns (job gunwear), owner asked: "Old robz had a
                  safety with cannons for blast it make sure they still died and they also worse are those still
                  in?" - it was not (tanks only) - then "Add the wear pool". DONE [T]: new robz_gun_wear.inc
                  (include in entity.set after robz_tear.inc), one {on blast_hit} feed in each gun class block
                  robz_gun_g0..g4 / robz_gun_fixed at the end of cannon.inc. Steps gw_1..gw_N, N 4 (g0) to 8 (g4),
                  fixed as g1 (5); band edges E_k x r^1.5 as the tank pool, E_k = today's one-blast kill line
                  (1.1 / 2.0 / 3.0 / 4.0 / 4.0); fringe f1-f3 stop at N-2. Only sourced blasts count (stuff
                  weapon, gun, mrl, fg, grenade, throwable), canister ring codes skipped, dead guns skipped.
                  Full: {call "explosion"} as today (quiet wreck via the nx gate). No intermediate rungs. ialint
                  and sdllint: no new findings. Alerts robz_gw_ko_dead, robz_gw_ko_failed, robz_gw_unspawned.
                  OPEN: (1) OWNER: class fixed uses the g1 table, but its MG stands would fit g0 and Karl g4;
                  give those defs the fitting class word instead (data job)? my pick yes. (2) OWNER: script
                  explosions (crates, vehicles) carry no source and do not wear guns; keep that? my pick keep.
                  (3) game: Pak 36 with three 105 mm HE at 6 m: alive after two, wrecked by the third (quiet
                  wreck, no explosion). (4) game: Pak 40 with 81 mm bombs at 3 m: wrecked after about 12 (6 min);
                  at 6 m never by 81 mm alone. (5) game: Pak 40 with two 150 mm HE at 3 m: wrecked by the second.
                  (6) game: 81 mm mortar and MG tripod with 81 mm at 6 m: about 4 bombs; at 3 m one bomb (as
                  before). (7) game: a mortar firing 50 rounds next to another mortar: neither wears (muzzle
                  blast no source). (8) game: canister at a gun: no wear. (9) game.log: no robz_gw_ alert in a
                  normal match. Notes: robz-safety-redesign-plan.md Part 5, robz-script-alerts.md, BALANCE.md
                  0zzzzzh. Records: E:/arsenal-tmp/wave23/gunwear.records.md.
            N-237 RESULT 03:34 2026-12-05 self-propelled artillery x 1.25, US 81 mm heavy HE resupply, WP back to
                  special (job spartcost), owner: "Increase self propelled artillery guns mp and CP cost by 25
                  percent.", "Increase us 81mm heavy ammo resupply cost by 25 percent.", "White and yellow
                  phosphorus go back to special ammo". DONE [T]: (A) 39 card lines in units/*/vehicles_*.set: cost
                  and points (CP) x 1.25 rounded to nearest whole, the class = artillery-tagged vehicle card whose
                  gun has an indirect mode (Bishop, M7, Wespe, Grille, Hummel, Ho-Ni II, Ho-Ro, SU-122, SU-152,
                  ISU-152, T19, M12; SS / Guards info cards cost only, CP from the base card); vehicles_x.set
                  m12gmc_vet cp 20 -> 25. Direct card edits: vehicle cards are hand priced, price_model.inc does
                  not cover them; pricecheck --check OK (769 cards, infantry only). (B) resupply_generic.inc
                  mortar81 us fg heavy value 2 -> 3 (2.5 not allowed) in truck_ammo_us_art and box_ammo_us_art.
                  (C) 18 WP special rows live again, 58 ordinary WP rows commented out. OPEN: (1) OWNER: Karl and
                  Ha-To (mortar carriers), Panzerwerfer / Calliope / Wurfrahmen / Katyusha (rockets) left as they
                  were; raise them too? my pick no. (2) OWNER: hero cards (two M7 hero 13 / 14, veteran M12 hero
                  12 hero points) keep their point cost, their CP rose with the base cards; raise the points too?
                  my pick no. (3) OWNER: 81 mm heavy HE is now 3 per round, +50 % (smallest whole step), same as
                  the light HE; keep? my pick yes. (4) game: buy panel of a 1943 German game shows Wespe 1000 MP,
                  19 CP; SS Wespe 1000 MP, 19 CP; Hummel 1438 / 25. (5) game: Soviet 1943 SU-122 750 / 13, Guards
                  SU-122 813 / 13. (6) game: US 81 mm mortar at truck_ammo_us_art: heavy HE takes 3 per round
                  from the zone limit; WP only at box_ammo_us_special (6 per round). (7) game.log clean.
                  Notes: robz-price-rule.md, robz-price-model-current.md, robz-resupply.md, BALANCE.md 0zzzzzi
                  and 0zzzzzg. Records: E:/arsenal-tmp/wave23/spartcost.records.md.
            N-237 CORRECTED 03:48 2026-12-05 owner: "SU and ISU series were not to be included in those
                  changes. This is specifically about units that were in the artillery tab and had range past
                  250" and "it also includes US veterans". DONE [T]: SU-122, SU-152, ISU-152 and the Guards
                  copies (9 card lines, rus and rus_guard, button v2) back to old cost and CP with a new dated
                  comment; isu_122_hero CP back to 20. Class now: Artillery tab (button v22) and range past 250
                  (largest fire mode, _2 included); the 30 other raised cards pass. US hero cards x 1.25 in hero
                  points: two M7 hero 13 -> 16 (1942), 14 -> 18 (1943-45), veteran M12 hero 12 -> 15 (answers
                  OPEN (2)). No other army has a veteran card of a raised vehicle. OPEN: (8) OWNER: in the
                  Artillery tab with range past 250 but not raised: Katyusha bm13 330, bm8-48 295, bm_8_24 295,
                  np_bm31 280, 3 inch gun carrier 260, Ha-To 265, Isuzu mortar truck 275, Karl 260, Calliope
                  280, M4 81 mm halftrack 265, Sd.Kfz 250/7 255, Panzerwerfer 310, zgkw303f 300; raise them? my
                  pick no (rockets and mortars, the owner said artillery guns). (9) game: Soviet 1943 SU-122
                  600 MP 10 CP again; US 1943 two M7 hero card 18 hero points, M12 veteran hero 15.
            N-236 RESULT 03:57 2026-12-05 blast and fragmentation test spawners for the editor (job blastspawn), owner:
                  "Add a bunch of blasts and fragmentation test spawners to the mod so I can test in the editor.
                  Describe what each representent. Make sure it covers all cases." DONE [T]: 168 spawners
                  robz_test_blast_<name> in entity/robz_test/blast/<16 group folders>, one folder each; script
                  set/interaction_entity/robz_test_blast.inc (entity.set: one include line, last). Each is the base
                  post-wood3 by path; on Start it waits 5 s, writes ROBZ-TEST lines and fires. Kinds: 94 charge (the
                  real item via stuff_detonate on an invisible charge, 89 items), 9 drop, 7 call-in, 3 thrown, 11
                  canister / shrapnel (the real dummy.inc carrier blocks bound by props to a stand-in body, launched
                  east at 100 m/s by a test fx: substitute launch), 44 script (vehicle and cook-off lines and defines,
                  sourceless as in play). Alerts robz_test_charge_not_detonated, _drop_not_landed, _callin_still_alive,
                  _thrown_left. Lint: sdllint, ialint, defcheck, refcheck clean for the new files. OPEN: (1) OWNER:
                  repeat timers only on the g16 and ck_series spawners, not on every one; my pick keep it so. (2)
                  finding: items air_bombju87, air_Bomb_500lb, air_new_bomb have no stuff file anywhere (No Stuff found
                  on use). (3) item "dynamite" also matches the Ladung and the satchel, load order picks [I]. (4) game:
                  editor tree robz_test / blast shows 16 groups, one item per spawner; post model shows. (5) game: Start
                  fires each 5 s later, no ROBZ-ALERT robz_test_ line. (6) game: he_075 hurts men at 2-8 m as a 75 mm HE
                  shell; can_76 and shr_76 rings hit men east of the post, shrapnel bursts about 89 m out. (7) game:
                  veh_nx7, ck_s075, call_105, drop_105 as in play. (8) game: rep_he075 steps the wear pool of a towed
                  gun. (9) Stop then Start fires again. Gaps: APHE in-armour burst and HEAT jet, burn-out, flamethrower,
                  world fuel objects, mine triggers. Notes: robz-blast-test-spawners.md, robz-script-alerts.md. Records:
                  E:/arsenal-tmp/wave23/blastspawn.records.md.
            N-238 RESULT 04:00 2026-12-05 Karl-Geraet hard to kill, easy to disable (job karlrule), owner: "Karl
                  is a massive vehicle that should be hard to kill, but easy to disable. Suggest how to change
                  that." then "Batch". DONE [T]: new set/interaction_entity/robz_karl.inc, block {"karlthor tank"}
                  (entity.set include after cannon.inc); karlthor.def props robz_gun_fixed commented out (no gun
                  wear pool, crash as a medium tank only), track repair 190 s, gun 265 s. mp_destroy and explosion
                  overloads: without a wreck cause (ammunition fire or cook-off tags, exploded, big hit) a
                  knock-out is a dead hulk (abandoned, immobile, gun out, crew out) and an explosion is held. Big
                  hit: shell_maximum or bomb direct hit, bomb blast over E 10, not on tracks. Fuel and engine fire
                  held. Tracks: any pierce; blast of 75 mm+ size tags over E 3, over E 1 at 0.5. Rungs: step 2
                  track, 4 loading gear, 6 engine. op_top + Karl seats in the open-top pick. Blast through the body
                  plate: crew roll only. Lint: ialint 9 / 9, sdllint 6 / 6 findings before / after, none in the
                  new files. OPEN: (1) OWNER: wear rung: keep the class fallback 50 / 30 (today) or the real 15 mm
                  plate (rung 16, about three times faster to the hulk and to each disable step)? my pick keep
                  50 / 30. (2) OWNER: stock hull pierce knock-out rows (body destroy) now make a hulk, not nothing;
                  keep? my pick keep. (3) OWNER: an ammunition fire (safety_fire.inc) counts as its own ammunition
                  and wrecks it; my pick yes. (4) finding: the 132 mm Katusha rocket carries the bomb tag, so it
                  counts as a big hit; my pick accept. (5) finding: the crew scuttle (leave_unit) still explodes
                  it; my pick keep. (6) game: checks 1-10 in notes/robz-karl.md section 5. (7) game.log: only
                  robz_karl_explosion_held after hull pierces. Notes: robz-karl.md, robz-script-alerts.md,
                  BALANCE.md 0zzzzzj. Records: E:/arsenal-tmp/wave23/karlrule.records.md.
            N-238 ANSWERED 04:06 2026-12-05 OPEN (1), owner: "wear by its real plates". DONE [T]: karlthor.def
                  {tag "sgf_16 sgr_16"} (nearest rung to the 15 mm plates), was no tag = medium fallback sgf_50 /
                  sgr_30. Near misses to steps 2 / 4 / 6 / 10 [E]: 105 mm within 1 m 1 / 2 / 2 / 4 (front was
                  1 / 2 / 3 / 5); 150 mm within 2 m 1 / 2 / 2 / 4 (same); 75 mm only within 0.2 m 1 / 2 / 2 / 4
                  (front was about 4 / 8 / 12 / never, rear 1 / 2 / 3 / 5). sdllint 6 / 6. Table: robz-karl.md.
            N-238 ANSWERED 04:15 2026-12-05 owner on the dead hulk: "it should still run the death script like
                  everything so kills are attributed". DONE [T]: robz_karl.inc mp_destroy overload runs robz_karl_quiet
                  once (crew out, parts out, repair off, notify_break), then the stock mp_destroy (stat_break, body
                  destroy): no explosion, no thrown turret. The hulk (abandoned, flag broken, player -1) is gone; it
                  blocked stat_break. Big hit: notify_break in the hit, stock death at 5 s. Kill credit [V engine read]:
                  the damage source of the moment, else the last enemy hitter; pool step 10, big hit and pierce rows run
                  inside the hit = the shooter; game result [T]. No double count: tag robz_karl_hulk, stock
                  body_destroyed, flag notified_broken [V files]. Alert robz_karl_hulk_crew_left removed. ialint 9 / 9,
                  sdllint 6 / 6.
            N-239 RESULT 04:44 2026-12-05 single-player missions (job spmissions), owner: "Update the unit
                  models and ammo loads in singleplayer missions so they arent broken. You can drop the
                  unsupported from the mission locals", then "for the single player things the tex mods may have
                  broken too". DONE [T]: 51 missions + 2 base tutorial includes, 279359 references, 0 unresolved
                  after. 243 soldiers: 30 breeds renamed, 18 closest role [I]; cruisermk1 / 3 -> crusaderi [I]
                  (battleaxe, tobruk, burma), gunner4 links -> seat1, pictures and .lng names. Ammunition 370 wrong
                  kind: 273 to def item and count, 69 out, 28 left (def broken). TexMod 12237 lines, 16 fixed.
                  "Mission locals" = the 0.mi files (only English .lng exists, nothing to delete): unsupported
                  lines out, no unit dropped. Lint 183 / 183, braces kept. OPEN: (1) OWNER: 7665 soldiers in the
                  missions stand on 93 base-game breeds (mp/ger/rifle 2225, mp/eng/rifle 871 ...) and show the
                  vanilla model; their RobZ TexMods (5970 lines) do not apply. Remap them to the current RobZ breed
                  of the same side and role by mission year? my pick yes, a role table first. (2) OWNER: 01b_jap-
                  burma enemy cruisers are now crusaderi; m3stuart_early fits Burma 1942 better; my pick switch.
                  (3) OWNER: the base tutorial units file has 10 wrong-kind ammunition lines; ship a fixed copy in
                  the mod? my pick yes. (4) finding: defs whose own load their guns cannot fire (a6m_m21_86,
                  bf109g, p-51mustang, flak38, sdkfz232 bullet20 zenite; humber belt red; pg1, m4a3m, universal_
                  carrier): unit job. (5) finding: 7 mission text keys missing (reinf_arty_hint). (6) game: notes
                  section 11. Notes: robz-singleplayer-missions.md, BALANCE.md 0zzzzzk. Records:
                  E:/arsenal-tmp/wave23/spmissions.records.md.
            N-240 RESULT 04:47 2026-12-05 gun permanent loss after a big hit (job gunrocket part 1), owner: "Guns hit
                  directly by comparably very large blasts or AP shells should create a tag that can cause a chance for
                  the gun to be destroyed permanetly". DONE [T]: robz_gun_bighit.inc (defines, one labelled header),
                  robz_gun_bighit_hits.inc (blocks), entity.set, gun_hit, tank.inc mantlet x2, cannon.inc gun. Round
                  class R from stuff words, gun class S at spawn; R >= S + 2 sets robz_gun_bighit. Tagged: the old
                  destroy rolls (row x 0.2 / 0.1 / 0.5), burst without pierce 0.2 / 0.1 / 0.15 [E]. Untagged: break
                  only. Left alone: wear pool band d, broken-breech firing, towed wear pool, crash, Karl. ialint 26 /
                  26, sdllint 17 / 17. OPEN: (1) game: checks in robz-gun-permanent-loss.md section 7. (2) OWNER: should
                  a very large blast near the gun (no direct hit) also set the tag? my pick no (the wear pools already
                  cover blasts). Notes: robz-gun-permanent-loss.md, BALANCE 0zzzzzn. Records: E:/arsenal-tmp/wave23/
                  gunrocket.records.md.
            N-241 RESULT 04:47 2026-12-05 rocket launchers (job gunrocket part 2), owner: "Rocket tube thicknesses
                  should be adjusted and be easy to break. If hit by high energy very close its ammo should cook off if
                  loaded". DONE [T]: robz_rocket_launchers.inc, 19 launcher defs (tags, tube walls lowered [E], bm13 /
                  bm31 rails hittable, component added to bm13 / bm31 / 44M), tank.inc Calliope rack. Any tube hit
                  breaks; loaded + direct hit class 2+ or blast E 4 cooks off, one event per rocket (cap 24). Loaded =
                  tags (no engine reading of loaded rockets). OPEN: (1) OWNER: destroy the launcher after the cook-off?
                  my pick yes. (2) OWNER: Land Mattress and Type 4 have no item blast row, so they only break; add rows
                  (rerun loadgate_gen)? my pick yes, a later job. (3) game: checks in robz-rocket-launchers.md section
                  6. Notes: robz-rocket-launchers.md, BALANCE 0zzzzzl.
            N-242 RESULT 04:47 2026-12-05 rockets in their filler groups (job gunrocket part 3), owner: "rockets should
                  be counted in their correct filler groups". DONE [T]: M-13 -> shell_maximum, M8 -> shell_big, Land
                  Mattress -> shell_verybig, RP-3 -> shell_maximum, 15 cm Wgr 41 (2 files) -> shell_big; tags only. Karl
                  big hit keyed on shell_maximum, not bomb. OPEN: (1) OWNER: Karl blast line E 10 on shell_maximum now
                  also counts 150 mm+ shells bursting next to it (before: only rockets with the word bomb); keep? my
                  pick yes. (2) finding: nebelwerfer42 (21 cm) fires the 28 cm round "ammo nebel"; switch to nebel42? my
                  pick yes, a later job. Notes: robz-rocket-launchers.md section 4, BALANCE 0zzzzzm, robz-karl.md
                  correction line.
            N-237 ANSWERED 05:06 2026-12-05 OPEN (3), owner: "188 sure". The US 81 mm heavy HE supply value
                  stays 3 (truck_ammo_us_art, box_ammo_us_art). Closed, nothing changed. robz-resupply.md.
            N-237 ANSWERED 05:06 2026-12-05 OPEN (8), owner: "189 only increase the cp by 25 percent". Built,
                  see N-243 (CP only, MP unchanged).
            N-238 ANSWERED 05:06 2026-12-05 owner: "191 quiet". A 150 mm and larger direct hit (shell_maximum
                  big hit) on the Karl stays the quiet death: no explosion. Closed, nothing changed. robz-karl.md.
            N-241 / N-242 ANSWERED 05:06 2026-12-05 finding "nebelwerfer42 (21 cm) fires the 28 cm round": NOT A
                  FAULT, owner 2026-12-05: "I thought we already established that it is supposed to the the
                  nebel 28/32?". Settled 2026-11-29 (owner "Nebelwerfer 42 is actually the 28/32 so change it and
                  its name and local as such.", BALANCE 0zg, CHANGES "Nebelwerfer 41 (28/32 cm) and Ha-To muzzle
                  blast"). Do not raise it again. Checked: rocket nebel.fg shell_maximum (about 50 kg filler) and
                  nebel.incendiary no group fit the 28/32 cm rounds; item row robz_cki_s_nebel_fg, 6 rockets fit.
                  Wall corrected 3 -> 5 [E] (crates on a frame, as swg41 and Wurfrahmen 40; 3 was set as thin
                  tubes). OPEN: (1) OWNER: its crash and wear class is g1 from the 21 cm weight 550 kg, the def
                  mass is 1130 kg (28/32 cm): move it to g2? my pick yes.
            N-243 RESULT 05:06 2026-12-05 fixed gun wear classes and CP x 1.25 (job answers193), owner: "186
                  add wear classes", "189 only increase the cp by 25 percent". DONE [T]: (A) 11 fixed defs got a
                  wear-only prop robz_gun_wear_g0 .. g4 (tag gw_size_<c> on spawn, blocks at the end of
                  cannon.inc); robz_gw_feed_fixed dispatches to that table, no prop = old g1 table + alert
                  robz_gw_fixed_unsized; robz_gun_fixed kept for crash. MG stands and tower g0 (5 -> 4 steps),
                  2 cm Flak 38 fix and Type 2 g1 (5), Flakvierling, 3.7 cm Flak 36, M45 fixed g2 (5 -> 6). Karl
                  untouched. ialint 26 findings, none in the new lines. (B) 35 card lines points() x 1.25 (10 ->
                  13, 15 -> 19, 20 -> 25, 25 -> 31), MP unchanged; vehicles_x.set zgkw303f 15 -> 19, karlthor
                  25 -> 31 (Karl hero, hero points kept). pricecheck --check OK. OPEN: (1) game: buy panel
                  Soviet 1943 bm13 850 MP 25 CP, Guards bm13 25 CP; US 1944 Calliope 900 / 25. (2) game: an MG 42
                  fixed stand dies at the 4th wear step (81 mm at 6 m, about 4 bombs), an M45 fixed takes 6.
                  (3) game.log: no robz_gw_fixed_unsized, no robz_gw_two_sizes. Notes: BALANCE 0zzzzzo,
                  robz-script-alerts.md, robz-price-rule.md. Records: E:/arsenal-tmp/wave23/answers193.records.md.
            N-244 RESULT 05:20 2026-12-05 single-only units (job singleonly), owner: "192 bring the missing breeds
                  and vehicles into their own folders for single only ... If there is a direct swap do it", then
                  "Token efficiency and it being relatively bug free is desired over accuracy". DONE [T]: guidelines
                  notes/robz-single-only-guidelines.md, scripts build/singleonly/ (roles, gen, apply, verify; rerun
                  safe). 93 base breeds: 64 direct swaps, 23 single-only breeds (set/breed/mp/<army>/single_only/),
                  6 mission characters left; 7646 soldier lines moved; TexMod misfits 6026 -> 141; 35 ammunition
                  lines fixed, sdkfz232.def load (single-player only), tutorial units file shipped fixed,
                  reinf_arty_hint in 5 .lng. verify 0 unresolved, milint 153 / 153. OPEN: (1) vehicles not built:
                  base planes, guns, mortars, boats, trains stay vanilla (list and needs in
                  robz-singleplayer-missions.md part 12); build single_only defs? my pick yes for the 11 guns and
                  5 mortars, a later job; planes, boats, trains stay. (2) game: load the missions in part 12.
            N-245 RESULT 05:30 2026-12-05 kill score and capture weight (job scorecap), owner: "Make sure all
                  the score are setup based on price for vehicles" and "Make sure cannons, cars, and armored cars have
                  capture weight". DONE [T]: 94 score lines to the price (card score = cost; hero and vehicles_x.set
                  lines = MP price of the vehicle), check build/scorecheck/scorecheck.js --check (0 off, 50 with no MP
                  price). Capture weight [E] in units/robz_capture_weight.inc: cannon 2, armoured car 2, car 1,
                  motorcycle 0.5, 198 units from 0; np_bm31 weight 1; tanks stay 0. pricecheck OK, sdllint 6 = 6.
                  Notes notes/robz-score-and-capture.md, BALANCE 0zzzzzq. OPEN: (1) 40 hero or tractor-only vehicles
                  with no MP base keep their score; my pick leave them. (2) one global vehicles_x score where prices
                  differ by era (52 lines): most common used; my pick keep. (3) tanks cw 0 while armoured cars get 2;
                  my pick keep. (4) mg42_lafette_ss cw and cp read 10 (vs_seq call with no cw / cp); my pick give it
                  cw(2) cp(the mg42_lafette value). (5) game checks in the note part 7.
            N-246 RESULT 05:43 2026-12-05 ace and hero vehicle kill score (job acescore), owner: "The ace tanks should
                  be 150 percent of base mp" / "Base score*". This answers Set 195 (ace kill score), closed. DONE [T]:
                  24 hero lines in vehicles_x.set that scorecap set to the base vehicle MP price now score round(1.5 x
                  base) (pz6bh_ace 2350 -> 3525, is2_elite 1800 -> 2700, m4a3e8_fury 500 -> 750); scorecheck --check
                  rule A1, OK (1205 on the rule, 0 off, 50 not checked). Notes robz-score-and-capture.md 2b, BALANCE
                  0zzzzzr. OPEN: (1) scope: 11 of the 24 are not tanks (m149_vet, m9053_vet, m12gmc_vet, stug3g_ace,
                  jagdtiger_ger2, m36_vet, pak38_elite, mg42_lafette_vet, pdr25_vet, nebelwerfer41_2,
                  type4_200mm_elite); keep 1.5 x for them? my pick keep for the tracked ones, back to base for the 5
                  towed guns, MG and rocket launchers. (2) game: kill a King Tiger ace, the killer gets 3525. Records:
                  E:/arsenal-tmp/wave23/acescore.records.md.
                  ACESCORE2 05:54 2026-12-05 follow-up (job acescore2), owner: "Veterans that do not have an mp buy
                  equivalent to service score should be 125% of base" and "Also this is only for u it's with the ace or
                  vet weapon presets". DONE [T]: the weapon preset in the entity def decides: _ace / _elite (and the
                  Fury _fury) 1.5 x base, _vet / _veteran 1.25 x, ordinary weapons the base price. 10 ace, 11 veteran, 3
                  back to base (t34_3_ger2 625, chi-ri_2 750, nebelwerfer41_2 450); scorecheck rules A0 / A1 / A2 read
                  the def, --check OK (1205 on the rule, 0 off, 50 not checked). OPEN: (3) Fury preset _fury taken as
                  ace; my pick keep. (4) not changed, candidates among the 40 unpriced: stug4g_vet, m4a4_firefly_vet,
                  type4_75mm_elite, Elite_Resita (vet or elite presets, base priced under another name); my pick a later
                  job gives them the same rule. Records: E:/arsenal-tmp/wave23/acescore2.records.md.
                  ACESCORE3 05:58 2026-12-05 (job acescore3), owner on the candidates: "Yes same rule". DONE [T]:
                  stug4g_vet 700 -> 688, m4a4_firefly_vet 1000 -> 1125 (veteran 1.25 x), type4_75mm_elite 1000 -> 900,
                  Elite_Resita 500 -> 450 (elite 1.5 x); stug4g base 550 (575 / 550 by era, tie = the lower); scorecheck
                  rule A3 with a HERO_BASE table, --check OK (1209 on the rule, 0 off, 46 not checked). Open (4) closed.
                  Records: E:/arsenal-tmp/wave23/acescore3.records.md.
            N-244 ANSWERED 06:49 2026-12-05 OPEN (1) = Set 194, owner: "For fixing the single player missions I mean
                  updating the vehicles to robz standards from what they were if a direct swap was not possible. Same
                  with the old breeds and just updating their weapons", then "And inventory". Closed: swap where a
                  twin exists, single-only def otherwise (N-247).
            N-247 RESULT 06:49 2026-12-05 single-player vehicles and old breed weapons (job spvehicles), owner as
                  N-244 above. DONE [T]: build/singleonly/vehicles.js (new, rerun safe), gen.js KIT table, verify.js
                  part 6. Mission units: 287 RobZ left, 11 swapped to a twin (90 lines), 9 single-only copies with 16
                  wreck stages (63 lines), 17 named and left; 6 k18 crew links, 2 loads mapped, 10 a6m ptr lines out.
                  15 single-only breeds get the base kit weapons as RobZ lines; inventory = the clone breed; mission
                  soldier inventories checked, no change. VERIFY OK, TexMod 141 not fitting (= before), milint 153 /
                  153. Values from donors are [E]: flak41 88mm_flak36 + flak18 load, 120mm_l50 114mm_bl45 fg 8 (was
                  50), mk10 oerlikon load, sks 60. OPEN: (1) flak41 crash class g3 by its def mass 7800, real about 11
                  t = g4; my pick g4. (2) 120mm_l50 keeps only 8 rounds (bl45 load) where the base had 50; my pick
                  keep the donor. (3) a6m: 10 mission ptr lines dropped, the plane has no ptr gun; my pick keep. Load
                  first in the game (part 13.4): 07_eng-narvik, 00_tutorial, 07_usa-normandy, 04_jap-okinawa,
                  06_rus-tarnopol; read game.log for unknown entity, place, item lines. Not in the 06:32 deploy.
                  Records: E:/arsenal-tmp/wave23/spvehicles.records.md.
            N-249 RESULT 08:17 2026-12-05 original breeds and units back, updated in place (job spinplace), owner: "Put
                  all the breeds you swapped back in and update told breeds weapons and inventory in place. Same with
                  tanks but update their relevant info" ("told" = the old), then "Single only weapon performance you can
                  look up" (coordinator readings, guidelines parts 10 and 11). REPLACES the swap approach of N-244 /
                  N-247 for the missions. DONE [T]: build/singleonly/inplace.js and weapon.js (new, rerun safe, --check
                  0 left), apply.js / vehicles.js refuse without --legacy, verify.js part 7. Missions: 7646 soldier
                  lines, 153 unit names, 6 crew links back (51 files); 7 flak41 round lines to the L/71 rounds. 87 base
                  breeds in place (only {inventory} RobZ, token diff 87 / 87 equal outside it), 6 unarmed left; 20 base
                  units in place; 88mm_flak41 and 120mm_l50 RobZ weapons from real figures [H] plus shell
                  bullet120.l50.fg. Kept: 243 spmissions breed fixes, cruisermk1 / mk3 as crusaderi (no model). VERIFY
                  OK, milint 153 / 153. TexMod: 6026 not fitting, 5970 on the in-place breeds (= before any swap), 56
                  others (bound 141). single_only folders: 28 breed and 25 vehicle files, unreferenced, kept. OPEN: (1)
                  TexMod on the in-place breeds (base skins do not have the mod face / camo variants the missions ask
                  for); my pick leave (the missions looked so before any swap), else give in-place breeds the skin of
                  the nearest RobZ breed. (2) the in-place defs also change mod multiplayer maps that place those units
                  (10 units, 19 map uses, part 14.3); my pick keep (RobZ standard there too). (3) delete the 53
                  unreferenced single_only files; my pick yes, after the first game test. (4) 120mm_l50 sits on the
                  Narvik destroyer (adn_destroyer, the German side): if it stands for the German 12.7 cm SK C/34, those
                  figures apply instead of the 12 cm L/50 class; my pick keep the name the base gives. (5) plane weapons
                  (20mm_mg151, arl_il2, arl_mustang, bomb droppers) are base-only too, not built; my pick a follow-up
                  job on the same rule. (6) mortars carry the donor loads (12-18 rounds, base 120 fg); my pick keep. (7)
                  flak41 crash class g3 (def mass 7800, real about 11 t = g4) from N-247: ANSWERED N-250 (g4). (8)
                  rangescale seed has no group row for 120mm_l50 / 88mm_flak41 (tool repo, fix-later). Load first in the
                  game: 07_eng-narvik, 01_usa-overlord, 06_rus-tarnopol, 00_tutorial, a radioman and a scout mission;
                  read game.log. Not in any deploy. Records: E:/arsenal-tmp/wave23/spinplace.records.md.
                  20:41 2026-12-05 (job mpwrecks): OPEN (2) settled, see N-300: p-51mustang and bf109g placed on
                  MP maps are wrecks now; the 8 guns and mortars stay live.
            N-248 RESULT 09:12 2026-12-05 deploy scripts (job deployscripts), owner: "Write a script that for the
                  deployment to mods folder of the game from it current location. Write another script that strips
                  all the comment lines fron all files and then does the same as above". DONE: build/deploy/
                  deploy.js, deploy-stripped.js, lib.js, strip.js, README.md. Preview by default, --write swaps with
                  a dated backup (build/deploy/backup, last 2). Tested: both previews OK against the game folder (read
                  and lock test only), both --write OK into E:/arsenal-tmp/wave23/deployscripts/out (plain, stripped);
                  stripped: 10624 files, 75615 lines, 0 check failures; --trailing proven on the tree, default off.
                  NEVER RUN against the game folder: owner holds "do not pack yet". OPEN: (1) OWNER: licence files
                  (26, incl. the 4 bot .lua) kept whole and 36 credit comment lines kept in the stripped copy; my pick
                  keep. (2) a deploy run fails verify when another job writes the tree during the 15-25 min pack; run
                  it when the wave is quiet. (3) swap rollback path (exit 6) not forced in a test [T]. (4) game: start
                  the stripped copy once, read game.log for parse errors [T]. Records:
                  E:/arsenal-tmp/wave23/deployscripts.records.md.
            N-250 RESULT 16:42 2026-12-05 mod Vanilla Skirmish Missions for RobZ merged in (job spintegrate), owner:
                  "Integrate this mod that fixes them. ... Then update any weapons and vehicles to robz standards.
                  Fix any other edge errors  Fix flak 41 weight". Mod by bro918, Workshop 2299577549, made with RobZ
                  1.28.1 (131 files: 50 missions, 81 breeds). DONE [T]: build/singleonly/integrate.js (new, rerun
                  safe, --check 0 left), verify.js part 8. 42 missions merged 3-way (base git 71c7d1db6, mod wins
                  the 238 conflict hunks), 8 equal; 18 breeds RobZ lacked copied (16 unused); 24 item renames, 7
                  wrong-kind lines out, 2 flak41 rounds, 3 p-51 load lines, 2 linked entity blocks put back. Plane
                  weapons: 20mm_mg151 rebuilt [H/E], p-51 on browning_an_m2 + hmgun 1880 + new arl_hvar.ammo, il-2
                  on new arl_rs82.ammo, bf109g rockets out, 3 bomb ammo files {from air_bomb}. Flak 41: mass 7800 ->
                  11200 (travelling, de.wikipedia [H]), robz_gun_g3 -> g4. This answers Set 199 (N-249 OPEN 7,
                  flak 41 weight), closed. VERIFY OK, milint 153 / 153, TexMod not fitting 6026 -> 1584 (in-place
                  breeds 5970 -> 1535). CREDITS.txt: mod and author added. OPEN: (1) OWNER: a public release with
                  the mod files needs bro918's permission; my pick ask before the next release. (2) il-2 cannon uses
                  the MG 151/20 figures for its ShVAK / VYa [E]; my pick keep. (3) bombs keep the base air_bomb
                  blast; my pick a follow-up job on real figures. (4) 16 copied breeds unused, ger2 ap_miner /
                  at_miner override base breeds; my pick keep. (5) 1535 TexMod misfits on in-place breeds (= N-249
                  OPEN 1); my pick leave. (6) bf109g ammo air_bomb_il2 2 with no dropper; my pick leave. (7) 2 base
                  text keys missing (officer_capture1 kharkov, officer_enemy_coastbattery crete); my pick leave. Load
                  first in the game: 01_usa-overlord (p-51), 02b_rus-sevastopol (il-2), 06_ger-battleforcaen
                  (flak41), 06_usa-dison, 02_usa-carentan, 00b_jap-marianaislands; read game.log for unknown entity,
                  item, place lines. Not in any deploy. Records: E:/arsenal-tmp/wave23/spintegrate.records.md.
            N-251 RESULT 2026-12-05 remaining single-player mission issues (job spremain), owner: "Fix the
                  remaining mission issues". The remark "the flak 41 weight is in the wrong unit" was withdrawn by
                  the owner: "ignore the 41 comment" (flak41 mass 11200, robz_gun_g4 stand). DONE [T]:
                  build/singleonly/remain.js (new, rerun safe, --check 0 left), verify.js part 9. Wrong-kind 179:
                  a reader gap (guns carried as items / placed by id), 0 wrong, 4 arisaka clips kept as supply.
                  TexMod: 1555 lines the engine clears commented out (1549 variant, 5 block, 1 entry; mapped 0;
                  29 equipment lines fit), 0 left. Texts officer_capture1 / officer_enemy_coastbattery [E]. bf109g
                  bomb line out. Bombs: SC 250 (ju87, new_bomb) and AN-M64 on the cubic rule. Il-2 VYa-23 (new
                  23mm_vya). milint 153 -> 133 (20 zone lines). tank_unarmed.ext emit_on_sink fixed (Unknown
                  props). VERIFY OK. OPEN: (1) AN-M64 filler 120 kg recalled [K]; my pick check a manual. (2)
                  air_new_bomb used by no mission, SC 250 [E]; my pick keep. (3) Ju 87 as SC 250 not SC 500; my
                  pick SC 250. (4) 5 all_flags task refs (exit_flag: fail); my pick leave. (5) 128 multiplayer
                  milint findings and 32 volume bone log lines; my pick other jobs. Test order [T]:
                  02b_rus-sevastopol (il-2), a Ju 87 mission, a US air strike, 05_ger-kharkov, 07_ger-crete, a
                  sinking unarmed vehicle; read game.log. Records: E:/arsenal-tmp/wave23/spremain.records.md.
            N-252 OPEN 18:32 2026-12-05 type94 duplicate (found by the check review, left out of job issuefix).
                  The base -vehicle/cannon/mortars/type94.def sorts first and wins (load order = lower-cased path
                  order), so the RobZ type94, type94_x, type94_xx defs under -vehicle/mortars/type97mortar never load.
                  OWNER choice pending: move the RobZ def to the base path (model path made to resolve there) or
                  rename the RobZ unit and its references; pick: move it. Source:
                  E:/arsenal-tmp/wave23/issuecheck.records.md fix 7.
                  20:06 2026-12-05 (job robzwin), owner: "make robz files win, adjust as needed": DONE [T] by the
                  mod own delete way (no file moved): 1.pat {delete} for the 3 base defs. See N-290.
            N-253 RESULT 18:32 2026-12-05 Check and Fix data fixes (job issuefix), owner:
                  "Apply fixes and update tools". DONE [T], none seen in the game: build/issuefix/issuefix.js
                  (rerun safe, --check). (1) sound.set loudness "engine" 20 0 (N-138); (2) new
                  set/stuff/bazooka/panzershreck6.weapon for the Wanze; (3) fiat35 ammo_box_small_axm; (4)
                  health.set 275% = 1.625; (5) jagdtiger and jagdtiger_ger2 open_driver back; (6) m15_contraereo
                  door1(emit1) door2(emit2); (7) town_wall_cr2/cr3 volume ..._1vol; (8) _macros.inc:535
                  {info "%vehicle1"}. Quick check after: no crash class, the 2 town wall rows gone. Game checks
                  [T]: tanks driving (engine sound range, no crash, game.log clean); a Wanze placed in the editor
                  spawns and fires six rounds; Bersaglieri_Mot fiat35 ammo box taken and used; rus elite4-6
                  health; jagdtiger driver hatch animates; m15_contraereo gunner and charger board; infantry
                  climbs town_wall_cr2/cr3; guard BM-8-48 card info. OPEN: Wanze reload 6 s for six tubes, single
                  shots, no salvo [E]; my pick keep until seen. Records: E:/arsenal-tmp/wave23/issuefix.records.md.
            N-270 RESULT 19:24 2026-12-05 Ostfront engineering truck, mine disposal (job ostengineer).
                  Owner: "Add missing shovels to ostfront engineering truck, its engineering truck and mine
                  disposal experts should be 150% of other factions prices", then "ostfront is ger2. Add a rule
                  to this". DONE [T]: blitz3_6eng_ger2.def + trench_spade 10 at cell 2 4 (as all 5 other
                  engineering trucks; the only item missing). New price rule {side_factor "ger2_ostfront_engineers"}
                  1.5 + class engineer_truck in price_model.inc and tools/pricecalc (rules, model, calc, test).
                  ger2 sappers 100 -> 105 (others 70), ger2 truck 250 -> 375, score 375. pricecheck OK 769,
                  scorecheck OK, pricecalc test PASS. Standing rule Ostfront = ger2 in BALANCE 0zzzzzy and
                  robz-price-rule.md. OPEN: (1) the spade shares cell 2 4 with a barbed wire kit that has no
                  inventory size [I]; my pick keep, check the truck inventory in game. (2) robz.rules.inc lacks
                  the kamikaze class the model has (older gap); my pick add it in a tools job. Game checks: ger2
                  buy panel truck 375, sappers 105; truck inventory shows 10 spades; truck kill scores 375.
                  Records: E:/arsenal-tmp/wave23/ostengineer.records.md.
            N-254 RESULT 19:24 2026-12-05 game log clean-up (job logclean), owner: "fix issues and build tools
                  as needed", "Clear up log errors"; smoke: "add some transparent material". DONE [T]:
                  build/logclean/logclean.js (rerun safe, --check). (1) crater_small_land copied to
                  entity/landscape/cut_entity/crater_small_land (texture copy kept; 23 spawn lines had no entity);
                  (2) {material "dummy"} uncommented in 5 smoke zone files (empty material = engine default, so
                  shots and sight unchanged); (3) spawn names: ice.inc:54, explosive.inc:380/404, human.inc:263,
                  rock.inc:27/30; (4) flak 36 -ger shell stuff tags bullet37 ger zenite (fg); (5) np_sdkfz234_4
                  enumerator off (no number bones); (6) test map breed ger_fallschirm_pzfst_stg. Already fixed in
                  the tree: health 275% (N-253), emit_on_sink (N-251). Base game or engine noise left: see
                  records. Game checks [T]: shell into grass, snow, mud gives a small crater; smoke grenade and WP
                  smoke still block sight, shots pass; mortar on ice and rock; head hit blood; Flak 36 crate
                  ammo; game.log free of the fixed lines. Records: E:/arsenal-tmp/wave23/logclean.records.md.
            N-255 RESULT 19:37 2026-12-05 pather.set snow lines + airborne spawner sounds (job snowpath), owner:
                  "Remove the snow path", "Clear up log errors". DONE [T]: build/snowpath/snowpath.js (rerun safe,
                  --check). (1) pather.set: 13 "snow" lines commented out as in base (no ground type snow; each line
                  set the undef cost: human, animal 0.8 = cost 0.25, the 11 vehicle and gun profiles 0.6 = cost
                  0.67); undef is back to the engine default -1 = blocked, as base. (2) tank.inc airborne_spawner,
                  _m1_57mm, _m8_howitzer: tracks/1, engine/1 -> tracks/trackclank, engine/tank, tank_end, tank_up
                  (plain tank defaults). Game checks [T]: pathing on a winter map (infantry, tank, truck, towed
                  gun; no unit stuck where it drove before, map edges); paradrop crate: paradrop loop still plays,
                  no tank engine heard over it; game.log free of "unknown terrain_pp type - snow" and
                  "vehicle/engine/1". Records: E:/arsenal-tmp/wave23/snowpath.records.md.
                  CORRECTED 19:57 2026-12-05 (job kitsound), owner: "We moved the airborne sound remember?":
                  part (2) reversed in intent. The five links now go to the new silent folder vehicle/silent; the
                  paradrop loop is again the only drop sound. See N-285.
            N-256 OPEN 19:24 2026-12-05 duplicate entity defs (job logclean). 32 names with two defs of other
                  content (only one loads): 28 RobZ vs RobZ (np_sdkfz251_1 group, t34 x / xx, bur and bush_nor,
                  haversacks, breda_30, beretta_m_1934, vickers_mgun, ammo_mortar120_fg, helmet_usa_marine,
                  browningm2hb_m2_xx), 4 RobZ vs base (beret_eng, tree, wire_left_b, wire_right_b); type94 is
                  N-252. Fixing means removing or renaming one copy. OWNER choice: a job that compares each pair
                  and keeps the meant one; pick: yes, one pair at a time. List: logclean.records.md.
                  19:57 2026-12-05 (job kitsound), owner: "fix issues and build tools as needed": 251/10 merged
                  [T]: ("turret_speed_medium35") and ("ger_1x11_sight_visor1") added to the copy that loads
                  (-vehicle/btr/np_sdkfz251_1/np_sdkfz251_10.def); car copy kept. Game check: turret traverse speed
                  and gunsight of the Sd.Kfz. 251/10.
                  20:06 2026-12-05 (job robzwin), owner: "make robz files win, adjust as needed": all 35 compared names
                  answered in N-290 (3 done, 28 already right, 4 listed for the owner); guard build/dupcheck.
                  20:34 2026-12-05 (job bushbank), owner answered "1 yes" to the bush_nor_06/07 rename: the earth-bank
                  hedgerow defs are now bush_nor_06_bank / bush_nor_07_bank; both objects exist. See N-295.
            N-285 RESULT 19:57 2026-12-05 airborne drop sound + kit items with no entity (job kitsound).
                  Owner: "We moved the airborne sound remember?", "Replace the kit items with no entity". DONE [T]:
                  build/kitsound/kitsound.js (rerun safe, --check). (1) tank.inc airborne_spawner, _m1_57mm,
                  _m8_howitzer: move, engine, engine_end, exhaust, idle -> sound/vehicle/silent (new folder.set +
                  silent.wav, 0.5 s zeros, volume 0, no signal). Engine: play_sound takes the first link of a name
                  (eIA_Generic.cpp:485-503) and is silent for a name with no link; a missing file logs "unknown sound
                  file" (eDeviceSoundManager.cpp:433-441). The vehicle block calls add_movement_sound (overload here)
                  before the tank block links move and idle at spawn, so a silent link was needed, commenting out
                  would let the tank idle loop and track clank play. (2) 12 stuff files: bandoliers -> entity
                  bandoliers; jap_army_helmetN_hatimaki (1, 3-11) -> jap_army_helmetN; mortar81.d832 ->
                  ammo_mortar81_sm. refcheck REF_STUFF_ENTITY_MISSING now 0. OPEN: no helmet with headband model
                  exists (hachimaki_1/_2 are headbands only); my pick keep the plain helmet. Game checks: each drop
                  (plain, M1 57 mm, M8) plays only the paradrop loop to the end; no "unknown sound file" lines;
                  jap charger rifle and charger smg wear a helmet. Records: E:/arsenal-tmp/wave23/kitsound.records.md.
            N-290 RESULT 20:07 2026-12-05 duplicate entity defs, RobZ copies win (job robzwin). Owner:
                  "make robz files win, adjust as needed". DONE [T]: build/robzwin/robzwin.js (rerun safe, --check). (1)
                  type94, type94_x, type94_xx: 1.pat + loose .patch {delete} lines for the 3 base e2 defs (same way as
                  captureflag.set; path checked in the e2 listing; 1.pat delete [V] KEY-23, mod.info Delete [T] on
                  3.262). RobZ 90 mm Type 94 now the only def; box ammo "ammo mortar fg" -> "ammo mortar90 fg" 120 (the
                  old round never fits filling mortar90). BALANCE 0zzzzzzw. (2) 28 names already right: the loaded copy
                  holds all newer RobZ work (car/ Sd.Kfz. 251 1, 16, 1w, 1_xx; T-34 wrecks; others same in effect);
                  np_sdkfz251_10 merged by kitsound; beret_eng RobZ wins. (3) New guard build/dupcheck/dupcheck.js +
                  allow.txt: 79 names, 27 allowed, 0 FAIL -> OK. OPEN (owner, one per matter): (a) bush_nor_06/07: soft
                  bush (flora/new) loads, the earth-bank hedgerow with the 12-03 armour (new_entity) never; two objects;
                  my pick rename the new_entity defs to bush_nor_06_bank / 07_bank. (b) tree and vickers_mgun item defs:
                  unused, must never win; my pick leave (or rename to robz_*). (c) cap1_jap, helmet1_jap, helmet1_jap_w:
                  RobZ japan/ copies hold older 2012 exports, base 2016 models load; my pick keep base. (d) the loose
                  .patch lacked 4 glubinka lines that 1.pat has (older drift, 1.pat is what loads); my pick leave. Game
                  checks: SP 04_usa-philippines and 04_jap-okinawa: Type 94 is the 90 mm model, fires, reloads from its
                  box, wreck model; game.log has no "Entity redefinition: type94". Records:
                  E:/arsenal-tmp/wave23/robzwin.records.md.
                  20:34 2026-12-05 (job bushbank): OPEN (a) answered, owner "1 yes": rename DONE [T], allow.txt
                  rows dropped, dupcheck 77 names, 25 allowed, 0 FAIL -> OK. See N-295.
            N-295 RESULT 20:34 2026-12-05 earth-bank hedgerows get their own names (job bushbank). Owner, asked
                  "Shall I rename the hedgerow pair to bush_nor_06_bank and bush_nor_07_bank so both exist?",
                  answered: "1 yes". DONE [T]: build/bushbank/bushbank.js (rerun safe, --check). git mv
                  new_entity/flora/bush/bush_nor_06/bush_nor_06.def -> bush_nor_06_bank.def, the same for 07
                  (folders, models and the relative Extension kept; one dated comment line per def). The soft bushes
                  flora/new/bush_nor_06, 07 still load as before. bush_nor_06_a / 07_a are soft bush variants
                  (bush.inc), not bank ones: left. No map, mission, set, script or def places or names either object
                  (text and binary map files searched), so nothing else followed. allow.txt rows dropped; dupcheck
                  77 names, 25 allowed, 0 FAIL -> OK. BALANCE 0zzzzzzx. Game checks: place bush_nor_06_bank,
                  bush_nor_07_bank and the soft bush_nor_06, 07 in the editor; the bank shows its model, blocks rifle
                  and gun shots as the 12-03 armour intends (ground 0.02, 39 mm over 1.93 m) and stops vehicles; the
                  soft bush is unchanged (vehicles flatten it); game.log has no "Entity redefinition" for bush_nor_06
                  or 07. Records: E:/arsenal-tmp/wave23/bushbank.records.md.
            N-300 RESULT 20:41 2026-12-05 multiplayer maps: every placed tank and plane is a wreck (job mpwrecks).
                  Owner: "Make all planes and tanks on multiplayer maps destroyed". DONE [T]: build/mpwrecks/mpwrecks.js
                  (rerun safe, second run 0 left). Scope: the map file and the mode .mi files the game loads
                  (battle_zones battle_zones_8x8 captureflag combat cooperative frontline); class from the def folder
                  (tank_light / tank_medium / tank_heavy / airborne). 108 blocks in 17 map files: 85 tanks, 23
                  planes; 51 live (Player 0, abandoned) and 57 editor-saved destroyed (live def + SkeletonSrc _xx).
                  Method: the wreck entity <name>_xx with the same uid, Position, xform, Constrain, TexMod, UseDecal
                  (base maps 3v3_river_bank, 2v2_ramelle do the same); actor lines dropped (a game_entity has no MID
                  or Player: eActorSerialize.cpp:42-46). No unit named by MID or Link in a script; .mi Tags lines
                  keep their uid. Skipped .mi files the game does not load (0.mi, 01.mi, mission.mi, test.mi: no
                  game card): 2v2_sidi_el-barrani, 3v3_cirenaica, 3v3_malmedy, 4v4_stanlingrad_2, 5v5_narva,
                  8v8_mogilev place tanks there, untouched. milint same before / after, dupcheck OK.
                  N-249 point 2 settled: of the 10 in-place units on mod MP maps, p-51mustang and bf109g (planes)
                  are now wrecks on every map that loads them; dshk_stan, m5, flak38, flak37, sgrw42, bm37, ml3,
                  flak41 are guns and mortars, not tanks or planes: they stay live with the in-place defs.
                  OPEN: (1) the 57 editor-saved wrecks were made plain wreck entities too (they were live actors
                  that run RobZ scripts); my pick keep, else rerun from git with --keep-editor-wrecks. (2) parked
                  planes keep their tail-down tilt (xform y about 15 deg) on the _xx model: may float or sink [T].
                  (3) pre-existing: 4v4_gold_rush places pz6b_xx, which has no def (not in scope, untouched).
                  Game checks: load 3v3_burnt, 5v5_stalingrad_tractor_factory, 4v4_desert_airport, 6v6_Lublin;
                  wrecks in place, no fire or explosion at start, no crew or repair, units path around them, shells
                  stop on them; game.log has no Unknown entity / SetSkeleton failed for a _xx name.
                  Records: E:/arsenal-tmp/wave23/mpwrecks.records.md.
                  21:42 2026-12-05 (job softwrecks): OPEN (3) settled, gold_rush now places sdkfz182b_xx (N-312). Found
                  after: 78 scene {Inventory uid} blocks of these wrecks in 9 map files were left live; commented out
                  (N-312). Slicer blocks stay (cut parts). Still [T].
            N-305 RESULT 21:18 2026-12-05 wreck and soft-object plates (job wreckplates). Owner: "Some wreck or look
                  like wreck entities like the truck on medvedovka would bounce shots. Is that fixed now?" then
                  "check other issues like this". DONE [T]: build/wreckplates/ (audit.js, classify.js, mapscan.js
                  read only; wreckplates.js writes, rerun safe). dtruck1: the 12-03 fix takes effect (ray cast off
                  merges into the construction area body, own 3 mm read; dupcheck unique, volume names match).
                  Fixed: 49 soft vehicle wrecks to the live plate, 16 scenery objects ray cast off with board or
                  sheet figures (boats, carts, benches, sentry box, tents, spade, gate, metal box, 2 broken states).
                  65 files, 20 of them base copies. dupcheck OK. BALANCE 0zzzzzzz1.
            N-306 OPEN 21:18 2026-12-05 wreckplates owner list, not changed [T]: crates, cargo_wood, stuff, beams,
                  barricades read 16-35 mm by ray cast (wood); barrels and water barrels own 10-20 mm steel; sandbag
                  debris _x 200 mm; elevator, tube and dok debris _x 30-50 mm above the intact object; sfh18_xx
                  part1-5 and gun_rot1 15 mm; k18_xx gun 50 mm (live gun 3 looks low). My pick: crates and beams
                  to the hollow-box rule 2, barrels keep (liquid fill), debris _x to the intact figure.
                  21:42 (job softwrecks): k18 part settled, live gun 59 and wreck gun 59 (N-311). Rest still open.
            N-307 OPEN 21:18 2026-12-05 editor-saved destroyed cars, trucks and guns on MP maps (38 blocks on 5 maps:
                  3v3_burnt, 4v4_burnt 15 each, 3v3_tobruk_outskirts 3, 4v4_satsinsgerad 4, 2v2_the_hill_138 1).
                  Live actors with the live plates and scripts (can burn or explode again). My pick: make them
                  _xx wrecks with the mpwrecks method. Not converted (brief).
                  21:42 (job softwrecks): DONE, owner "fix them": all 38 converted, see N-310. Still [T].
            N-308 TEST 21:18 2026-12-05 wreckplates game checks: Medvedovka dtruck1 wreck with rifles and a tank gun
                  (no bounce); Blitz, ZiS-5 wreck, a boat, a cart, tent-01 with rifles (pass) and HE (burst);
                  game.log has no "Incorrect thickness" or keyword line for the changed defs.
                  Records: E:/arsenal-tmp/wave23/wreckplates.records.md.
            N-310 RESULT 21:42 2026-12-05 burnt soft units on MP maps are wrecks (job softwrecks). Owner, asked
                  "shall I convert the 38 burnt soft units to wrecks and correct the K18 live barrel?": "fix them".
                  DONE [T]: build/mpwrecks/mpwrecks.js mode --soft-burnt, run by build/softwrecks/softwrecks.js (rerun
                  safe, second run 0). Only units the editor saved as destroyed (SkeletonSrc _xx); live usable cars,
                  trucks and guns stay live. 38 blocks: 3v3_burnt 15, 4v4_burnt 15, 3v3_tobruk_outskirts 3,
                  4v4_satsinsgerad 4, a_frontlines/2v2_the_hill_138 1. Wrecks: bedford_xx 26, blitz3_6eng_xx 4,
                  gmc_fuel_xx 5, sdkfz234_xx 2, qf6_xx 1 (all the saved SkeletonSrc name; defs exist, models found).
                  Same uid, Position, xform, Constrain, TexMod, UseDecal; actor lines dropped. No MID or Link use;
                  .mi Tags lines kept (armored_car 0xbea; tobruk ammo_normal_load, gun_brake, destroyed). Plates:
                  truck wrecks 0-2 mm (soft), sdkfz234_xx keeps live armour 8-30, qf6_xx barrel 29. Skipped 0.
            N-311 RESULT 21:42 2026-12-05 K18 barrel and other thin live barrels (job softwrecks), "fix them".
                  k18 is the 17 cm Kanone 18 (weapon 170mm_Kanone_18, donor 17cm_kanone), not a 10 cm gun. Live Gun
                  3 -> 59 [E] (barrel rule: measured mean wall 83.6 x 0.7, the figure 17cm_kanone.def has), Gun_rot
                  0 -> 7 (cradles 7). k18_xx gun 50 -> 59, gun_rot 50 -> 7. Other live barrels under 5 mm on guns:
                  pz_turret (Pz III turret emplacement, 50mm_kwk38) 3 -> 26 [E] as pz3j / pz3f (base def copied to the
                  mod path). Left by rule: brixia45 2.5 (mortar, sourced), 2_inch_mk_ii 3, 60mm_brandt_usa 3.5
                  (mortar tubes), nebelwerfer41 / 41_2 3, land_mattress 2 (rocket tubes and frames kept).
                  Scripts: nothing reads the figure; cannon.inc gun pierce rows (break roll, bighit destroy) now fire
                  only when a round beats 59 mm; the bighit test (bullet_hit) and blast wear do not use it.
            N-312 RESULT 21:42 2026-12-05 orphan scene blocks and gold rush (job softwrecks), "fix them". 116
                  {Inventory uid} blocks (38 soft + 78 left by mpwrecks) and 2 {Brain uid} blocks (tobruk combat.mi)
                  that name a unit now a wreck: commented out with a dated line. Inventory on an entity without an
                  inventory extender goes into the shared empty manager (eInventoryTypes.cpp:58); Brain needs an actor
                  (eSceneSerialize.cpp:593). Slicer blocks kept. 4v4_gold_rush pz6b_xx (no def) -> sdkfz182b_xx, the
                  King Tiger wreck with model pz6b_xx.mdl (live sdkfz182b uses pz6b.mdl). milint same, dupcheck OK.
            N-313 TEST 21:42 2026-12-05 softwrecks game checks: load 3v3_burnt, 3v3_tobruk_outskirts,
                  4v4_satsinsgerad, 2v2_the_hill_138, 4v4_gold_rush, 5v5_stalingrad_tractor_factory; wrecks stand in
                  place with their cut parts, no fire or fuel-truck blast, no crew, repair or capture; rifles pass the
                  truck wrecks; game.log has no Unknown entity, Unsupported entity type or SetSkeleton line. K18 and
                  pz_turret in the editor: rifles and small AP no longer break the gun; a big AP hit can.
                  Records: E:/arsenal-tmp/wave23/softwrecks.records.md.
            N-320 RESULT 22:04 2026-12-05 Axis minor shell loads (job axisminorammo) [T]. Owner: "Check that axis
                  minor have accurate amount of shells in total and of each type in their inventory by historical cases.
                  Cannon classes have fixed amount use Germany as a reference". 43 units of the axis_minor list (one
                  army, tagged 44) audited: 8 OK, 24 fixed, 11 unsure. Vehicles to historical stowage, towed guns to the
                  German load of their class (role + calibre). Notes: notes/robz-axis-minor-ammo.md; BALANCE 0zzzzzzz3.
                  Script build/axisminorammo/axisminorammo.js. Defect fixed: obice14940 had the 210 mm gun file, which
                  could not load its 149 mm rounds; now 149mm_obice. dupcheck, pricecheck, scorecheck OK.
            N-321 OPEN 22:04 2026-12-05 axisminorammo unsure loads [T], no source found, unchanged: as423 40,
                  fiataa35 480, m15_contraereo 1600, turan3 and turan3_vet 82, zrinyi1 82 (prototypes), 3ro 30, m149 and
                  m149_vet 20, brixia45 20 (no German light mortar class). pz6e_ace 40/40/6/5 is shared with ger_ss.
            N-322 OWNER 22:04 2026-12-05 axisminorammo question [T]: German standard loads carry 2-5 APCR / HEAT;
                  the special-crate rule keeps such rounds out of the standard inventory. Kept the German counts as the
                  reference and never added a special round (pick: keep).
                  CLOSED 22:35 2026-12-05 answered by the vehloads brief: add none, existing counts stay.
            N-323 OPEN 22:04 2026-12-05 axisminorammo machine-gun totals off the sources, not changed [T]: csaba39m
                  700 (3000), panhard_rom 2750 (3750, 1500 AP), ab41 1560 (1992), toldi1 2300 (2400),
                  turan2 3150 (1800), m7518 1104 (1108).
                  CLOSED 22:35 2026-12-05 vehloads set all to the sources (N-350).
            N-324 NOTE 22:04 2026-12-05 axisminorammo German inconsistencies (list only) [T]: flak18a 11 vs flak36a
                  20; flak38 720 vs 2cm_flakvierling38 400; flak41 100; pz2f 380 (180 real); sdkfz222 200 (180); pz6e 91
                  (92 real).
                  CLOSED 22:35 2026-12-05 vehloads: pz2f 180, sdkfz222 180; pz6e was 92 already (box 91 + 1
                  in the gun). Towed flak rows left (towed guns keep the German class).
            N-325 TEST 22:04 2026-12-05 axisminorammo game checks: inventories of the 24 fixed units; obice14940
                  fires its 149 mm rounds; Nimrod 640 and Turan I 101 show every stack; resupply fills to the new loads.
                  Records: E:/arsenal-tmp/wave23/axisminorammo.records.md.
            N-330 RESULT 22:16 2026-12-05 Mod findings sorted (job sortfix) [T]. Owner: "fix issues and build
                  tools as needed". 261 crash + silent rows: 78 fixed, 3 FALSE, 29 by design, 149 harmless, 2 open.
                  Fixed: 59 side_star map entities + Links (5v5_december, 5v5_disaster, 8v8_forest2), 7 dead Links
                  2v2_gsm_westland, 2 MID clashes 3v3_russy_2, m3grant boarder close, m19 anim name, human.inc
                  hand_right call, ger_ss vehicles_44 cw / cp, sdkfz182b_xx turret plates. type94 trio: the 1.pat
                  deletes work in the engine (eIOInit.cpp:195-229); refcheck BASE_WINS row is a tool fault.
                  Script build/sortfix/sortfix.js. CHANGES and BALANCE 0zzzzzzz4. refcheck, milint, keylint,
                  sdllint, ialint reruns clean on the fixed codes; dupcheck, scorecheck OK.
            N-331 OWNER 22:16 2026-12-05 sortfix questions [T], pick first: SS MG 42 tripod card cp 10 vs 5 on the
                  other MG 42 tripods (pick 5); soldiers.set:3407 eng_elite_tankcommander card, no breed, no user
                  (pick comment out); sdkfz182b_xx wreck mantlet 0 mm, live 117.4 (pick set it); 5v5_road_to_bagstogne
                  _day combat.mi 17 flags (pick keep); useUnitLevelRestrictions 0 (pick leave); all_flags task in 5
                  missions (pick leave, vanilla); 3ro doorback, m4a1_76w open_driver no door in the model (pick leave);
                  sdkfz251 models without pivot_back (pick leave); dead terrain branches mortar_ab_light, mortar_smoke
                  (pick leave).
                  CLOSED 22:45 2026-12-05 leftfix did the picks and the left items: cp 5, eng card
                  commented, mantlet 117.4, all_flags action commented, doors taken off, pivot_back added, dead terrain
                  branches commented; combat.mi flags and useUnitLevelRestrictions left as picked (N-360).
            N-332 OPEN 22:16 2026-12-05 sortfix for the coordinator [T]: t20_fin.def:157 tow_rope REF_ITEM_UNKNOWN
                  (axis minor inventory line, job axisminorammo); 3 JOINT_DEFINE_MISSING rows only with the blast test
                  range mod (ignored). Tool faults for a tool job: refcheck ignores N.pat delete / remap and mod.info
                  Delete; boarder rows on base-only lines rated silent; ialint should call tag-guarded branches with no
                  carrier unreachable. Records: E:/arsenal-tmp/wave23/sortfix.records.md.
                  PART CLOSED 22:45 2026-12-05 leftfix: t20_fin tow_rope commented out (N-360). The test range and
                  tool fault parts stay open.
            N-333 TEST 22:16 2026-12-05 sortfix game checks: 5v5_december, 5v5_disaster, 8v8_forest2, 2v2_gsm
                  _westland load with working flags, no "can't spawn entity" or "Link failed" lines; 3v3_russy_2
                  chickens; M3 Grant right boarding opens the gunner door; M19 crew seat pose; SS MG 42 tripod
                  capture speed; King Tiger Porsche wreck turret stops weak rounds (4v4_gold_rush).
            N-350 RESULT 22:35 2026-12-05 Historical vehicle loads (job vehloads) [T]. Owner: "Use historical loads
                  for the vehicles." 65 rows, 61 files: German sweep 45 units, Axis minor 20 units incl. MG totals.
                  On board = box + loaded in the weapons (German rule; pz6e was 92 already). Nimrod 640 [H]
                  (160 = clips). Notes: notes/robz-vehicle-loads.md, notes/robz-axis-minor-ammo.md; BALANCE 0zzzzzzz5.
                  Script build/vehloads/vehloads.js. Loadgate regenerated; dupcheck, pricecheck, scorecheck OK.
            N-351 OPEN 22:35 2026-12-05 vehloads loads with no clear source, unchanged [T]: as423 40, fiataa35 480,
                  m15_contraereo 1600, 3ro 30, grille / sdkfz138_1 19 (variant), stug3f / stug3f_8 54, stuh42 37,
                  np_sdkfz234_1 490 (250 vs 480), np_sdkfz250_10 101, np_sdkfz251_10 161, np_sdkfz250_7,
                  np_sdkfz251_17, sdkfz8 flak, sdkfz7_2, sdkfz250_11, pz1, pz1_ger2, pzkpfw756, pzkpfw38t_aufk.
                  CLOSED 23:16 2026-12-05 vehloads2 set them from history, GoH [G], MACE [M] or the nearest relative [E]
                  (N-380); fiataa35, 3ro and sdkfz250_11 kept.
            N-352 OWNER 22:35 2026-12-05 vehloads question [T]: Pz 38(t) 90 rounds, or 72 once a fourth man rode in
                  the turret (en.wikipedia). Set 90 (pick: 90).
                  CLOSED 23:16 2026-12-05 vehloads2 brief: Pz 38(t) stays 90.
            N-353 OWNER 22:35 2026-12-05 vehloads question [T]: totals cut, special counts kept, so APCR is now a
                  large share: pz2f 60 of 180, np_sdkfz231 80 of 200, np_sdkfz250_9 80 of 230, sdkfz222 40 of 180
                  (pick: keep, the rule says existing counts stay).
            N-354 OPEN 22:35 2026-12-05 vehloads German MG totals below the sources, listed only [T]: pz6e 3250
                  (4800), pz4h 1850 (3150), pz5g 1650 (4800-5100), pz3j 2550 (3750); no common factor.
                  CLOSED 23:16 2026-12-05 vehloads2 set 80 German units to the sources (N-380).
            N-355 NOTE 22:35 2026-12-05 vehloads defects met, not changed [T]: brummbar and brummbar_early load
                  "ammo bullet150 ger fg" while the box holds gers rounds; np_sdkfz234_3 has no main-gun weapon line.
                  CLOSED 23:16 2026-12-05 vehloads2: Brummbaer guns load the gers fg round; np_sdkfz234_3 has the line
                  as {Weapon ...} (game reads it, script fixed), on board 50 (N-380).
            N-356 TEST 22:35 2026-12-05 vehloads game checks: inventories of the changed units fit and show the
                  counts; shared bodies (hetzer, jagdpanther, nashorn, pz3_m) change base and SS units together;
                  panhard_rom MG fires the new reibel_belt ap; resupply fills to the new loads.
                  Records: E:/arsenal-tmp/wave23/vehloads.records.md.
            N-360 RESULT 22:45 2026-12-05 Owner list of the findings sort (job leftfix) [T]. Owner: "Do all
                  suggested. Fix the ones you left unchanged as you think best." 33 files. SS MG 42 tripod and ZB 53
                  seq cards cp 10 -> 5; sdkfz182b_xx wreck mantlet 0 -> 117.4; eng_elite_tankcommander card commented;
                  t20_fin tow_rope commented; all_flags task action commented in 5 skirmish missions (plays as before);
                  pivot_back added to 10 Sd.Kfz. 251 models (2.92 m, base 251); 21 dead mortar terrain branches
                  commented; 3ro doorback and m4a1_76w(_eng) open_driver taken off.
                  Left: 5v5_road_to_bagstogne_day combat.mi 17 flags (combat: bots off, score by kills, flags harmless).
                  Script build/leftfix/leftfix.js.
                  CHANGES, BALANCE 0zzzzzzz6. movlint, milint, ialint, refcheck, humlint clean on the fixed codes;
                  dupcheck, scorecheck, pricecheck OK.
            N-361 OWNER 22:45 2026-12-05 leftfix question [T]: the 5 skirmish missions could instead fail
                  task extraction_flag on defeat (what the trigger meant; the objective then shows failed).
                  Pick: leave commented.
            N-362 OPEN 22:45 2026-12-05 leftfix seen, not changed [T]: np_sdkfz251_17 and np_sdkfz250_7
                  models also have no pivot_back but movlint does not list them (tool question); 28 WARN_MI_LINK_REF
                  rows in 13 single player skirmish missions (not in the full check list; not from this job);
                  unit.reg second type1hmg_stan_fix block (base text, first wins).
            N-363 TEST 22:45 2026-12-05 leftfix game checks: Sd.Kfz. 251 variants drive and turn (no
                  pivot_back warning, turn circle like the base 251, no path trouble); SS MG 42 tripod card costs 5 CP;
                  King Tiger Porsche wreck mantlet stops weak rounds; the 5 skirmish missions end normally on defeat;
                  terrain hits of mortars unchanged; 3ro and M4A1 76 W crews board; t20_fin buys in MP with no item
                  error.
                  Records: E:/arsenal-tmp/wave23/leftfix.records.md.
            N-370 RESULT 22:58 2026-12-05 Price model tune (job pricetune) [T]. Owner: "Adjust the
                  price-model-current. Sniper should go 30, 30, the follow mg medium. Carbines epcial can just be
                  carbines high. flame gains 1 mp per skill level. Also japan mortar buy and soviet at rifle buy use
                  the single buy modifier and then sequence down to half the starting cost after 5 buys."
                  price_model.inc: snipers medium MP 30 30 35 45 50 52.5 55 57.5 60 62.5; flame medium MP 40 41 ...
                  49; m3_carbine in carbines high, the special tier commented out; families jap_knee and rus_at_rifle
                  100 87.5 75 62.5 50; {single_buy} rows jap_knee_mortar and soviet_at_rifle; knee mortar out of the
                  light_mortar hand class. 112 card prices in 21 files: snipers 74, flame 26, knee mortar 5, AT rifles
                  7, M3 0. pricecheck --sync 128 lines (incl. 14 hero comments). pricecheck --check, scorecheck,
                  dupcheck OK. Calculator {single_buy} rule + test section 11 (tools/pricecalc, PASS). CHANGES,
                  BALANCE 0zzzzzzz7, robz-price-model-current.md 3 / 7.1 / 7.4 / 9 / 10.2 / 10.6 / 11.0,
                  robz-price-rule.md.
            N-371 OWNER 22:58 2026-12-05 pricetune question [T]: the jap 42-43 type89mortarinf is a single card, not a
                  sequence; it was hand priced 90 and now costs buy 1 of the knee mortar rule, 23. Pick: keep 23
                  (owner: "japan mortar buy").
            N-372 OWNER 22:58 2026-12-05 pricetune question [T]: rus 41-42 at_rifles (71) and rus_guard at_rifles
                  (101) are single squad cards, not sequences; they got the single buy x 1.5 but no sequence. Pick:
                  keep; add sequences only if the owner wants buys 2 - 5 there too.
            N-373 OPEN 22:58 2026-12-05 pricetune seen, not changed [T]: soldier ;{price} rows in soldiers.set are
                  stale (sniper MP 70, kit 8) and were left as they are; a fresh seed from the owner sheet would give
                  the old sniper and flame tables (the rules file holds no MP tables); rules/robz.rules.inc still
                  lacks the kamikaze hand class (older gap); plan/reports copies of the price notes not updated; buy 5
                  of the knee mortar rounds 11.5 -> 12 (half up), not exactly half.
            N-374 TEST 22:58 2026-12-05 pricetune game checks: ger sniper card 79 MP, rus 2-man snipers 100; ger
                  flamers 54; jap 44-45 knee mortar buys 23 20 17 14 12 then 12; rus 43-45 AT rifle buys 66 58 50 41
                  33 then 33; rus 41-42 AT rifles 71, rus_guard 101; game.log clean after loading the rosters.
                  Records: E:/arsenal-tmp/wave23/pricetune.records.md.
            N-390 RESULT 23:11 2026-12-05 Light mortar prices (job pricetune2) [T]. Owner: "no the knee mortar is
                  light_mortar medium. as is the british 2 in if it has he. The Germand and American light mortars are
                  fixed price" price_model.inc: type89_grenadelauncher moved rifle_grenades medium -> light_mortar
                  medium; mortar_mkvii in smoke_only, medium by {when_carried "mortar_mkvii" "mortar50 eng fg"};
                  light_mortar_eng out of the light_mortar hand class (German 5 cm cards stay). 16 card prices in 9
                  files: jap 44-45 knee mortar buys 46 40 35 29 23 (were 23 20 17 14 12), 42-43 single 46,
                  type89_section 203; eng light_mortar_eng 170 / 140 -> 49; eng paratroopers 240, drop 288. pricecheck
                  --sync 18 lines; pricecheck --check, scorecheck, dupcheck OK; pricecalc test PASS. CHANGES, BALANCE
                  0zzzzzzz9, robz-price-model-current.md 3 / 7.1 / 7.4 / 9 / 11.00, robz-price-rule.md.
            N-391 ANSWERED 23:11 2026-12-05 N-371 (jap 42-43 knee mortar single card): owner: "no the knee mortar
                  is light_mortar medium". It stays buy 1 of the knee mortar rule, now 46. Closed.
            N-392 ANSWERED 23:11 2026-12-05 N-373 part: the knee mortar buy 5 no longer rounds (46 x 0.5 = 23
                  exact). Closed. Still open of N-373: stale soldier ;{price} rows (the calculator has no rows-only
                  mode: apply also rewrites every card comment and adds card_price lines in about 45 unit files), fresh
                  seed tables, kamikaze class in the rules file, plan/reports copies.
            N-393 OWNER 23:11 2026-12-05 pricetune2 question [T]: light_mortar_eng now costs 49 (2-man team,
                  member sum, mult 1; its mortar man is skill level 1) against 150 / 110 for the German 5 cm team, which
                  stays hand priced. Pick: keep 49 as the formula gives; a {single_buy} row like the knee mortar would
                  make it 56.
            N-394 OPEN 23:11 2026-12-05 pricetune2 seen, not changed [T]: usa 60mm_brandt_usa (220) and axis_minor
                  Brixia45_seq (100 75 50) are gun cards, hand priced by the vehicle rule, not members of the
                  light_mortar class; type99rifle_at (Japanese cup launcher) is rifles low, the rifle_grenades low (jap)
                  tier is empty; axis_minor card "22" is tagged mortar but is the Scotti 20 mm; eng 2_inch_mk_ii gun
                  entity used by no card; ger2 beutepanzer_t_34_85_hero has no calculator line (pricecheck note, not
                  from this job).
            N-395 TEST 23:11 2026-12-05 pricetune2 game checks: jap 44-45 knee mortar buys 46 40 35 29 23 then 23,
                  type89_section 203, jap 42-43 knee mortar 46; eng 2 inch team 49, paratroopers 240 and drop 288;
                  German 5 cm teams 150 / 110 and US 60 mm 220 unchanged; game.log clean after loading the rosters.
                  Records: E:/arsenal-tmp/wave23/pricetune2.records.md.
            N-380 RESULT 23:16 2026-12-05 German MG ammunition, two defects, loads with no source (job vehloads2) [T].
                  Owner: "For weapon loads adjust german mg ammo, fix the defects. Look at GoH and mace for the other
                  ammo loads you did not find a source on. Otherwise make an educated guess." vehloads.js rows own: 2:
                  80 MG rows (AP belt 40 % of the on-board total), 21 main-gun rows, 3 rows fixed; 94 defs and includes,
                  loadgate regenerated (--check ok); dupcheck, pricecheck --check, scorecheck --check OK. GoH loads are
                  real figures (12 of 14 German main-gun loads exact), no scaling. Notes: notes/robz-vehicle-loads.md;
                  CHANGES; BALANCE 0zzzzzzz8.
            N-381 OWNER 23:16 2026-12-05 vehloads2 question [T]: sdkfz7_2 set 300 [G]; one fan page gives 120 on the
                  vehicle plus 432 in the Sd.Ah. trailer (552). Pick: keep 300.
            N-382 OPEN 23:16 2026-12-05 vehloads2 seen, not changed [T]: pz1_ger2 carries MG 2280 but the Flakpanzer I
                  had no MG; np_sdkfz251_1 and _late hold {item "mg_mauser" "drum" "ammo" 2500} (odd quoting, left);
                  other halftrack MG loads (250/10, 251/10, 251/9, 251/1w, 251_1_stuka), soft vehicles and MG tripods
                  kept, no source; np_sdkfz251_9 also writes {Weapon ...} (works).
            N-383 OWNER 23:16 2026-12-05 vehloads2 question [T]: as423 (AS42 with 47/32) 41 -> 70 [E] as the Semovente
                  L40 da 47/32 and m15_contraereo 1720 -> 640 [W] only; no GoH or MACE Italian units. Pick: keep both.
            N-384 OWNER 23:16 2026-12-05 vehloads2 question [T]: conflicts settled by the pick: StuG III F 44 (QMS 54),
                  234/1 250 (en.wikipedia and QMS 480), Puma MG 1050 (GoH 3000), Panther G MG 4800 (QMS 6900 with the AA
                  MG), Pz IV G MG 3000 (US report 2250). Pick: keep.
            N-385 TEST 23:16 2026-12-05 vehloads2 game checks: Tiger E inventory shows 2600 + 1900 AP belts and every
                  stack fits; Brummbaer fires its first round and resupply fills gers fg; np_sdkfz234_3 shows 50 rounds;
                  Grille 15 (two gun objects load 3 + 1); 251/1 drums 2010 refill; loadgate full-load answers match.
                  Records: E:/arsenal-tmp/wave23/vehloads2.records.md.
            N-400 RESULT 23:41 2026-12-05 Interim rifle shot times and rifle prices (job boltprice) [T]. Owner: "store
                  this as a note. For now just move all bolts actions to 1.4 seconds except the lee enfield. Adjust
                  for veteran appropriately. Adjust snipers to the similar rifles. SKS and johnson to 0.4 fire rate.
                  Then recalculate the rifle firepower and apply the pricing table. Show me firepower and price of an
                  array of german squads" build/boltprice/boltprice.js: 23 rifle files (2.2 s bolt rifles -> 1.4,
                  their vets 1.65 -> 1.05, de_lisle 0.6 auto -> 1.4 single, mosin_s_elite 0.84 -> 1.05, sks and
                  johnson 0.6 -> 0.4); reloads, magazines unchanged. boltprice_model.js: rifles medium / high / vet MP
                  by rule B (factors 1.2436 / 1.4553 / 1.0795). 170 card prices in 24 unit files (all armies -6.3 %);
                  pricecheck --sync 192 lines; --check, scorecheck, dupcheck OK; sdllint and refcheck: no finding in
                  the changed files. Notes: robz-rifle-fire-rates.md (new), robz-price-model-current.md 3 / 11.000,
                  CHANGES, BALANCE 0zzzzzzzA / 0zzzzzzzB; rules file comment only.
            N-401 OWNER 23:41 2026-12-05 boltprice question [T]: de_lisle now fires single shots at 1.4 s but has no
                  bolt animation class (it never had one; its tag "autorifle" is kept, no script reads it). Pick: add
                  bolt_r140 after a look in game.
            N-402 OWNER 23:41 2026-12-05 boltprice question [T]: em3_mark1 (Lee-Enfield rifle grenade launcher) is an
                  item of rifles medium, so the eng rifle grenadiers got cheaper with the de_lisle change. Pick: keep;
                  price it by rifle_grenades medium with a {when_carried} row in a later price job.
            N-403 OPEN 23:41 2026-12-05 boltprice seen, not changed [T]: 6 jap cards stay 1 - 2 MP off the calculator
                  (riflemans_t96_42_4, riflemans_42_4, elites_ig_42, riflemans_t96_4, riflemans_4, elites_ig); off
                  before this job, not moved by it. sks has no price tier (falls to rifles medium as undetermined).
                  The elite squad rules E3 / E6 of priceadvice are not applied. The historical timings of
                  robz-rifle-fire-rates.md section 5 wait for the N-404 timing test.
            N-404 TEST 23:41 2026-12-05 boltprice game checks, shot time: time one rifleman firing at a static target
                  for 60 s per changed group and note shots and reloads: a 2.2 s group rifle (e.g. carcano_m91, m1903,
                  type38rifle) now 1.4 s (about 23 rounds a minute with reloads), a vet of that group 1.05 s, de_lisle
                  single shots at 1.4 s with no burst, mosin_s_elite 1.05 s, sks and johnson 0.4 s inside a magazine;
                  compare with a Mauser man (1.4 s, 7.5 s reload). Watch that the bolt animation ends before the next
                  shot.
            N-405 TEST 23:41 2026-12-05 boltprice game checks, prices: buy panel shows ger gebirgsjager_42 220, ger2
                  riflemans 192, ger_ss lssah_pzgrens_44 395, eng riflemans_scot 151, jap elites_42 265, ger
                  volksgrens_sturm 114; game.log clean after loading the rosters. Records:
                  E:/arsenal-tmp/wave23/boltprice.records.md.
            N-420 RESULT 23:56 2026-12-05 MG ammunition 250, Breda-SAFAT price, T-70 prices (job mgcap) [T]. Owner:
                  "Adjust breda safat and type 92 heavy mg to max ammo of 250. Increase breda safat price to mg34
                  stan/laffette price. Check breda saffat abm. Increase t70 prices by 20mp." build/mgcap/mgcap.js:
                  Breda-SAFAT stand 2000 -> 250 rounds (belt 50 + box 200), Type 92 / Type 1 HMG stands 510 / 1030 ->
                  250 (strip 30 + box 220); Breda card 75 -> 130 (ger 1944 MG 34 Lafette); T-70 cards 280 / 280 / 230
                  / 330 -> 300 / 300 / 250 / 350, score = cost. abm: no stand MG has one, nothing changed. dupcheck,
                  scorecheck --check, pricecheck --check OK. Notes: CHANGES, BALANCE 0zzzzzzzC.
            N-421 OWNER 23:56 2026-12-05 mgcap question [T]: resupply fills gun + box only up to the box stock of the
                  def (engine rule), so a refilled Breda holds 200 and a refilled Type 92 220, not 250. Exact 250 both
                  ways needs the gun to start empty or the box at 250 (start 300 / 280). Pick: keep (start 250, refill
                  200 / 220).
            N-422 OWNER 23:56 2026-12-05 mgcap question [T]: the Breda-SAFAT weapon (set/stuff/mgun/breda_safat88) has
                  the bipod accuracy macro accuracy_mgun (tripods: accuracy_mgun_mount), a short burst table 100 .. 80
                  (tripods 100 .. 20) and the pattern reload 5 s (tripods 9 s). Not changed (owner: abm = the abm
                  macros). Pick: move it to accuracy_mgun_mount and the tripod burst table.
            N-423 OWNER 23:56 2026-12-05 mgcap question [T]: type1hmg_stan_fix (fixed Type 1 HMG on map bunkers, no
                  card) keeps 6000 rounds in the box. Pick: keep (map emplacement).
            N-424 OPEN 23:56 2026-12-05 mgcap seen, not changed [T]: rus_guard/vehicles_43.set (old format, not
                  included by any units_*.set) has t70 280; hero cards stalins_gamble_hero (rus, 4 hero points, T-60 +
                  T-70) and static_defence_hero (axis_minor, 10 hero points, with the Breda) unchanged. The Breda
                  model has its close sequence commented out (close.anm is in the folder): the stand does not fold
                  when moved. Pick: leave.
            N-425 TEST 23:56 2026-12-05 mgcap game checks: Breda-SAFAT stand (axis_minor) shows 50 loaded + 200 in the
                  box, fires and reloads 50-round belts, refills at an Italian box to 200; Type 92 stand (jap) 30 +
                  220, refills at a Japanese box to 220; buy panel: Breda 130, rus T-70 300 (42, 43) / 250 (44-45),
                  guard T-70 350; game.log clean. Records: E:/arsenal-tmp/wave23/mgcap.records.md.
            N-420 CORRECTED 00:02 2026-12-06 owner 2026-12-05: "no the safat and type 92 keep the same total ammo as
                  the laffetes have but their magazine size was to go to 250". Done (mgcap2, build/mgcap/mgcap2.js)
                  [T]: Breda-SAFAT stand belt 250 + box 500, belt change 9 s; Type 92 stand magazine 250 + box 500,
                  reload 9 s; total 750 = MG 34 Lafette (gun 250 + 400 + 100 AP). Type 1 HMG stands back to 30 + 480 /
                  30 + 1000, weapon type1hmg keeps 30 and 1.5 s by explicit lines. Italian bredasafat_belt supply cap
                  200 -> 250. Prices and T-70 as before. dupcheck, scorecheck --check, pricecheck --check OK. CHANGES
                  and BALANCE 0zzzzzzzC updated.
            N-421 ANSWERED 00:02 2026-12-06 by the N-420 correction: start is 750, not 250. Left from it as N-426.
            N-423 ANSWERED 00:02 2026-12-06 by the N-420 correction: the Type 1 HMG stands were not named; type1_stan,
                  type1hmg_stan and type1hmg_stan_fix keep their loads.
            N-426 OWNER 00:02 2026-12-06 mgcap2 question [T]: a supply box refills gun + box only to min(box {max},
                  box stock of the def) = 250 with the MG belt cap of 250 (owner "Adjust mg ammo resupplies to 250
                  max"), so the Breda, the Type 92 and the MG 34 / MG 42 Lafettes all refill to 250, not to 750; even
                  without the cap the box stock 500 is the limit. Pick: keep (same rule as the Lafettes).
            N-427 TEST 00:02 2026-12-06 mgcap2 game checks: Breda-SAFAT stand shows 250 loaded + 500 in the box, fires
                  a full 250 belt, belt change about 9 s, refills at an Italian box to 250; Type 92 stand 250 + 500,
                  reload about 9 s; Type 1 HMG stand still 30-round strips, 1.5 s; game.log clean. Records:
                  E:/arsenal-tmp/wave23/mgcap2.records.md.
            N-440 OWNER 00:09 2026-12-06 rifleclass question [I]: the rifle grenade launchers em3_mark1, type99rifle_at,
                  type99rifle_he went to rifle_grenades medium (owner rule: launcher = medium unless {when_carried}).
                  The tier rifle_grenades low_jap (MP -1 -1 10 15 20 25 30) is still empty; the Japanese launchers
                  could use it instead (jap rifle grenadier L3 20.05 -> 10.05, riflemans cards about 10 lower).
                  Pick: keep medium.
            N-441 OWNER 00:09 2026-12-06 rifleclass question [V soldiers.set]: sniper CP that is off the snipers
                  table, left as it is (only CW followed CP): level_20_v2 cp 4.55 (model 3.34 / 2.77), level_47_v2
                  cp 7 (model 5.19 / 3.34); shared defines whose CP differs from the sniper model CP: level_45 (1.56,
                  jap model 2.05, also holds jap/elite_ig2_scoped), level_61 (also usa/usa_raiderdemo), level_104,
                  level_116 (2.97 vs 3.99), level_173, level_174, das_reich. The Japanese sniper define level_45
                  keeps score 35 (calculator MP now 40). Pick: leave the game rows; a define split is its own job.
            N-442 FOUND 00:09 2026-12-06 rifleclass, report only [V data]: brixia45_m35 (45 mm Brixia mortar in
                  stuff/rifle) has no class and no breed; mgun/johnson_m1941 is not in the model and no breed
                  carries it; jap/bazooker3 and eng/squadleader2 carry type99rifle_at / em3_mark1 but have no price
                  row or card; rus/sturmovik3 (the only SKS carrier) is not priced; soldier.set:571 holds
                  ki_at_stick at level_14 but soldier.set is in no units list; years_soldiers.set rows (jap sniper,
                  sniper2, the vet_N fallschirm / devil brigade grenadiers) use their own defines, not the model;
                  "ammo type99_grenade fg" is not in the model. Pick: leave.
            N-443 FOUND 00:09 2026-12-06 rifleclass [V calc.js]: suggestion 1 (Panzerfaust add-on CP to one fifth)
                  changes nothing: the calculator adds only the add-on MP; soldier CP = main weapon CP curve +
                  throwable CP (example ger_volksgren_pzfst: {addon 2.25} {cp 0.42} = rifles low L2 + 0.02). The pzf
                  CP rows stay. Pick: leave (or a new rule if the owner wants add-on CP counted).
            N-444 FOUND 00:09 2026-12-06 rifleclass [V robz.rules.inc]: the rifle_grenades CP rows come from the
                  owner sheet, so a fresh seed would bring back 2.77 .. 5.19 and the L3 10; only price_model.inc
                  holds the new rows. Pick: fix the sheet when it is next exported.
            N-445 TEST 00:09 2026-12-06 rifleclass game checks: buy panel eng riflemans 190, jap riflemans_42 174,
                  usa paramarines 234 (1942), devils_brigade 255, jap snipers 60; a Japanese sniper (sniper,
                  jap_sniper_type97) can build a tree from the inventory; the lunge mine man (ki_gata_koho_hero)
                  shows cp 0.25; a sniper capture weight equals his CP; game.log clean. Records:
                  E:/arsenal-tmp/wave23/rifleclass.records.md.
            N-460 RESULT 00:36 2026-12-06 macrofix done [T], owner 2026-12-06 on the macrodev audit:
                  "Fix all of them as you suggest for the above."
                  build/macrofix/macrofix.js, 78 edits in 66 files, old lines kept as comments: abm k61_fix zenite,
                  k18 and 120mm_l50 howitzer, pg1 abm_mgun (+ armor.inc include), Black Prince abm_high, five car
                  guns abm_low_v4 (define added to car.ext); 15 weapon outliers S1-S3 R1-R4 G1-G6; maxim, maxim_inv,
                  breda_safat88 on accuracy_mgun_mount (Breda MG 34 tripod burst table); 22 direct-fire howitzers
                  RelaxationTime 0.0001; AA 20mm_m35, 20mm_s18_100, 20mm_fka_wz, 37mm_flak43, 40mm_bofors_36m,
                  12mm_vickers50 RelaxationTime 0 (37mm_m1a2 already had 0); breda_m35, fka_wz, bofors_36m
                  AimingTolerance 0.1; 128mm_l61, 128mm_pak44, 76mm_m43 hand zeroing off; doublebazooka spreading
                  4. Checks: dupcheck OK, sdllint 0 new findings, refcheck 0 new findings, rerun changes nothing.
                  BALANCE 0zzzzzzzE. Records: E:/arsenal-tmp/wave23/macrofix.records.md.
            N-461 RESULT 00:36 2026-12-06 macrofix J [T], owner 2026-12-06:
                  "Increase rifle grenade weapon accuracy by 20%". Read as spread radius / 1.2,
                  in every fire mode of the 5 launchers (k98_gewehrgranat 10 / 4 / 5.5 / 5.5,
                  garand_grenade 9 / 7, em3_mark1 7, type99rifle_at 5.5, type99rifle_he 9). Pick: keep the reading.
            N-462 OWNER 00:36 2026-12-06 macrofix question [V data]: stand MGs whose weapon file is shared with
                  vehicles stay on accuracy_mgun: degtyarev_stan(+_fix) use ds (gaz67b, m72, pg1 too), browning_stan
                  (+_fix) use browning_m19 (40+ tanks, cars), zb53_stan uses zb53 (marder_3h, pzkpfw38t_b,
                  tacam_r2). ds_mount and browning_m19_mount exist (mount accuracy, reload 9 not 12, own burst
                  table); zb53 has no _mount. Pick: point the stands at the _mount files and add a zb53_mount.
            N-463 FOUND 00:36 2026-12-06 macrofix seen, not changed: sg_43, breda_37, hotchkiss1914 (+t, t_pol) and
                  fiat_65 are the carried form (inventory item, no stand unit uses them; sg_43_mount exists);
                  fiat_14 is the Lancia 1ZM vehicle MG; mg151 and 23mm_vya keep AimingTolerance 40 (aircraft guns,
                  strafing); pg1_single has the same missing MG abm block as pg1; buzogany spreading 3.7. Audit rows
                  outside this job: suomi burst, mkb42, boyes, type44_carbine, vsg, fg42_sc; guns without
                  range_zenite (20mm_solothurn, 30mm_mk103x2); two-macro files (75mm_m75_18, _27); no-pattern guns
                  (37mm_hori, 37mm_m5); dead keys (spreading beside a table, PrepareTime on guns, boost before
                  sa_zeroing). Pick: leave for a cleanup pass.
            N-464 TEST 00:36 2026-12-06 macrofix game checks: k61_fix fires at a plane while the gun turns (zenite
                  penalty), k18 and 120mm_l50 load and fire indirect, pg1 boat MG fires while moving (no log error on
                  accuracy_by_motion), a maxim stand and the Breda-SAFAT stand fire tight bursts, a direct-fire
                  howitzer (105mm_l31_2 Wespe) fires at once after aiming, a rifle grenade lands tighter; game.log
                  clean. Records: E:/arsenal-tmp/wave23/macrofix.records.md.
            N-462 CLOSED 00:55 2026-12-06 standmount, owner 2026-12-06: "Yes, mount versions". degtyarev_stan (+_fix) ->
                  ds_mount, browning_stan (+_fix) -> browning_m19_mount, zb53_stan -> zb53_mount (new, from zb53).
                  Vehicles keep ds / browning_m19 / zb53. Result N-470.
            N-463 UPDATE 00:55 2026-12-06 standmount: pg1_single done as pg1 (armor.inc include, local abm_mgun
                  16/0.5/4/0.8/1.2/2.0, ("abm_mgun") on the MG place). The file came from build/singleonly/
                  vehicles.js (now --legacy only); a legacy rerun would drop the fix. The rest of N-463 stays open.
            N-470 RESULT 00:55 2026-12-06 standmount done [T]: build/standmount/standmount.js, 19 edits in 11 files
                  + new set/stuff/mgun/zb53_mount (from zb53: reload 8 -> 9, tripod burst table, accuracy_mgun_mount).
                  Stands: ds -> ds_mount, browning_m19 -> browning_m19_mount (reload 12 -> 9, burst tail 50 30 10
                  -> 60 40 20, accuracy_mgun_mount). Ammo, belts, damage, rate of fire, box loads unchanged. Saved
                  stand weapons renamed in 3v3_malmedy 01.mi (1) and 8v8_mogilev 0.mi (3). zb53_mount added to
                  human_jam_models.inc, desc mgun.inc text, range_scale.rules.inc. No price row needed (the price
                  model lists no mgun items). Checks: dupcheck OK, sdllint 3 findings (all old), refcheck --scope mod
                  188 (none new), pricecheck and scorecheck OK, rangescale check 0, rerun changes nothing.
                  BALANCE 0zzzzzzzF. Records: E:/arsenal-tmp/wave23/standmount.records.md.
            N-471 OWNER 00:55 2026-12-06 standmount question [V data]: the DS and M1919 stands now reach 150, not
                  130: ds_mount and browning_m19_mount set {range 150 150}, the mounted MG class of the range
                  rules (maxim, sg_43_mount, zb53 stands are 150 too). Pick: keep 150.
            N-472 FOUND 00:55 2026-12-06 standmount [V]: human_jam_models.inc was out of date before this job
                  (jam-models-gen.js --check: type99rifle_he and uber_browning missing). zb53_mount was added by
                  hand where the generator puts it. Pick: rerun the generator in a later job (its output also
                  drops the hand comments).
            N-473 TEST 00:55 2026-12-06 standmount game checks: a degtyarev_stan, a browning_stan and a zb53_stan
                  fire tight bursts and reload in 9 s; the weapon name shows (zb53_stan: "TK vz. 37 mounted");
                  the placed stands on 3v3_malmedy and 8v8_mogilev carry the mount weapon; a tank with
                  browning_m19 and a Pz 38(t) with zb53 still reload in 12 / 8 s; pg1_single boat MG fires while
                  moving with no log error on accuracy_by_motion; game.log clean.
            N-480 RESULT 01:09 2026-12-06 pricefill done [T], owner 2026-12-06: "make sure the bazooka man and squad
                  leaders have the relavant prices. Johnson is an auto rifle as already said. We are not doing the elite
                  squad rules". build/pricefill/pricefill.js: soldiers.set rows mp/jap/bazooker3 level_200
                  (type99rifle_at, rifle_grenades medium, rifle L3: MP 20.1, CP / CW / score 0.6 / 0.6 / 20.1) and
                  mp/eng/squadleader2 level_201 (em3_mark1, same class, rifle L3: MP 20.4, 0.66 / 0.66 / 20.4); was no
                  row. Both are on no card: 0 card prices changed. price_model.inc: johnson_m1941 (stuff mgun) in
                  auto_rifle medium (skill perk mgun by skill_from_item; no breed carries it); helmet1_jap, cap_eng in
                  helmet (0). The rules file has the Johnson item too; pricecalc test PASS; pricecheck and scorecheck
                  OK. Elite squad rules not done (owner declined). BALANCE 0zzzzzzzG. Records:
                  E:/arsenal-tmp/wave23/pricefill.records.md.
            N-481 OWNER 01:09 2026-12-06 pricefill question [V data]: rus_guard/vehicles_43.set:96 rifle_platoon_hero
                  (side rus, hero card) names rus/penal_rifle x30 and rus/penal_smg x3: no breed file in the mod or the
                  base game, no price row (the hero spawns no men; member sum 0). Pick: point the card at rus/rus_rifle
                  and rus/rus_smg (the 1943 rifle and smg men) unless penal breeds are to be made.
            N-482 FOUND 01:09 2026-12-06 pricefill [V calculator]: the pistol tank crew breeds price 0 by the model
                  (pistol flat 0) on the tankmans / tankcrew cards of every army (17 breeds, 2 hero cards); those cards
                  are hand priced by the tank_crew class, so no card is off. Pick: leave.
            N-483 FOUND 01:09 2026-12-06 pricefill [V calculator]: items in no price group, priced 0 (ammunition is kit
                  0 anyway): ammo bar_mag ap, dt29_mag ap, garand_clip ap, mg_mauser belt ap, springfield_belt ap,
                  springfield_clip ap, type99_grenade fg. Pick: add them to the ammo group (price 0) in the next model
                  pass.
            N-484 FOUND 01:09 2026-12-06 pricefill, report only [V data]: brixia45_m35 (stuff rifle) is in no class and
                  no breed carries it; rus/sturmovik3 (the only SKS carrier) has no price row and is on no card (no card
                  holds it; only commented-out lines name sturmovik3_40 / _42); ;{price} lines of soldier rows: 320
                  differ from what the calculator writes now (example flamers 40 -> 42, jap_rifle_grenadier 9.05 ->
                  20.05) and 344 rows have none (330 in years_soldiers.set); comment only, the game reads the level
                  define. Pick: refresh the soldier lines in one pass (as rifleclass_rows.js did), keep
                  years_soldiers.set as it is.
            N-485 TEST 01:09 2026-12-06 pricefill game checks: game.log has no error on level_200 / level_201 or the two
                  new rows; a placed jap/bazooker3 or eng/squadleader2 (editor or mission) gives 20 kill score; buy
                  panel prices of every card unchanged.
            N-490 RESULT 04:36 2026-12-06 autosmoke done [T], owner 2026-12-06: "the auto smoke needs to delay in its
                  response of at least 5 seconds. It needs to be delayed by the stun effect and needs to be stopped if
                  the tank bails or the hull becomes destroyed or damaged. For infantry they must not be dead or knocked
                  out." Correction the same day: "The smoke countdown does not start until the stun or knockdown ends".
                  Vehicle (vehicle.inc define robz_asv): launch at the end of a 5.0-5.4 s countdown (was 0.5 s after the
                  hit); the countdown starts at the hit or, if stunned, at the stun end; a new stun restarts it from its
                  end. Stun mark: new tag robz_stun in define crew_shock (general_scripts_defines.inc, every mod stun
                  goes through it) plus a call robz_asv_stun. Dropped on bail (able select 0, not operatable, destroyed)
                  or hull damage (not work "body"), at the start, at each hit (robz_asv.inc robz_asv_watch), at define
                  crew_bail and at the launch. Infantry (human.inc): throw at the end of a 5.0-5.6 s countdown (was 0.5
                  s); a knocked-down man (senseless) waits, a knockdown in the countdown restarts it; dead or in a
                  vehicle drops it; the readied grenade is kept (count now taken at the throw). Cooldowns 20 s now run
                  from the launch / throw. Alerts robz_asv_wait_cap, robz_auto_smoke_none_at_throw. ialint and sdllint:
                  no new finding. BALANCE 0zzzzzzzH. Records: E:/arsenal-tmp/wave23/autosmoke.records.md.
            N-491 ANSWERED 2026-12-06 (kept, Set 225): a knockdown and a knock-out are the same state to a script
                  (senseless); a man still down 40 s [E] after the hit is taken as knocked out and his throw is dropped
                  (grenade kept). Pick: keep 40 s.
            N-492 ANSWERED 2026-12-06 (kept, Set 225): "hull damaged" read as any part tagged body broken or destroyed,
                  so a vehicle with a red hull gives no auto smoke at all until repaired (the hit that breaks the hull
                  gives none either). Pick: keep.
            N-493 FOUND 04:36 2026-12-06 autosmoke [V file]: the knock-outs written out in tank.inc (about 25, another
                  job's file) bail through their own crew_emit lines, not define crew_bail: they drop a pending launch
                  at the next hit or at the launch (able select 0, destroyed or crew gone), not at once. No message
                  tells the player that an auto smoke was dropped. The hand buttons (throw_smoke_mass_on_self, the 4th
                  readied grenade of the auto smoke order) still throw at once: player orders, not auto responses. Pick:
                  leave.
            N-494 TEST 04:36 2026-12-06 autosmoke game checks (cases E32-003..E32-007, E31-003..E31-005 in
                  E:/arsenal-tmp/pbtest/effects-131.md): launcher tank hit by a 37 mm AP: "Auto smoke" 5 s or more after
                  the hit, never before; a stun (crew_shock) at the hit or in the countdown: smoke 5 s or more after the
                  weapons come back; a hit that bails the crew or breaks the hull: no smoke; armed man hit: smoke 5 s or
                  more after; killed or knocked down: none while down; game.log has no ROBZ-ALERT robz_asv_* /
                  robz_auto_smoke_* line.
            N-500 DONE 06:35 2026-12-06 effdiag [V trace + file, T game]: owner "Plan out a testing editor
                  scenario so you can confirm all the blast and penetration systems are working as intended"
                  and "you are mostly looking for the new script effects added in 1.31". Diagnosis of pbtest
                  run1 b1_01..b1_05. Fixed: the shared blocks of define
                  damage_process_bullet_hit (tank.inc; Hit: popups, hit sounds, dust) ran once per class row, 7 times
                  per hit; now once per hit, entity tag rhl_once set in tank.inc, cleared in tank_light / medium /
                  heavy / armoredcar.inc before the first and after the last row, alert robz_hl_once_stale. No roll,
                  damage or tag outside %staff was repeated (only sound rolls). BALANCE 0zzzzzzzI. Records:
                  E:/arsenal-tmp/wave23/effdiag.records.md.
            N-501 ANSWERED / DONE [T] 08:25 2026-12-06 launcherfix (owner "yes", Set 226). Was: QUESTION 06:35
                  2026-12-06 effdiag [V file]: tank/tank_light.inc has two rows staff(shell_big fg)
                  (about l.1890 and l.2040, different values), so a shell_big fg hit on a light tank rolls spall, seat
                  kills and ammo fire twice. The same fault in tank_heavy.inc was commented out 2026-12-04. Pick:
                  comment out the second, weaker row (keep the first), as done for heavy.
                  Done: tank_light.inc l.2035-2066, row commented out (not deleted), see N-512.
            N-502 FOUND 06:35 2026-12-06 effdiag [V engine code]: a mission {Tags} line replaces all instance tags
                  of the unit (eSceneSerialize.cpp ApplyTagRecords -> eGameEntity::SetTags, m_tags = tags), so the
                  def {tag} lines (LOADGATE robz_ckv / robz_pm_* / robz_prk_* / robz_nxt_*, SAFETYGEN sgf_* / sgr_*)
                  are gone on every tagged unit. pbtest tags every target: alerts robz_prop_tag_missing,
                  robz_nx_base_tag_missing, robz_af_step_none, robz_ck_box_tags_missing in run1 are test faults, and
                  every pool, module, cook-off and explosion case of batch 1 ran without its def tags (void). Also
                  true for any mission maker who tags a RobZ vehicle. Pick: pbtest writes the def tags into its
                  {Tags} line (tool job); a note for mission makers in the RobZ docs.
            N-503 TEST 06:35 2026-12-06 effdiag game checks, rerun after N-502: E36 any tank hit: one "Hit: ..."
                  popup per volume hit, no ROBZ-ALERT robz_hl_once_stale; E01 needs a classed round (37 mm Pak 36 AP
                  has no highvel class by owner 113.2, so no spall by design): 50 mm Pak 38 or 75 mm on a front it
                  does not pierce; E07 needs 10+ engine pierces (3 of 14 shots reached the engine, rolls 0.42 0.32
                  0.29 vs 0.25); E20-001 must hit volume gun (shots hit shield and wheel); E01-002 aim stays on the
                  track (4 shots went on into the hull); E13 E18 E19 S29 rerun after N-502.
            N-510 TEST 08:03 2026-12-06 effdiag2 (run2 diagnosis, no mod change; records effdiag2.records.md):
                  every run2 FAIL left to check is a test fault or works as written. E01-001 / S10-001: the 50 mm
                  Pak 38 APC (bullet50.gerl.apc) has no highvel class by owner 113.2 (about 0.4-0.7 MJ), so no spall
                  row runs (my N-503 advice to use it was wrong); use 75 mm Pak 40 APCBC (highvel_medium) and at least
                  60 front hits on the Tiger II (front spall 0.075 x 0.7: 26 hits give 0 spall 25 % of the time).
                  E28-001: the tyre did go flat (wheelright1 broken 3828068) but the 5-19 s delay ran after the
                  SCRIPT window closed, so the "Tyre flat" line was never written. E29-001: 0 of 10 rzt_shoot rifle
                  rounds touched the man (no bullet_hit, no HEALTH2, health 110). E30-001: 17 of 22 men died in the
                  burst, 5 far-zone rolls at 0.30 all failed (P 0.17). E30-002: the "AI" men were user_control 1
                  (Player 15, no AI player), so bleeding is right for them. E32-003: the round fell short (ground
                  ricochet) and the Pz II F has no smoke launcher. S33: both robz_pierce_ko_twice are one 88 mm round
                  knocking out by ammo fire on body1 and again by damage count on engine; robz_open_dead_vehicle is a
                  KV-2 whose ammo blew up between the burst and its 0.05 s roll: guards worked.
            N-511 ANSWERED / DONE [T] 08:25 2026-12-06 launcherfix (see N-512). Was: Q 08:03 2026-12-06 effdiag2
                  (owner): a rifle bullet breaks a rocket launcher (BM-13 rails, 2 mm,
                  robz_rocket_launchers.inc "break any hit"); case E21-002 expected it not to. Should rifle and MG
                  bullets break launchers? Pick: yes, keep it (a holed rail or rocket motor is real, "easy to break");
                  the test case changes instead.
                  Owner 2026-12-06: "yes but it should require penetration of the ammo if it's loaded as the
                  cutoff for the no explosion cook off". Bullets keep breaking launchers (no change).
            N-512 DONE [T] 08:25 2026-12-06 launcherfix [V file, T game]: (A) robz_rocket_launchers.inc: the
                  direct-hit cook-off of a loaded launcher (round class 2 and up, chance 1, unchanged) now also needs
                  the round to pierce the tube volume: the test moved from {on bullet_hit} (runs before the pen
                  test) to a new {on pierce} (round passed the tube wall or rail into the rockets), blocks robz_rl
                  and m4calliope. Any hit still breaks the launcher. HE (fg) rounds never pierce (engine
                  detonationThickness 2): their direct hit only breaks it; their blast line (E over 4 on a tube)
                  is unchanged. The rocket casing has no own volume (bm13.mdl), so the tube volume is the only
                  plate tested [I]; no casing figure added. New alert robz_rl_pierce_fg. (B) tank_light.inc:
                  second staff(shell_big fg) row commented out (N-501). ialint: 25 findings before and after,
                  identical. BALANCE 0zzzzzzzJ, 0zzzzzzzK. Records: E:/arsenal-tmp/wave23/launcherfix.records.md.
            N-513 ANSWERED / DONE [T] 08:38 2026-12-06 launcherfix round 2 (owner "yes": the cutoff covers both).
                  Was: Q 08:25 2026-12-06 launcherfix (owner): does the penetration cutoff also cover the blast
                  line (a burst of E over 4 on a tube cooks a loaded launcher off with no penetration) and rifle /
                  MG rounds that pierce the tube (class under 2, today they only break it)? Pick: keep both as
                  now: a very close heavy burst is the 2026-12-05 "high energy very close" order, and a rifle
                  round is not taken to set a rocket off.
            N-514 TEST 08:25 2026-12-06 launcherfix game checks: loaded BM-13, side shot on the rails: 7.92 mm
                  rifle: Main gun damaged, no events; 76 mm or 75 mm AP (pierces 2 mm): 16 events, launcher
                  destroyed at 7.5 s; 75 mm HE direct hit on the rails: broken only, no events (unless its blast
                  is over E 4 on the tube volume); empty (after a salvo): AP only breaks it. Light tank hit by a
                  shell_big fg round (105 mm HE): one shell_big fg row runs (trace: one spall / kill roll set).
                  game.log: no ROBZ-ALERT robz_rl_pierce_fg.
                  Round 2 (08:38, N-513 "yes"): robz_rocket_launchers.inc: any round that pierces the tube of a
                  loaded launcher cooks it off, class under 2 too (class test commented out in robz_rl_hit_round);
                  the blast cook-off line (E over 4) is commented out in both blocks, the blast break stays. ialint
                  identical. BALANCE 0zzzzzzzL. Checks now: loaded BM-13, 7.92 mm rifle ball on the rails at short
                  range (pierces 2 mm): cook-off, 16 events, launcher destroyed at 7.5 s; SMG round (1.9 mm): break
                  only; heavy HE burst beside or on a loaded launcher: break only, no cook-off unless a fragment
                  pierces the tube (then the trace shows pierce vol=gun); 5 mm Nebelwerfer 28/32 crates: rifle ball
                  at long range (real over 200 m): break only. The old E21-002 case becomes a MUST cook-off.
            N-515 DONE [T] 08:47 2026-12-06 launcherfix round 3 [V file, T game]: owner "Auto deploy
                  smoke should be off by default". Before: vehicle auto smoke was ON for every launcher vehicle
                  (no robz_asv_off tag = ON; player, AI, bot and mission units alike; the bots use it only through
                  this default, they never press the button). Squad auto smoke (infantry) was already OFF for
                  everyone: only the button order readies a grenade (tag robz_auto_smoke); bots never use it.
                  Now: a player vehicle (user_control) is OFF until its button sets tag robz_asv_on; the first
                  press says Auto smoke ON (it said OFF before). AI and bot vehicles unchanged (ON). vehicle.inc
                  define robz_asv (button and robz_asv_go), robz_asv.inc header, actionbar.inc hint ("OFF from the
                  start for your own vehicles"). Infantry: no change needed. Alert robz_asv_on_off_both. ialint:
                  same 25 findings (line shifts only). BALANCE 0zzzzzzzM.
            N-516 TEST 08:47 2026-12-06 launcherfix round 3 game checks: own Pz IV H with launchers, hit by a
                  75 mm AP that pierces: no smoke; press the button once: "Auto smoke ON", next pierce: smoke 5 s
                  or more later; press again: "Auto smoke OFF", no smoke. An AI / bot launcher vehicle: smoke after
                  a pierce without any press. A vehicle placed for the player in a mission: OFF. A player vehicle
                  taken over by the AI keeps robz_asv_off from its last player state [I]. game.log: no ROBZ-ALERT
                  robz_asv_on_off_both. Squad auto smoke: men without the order never drop smoke.
            N-517 DONE [T] 08:57 2026-12-06 launcherfix round 4 [V file, T game]: owner "Your pick" to: remove the up
                  part for tanks, keep a small sideways rock (whole vehicles hopped when destroyed). tank.inc blocks
                  light, medium and heavy tank (blast_hit energy rows and _explosion): 13 whole-vehicle impulses, up
                  part removed, dir capped at 1 m/s (light 6, medium 4 and 1.5, heavy 2.5 were higher). The up-only
                  line (light _explosion) and the two dir-only _explosion lines (medium 0.2, heavy 0.1) are commented
                  out: impulse dir follows the event direction, and with none (fire or timer path into _explosion) it
                  is straight up (eIA_GameEntity.cpp:210-213 [V]). On blast_hit the direction runs burst to vehicle,
                  so a burst below the hull can still lift by at most the dir value (1 m/s) [I]. imp() in
                  damage_process_bullet_hit: all 27 uses are imp(0), no change. Tear pieces, turrets, armoured cars,
                  cars, guns, humans untouched (list in the records). No chance or damage number changed, no alert (no
                  condition added). ialint: same 25. BALANCE 0zzzzzzzN.
            N-518 TEST 08:57 2026-12-06 launcherfix round 4 game checks: kill a light, a medium and a heavy tank with
                  a big HE or a 150 mm burst beside it and with an ammo explosion (fire): no hop, at most a small
                  sideways rock; turret and torn parts still fly. An HE burst under the belly: lift small [I].
                  Armoured car and car kills unchanged. game.log: no new errors from tank.inc.
            N-520 TEST 11:01 2026-12-06 r3notes (S33, mod data; fix proposed, not applied): alert
                  robz_mantlet_gun_turret_tag on pz6bh mantlet hits (run3c b1_01 game.log:1576). The def blocks
                  {tags "-turret mantlet_gun"} are one string; the engine reads one string into a new set first
                  (eTags.cpp:77-128), so the "-turret" word removes nothing and the volume keeps the turret tag of
                  macro armor_mantlet (tank_unarmed.ext:552): runtime tags mantlet|turret|mantlet_gun [V hitreport
                  LIST]. A mantlet pierce then runs the turret branch (tank.inc:1601 before :1622): turret damage
                  count, "Penetration", turret explosive / destroy / break and ammo fire rolls. 169 mantlet volumes
                  in 169 vehicle defs (251 one-string blocks in 245 files, three forms). Fix: separate strings
                  {tags "-turret" "mantlet_gun"} by a byte-safe script (E:/arsenal-tmp/wave23/r3notes.records.md).
                  Same engine rule: ju-52.def:53 and ju-52_single.def:53 {tags "-body"} remove nothing either.
            N-521 TEST 11:01 2026-12-06 r3notes: E32-003 (MUST auto smoke) can be cancelled by a random crew
                  bail when the 50 mm APC pierces the Pz IV G hull front (run3e). Pick: grade VOID when crew_out
                  comes before the launch (tools/pbtest).
            N-522 TEST 11:01 2026-12-06 r3notes: E25-001 OBSERVE, 0 "Fire bottle broke inside the fighting
                  compartment" in 10 landed throws (run3b); the bottle {on contact} may break on the rim. Needs a
                  synthetic bottle burst inside or a mod-side check.
            N-523 TEST 11:01 2026-12-06 r3notes: E21-002 OBSERVE until the launcher change (N-512, N-513) is in
                  the game copy; then a MUST cook-off: rifle ball on the rails of a loaded BM-13.
            N-524 TEST 11:01 2026-12-06 r3notes: S13-001 VOID (run2, run3): the binomial grader counts `RZT shot`
                  marks that runner cases do not write. Grader fix in tools/pbtest.
            N-525 TEST 11:01 2026-12-06 r3notes: a shot with more than about 4 popups loses the oldest before the
                  picture ("70% Degraded From Total Damage", "Crew injured"). Mod popup lifetime not changed; the
                  log is the record. Owner call if popups should stay longer.
                  19:36 2026-12-06 explained by popup1 [I from V source]: the same vehicle and the same part tag
                  within 1 s replace the earlier line (ui_damage_report.cpp:151-171); "Penetration", "N% Degraded",
                  "Early Bailing" and the total-damage knock-out all used the tag penetration. popfix1 puts the end
                  lines on their own tag "end", and rifle rounds no longer print "Degraded" (N-582, N-583).
            N-526 TEST 11:01 2026-12-06 r3notes: E22 keeps the MUST-NOT handler robz_gw_ko (outside batch 1):
                  check it is not a roll called on every burst before batch 2.
            N-527 TEST 11:01 2026-12-06 r3notes: batches 2-4 not run; the full plan has 28 source failures
                  (S30/S31: no mg42 / dshk shooter unit, no fuel volume on sdkfz251_1).
            N-528 TEST 11:01 2026-12-06 r3notes: the 2026-12-06 script changes need their own cases after the
                  deploy (not in the round 3 game copy): launcher cook-off by pierce (N-514), player auto smoke off
                  (N-516), no tank hop (N-518), light tank duplicate row off (N-514). List with must / must-not:
                  notes/robz-blast-pen-test-results.md section 7.
            N-530 DONE 11:15 2026-12-06 mantletfix (fix of N-520, S33): the 251 one-string tag blocks with a "-turret"
                  word (245 files, 169 vehicle defs; forms "-turret mantlet_gun" 196, "turret -turret mantlet_gun"
                  32, "-turret mantlet mantlet_gun" 23) are now one string per tag, {tags "-turret" "mantlet_gun"}.
                  Engine: eTags.cpp:117-120 one string = new set, "-" lost; :121-131 separate strings, Apply ->
                  Remove [V source]. Script, rerun safe: build/mantlettags/mantlettags.js (+ README.md). Census
                  after: 258 mantlet_gun volumes, 0 still turret. tank_unarmed.ext :550 and :580 comments corrected.
                  Not run in the game [T]: S33-001 on b1_01, no robz_mantlet_gun_turret_tag, pz6bh LIST tags
                  mantlet|mantlet_gun, a mantlet pierce gives only gun rows, no "50% Degraded" from it.
            N-531 DONE 11:15 2026-12-06 mantletfix: su122.def mantlet2 (tags mantlet2|gun|mantlet_gun) has no mantlet
                  tag, so a pierce there now runs no mantlet rows (tank.inc pierce chain has no mantlet2 branch);
                  only the gun row (gun_hit, pierce_gun_main) runs. Before it ran the turret branch. Pick: add
                  "mantlet" as its own string to su122.def:101 so it takes the mantlet rows like the main mantlet.
                  DONE 15:46 2026-12-06 mantletplate (owner 2026-12-06: "do the mantlet fix and wreck fix as you
                  suggest"): su122.def:102 now {tags "-turret" "mantlet" "mantlet_gun"}: a pierce runs the mantlet rows.
                  Not run [T]. Commit: 6fdc59aed
            N-532 DONE 11:15 2026-12-06 mantletfix: 22 mantlet volumes also carry the gun tag (su76 x2, grant_m3 x2,
                  hetzer x3, jagdpanzer_iv_l48 x2, 12 M4 defs, su122 mantlet2): a pierce rolls gun_hit AND the
                  mantlet gun break (two gun break rolls). Was gun_hit plus the turret branch. Pick: leave, the
                  gun row is the barrel behind the mantlet; owner call if one roll is wanted.
                  DONE 15:46 2026-12-06 mantletplate (owner 2026-12-06: "do the mantlet fix and wreck fix as you
                  suggest"): tank.inc mantlet pierce branch: gun rows only when the volume is not also tagged gun
                  (gun_hit rolled). Not run [T]. Commit: 6fdc59aed
            N-533 DONE 11:15 2026-12-06 mantletfix: ju-52.def:53 and ju-52_single.def:53 {tags "-body"} (engine
                  volume) remove nothing: one string goes the new-set path. A spelling that works exists,
                  {tags "-body" "-body"} (two strings, both Apply -> Remove) [I from source]. Left as is: plane
                  damage, not part of this fix. Pick: apply it with the airborne job after an owner yes.
                  DONE 15:46 2026-12-06 mantletplate (owner 2026-12-06: "do the mantlet fix and wreck fix as you
                  suggest"): ju-52.def:54, ju-52_single.def:54 now {tags "-body" "-body"}; engine tags engine,
                  inflammable. Not run [T]. Commit: 6fdc59aed
            N-534 OPEN 11:15 2026-12-06 mantletfix: tool models still treat "-x" inside one string as a removal:
                  C:/dev/as64/src/tools/lib/goharmour.js:202 applyProps [I] and the wave7 order proof. Tool job.
            N-535 OPEN 15:46 2026-12-06 mantletplate: 24 mantlet rows (not wrecks) got no 0.1 mm plate, left for
                  a clean deploy. (a) casemate or open mount, no turret bone or plate outside the turret volumes:
                  jagdpanther x3, brummbar_early, stug4g x2, hummel, m12gmc x2 (mantlet, mantlet1, mantlet3),
                  sdkfz250_11, sdkfz7_2; (b) hull gun, plate would sit on the turret bone: grant_m3, grant_m3r;
                  (c) leak over 15 % (mantlet outline not over the gap): sturmtiger, marder_3h, wespe x2, crusaderi,
                  crusaderics, crusaderii; (d) model only in the game: black_prince. Pick: (a) plate tagged body
                  (the casemate is the "turret" there) after an owner yes; (b) plate on the hull bone, tag body;
                  (c) hand-placed boxes; (d) copy the model into the mod with the plate. Survey and plans:
                  E:/arsenal-tmp/wave23/mantletplate/rerun.out.txt. Not run in the game [T].
            N-536 DONE 15:46 2026-12-06 mantletplate: decision 3.1 SUPERSEDED (owner 2026-12-06: "Just piercing the
                  mantlet should only damage the gun"). tank_unarmed.ext armor_mantlet / armor_spa_mantlet
                  {tags "mantlet turret"} -> {tags "mantlet" "mantlet_gun"}. 35 defs move from turret to gun
                  group: centurion, churchill_mk_vii, ho-ri, ho-ri_1, is3, bt5, marder_3h, pz2f, tacam_t60, archer,
                  m4a1_76w, m4a1_76w_eng, pz3_l, pz3j, pz3e, pz3f, pz3f_ger2, pz3_m, pz3_m_flamer, pz3_m_ss, pz4d,
                  pz4e, pz4f, pz4j, pz4j_vet, sig33b, stug3e, ot34_2, t34_3_elite, t34_3_43, t34_3_fin,
                  t34_3_fin_vet, t34_41, t34_42, t34_42m. 16 plates added (BALANCE.md 0zzzzzzzP). Not run [T].
            N-537 OPEN 15:46 2026-12-06 mantletplate (run 5 alert robz_mantlet_gun_turret_tag on t34_2, kv1): cause is
                  the sub-mod robz shrapnel canister, not the main mod. It holds stale whole-file copies of 48
                  defs (build/gen_copies.js); 21 still have the one-string {tags "-turret mantlet_gun"} block, so
                  the volume keeps turret when the sub-mod is on: kv1, kv1_42, kv1_guard, kv1s, kv1s_42,
                  kv1s_guard, kv1_40, kv1_41, kv8_41, m5a1, m5a1_eng, su76, su76_guard, t26, t70, t70_guard,
                  m3grant, t34_0, ot34_2, t34_2, t34_2_guard. Its m3grant.def copy also lacks the new plate block
                  (the plate then has no turret tag; alert robz_mantlet_plate_no_turret covers it). Pick: rerun
                  node "E:/RobZ Realism/robz shrapnel canister/build/gen_copies.js" before the pack (outside this
                  job's write tree), then repack that sub-mod.
            N-538 OPEN 15:46 2026-12-06 mantletplate: 38 mantlet rows (not wrecks) still have no mantlet_gun tag.
                  kv1s mantlet2 x3 is a turret cheek on purpose; ho-ri_1 x2 and sdkfz250_11 carry gun. Model-only
                  mantlets: ba11, m8grayhound, mk2daimler x3, np_sdkfz234_3, staghound_mk3, ho-ni_3, l335, l335c,
                  l35lf, m18, wespe x2, hummel, m7 x2, mk6 x2, nashorn x3, m12gmc x2. A pierce there runs the
                  mantlet rows (gun only) and also the spall rows; sdkfz7_2 mantlet carries turret, so its pierce
                  runs the turret branch. List: E:/arsenal-tmp/wave23/mantletplate/census.out.txt. Pick: tag them
                  mantlet_gun in the next round, after the plate test passes.
            N-539 OPEN 15:46 2026-12-06 mantletplate: thin plate side effects [I]: a round through mantlet and plate
                  shows "Penetration" twice (mantlet, then turret line); a rifle or MG round that pierces a thin
                  mantlet (ostwind 7 mm, welberwind) goes on through the 0.1 mm plate and runs the turret bullet
                  rows; HE never reaches the plate (stops on any plate of 2 mm and up). Pick: leave, the round is
                  inside the turret then.
            N-540 Q 15:50 2026-12-06 run5diag (owner): the pen grader (tools/pbtest lib.js) fails a hit more than
                  3 deg off the planned angle although pen, plate and effective thickness all match: S01-019 026 029
                  035 047, S09-006 031 036 053 060 (S09-060: pen 86 against eff 83.4, the pierce is right). Grade
                  against the logged angle, call an unseen shot VOID and re-grade the run 5 logs? Pick: yes, and
                  re-aim S09-050 (multi-facet turret front) and S09-061 (hit the barrel). Until then all 12 stay
                  in the rerun list. Records: E:/arsenal-tmp/wave23/run5diag.records.md part 2.
            N-541 OPEN 15:50 2026-12-06 run5diag: passed then failed, dropped from the reruns, investigate later on
                  the owner's order (owner 2026-12-06: "Anything that passed and then failed can be dropped for now
                  with a note to investigate later on my orders"): S29-004, S17-001, E07-001, E19-001, E21-002,
                  E32-001, E32-003, S33-001. E07-001: 6 of 40 shots ran, none hit the engine (rig). E19-001: rear
                  plate HE goes to the hull pool, P(no engine hit in 5) about 0.40 (chance, case design). Evidence:
                  notes/robz-blast-pen-test-results.md table 3.
            N-542 TEST 15:50 2026-12-06 run5diag: E38-005 (emptied BM-13) not proven: in run 5 the entity_state
                  tag_add showed no rl_fired in any target tag list. The tag is now also written in the target's
                  mission {Tags} line (tools/pbtest build.js) [T]. If run 6 is VOID again (robz_rl_reloaded or a
                  spawn handler removes the tag before the hit), mark the case not testable by mission.
            N-543 OPEN 15:50 2026-12-06 run5diag: S11 gun break chance FAILs against armorsim, not diagnosed:
                  S11-001 0 of 10 at p 1, S11-003 5 in 4 shots at p 1, S11-004 4 of 10 at p 0. In the rerun list.
            N-544 OPEN 15:50 2026-12-06 run5diag: not diagnosed: S24-002 (AT mine beside the tanks) logs a blast
                  layer charge 3, r 3-8 that is not in the plan (run5-b4 b4_17 hitreport 15); S27-003 (launcher
                  warhead) has no BLAST2 line. Both in the rerun list.
            N-545 OPEN 15:50 2026-12-06 run5diag / wreckfix: tool gap: sdllint checks syntax only, so it passes a
                  .mdl whose top-level block is not a keyword of its def's entity class (the 8 wreck models with
                  {Obstacle} under a plain {entity {Extension}} def: 0 findings on the broken pak43_x.mdl; the game
                  says unexpected token and the mission does not load). obscheck sized the obstacles without
                  checking the def class. Tool job: fix-later row for the tools repo, area lint.
            N-546 DONE [T] 15:50 2026-12-06 wreckfix third pass (owner 2026-12-06: "wrecks should just be
                  entities, drop the obstacles"; answers the run5diag question on game_entity wrecks). The 8 wreck
                  models bl45_x, bs3_x, 105mm_m2a1_x, m30_1938_x, pak43_x, pak44_x, tacam_t60_x, tacam_t60_xx lost
                  the {Obstacle "wreck"} block of 2026-12-04 and its comments, one dated owner line in their place;
                  every def using them stays plain entity (byte-identical to 58aa83682). The game_entity defs and
                  the 4 new base defs of the second pass are gone. Mod commit 396b9aae7. These 8 wrecks no longer
                  block pathing, as before 2026-12-04; the other wrecks keep their 2026-12-04 obstacle. Game check
                  [T]: run 6 loads b4_06 (S12-002..005) with no "unexpected token"; each of the 8 wrecks spawns
                  (gun killed or placed) and units path through its spot; game.log clean.
            N-547 DONE [T] 15:50 2026-12-06 cardcrash (owner 2026-12-06 "Do 1"): AS64 crash at match load, "to_lower
                  returned error 15. src=543 dst=512": a card whose content is 512 bytes or more after macro
                  expansion kills the load on every exe (engine makes the content a tag, 512-byte buffer). Only
                  sturmkampfgruppe_hero(ger) is over: 543 bytes (ger/vehicles_44.set:184, macro v229) since the
                  2026-11-29 card fix put the AT soldier back (%9 -> %n9; it was 509 bytes with the soldier
                  missing). Every match with a German player in a set that lets "44" hero cards through dies.
                  Which fix: the old 509-byte text (AT soldier missing, as in earlier releases), short alias breeds
                  for v229 (every soldier kept, about 176 bytes off), or changed card content? Pick: alias breeds;
                  the old 509-byte text only as a stopgap if a release must go out first. After any fix: rerun
                  node E:/arsenal-tmp/wave23/cardcrash/cardlen.js, then one MP start with a German player in 1944
                  [T]. Records: E:/arsenal-tmp/wave23/cardcrash.records.md.
                  Closed 16:02 2026-12-06 cardfix1: alias breeds mp/ger/skg_* (each includes its ger_pzgren_pio_*),
                  card 543 -> 361 bytes, commit 40f72a602. The in-game test stays open as N-552.
            N-548 OPEN 15:50 2026-12-06 cardcrash: watch list, card content 400-511 bytes (one edit from the crash):
                  hungarian_mobile_unit_hero(axis_minor) 494 (axis_minor/vehicles.set:142),
                  bersaglieri_motorcycle(axis_minor) 487 (axis_minor/squads.set:45),
                  volksgrenadier_sturm_platoon_hero(ger) 413 (ger/vehicles_44.set:172). Vanilla: none over 400.
                  Rule: every card change reruns cardlen.js; nothing over 511.
                  Standing rule (16:02 2026-12-06 cardfix1): every multiplayer card's content, after macro expansion,
                  stays at 511 bytes or less (512+ crashes the match load on every exe). After every card or
                  card-macro change run node E:/arsenal-tmp/wave23/cardcrash/cardlen.js <mod> <game>. The skg_* aliases
                  stay in step with ger_pzgren_pio_* (name texts in localization/desc/mod/human/ger.inc, soldiers.set).
            N-549 TEST 15:50 2026-12-06 cardcrash [I]: v229 glues every ")" to the last soldier (mp/%s/%n9)), so
                  no ")" token reaches the content parser and the group is never closed; the second Nebelwerfer may
                  spawn while the first is still the open vehicle and go in as its cargo. Game check [T]: buy the
                  card, both Nebelwerfers stand on their own with 2 crew each. Fix rides on N-547 (alias breeds
                  leave room for " )" with a space).
                  16:02 2026-12-06 cardfix1: the card now has 150 bytes of room for the fix. Pick: check in the same
                  game run (N-552); fix with " )" only if the second Nebelwerfer comes out wrong.
            N-550 OPEN 15:50 2026-12-06 cardcrash: engine defect, described only (owner rule: no AS64 engine
                  changes for now): the multiplayer card loader turns the whole card content into a tag, which
                  has a fixed lower-case buffer, so long content kills the load (the purchase path has the same
                  flaw); the space-split reader also has no bound on a single very long word. The engine fix is
                  to keep the content a plain string; the mod path is to keep every card at 511 bytes or less.
            N-551 HELD 15:50 2026-12-06 run5diag: test run 6 held back by the owner. 63 cases (60 never passed +
                  S32-001..003), plan E:/arsenal-tmp/pbtest/plan6 (cases.json keeps all 333), rerun list
                  E:/arsenal-tmp/wave23/run5diag/rerun-ids.txt; test sub-mod rebuilt with 25 missions. The builder
                  cleared the git-tracked run 5 mission files that were not rebuilt (git still has them). Before
                  run 6 or a pack: N-537 (stale whole-file copies in the sub-mod robz shrapnel canister), N-540.
            N-552 TEST 16:02 2026-12-06 cardfix1 (owner "Do 1", from N-547): sturmkampfgruppe_hero(ger) uses the
                  short alias breeds mp/ger/skg_* (include files), content 543 -> 361 bytes, commit 40f72a602. Game
                  check [T]: start an MP match with a German player in 1944 (it loads), buy the card, count per
                  half-track nine pioneers (squad leader, three pioneers, flamer, two MG, MG assistant, Panzerschreck),
                  names and portraits as the pzgren_pios squad, kit and rank the same; both Nebelwerfers stand with 2
                  crew each (N-549, same run). Not packed yet: the game copy has the 543-byte card until the next pack.
                  Records: E:/arsenal-tmp/wave23/cardfix1.records.md.
            N-553 OPEN 16:02 2026-12-06 cardfix1: cosmetic leftovers of the skg_* alias breeds, no fix without an
                  engine change: kill and damage statistics key on the breed name, so these soldiers count as skg_*
                  in any per-breed tally [I]; the editor soldier library lists the 8 aliases as extra entries with the
                  same names; the example comment at vehicles.set:1761 still names the old breeds (comment only).
            N-554 RULE 16:02 2026-12-06 owner: "move the backups out of E:\RobZ Realism\robz realism mod 1.31.0.
                  Make it a rule to not do this again". Done: .arsenal-undo (18131 files), .mapviz-backup (314) and
                  nine veterancy_generic.inc.bak moved to E:\RobZ Realism\backups\from-mod-tree-20261206 (git
                  ignored); about 18140 files left git tracking, commit 2bb6e2e00. Standing rule: no backup, undo copy
                  or .bak inside the mod folder; tools change in progress in the tools repo. Open for the owner, left
                  in place (look like original content): unit_icon_small/kanon_17cm_00 - copy.tga; sound
                  hit/medium/metal_whistle "bullet hit metal d 11 - copy.wav"; texture/fx/_bmp/smoke/dirtblack.tga/NN
                  copy.tga. Keep, rename or delete?
            N-555 TEST 17:46 2026-12-06 loadscan/lanloop: in-game check [T] of the 50 load fixes (commits
                  9c3b7b40a, d3192e792, 36b14e8fd; CHANGES "Load crashes ... 50 defs"). Buy and spawn MG34/MG42
                  Lafette (ger, ger2, ss), Type 92, Flak 36, 76 mm M1909, 44M Buzoganyveto (tube still breaks as
                  2 mm), one of the 30 MG defs and the Sd.Kfz. 251/10; load 01_usa-overlord,
                  02_ger-skirmish/01_ger-caen and 05_jap-skirmish/01_jap-khalkhingol; destroy a Japanese trench on
                  4v4_bulge and a Chi-Ri II; game.log clean. LAN loop (9 bots, 6v6_lublin): Units 1944-1945 clean
                  for 5.7 min; Units 41 about 2 min clean, then stopped on the owner order; Units 42, 43, 44, 45
                  not run. Records: E:/arsenal-tmp/wave23/loadscan, lanloop, loadfix .records.md.
            N-556 HELD 17:46 2026-12-06 lanloop: the CAR copy entity/-vehicle/car/np_sdkfz251_1/np_sdkfz251_10.def:176
                  still calls turret_speed_medium35 on a model with no turret bone (the btr copy is fixed,
                  36b14e8fd). Not read now (the engine keeps the btr copy, 12-05 note); a "Block terminator
                  expected" load crash if it ever is read [T]. Pick: comment it out the same way (no effect).
                  18:33 2026-12-06 owner: "Note everything else and leave it for now": noted and parked.
            N-557 OPEN 17:46 2026-12-06 loadscan: not covered by the load scan: readers other than entity, armor
                  and volume (extender, weaponry, chassis, brain, views, stuff, breed) not emulated block by block;
                  set/** meaning beyond syntax; {extension "file"} and {skeleton "file"} sub-reads; pak content
                  (same text as the loose tree); whether a def is read at match start or at first spawn.
            N-558 OPEN 17:46 2026-12-06 loadscan: map/multi/2v2_junction/0.mi lines 2-3 include
                  skirmish_units6(usa).mi and skirmish_script6(usa).mi, present in no layer: "File not found" when
                  the 0.mi is read [I]. Base content of 2026-11-16. Pick: drop the two include lines.
            N-559 OPEN 17:46 2026-12-06 loadscan: 36 entity names on mod maps match no def in any layer; the engine
                  warns "can't spawn entity" and skips them (no crash), the objects are missing on the map.
                  3v3_sidi_abdel_rahman 14 names (spain_mauser_m1893 x117, mauzer_b x123, spain_mauser_m1916 x92 ...),
                  4v4_stanlingrad_2 9, 5v5_narva 6, 5v5_december side_star x59, pool_benz2a_burn (desert_hills,
                  december and remixes), a_frontlines pool_benz2a/pool_dirta, 3v3_malmedy
                  radiostation_field_eng_01, 8v8_mogilev horse_double. All from the 2026-11-16 base import.
                  List: E:/arsenal-tmp/wave23/loadscan/maps.json (miss).
            N-560 OPEN 17:46 2026-12-06 lanloop: non-fatal log messages of the clean LAN run (round 4, 94 findings,
                  none fatal): card riflemans2(axis_minor) not found (x14, that bot bought only 4 units); 8 "No
                  Stuff found ... (may lead to crash)" items: ammo_box_axm_inf '7,5x55 ammo' and '9x19b ammo',
                  ammo_box_us_inf 'bazooka ap cumulative_small ammo', shell_cu_47 'bullet47 cu',
                  steyer_pistol_1912 'modele_1935', grenade_type97_dummy, spider_spade, hun_shell_105_heat
                  'bullet105_hun cu' [T]; missing sounds weapon/reload/breda30_reload and weapon/reload/mosin;
                  about 83 unknown props (vision_cannon_*_vet / _elite / maximum_vet / low_vet on guard, vet and
                  elite guns, vision_lev00/03, open_door2 on botond); volumes naming missing bones (botond,
                  botond_x, botond_xx, np_sdkfz250_9_xx and others); "No MIP levels!" on Japanese skins and
                  helmets (00_jap_ija). Log: E:/arsenal-tmp/wave23/lanloop/round4/game.log.
            N-561 OPEN 17:46 2026-12-06 loadscan/lanloop: proposed lint rules for the deploy check and for every
                  job that inserts lines at the top of defs: (1) the entity type word comes first, after includes
                  are expanded (eEntityRaw.cpp:166-170); (2) a bone named by a macro or bone block exists in the
                  model; (3) no {volume} inside a {volume} (eGameEntityVolume.cpp:75-88). Scanners to build on:
                  E:/arsenal-tmp/wave23/loadscan/scan.js, lanloop/scan/bonescan.js and nestvol.js. Tools repo work.
            N-562 HELD 17:46 2026-12-06 deploy: the deployed copy still lacks the ;SDL first-line markers (strip.js
                  6b77e688a) until the next full deploy; the engine ignores them, so no effect in game. The
                  pakpatch backups in build/deploy/backup/pakpatch-2026-12-06* (about 3 GB each) can be deleted
                  after that deploy.
                  18:33 2026-12-06 owner: "Note everything else and leave it for now": noted and parked.
            N-563 HELD 17:46 2026-12-06 tools repo: the no-backup change (rule N-554) is done and not committed;
                  3 test failures unrelated to it: GUI share page clash count, registry lacks pbtest, sarif-all
                  jointload.
                  18:33 2026-12-06 owner: "Note everything else and leave it for now": noted and parked.
            N-564 DONE 17:46 2026-12-06 spawnall: editor spawn-all sweep of every entity name.
                  18:33 2026-12-06 done: 6249 names, 5 stopped the editor, all 5 fixed and retested PASS (CHANGES
                  "Editor spawn-all sweep"); 0 crashes after the fix. Non-fatal finds N-566 to N-575. Records:
                  E:/arsenal-tmp/wave23/spawnall.records.md.
            N-565 OPEN 18:33 2026-12-06 spawnall: jap_bunker_can has no gun now (its gun_nest named pak40_bun, which
                  exists nowhere; line commented out, commit 0a03e000f). Owner to name the gun if one is wanted; else it
                  stays empty.
            N-566 TEST 18:33 2026-12-06 spawnall: grenade_mine_o33 / _z33 load (no crash) but log "No Stuff found" for
                  the tags 'poland_o33 grenade' / 'poland_z33 grenade' (.def:7) and, on the placed wz33, 'wz33'
                  (wz33.def:5); also Unknown props "grenade_mine" (.def:20). Check in play [T]: lay both mines, set them
                  off, game.log.
            N-567 OPEN 18:33 2026-12-06 spawnall: jap_army_ig_rifle2 copied skin.ply logs "Mesh repaired" (31 bad
                  tangents, jap_army_rifle.mdl:286) and "No MIP levels" on 3 .dds; warnings only, the skin loads.
            N-568 OPEN 18:33 2026-12-06 spawnall: non-fatal "No Stuff found for tags ... (may lead to crash)" on 714
                  entities, 694 distinct tags: weapon / ammo / item defs whose stuff tag matches no stuff entry; no
                  crash on spawn. List: E:/arsenal-tmp/wave23/spawnall/failing.tsv. Related: N-560.
            N-569 OPEN 18:33 2026-12-06 spawnall: "Unknown props" on 351 entities. Top: wall 102, wood_stamp 100,
                  fire_light 30, burning 18, open_door2 14, one 12, smoke 11, grenade_mine 10. "heavy tow" (8) is in use
                  on purpose, not a finding.
            N-570 OPEN 18:33 2026-12-06 spawnall: "Undefined material for entity" on 192 entities: shells, bullets,
                  torpedoes, ditches; smoke_launcher_grenade children (43 lines after load).
            N-571 OPEN 18:33 2026-12-06 spawnall: collider profile not found on 5: torpedo_mas, torpedo_sb,
                  torpedo_uboat ('torpedo'), canister ('canister', service/slicer/canister.def:7), tow_gun_signal.
            N-572 OPEN 18:33 2026-12-06 spawnall: Bone "tent" not found in structure on 3: ardenn_trench_baza_3_ger,
                  _jap, _usa (.def:19).
            N-573 OPEN 18:33 2026-12-06 spawnall: unknown sound file in 2 mission batches, not tied to one def:
                  'vehicle/tracks/1', 'vehicle/engine/1' (sa_0005), 'explosion/vehic_die_new' (sa_0045).
            N-574 NOTE 18:33 2026-12-06 spawnall: warning kinds (2178 entities with warnings only): Volume names bone ""
                  which its model lacks, volume left out 1311; Mesh repaired 402; No MIP levels about 200; Using bump
                  material on non-bump geometry 81; No obstacle ID (no count). No action planned.
            N-575 NOTE 18:33 2026-12-06 spawnall: not covered by the sweep: editor load only (no play, AI, scripts,
                  interactions or damage; "delete" = scene closed by the next load); breeds from set/breed not placed;
                  66 names with two .def paths: only the one the engine keeps; 1718 .def files under texture/ (not
                  entities); base game entities the mod does not replace; render faults outside the camera view; 333
                  after-load lines not tied to one entity (results.json summary.unplacedAfterLoad).
            N-576 OPEN 18:33 2026-12-06 spawnall: junction mods/robz_spawnall is kept in the game mods folder and points
                  to E:/arsenal-tmp/wave23/spawnall/mod/robz_spawnall. Remove it when the sweeps are over; needs the
                  owner yes.
            N-577 TEST 18:33 2026-12-06 spawnall: the 5 sweep fixes (bul-elite-smg, grenade_mine_o33, grenade_mine_z33,
                  jap_army_ig_rifle2, jap_bunker_can) are not yet seen in a played match [T]: buy or place each,
                  game.log clean.
            N-578 HELD 18:33 2026-12-06 owner parked: files named "copy" in the mod (unit_icon_small/kanon_17cm_00 -
                  copy.tga, sound "bullet hit metal d 11 - copy.wav", texture/fx/_bmp/smoke/dirtblack.tga/NN copy.tga;
                  from N-554): keep or remove. Owner: "Note everything else and leave it for now". Left in place.
            N-579 HELD 18:33 2026-12-06 owner parked: pak backups under build/deploy/backup, about 23 GB (6 folders:
                  2026-12-06_162753 and 5 pakpatch-2026-12-06*), stay until the owner says. Related: N-562.
            N-580 TEST 19:36 2026-12-06 scrfix1 (cook1; owner "same tank cook off fx multiple times"), commit 25f0d2ec3,
                  in the game copy by pakpatch, not run. Game checks [T]:
                  - Pz IV H, AP into the turret rack until "Burnt out" (af_burn): flash and sound 0-25 s only, then
                    nothing for 11 min; game.log no ROBZ-ALERT robz_ck_*.
                  - Half-track knocked out with the explosion gate shut: one slow cook-off, ends by 420 s.
                  - Molotov or flamethrower on a burnt tank: no tank_fuel_die fireballs, no repeated crew line;
                    robz_fuel_fire_on_wreck may print (that is the guard catching it).
                  Records: E:/arsenal-tmp/wave23/cook1.records.md, scrfix1.records.md part 1.
            N-581 TEST 19:36 2026-12-06 scrfix1 (wear1; owner "Set it to speed low ..."), commit 25f0d2ec3, in the game
                  copy, not run. Game checks [T]:
                  - W1-1 Cromwell (or any tracked tank): console sp_drive <uid> shows limit fast before the hit.
                  - W1-2 HE into the hull (bands h / d) until red "Drive Train Damaged: Top Speed Cut": sp_drive shows
                    limit slow; a fast move on a flat road tops out at about 0.45 x the governed top (Cromwell about
                    19 km/h); direct drive and reverse are capped too.
                  - W1-3 repair truck on tracks and transmission, then save and load: the cap stays.
                  - W1-4 same hits on an armoured car (ba64): no line, no cap, no robz_susp_no_running_gear.
                  - W1-5 two-PC multiplayer: no desync (movement_limit is a lockstep action [I]).
                  - W1-6 / W1-7 turret front and other HE hits: no "Gun sight destroyed", no "Fittings damaged".
                  - Transmission: break it with a light hit, then land a wear roll: "Transmission destroyed", the
                    repair truck cannot fix it, no robz_module_destroyed_repaired line.
                  Records: E:/arsenal-tmp/wave23/wear1.records.md, scrfix1.records.md part 2.
            N-582 TEST 19:36 2026-12-06 scrfix1 (degr1; owner "Halftracks still show the % degraded from rifle fire"),
                  commit 25f0d2ec3, in the game copy, not run. Game checks [T]:
                  - Sd.Kfz. 251/1 and M3 under a rifle squad and an MG 34 (ball) at game 30 m for 2 minutes, aimed
                    into the open top: no "Degraded", no total-damage knock-out; the crew is still hit.
                  - MG 42 SmK AP at game 20 m on the 251 side: no "Degraded".
                  - Sd.Kfz. 7 under rifle fire: no "Degraded"; the engine may stop (class row), repairable.
                  - .50 M2 or DShK on a 251 side at game 50 m: "10% Degraded", "20% ..." still show (HMG counted).
                  - PTRD on a 251: +2 per pierce as before; shell pierces on a tank unchanged.
                  - game.log: no robz_pierce_count_tag_stale.
                  Records: E:/arsenal-tmp/wave23/degr1.records.md, scrfix1.records.md part 3.
            N-583 TEST 19:36 2026-12-06 popfix1 (popup1; owner "knocked out can pop up after hull destroyed"), commit
                  6b46df61d, in the game copy, not run. Game checks [T] (popfix1 records section 7):
                  - game.log after load: no unknown define, unknown condition or parse error from robz_endstate.inc
                    or entity.set.
                  - Pierce knock-out: red "Knocked Out: Crew Bailing", about 10 s later red "Destroyed: Wreck";
                    more AP hits on the wreck: no new line, console robz_end_ko_on_dead.
                  - Light tank, shell_maximum HE on the body (same-tick wreck): only "Destroyed: Wreck".
                  - Ammunition fire: "Ammunition on fire" and orange "Knocked Out: On Fire, Crew Bailing"; on a
                    wreck only "Wreck On Fire".
                  - Fuel fire chain: orange fire line at 2-6 s, wreck line at 13 s; a later ammo fire: Wreck On Fire.
                  - Burn-out (explosion gate shut): one orange line, wreck line at 7 s. Explosion: "Destroyed: Wreck".
                  - Survivable bail: yellow "Crew Bailing: Vehicle Intact"; 20 s later, crew not back: grey
                    "Abandoned: Can Be Recrewed"; crew back: no grey line. A bail after a same-hit knock-out: no
                    yellow line, console robz_end_bail_on_dead.
                  - All crew killed by pierce rolls, tank intact: grey line about 0.5 s later; recrewing works.
                  - Worn hull armour on a live tank: yellow "Hull Armor Broken"; a wreck shows no "Hull Armor Broken"
                    (the mp_destroy wipe assumes the engine line is made inside the destroy command [I]).
                  - No "N% Degraded" or "Early Bailing" on a knocked-out tank or a wreck.
                  - Gun and Karl quiet deaths: red "Knocked Out: Crew Bailing" (Karl then "Destroyed: Wreck").
                  The cook1 side finds (ammo fire line on a burnt-out wreck, repeated crew line from fuel_fire_2, two
                  "Burnt out" lines) fall under these guards [I]; check them in the same run.
            N-584 TEST 19:36 2026-12-06 actgrp2 (owner "holster and take actions can be moved to the target action
                  group"), commit 7d58bdbda, in the game copy, not run. Game checks [T] with a rifleman with smoke
                  grenades, an engineer squad with kits, a tank, a towed gun with tractor, soldiers and a tank together:
                  - Attack tab: holster column 4 row 1, take column 4 row 2, two smoke buttons in row 3; holster
                    toggles, take picks up.
                  - Main tab: smoke on self and auto smoke shown for soldiers; call_84_smoke keeps its place.
                  - Tank: attack tab unchanged (smoke launcher, burst mode, auto smoke), no holster anywhere.
                  - Fortification tab: no holster, no take.
                  - game.log: no "Unknown control panel item", no "Unknown condition term".
                  Records: E:/arsenal-tmp/wave23/actgrp1.records.md, actgrp2.records.md.
            N-585 TEST 19:36 2026-12-06 main session (owner "the US 203 HE shell is missing localization"), commit
                  f407b2df6, in the game copy, not run. Check [T]: the US 203 mm HE round shows "203mm HE M106 Shell"
                  in the inventory and the ammo tooltip of the US 8 inch gun. The old key "bullet203 us fg" stays and
                  forms no item (harmless). Other text keys that no item forms were not searched.
            N-586 Q 19:36 2026-12-06 degr1 Q1: rifle and pistol body pierces still roll body break 0.05
                  (pierce_body__body_brake) and body destroy 0.0225 (pierce_body__body_destroy) in the class bullet
                  rows of the four tank class files (tank_armoredcar.inc sac_pis / sac_rb / sac_rap / sac_rinc and
                  the same rows in tank_light / tank_medium / tank_heavy.inc), on 0.1 mm inner faces too: about 7 in
                  100 rifle pierces of a body face end a half-track. Set both to 0 for the rifle and pistol classes
                  and keep the crew and engine odds? Pick: remove them for rifle and pistol (a rifle round does not
                  break the plate; crew losses come from the bullet hitting men).
            N-587 Q 19:36 2026-12-06 popup1 Q3: a body break (tank.inc 476-503) sends the crew out and the tank is never
                  selectable again; it shows only yellow "Hull damaged". Show it as an intact bail ("Crew Bailing:
                  Vehicle Intact") and give select back through crew_bail_timer, or as a knock-out? Pick: intact bail
                  and select back (a behaviour change, its own job).
            N-588 Q 19:36 2026-12-06 popup1 Q4: mp_destroy sets the tag destroyed only 2 s late, and bullet_hit
                  (tank.inc about 1589) wrecks the vehicle before the spall rows of the same hit run. Change that
                  order (a behaviour change)? Pick: a later job; the robz_end tag already hides the wrong popup.
            N-589 Q 19:36 2026-12-06 cook1 alternative, not chosen: keep the slow tail after a fast cook-off but start
                  it at 25 s (delay 250 -> 25 in safety_fire.inc robz_af_tl), so it is one cook-off that tapers off and
                  not a second one 4 minutes later. Built instead: no tail (commit 25f0d2ec3). Pick: keep as built.
            N-590 Q 19:36 2026-12-06 wear1 alternative, not chosen: turn the gun sight hit into a repairable
                  elevation-drive break (vertical_drive; the repair branch in tank.inc already gives gun_rot back). A
                  real effect, but it changes what the result means. Built instead: sight line removed, tag
                  mod_sight_gone kept. Pick: keep as built.
            N-591 Q 19:36 2026-12-06 popup1 Q1: script popups (damage_report) show only to the player who owns the
                  vehicle, never to the enemy and most likely not to allies (eIA_Actor.cpp:1019, limits INT-16) [V];
                  an abandoned vehicle keeps its owner until leave_unit sets player -1 at 15 s. Engine rule, no data
                  fix. Engine idea (one line, not built: no engine changes for now): a damage_report option that
                  also shows the line to allies or to all players. Pick: accept, own units only.
            N-592 Q 19:36 2026-12-06 degr1 Q2: an HMG round (12.7-15 mm) that passes only an open-top 0.1 mm face still
                  adds to the damage count (the script cannot see which face was passed). Pick: keep counting HMG
                  for now; revisit with the wear plan 59.2.
            N-593 Q 19:36 2026-12-06 wear1 5.2: robz_mod_engine skips an engine that is already broken ({if work
                  "engine"}), so a wear hit on a broken engine leaves it repairable; the transmission had the same
                  gap and is fixed (N-581). Make the engine permanent the same way? Pick (notes10, the record gave
                  none): yes, the same form as the transmission fix.
            N-594 NOTE 19:36 2026-12-06 wear1 / cook1 / scrfix1 side finds, no action planned:
                  - robz_mod_fittings now only adds and removes the scratch tag mod_hit (its line is gone); kept as a
                    hook, its five calls can go later.
                  - Vehicles with wheel parts (armoured cars, half-tracks with prop tank) get no suspension cap:
                    car.inc check_work_mover writes movement_limit fast again on move, wheel break and repair.
                  - On the 32-bit mowas2 exe the gear scaling of AS64 PR #24 is absent: the cap holds for ordered
                    moves, a directly driven tank may pass it [I].
                  - If the owner wants the suspension repairable later: a track branch in tank.inc {on repair} that
                    removes mod_susp_gone and sets movement_limit fast (wear1 4.1).
                  - Vehicles with the explosion gate shut (robz_nx_burnout) keep one slow cook-off, events 15-360 s
                    with the same flash and sound; if the owner still sees repeats on such a vehicle, this is the
                    path (cook1 A2).
                  - scrfix1 guarded only the two fuel fire branches of burn_volume, not the whole block, so other
                    volumes of a wreck still smoke and burn.
            N-595 NOTE 19:36 2026-12-06 actgrp1 / actgrp2 side finds, no action planned:
                  - Two buttons on one cell with equal priority: the engine sort is not stable, so file order is not
                    kept (eGC_PanelControl.cpp ItemOrder) [V source]; actgrp1 had said "else file order".
                  - Main-tab overlaps of vehicle items (gun_mode, supply, cannon, enginetoggle, commander_hatch,
                    attach on cells 2 0 / 3 0 / 2 2) are base game design, not touched.
                  - The mod "# v a l o u r" carries its own set/panel_control/right_*.set: with RobZ, load order
                    decides which panel wins. The RobZ-compatible UI pak has no panel files (no clash).
                  - uilint on the mod: 21 WARN_ACTION_SET_MP_MISMATCH on action files, none in the panel files; not
                    looked at.
                  - Hotkeys unchanged: the default keys.set binds neither weapon_prepare nor collect.
                  Results: to be added here. Not started: armorview gap L-22 (tool job, after the wave),
                  sdkfz7_2 (its body1.vol is not in the mod folder).
            N-176 RESULT 2026-12-04 loadgate C built, owner: "set blast loads thresholds and sizes based on
                  individual vehicles and their base loads". build/loadgate/loadgate_gen.js tagged 424 of 565
                  fielded defs (82 robz_nxt_never); include robz_loadgate.inc; table notes/robz-vehicle-load-
                  gates.md; BALANCE 0zzzt. 46 full-load answers changed. Not run in the game [T]: the gate
                  and blast steps, the repick at the explosion, the 5 new alerts (none should print).
                  Mortars: all 15 mortar defs get robz_nxt_never = quiet wreck (coordinator follow-up, owner
                  standing rule "small guns and mortars neither explode nor burn out");
                  9 of them exploded before (pm_38 x2, sgrw_42 x2, 4.2 inch x2, 81 mm Brandt, Type 97 x2).
                  Open for the owner: (a) qf17 x2 and type4_75mm now explode (B 2.4 / 2.8 kg, just over the
                  2 kg floor); keep? (b) box mines and charges of gunless vehicles left out (Set 160 pick); the
                  generator option --box-explosives=count turns them on (451 tagged, 71 changed). (c) the test
                  range copy of entity.set lacks the include line: rerun its build/fuze_test.js (not done).
            T-66  First firing of shrapnel plan 2 (needs the editor restart, 73.1). Fire the ZiS-3 flat
                  at 40, 100 and 170 m, then the lob round at 50 and 90 m. Read in game.log:
                  robz_shrapnel2_probe_spawn (about 6 lines per flat shot = the tail emits in flight);
                  robz_shrapnel2_probe_landed (1 to 3 per shot); robz_shrapnel2_pointer_spawn (the
                  pointer's own script runs); robz_shrapnel2_ball_kill and robz_ring_kill_row (which
                  rows die); none of robz_shrapnel_ring_with_source, robz_shrapnel2_probe_not_deleted.
                  See: a dust puff in the air at the burst point, 16.5 m short of the landing point.
            T-67  Not known until T-66: a blast centre under the ground reaches men on the surface
                  (the spheres past the landing point); the lob round's flight; a burst from a probe
                  that strikes a tank or wall; the pointer and node entities delete themselves.
            L-20  Shrapnel plan 2 limits: the landing point is found up to 8.5 m (lob round 5 m) past
                  the true one at a 50 ms step; no burst when the shell lands nearer than about 17 m
                  (a probe is armed after 0.1 s, so a probe that touches the own gun fires nothing);
                  a second shrapnel shell on the same man within 1 s rolls nothing; chance steps of
                  0.05, on a flat shot 0.90 near the line before the landing point, 0.45 just past it,
                  0.05 from 37 m to 63 m past it; the shell itself still kills the man it strikes.
            L-21  Shrapnel plan 2 prints one line per probe (6 a flat shot, about 26 a lob shot) and
                  one per ball kill: test range only, to be cut for the main mod.
            Q-90  Set 73, asked 2026-11-30: 73.1 restart the editor; 73.2 shrapnel plan 2: build its
                  first step, the probe test on the range; 73.3 canister past the range end: as built,
                  nothing at all, or a rare chance out to 1.5 x.
                  73.2 answered 2026-11-30: "build the shrapnel plan". 73.1 and 73.3 answered the same
                  day: "73.1 can be dropped", "73.3 rarer" (N-60). Set 73 closed.
2026-11-30  OPEN. Owner 15:13 after the restart: "There is nothing in the test range scenario now".
            Cause (game.log lines 362 and 424): the editor opened multi/robz_blast_range/combat.mi, twice.
            That is the bare flat multiplayer map of the sub-mod (4 spawn points, made 2026-11-29 14:08,
            5 entities in the log). The test is single/robz_blast_test/blast_range/0.mi; the run before
            (game.prev.log line 436) had opened that one. The test mission in the game is byte for byte
            the loose file (91243 bytes, 15:01: gun lines, ladders, 76 mm lane with T-34, ZiS-3, 115 men).
            Nothing is broken; the 15:01 mission has still not been loaded [T].
            L-17  Two maps with nearly the same name in the sub-mod. Way out, asked as Set 72.1: remove
                  the bare multiplayer map (source and game copy), so only the test mission can be opened.
            Q-89  Set 72, asked 2026-11-30: 72.1 remove the bare multiplayer map; 72.2 M4A3 nose: split
                  as built or one piece 50.8; 72.3 M4A1 hull lines "body1" -> "body"; 72.4 Firefly radio
                  box 6 -> 44.3 / 56.4; 72.5 open tops of Nashorn and Hummel at 0.1; 72.6 bolted-on
                  plates as one summed figure.
2026-11-30  OPEN. Canister, third test build, and a field gun for shrapnel. Owner after firing the 76 mm lane:
            "cannister is good, need shrapnel to test. Also need the the skeletons to go back to only have a
            chance to kill at 150% of max range", "Also the fx of the shell is there for caniser, which it
            needs to not be, the actual skeleton of the dummy canister boxes need to look like a giant array
            of bullets", then "sorry sharpnel needs an artillery piece to test I mean".
            Seen in the game by the owner: the second canister build works on 37 and 76 mm ("is good").
            BUILT, test range only (build/canister_v2.js, build/lane76.js), copied to the game at 15:02:
            - End of the pattern: 1.5 x the range end; no layer reaches past it. 37 mm: 117.5 m (was
              149.3), last ring at 103.1 m; 76 mm: 142.5 m (was 193), last ring at 120.2 m. 40 and 37
              blasts per shot. Claude's reading of "skeletons": the carrier entities.
            - The flying shell has no model: new entity canister_shot (one bone, no mesh), named as the
              bullet_view of the canister block in the test copies of 37mm_m3 and 76mm_f34.
            - Each carrier has its own model, an array of ball meshes under the bone basis (the game's own
              shell mesh howitzer_shell_lod1.ply, named by path, scaled 1 x 0.3 x 0.3, no file copied):
              near carrier 36 balls, far carrier 60. Widths: 37 mm 3.2 m and 13.1 m; 76 mm 4.2 m and
              18.0 m; height 0.4 of the width. Test copies of canister_near_NN.def and
              canister_carrier_NN.def now name NN.mdl instead of /properties/piece.ext.
              The model tool finds every file of the new models (mow_model_info, nothing unresolved).
            - The dirt kicks at the rings are off (RING_LOOK = false in the script); the ten
              canister_balls_*.def files stay in the sub-mod, unused.
            - Field gun: one ZiS-3 (zis3, gun file 76mm_zis3) 12 m south of the T-34, 3 crew, +40
              shrapnel, +10 HE (the ZiS-3 has no canister, owner 32.2). Test copy of set/stuff/gun/76mm_zis3
              = the loose file unchanged (the packed main mod lacks the tail bone fix).
            Needs an editor restart (gun files, new entities). NOT run in the game [T].
            Owner 2026-11-30 on Set 71.1: "Yes, restart". Editor stopped and started 15:08 (the first
            start right after the stop ended at once without a log; the second came up). Load log: both
            mods mounted, no line about the new files (entities load at first use, so a model fault
            would show at the first shot).
            Log of the owner's test: one line ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst
            (shrapnel_carrier_76 met the ground before its burst). The alert works as meant. Cause: the
            shrapnel fuze is fixed: burst 89 m from where the carrier starts, rings from 91 to 140 m.
            A shot aimed nearer than about 95 m ends in the ground first and fires no ring.
            New open rows:
            T-60  Ball array: is the carrier turned along its flight (balls spread across the line and
                  not along it); do scaled bones draw; does the mesh show its texture. To see in game.
            T-61  canister_shot: a bullet view without a mesh [I that the engine accepts it]. Sign of a
                  fault: no rings at all (the tail hangs on that entity).
            L-13  The array has one fixed width per carrier: narrow to the hand-over (28 / 22 m), then
                  wide at once. A model cannot grow in flight. Other way, not built: the tail throws
                  30 to 60 single ball entities in a cone, which spread by themselves.
            L-14  Two arrays are seen for a moment: the fast one (150 m/s) runs ahead of the slow near
                  one (60 m/s).
            L-15  The shell still makes its strike effect where it meets the ground or a wall.
            L-16  Shrapnel works only for targets about 95 to 140 m away (fixed fuze, stage 1 design).
                  Data-only idea, not built, not checked in code: fire the rings when the carrier meets
                  the ground at the aim point, laid back along its own line, so the burst follows the
                  aim. Asked as Set 71.2.
            Q-88  Set 71, asked 2026-11-30: 71.1 restart the editor now; 71.2 shrapnel burst: keep the
                  fixed 89 m or look into a burst that follows the aim point; 71.3 after seeing the
                  arrays: fixed widths, or single balls thrown in a cone (L-13).
2026-11-30  OPEN. Armour split of the remaining vehicles. Owner on Set 70: "yes begin doing it token
            efficently while maintaining accuracy" (70.1 yes; 70.2 not answered, Claude's pick taken:
            tanks first, then half-tracks and armoured cars, then guns and trucks).
            Brief: E:/arsenal-tmp/wave18/splits/BRIEF.md (the wave 11 brief, shortened; one job per hull
            family so one finding serves all variants; a folder outside a job's list is read-only).
            Usage before the wave: weekly all models 88 %, Fable 74 %.
            Wave 18a, started 14:51, six jobs (Opus 5.5, medium):
              sherman75    m4 m4a1 m4a1_eng m4a2 m4a3_75 m4a3_105 m4a3_zippo m4a3c m4a3m m4a4 m4a4_tulip
              shermanlate  m4a1_76w m4a1_76w_eng m4a3e8 m4a3e8_fury m4a3e2_jumbo m4a3e2_jumbo_76 m4a4_firefly
              t34          t34_0 t34_1 t34_3 t34_3_43 t34_3_fin t34_3_ger2 t34_41 t34_42 t34m su85 su100 su122
              kv           kv1 kv1_41 kv2 kv85 t70 su76 bt5 bt7 bt7a t26 zis30
              gerheavy     elefant jagdtiger pz6e_205 pzkpfw756 sdkfz182b sturmtiger pz5d
              germedium    pz3f pz4f stug3e stug3f stug3f_8 stug4g hetzer hetzer_ger2 nashorn hummel
            Records come to E:/arsenal-tmp/wave18/splits/<group>.records.md. Results: to be added here.
            RESULT sherman75 (back 15:11; checked by Claude: 11 defs changed, CRLF, braces, dated lines;
            records sherman75.records.md, 159 lines). Data only, no model edit; turret and body macro areas
            set to 0 so each volume reads its own plates; Gates of Hell figures, cast factor commented.
            - M4A3 hull (m4a3_75, m4a3_105, m4a3_zippo, m4a3c): nose upright 38 -> 103.5, nose curve
              64 -> 44.3, glacis 51 -> 63.5, roof 22 -> 19.5, sponson floor 22 -> 9.5, belly 25.4; turret
              front 76 -> 69.2, sides and rear 51 -> 44.3, roof 25 -> 21; mantlet 89 -> 82.7; mud guards 5.
            - M4A4 and Tulip: nose 44.1, glacis 50.8, belly 12.5, turret 69.2 / 44.3 / 21, gun shield 82.7,
              mud guards 5 (Tulip had 35 on a soft part).
            - Old model (m4, m4a1, m4a1_eng, m4a2, m4a2_76w): new volume blocks in each def; M4 nose
              103.5 / glacis 50.8 / sides 38.1; M4A1 cast glacis 44.1, cast sides 32.3.
            - Skipped: m36b1.def (open-topped, own pass; changed earlier today), m4a3m (mine roller).
            - Left: engine box inside, rocket tubes of m4a3c, Tulip applique (no volume), 76W turret
              front pieces (no volume), shared slots on the old model nose and the M4A4 turret rear.
            - For the owner (Set 72): 72.1 M4A3 nose: the split nose of the 105 file (107.9 upright / 51
              curve) on all four, or the one-piece 50.8 nose of the late 75 file; 72.2 m4a1 and m4a1_eng
              name the upper hull "body1" in tag and component lines but the model volume is "body":
              rename those lines; 72.3 M4A2 76W: the model has the 56 degree hull, the real tank the
              47 degree one: real figures were brought over and noted.
            RESULT shermanlate (back 15:13; checked by Claude: 11 defs, CRLF, braces, 26 to 49 dated lines
            each, no apostrophes, sheets before and after; records shermanlate.records.md, 167 lines).
            Data only, no model edit, no folder was split before. Every mantlet layered, tag mantlet_gun.
            - M4A3E8 and Fury: nose 64 -> 103.5 (cast 107.9), glacis 51 -> 63.5, sides 38.1, roof 19.5,
              belly 25.4; turret 64 -> 56.4 (cast 63.5), roof 25 -> 18.3, mantlet 89 -> 83.8. Fury (own
              model): new turret, cupola and engine blocks.
            - Jumbo (3 defs): nose 102 -> 139.7, glacis 114 -> 101.6, upper sides 38 -> 76.2, lower sides
              76 -> 38.1; turret 152.4, roof 21; mantlet 178 kept.
            - Firefly (3 defs) and Firefly Tulip: glacis 50.8, nose 51 -> 44.1, belly 12.5, turret front
              76 -> 69.2, sides 44.3, rotor 82.7, mantlet 89 -> 44.3. Fault fixed: a second "plate1" block
              (read 0) is now plate2 and reads 25.4.
            - M4A1(76)W and _eng: cast glacis 56.4, cast sides 32.3, nose 103.5, sponson floor 9.5 [I];
              turret 56.4, gun shield box 83.8; engine reads its own plates.
            - Left: Jumbo final drives 114.3 (no own face); Firefly side applique 63.5 (no volume); turret
              front roof on the m4a1 and Fury models (no slot); mud guards not touched; m4a1 shields read 0.
              Model faults, not changed: Fury "turret" volume has no turret tag; m4a1 "body" volume has no
              body tag; the m4a1 model has no mantlet volume (armor_mantlet does nothing there).
            - Kept at the Gates of Hell figure ("Assume goh is right"): Firefly hood top 44.1 (old comment
              said 19.05); roof 19.5 (likely 19.05). Asked: Firefly radio box zip1 (Set 72.4).
            RESULT germedium (back 15:13; checked by Claude: 14 defs / incs, CRLF, braces, dated blocks,
            8 .vol files same size as before; records germedium.records.md, 141 lines; sheets 14 + 14).
            Already split, skipped: hetzer (through hetzer_body.inc), hetzer_ger2.
            Model edits, form b (side bytes only): pz3f body1/body2.vol (as pz3j); pz4f and stug4g
            body1.vol; stug3f and stug3f_8 body.vol and body2.vol.
            - Panzer III E / F / F ger2: rear 50 (E 21) -> 20, roof 22 -> 16, glacis 30 -> 25, belly
              22 -> 16; the mantlet volume is named "mantled" in the model and read 0: now 20, layered.
            - Panzer IV D / E / F: glacis 30-50 -> 20, belly 22 -> 10, roof 22 -> 12; "mantled" 0 -> 35 /
              35 / 50. Panzer IV E has no Gates of Hell file: nose 50, driver plate 30+30, sides 20+20,
              turret 30 / 20, all [I].
            - StuG III E (StuG III B figures): roof 17 -> 10, glacis 25, deck 16, belly 15.
            - StuG III F and F/8: the hull volume "body" was never declared (the body1 line covered
              nothing): declared now. Glacis 25, roof 10, belly 15; F/8 front 80 (50+30 [I]), mantlet
              80 -> 50.
            - StuG IV (2 defs; no Gates of Hell file, Panzer IV H hull + StuG III G casemate, [I]):
              glacis 80 -> 20, belly and deck 30 -> 10, rear 30 -> 20, roof 30 -> 10, mantlet 0 -> 50.
            - Nashorn (2) and Hummel: open compartment walls 20 / 30 -> 10, its top 15 -> 0.1 (open), hull
              rear 20 -> 10, gun shield 20 -> 15.
            - Left: engine volumes still read the class value (Nashorn and Hummel 30 all round, Panzer IV
              E top 22): needs a follow-up pass. StuG IV cab roof 30 and casemate floor 30 (no source).
              Panzer IV engine deck 10 shares the 12 roof slot.
            - Kept at the Gates of Hell figure: Panzer IV D hull side 30 (real 20), Panzer III rear 20
              (real 21).
            RESULT gerheavy (back 15:19; checked by Claude: 8 defs CRLF, braces, dated lines; 3 .mdl with
            6 new box volumes, braces as before, volume count 20 -> 22, 24 -> 25, 15 -> 18; records
            gerheavy.records.md, 139 lines; sheets before and after). pz6e_205 is a skin folder without
            a def: nothing to split.
            - Panther D (pz5d): hull 85 / 82 / 62 -> 80 / 80 / 60 own slots, roof 16, belly 30; turret
              100 / 45 / 45 / 17; mantlet 100 -> 94.7 (cast), tag mantlet_gun; skirts 8 -> 5.
            - Tiger II, early turret (sdkfz182b): belly 40 -> 25; turret front 110 -> 100; mantlet
              110 -> 117.4 (cast 120); skirts 10 -> 5.
            - Jagdtiger (2 defs): one value per side -> per plate: casemate front 250 kept, glacis 50,
              lower front 100, belly 25; mantlet 500 -> 200; skirts 8 -> 5.
            - Elefant (2 defs): nose and driver plate 200 -> 100 base + 100 bolted on as its own layer
              (2 new boxes body5, body6 in elefant.mdl); sponson floors 25; mantlet 125 -> 123.3 (cast).
            - Sturmtiger: sides 80 upper / 60 lower, glacis 60, belly, deck and sponson floors 25; lower
              nose 100 base + 50 bolted on as its own layer (new box body6 in sturmtiger.mdl); mantlet
              110 kept; skirts 8 -> 4 [I].
            - Captured KV-1 1942 (pzkpfw756): hull 75 / 40 / 75, sides 90; 3 new boxes (body4 to body6)
              for the add-on plates 25.0 / 20.7 / 20.7 (cast factor, as Gates of Hell tags them); turret
              75 -> 100.2 (cast), roof 34; engine 40 75 60 40 -> 10 90 60 30; skirts 25 -> 5; engine.vol
              2 deck triangles rear -> top so the deck reads 30, not 60.
            - Left: no cupola volume on Panther D and Tiger II; Sturmtiger MG port 150 (no volume);
              Elefant glacis strip kept 40, gun shield kept 80, belly one figure 50; 756 mantlet kept 90
              (one volume for centre 50 and cheeks 105); gun barrel value in the shared class macro.
            - Kept without asking ("Assume goh is right"): the 756 add-on boxes with the cast factor.
              [I]: Sturmtiger rear sponson floor 25 (Gates of Hell sets no bottom there).
            - New in this job against the others: bolted-on plates as their OWN layer (new boxes), where
              germedium entered them as one summed figure. Asked as Set 72.6.
            T-62  New box volumes in elefant.mdl, sturmtiger.mdl, pzkpfw756.mdl: spawn each tank, read
                  the log for volume faults; a front hit must pass both layers. Not run.
            RESULT t34 (back 15:24; checked by Claude: 19 defs / incs CRLF, braces, 7 to 29 dated lines
            each; 11 .vol files same size as before; t34_2 not touched; records t34.records.md, 197
            lines; 40 after sheets). No folder was split before. No .mdl changed.
            Cast figures used: 45 -> 38.6, 53 -> 46.2, 75 -> 68, 90 -> 83.8, 100 -> 94.7.
            - T-34 1940 (t34_0) and T-34-57 (t34_1): hull as the built t34_2, nose beam 94.7; turret
              52 -> 45, roof 15; mantlet t34_0 12.2 (15 cast), t34_1 45.
            - T-34-85 (t34_3, guard, OT, ger2): turret 90 / 75 / 75 / 22 -> front 83.8, sides 68, rear
              45.2, roof 16.4; mantlet 83.8, layered.
            - T-34-85 on the other model (t34_3_elite, t34_3_43, t34_3_fin, fin_vet): new volume blocks,
              same turret figures, hull 45 / 45 / 45, roof and deck 20. t34_3_43 is the 1943 tank (D-5T):
              the 1944 figures were brought over, noted.
            - T-34 1941, 1942, STZ (t34_41, t34_42, t34_42m): hull 45, upper side 40 (it read the belly
              16 / 22 before), rear 40, deck 16; turret 41 welded 45, 42 cast 46.2 (was 52); roofs 15 /
              12.2. STZ turret: no Gates of Hell file, welded 45 [I].
            - T-34 tractor (t34m): 45 front and sides, upper side 40, deck 16.
            - SU-85, SU-100, SU-122 and guards: fronts 45 / 75 / 45, driver hatch 68, spare track
              15 -> 10; mantlet 75 / 75 / 65 -> 45.2 / 68 / 45.2, layered; SU-122 nose beam 94.7.
            Model edits, form b (side bytes): t34_3, t34_3_43, t34_3_fin body1 and turret1; t34_41 and
            t34_42 body1 and body2; t34m body1.
            - Left: no MG port, cupola, mud guard volumes on these models; glacis and nose share a slot
              on t34-85.mdl and the SU-85 / 100; roof and engine deck share a slot on the other T-34-85
              model, whose mantlet block is turret2 (not layered); SU-122 zipl1 reads 0 as before.
            - Follow-ups found (not done, for the left-overs job): t34_2/ot34__body1.vol has the fault
              fixed on t34_41 (triangles 18, 19 bottom -> top); SU-100 engine box front reads 110 (the
              mantlet figure on an inner box); t34_0 mantlet 12.2 is thin (Gates of Hell 15 cast; its
              recoil housing 25 has no volume here).
            RESULT kv (back 15:31; checked by Claude: 25 defs CRLF, braces, dated lines, no apostrophes;
            no .mdl or .vol changed; records kv.records.md, 243 lines; 50 after sheets). Its folders
            also hold KV-1S, KV-8 and SU-152 defs (in kv1_41): split too. No folder was split before.
            - KV-1 1942 (kv1, kv1_42, kv1_guard): lower front 100 -> 94.0 (cast, 75+25), glacis
              75 -> 54.9, driver plate 100 -> 97.5, sides 75 -> 90, cast turret 75 -> 100.2, mantlet
              90 -> 83.8 / 68.0 layered, gun 30 -> 25.
            - KV-1 1940 / 1941, KV-8: driver plate and lower front 75 -> 94.0, glacis 54.9, roof 40, deck
              30, upper rear 52, turret 75 / 90 / 90, mantlet 120 -> 68.0 or 83.8; kv1_40 screens turret
              30, hull 25.
            - KV-1S (3 defs): glacis 65.3, nose 75.3, cast turret 75.3 / 68.0 / roof 25, mantlet 83.8.
            - KV-2: nose 75 -> 90.0, glacis 54.9, belly 20, box turret 75 (roof 30), mantlet 110 -> 90.
            - KV-85 (2 defs): nose 100 -> 75.3, glacis 65.3, sides 60, turret 94.7, mantlet 95 -> 100.
            - SU-152: casemate front 75, sides 60, nose 75, mantlet 60 -> 94.7 (cast).
            - T-70 (2): glacis 15 -> 35 [I], turret front 50, mantlet 43.3. SU-76M (2): glacis 25,
              casemate front 25, sides 10, gun 25 -> 20.
            - BT-7 (4) and BT-7A: nose 20, sides 15, glacis 15, rear 13, roof 10, belly 6, turret 15 / 13.
              T-26: deck 7, belly 6, roof 10. ZiS-30: cab front 10, rest 7, deck 5, shield 8. BT-5:
              turret only (front 20, sides and rear 15).
            - Left: SU-152 has no lower hull volume; kv1_41 and KV-8 screens stay 25 (no source); shared
              slots (SU-76M lower nose with glacis, BT-7 roof with glacis); SU-76M casemate strips read
              their own 15 (mapping unsure); BT-5 hull kept (the Gates of Hell comments there are shifted
              against the values).
            WAVE 18a CLOSED 15:35. Six jobs, 88 defs / incs, 20 .vol side re-tags, 3 .mdl (6 new boxes)
            in 54 unit folders. Usage after: weekly all models 90 % (before the wave 88 %).
            Left-overs job, queued, not started (Claude's picks, all inside the approved method):
            - engine boxes still on the class value: Nashorn, Hummel, Panzer IV E, SU-100 (front 110);
            - t34_2/ot34__body1.vol: upper side on the belly slot (as fixed on t34_41);
            - SU-152: lower hull box (form c); SU-76M: lower nose re-tag (form b) so it reads 30;
            - m4a1 / m4a1_eng / m4a1_76w hull tag lines (Set 72.3), Fury turret tag;
            - bolted-on plates: one way for all (Set 72.6);
            - BT-5 hull stays 13 (no sure source); the 4 mm of the Gates of Hell "15 + 4" BT side is
              left out;
            - M36B1 and the mine roller Sherman go with the US wave.
            Next wave not started: usage at 90 %, stop line asked as Set 72.7.
            Queue after 18a (tank folders without a split comment, by family):
              German AA and light guns on tracks: ostwind welberwind kblitz sig33b sdkfz138_1 grille
                marder_3h marder_3m wespe sdkfz303
              US: m10wolverine m36 m18 m7 m12gmc m19 m8 m24 m15_contraereo lvt4 grant_m3 m3grant
                m3stuart_early m26_pershing m26e4
              British: churchill_avre churchill_crocodile churchill_mk_vii challenger_a30 cometa34
                crusaderaa1 crusaderaa2 crusaderi achilles archer matildamk1 mk4 mk6
              Japanese (no Gates of Hell reference expected): chi-ri ho-ri ho-ri_1 chi-he chi-nu chi-to
                ho-i chi-ha57 ha-go ho-ni ho-ni_3 ho-ro ke-nu shinhoto ss-d
              Italian, Hungarian, Romanian, Finnish: m1139 m149 m7518 m9053 p40 L35Lf l335 l335c turan1
                turan2 turan3 zrinyi1 zrinyi2 toldi1 toldi2 nimrod tacam_r2 tacam_t60 bt42 bm_8_24
              then btr (52 folders), cannon (86), car (36).
            Note: the count of Q-87 goes by split comments in the folder; hetzer and hetzer_ger2 show as
            not split though the Hetzer was reported built: job germedium checks this first.

            N-596 T    2026-12-07 ammunition crates, crash on a blast kill (owner: "when the infantry, heavy, and
                  special ammo crates models break the game crashes"). Fixed in cannon.inc ammo_box end (model swap
                  in delay_ex 0). Check in game: destroy each crate kind with a shell, a grenade, a satchel and by
                  a neighbour crate exploding; no crash, the crate_x debris appears, the blast is as before.
                  Other swaps that still run at once: car.inc:1159 (_x), safety_fire.inc:642, fortify.inc:161;
                  not changed, no crash reported there.

            N-597 OPEN 2026-12-09 car/np_sdkfz251_10 and car/np_sdkfz251_1w: the models name {extension}
                  properties/damage_components.ext and damage_components_vol.ext (sdkfz251_10.mdl:18, :737;
                  sdkfz251_1w.mdl:17, :897); neither file is in the mod or the game. Found by the armour sheet
                  run (job armfix). Not changed. What the game does with the missing files: not checked.

            N-598 T    2026-12-09 armour sheets (armour-sheets/current, 682 units) are drawn from the files and the
                  engine source only. Owed in game: shots straight on at each face of 5-6 units with different
                  set-ups (own thickness, class value, mantlet plate, split hull, mesh hull such as IS-2
                  shoulders), pierce or no pierce against the sheet; whether shells meet the interior boxes;
                  the single-player difficulty factors.

            N-599 T    2026-12-10 wreck and damaged-part meshes re-based (CHANGES 2026-12-10; 6131 x/xx files). Check in
                  game, each on component damage (track, turret, gun, engine, body) and on death: IS-1, Pz I B,
                  Jagdtiger, Jagdpanther, Nashorn, Pak 40, one Sherman, one halftrack, one base-game tank of plan B
                  (Black Prince or Centurion). Parts stay in place; break and death animations look as before.
                  Scratch: E:/arsenal-tmp/wave24/xfix (xrefit.records.md, xrefit2.records.md, xfind.report.md).

            N-600 T    2026-12-10 wreck fit: 7 volumes got a mirrored matrix in the re-base (list:
                  xfix/refit/volmir.txt). Check that shots and blast still hit those wreck volumes; else
                  rebuild them without the mirror.

            N-601 T    2026-12-10 wreck fit: x models with a bone name used twice (m4a1_x, m4a1_eng_x, m4a2_x, m4_x
                  visor1; m4a2_76_x mgun2). Bones were paired by first name as the engine does. Check the M4A2 76
                  bow machine gun on component damage: its mesh sits on the second bone named mgun2.

            N-602 OPEN 2026-12-10 wrecks not fitted: 30_browning_m1919a4_xx (15 units off; the def gets its model
                  through a shared include), kblitz_xx (84 units) and pzkpfw38t_aufk_xx (21 units), both unsure:
                  may be a different pose on purpose. Look at each in game before changing.

            N-603 NOTE 2026-12-10 Churchill Mk IX wreck gun (churchill_mk_vii_x gun_b.anm): 1.2 units (6 cm) off after
                  the fit, was 9.9 on the wreck swap. The animation format cannot hold the exact key. Left.

            N-604 T    2026-12-10 N-602 done (owner: "Yes, fit them"): kblitz_xx, pz38t_aufk_xx and
                  30_browning_m1919a4_xx fitted (36 files, records xfix/xrefit3.records.md). Check in game: kill a
                  Kugelblitz, a Pz 38(t) Aufklaerer and a Browning M1919A4 tripod; also their component damage.
                  Side find: both browningm2hb_m2_xx.def files (mg_tripods/x) are never used; left in place.

            N-605 NOTE 2026-12-10 N-603 cause: the living Churchill Mk IX gun bone is scaled 0.76 on two axes. The key
                  cannot hold a scale. Either the break key is 1.2 units off (now) or the gun at rest 0.45 off.
                  A fix needs the living model changed (no scale on the bone); not an x file, not done.

            N-606 DONE 2026-12-10 (owner: "yes delete them"; see N-609) map previews hidden by an old picture of
                  another type (png > jpg > bmp > tga > dds).
                  Fixed by overwrite on the 5 maps the owner named. 34 more maps: the large preview only (list
                  with the winning file: E:/arsenal-tmp/wave24/mapprev/A/records.md section 5). Owner to say:
                  delete the old pictures on all 39 (clean), or overwrite the 34 as well. Tool gap: the batch
                  raised the note PRV_STRONGER_FILE and wrote the dds anyway.

            N-607 DONE 2026-12-10 (all 20 redrawn later the same day, see N-613; only 3v3_alexandria is left)
                  map previews framed on the whole ground mesh: 5 redrawn (owner list). Same fault,
                  clearly: 3v3_bir_hacheim (worst), 4v4_bulge, 6v6_bulge, 6v6_bulge_remix, _remix2, _remix3,
                  3x3_gsm_homefront; 25 more with some ground past the view (mapprev/B/scan.tsv). Not redrawn.
                  3v3_alexandria has no map.net and could not be read.

            N-608 T    2026-12-10 map previews of the 10 maps (CHANGES 2026-12-10): look at each in the lobby map
                  list and on the map card: new picture shows, play area fills the frame, flags in place.

            N-609 T    2026-12-10 82 old map pictures deleted (39 preview, 5 preview_small, 38 minimap), 36 minimaps
                  redrawn (CHANGES 2026-12-10). To see in the game: lobby preview and in-match minimap on a few
                  of the maps, one frontline map included (for example 3v3_dogma), and 3v3_durst and
                  4v4_flankenmaneuver, which had no minimap the game could find. Lists and proof:
                  E:/arsenal-tmp/wave24/mapprev/C/records.md.

            N-610 OPEN 2026-12-10 frontline maps (multi/a_frontlines, 21 maps) were not in the recon preview batch:
                  their previews are the 2025 pictures (19 preview, 10 preview_small; three maps jpg or png
                  only). Minimaps are new. Not made: nobody asked for new previews there.

            N-611 OPEN 2026-12-10 multi/a_frontlines/3v3_durst/minimap.dds.dds: misnamed file the game never loads;
                  a new minimap.dds now sits beside it. Delete needs the owner word.

            N-612 NOTE 2026-12-10 map picture rule for later batches: when a tool writes preview.dds, preview_small.dds
                  or minimap.dds, any tga, bmp, jpg or png of the same name in the folder wins over it and must
                  go in the same step. Tool gap: mapviz only raises the note PRV_STRONGER_FILE.

            N-613 T    2026-12-10 20 more map previews reframed (CHANGES 2026-12-10; records, old and new pictures:
                  E:/arsenal-tmp/wave24/mapprev/B/records2.md, before2, after2). To see in the lobby:
                  3v3_bir_hacheim and one bulge map.

            N-614 OPEN 2026-12-10 many files in the map folders have a second hard link somewhere on E:. The picture
                  tool replaces the file, so the other link keeps the old picture (also the 5 maps of the
                  first redraw). Where the second copy is was not found. Owner to say if anything is built
                  from that copy.

            N-615 NOTE 2026-12-10 tools: mapviz map keys are lower case only (5v5_Suburb_remixed failed as "no map.net"
                  until asked for in small letters; the map itself is whole). The map read step has a fixed
                  120 s limit that ran out twice with little free memory. Both are tool gaps, not mod faults.

            N-616 OPEN 2026-12-10 card descriptions for all cards (owner 2026-12-10): plan in
                  notes/robz-card-description-plan.md section 12. Infantry (593 texts) being written; the short
                  formats for vehicles (12.2) and for sequence and group cards (12.3) wait for the owner yes.
                  Later the same day: owner said yes with changes; 1312 cards written (CHANGES 2026-12-10).

            N-617 DONE 2026-12-10 (written later the same day; the engine drops the glued bracket, the tool now
                  reads the same way)
                  card descriptions: 15 cards not written, old text kept: the tool reads their content
                  as broken (a ")" directly after a member count, as the sequence macros in units/_macros.inc
                  write it). Being checked against the engine reader. List:
                  E:/arsenal-tmp/wave25/carddesc/veh/left.md.

            N-618 OPEN 2026-12-10 morser18(ger) and morser18(ger_ss) share the key info/squad/morser18 but would get
                  different texts; neither was changed. Needs one key per card or one agreed text.

            N-619 OPEN 2026-12-10 34 guns have a penetration table that reaches 0 mm before the longest range of the
                  gun (PaK 44: 0 at 255 m, range 260 m), so their cards show no penetration; 2 guns have no
                  longest range set (Goliath). Owner to say if the tables should reach the range. Also in
                  left.md: 5 rounds no weapon on the vehicle loads, 13 items with no name text.

            N-620 DONE 2026-12-10 (owner: "Break the year copies up"; see N-626, N-627)
                  card descriptions, year copies: 27 vehicle and group cards and the infantry cards in
                  inf/left.md hold different content per year file under one text key; the newest year is
                  shown in every year. Needs a card split (owner 2026-11-29: "card split").

            N-621 T    2026-12-10 card descriptions in the game: open the info window of one card of each kind (rifle
                  squad, single buy, hero, tank, towed gun, truck, group card): line breaks, nothing cut off,
                  no raw keys. Rules the tool inferred and nobody confirmed: class words, armour words (light
                  under 20 mm hull front, medium under 60, heavy from 60, no slope counted), who counts as a
                  rider, towing from tags. Penetration is the engine formula as read in code, not measured.

            N-622 DONE 2026-12-10 (tool shows the direct-fire figures now)
                  card descriptions show no penetration on leFH 18, Wespe, Grille, sIG 33, M12, M-30 and
                  25-pounder veteran cards: the tool read the indirect-fire weapon (no penetration table); the
                  vehicles mount a second direct-fire weapon that has one. Tool to show the direct-fire figures.
                  Not a data fault. Guns with no table at all (152mm_ml20, 155mm_gpf, 155mm_m114 and others):
                  E:/arsenal-tmp/wave25/penfix/records.md.

            N-623 DONE 2026-12-10 (owner: "Yes, fix it"; own heat table to 200 m in the veteran file; card text
                  rewritten; in the game copy) 105mm_stuh42_vet HEAT: range 200, table ends at 190 (same fault as the 43.M veteran).
                  Found by the scan, not on the owner list, not changed.

            N-624 T    2026-12-10 penetration tail fix (BALANCE 0zzzzzzzW): fire a PaK 44 at a plate at 255 to 260 m.
                  The Solothurn 24 mm at 170 m is a straight-line run-on of the last table segment.

            N-625 T    2026-12-10 Sturmkampfgruppe 1944: buy the card; both launchers should arrive hooked to the
                  halftracks (needs them within 12 m at spawn, not checked). The card now arrives as 4 squads
                  (9, 2, 9, 2), before one of 25; see how that plays. Other cards with a ")" glued to a name
                  never close their group either (15 cards, N-617); they spawn the right things in one squad.

            N-626 OPEN 2026-12-10 year texts, 11 single-vehicle cards left with one text for all years: sdkfz222,
                  sdkfz222_ss, pz3n_ss, marder_3m_ss, hetzer_ss, nashorn_ss, jagdpanzer_iv_l48_ss,
                  jagdpanzer_iv_ss, jagdpanther_ss, how_b(rus), pak36_ss(ger_ss). An own info key there would
                  lose the stats panel and picture. Options for the owner:
                  E:/arsenal-tmp/wave25/carddesc/split/left.md.

            N-627 T    2026-12-10 year texts in the game: in each year setting open the info window of a split card
                  (for example riflemans(usa) in 1942 and in 1944): the text is the one of that year and the
                  title is the card name. Rests on the engine merging a second block of the same card name
                  (dda_service.cpp:96-125) and only the window reading the info key (mp_unit.cpp:59); read in
                  code, not seen. Also: the howitzer direct-fire weapon is found by the place type
                  gun_change_direct only.
            N-628 RUN  2026-12-10 HE on tanks: code-only comparison of 1.30.10 and current, run (owner: "Yes, build and
                  run"). Results: notes/robz-he-compare-test-results.md. Nothing changed in the mod. Follow-ups
                  N-632 to N-635.
            N-629 T    2026-12-10 ram boxes in the game: medium tank into a crewless enemy 57 mm gun and into a parked
                  enemy car; two friendly tanks passing in a lane; purchase spawn in a tight zone; game.log
                  free of "Invalid volume" and "box already configured".
            N-630 OPEN 2026-12-10 ram boxes, edge cases: Goliath (sdkfz303) got a box 2.5 x 1.0 x 1.0 m on a 1.5 m
                  vehicle (height floor 1 m; same floor on the two motorcycles and the Kubelwagen); 33 models
                  capped at 2 m height; 2 game models have no mod file and got none; 4 defs with an empty
                  ram block (ho-ni1, ho-ni2, chi-he, chi-to, chi-to_2) as reported by the plan.
            N-631 OPEN 2026-12-10 ram boxes, owner calls: towed guns left out (harmless, no use; Gates of Hell has
                  none); the 169 older ram volumes carry weight, the new boxes do not.
            N-632 OPEN 2026-12-10 HE finding: highlights_mto (145 models, 0 mm, takes blasts and shells, part engine)
                  lets any burst within its outer layer break the engine; seen to 8 m with 75 mm. Not fixed.
            N-633 OPEN 2026-12-10 HE finding: track strength tripled with the track plate (6 to 15/20/30 mm);
                  tracks need 2 to 8 hits where 1.30.10 needed 1 or 2. Not changed.
            N-634 OPEN 2026-12-10 HE finding: side and turret hits never feed the wear pool; rear far weaker than
                  before (75 mm HE: T-70 out in 1 hit, Pz IV H in 4); 150 mm burst 1 m behind a Pz IV H takes
                  it out (floor 22 to 10 mm). Not changed.
            N-635 T    2026-12-10 HE tests: repeat one track row, one far-burst engine row and one side-hit row in
                  the game; Tiger track rows for 105 and 150 mm (current) did not run; bullets against
                  highlights_mto not tested.
            N-636 T    2026-12-10 old rams resized (76) and crash rule on the ram box: game checks 1 to 5 in
                  notes/robz-crash-ram-review.md section 6; one T-34 and one Sd.Kfz. 251 pushing a crewless
                  gun; game.log free of volume warnings.
            N-637 OPEN 2026-12-10 crash rule, owner call: an armoured car or truck that pushes with its ram box
                  in a part band gets its body broken (same as a hull touch). Keep, or something lighter.
                  A wheeled pusher loses no wheel in the wheel step (a hull touch does nothing there).
            N-638 OPEN 2026-12-10 crash rule, reported by the review, not verified: tanks built from
                  tank_unarmed.ext components_tank have track parts without the tag "track", so a direct
                  track touch breaks nothing. Older code, not changed. A plate touch more than 2 s after a
                  ram roll can add a second track.
            N-639 OPEN 2026-12-10 resized rams: the 76 replaced shapes no longer add weight (density 0); handling
                  not measured. 17 of the 76 are wrong only because the meshes are wider or longer than the
                  hit volumes (pz1, mk4, m149, ab41, sdkfz8 and others). Height cap 2 m: the box is lower
                  than the old shape, which covered the turret. 76 old ram.vol files are now unused (delete
                  needs the owner).
            N-640 OPEN 2026-12-10 blast fix plan written (notes/robz-blast-fix-plan.md, plan only). Owner call:
                  the target table of HE hits in its section 4. Step 1 (highlights_mto stops taking blast)
                  can go ahead without it.
                  Owner, later the same day: "Update blast plan do not start / Do all steps and test at end";
                  step 1 option B, step 2 a third pool for side hits, step 5 option A with the direct-hit
                  rule, step 6 option A. Plan updated. NOT STARTED: waits for the word to begin. Open in it:
                  where "massive" starts for tracks; steps 3 and 4 follow the recommendation.

2026-11-30  OPEN. 76 mm lane on the blast test range, in the game since 14:50. Owner 14:47: "test test has
            no 76mm weapons was it deployed correctly?" Answer: the gun and shell files were in; the lane
            (the unit) was still being built. Built by build/lane76.js (job, checked by Claude: braces,
            CRLF, 282 unique MIDs, entity and gun file exist):
            - one T-34/76 (t34_2, gun file 76mm_f34) at x -205 m, y 193 m, facing east, Player 2, 4 crew
              boarded by the start trigger; start trigger adds 40 canister, 40 shrapnel, 10 HE;
            - 115 enemy men (Player 1), 5 across 4 m apart, 23 rows every 7.5 m, 20 to 185 m from the
              muzzle, tags rb_l76_men and rb_l76_r01 .. r23; hold fire, hold place, no_retreat, no_advance.
            The mission must be loaded again in the editor (no restart needed for a mission file).
            Open, all [T]: facing of tank and men (zl 0 east, zl 180 west [I]); muzzle taken 4.5 m ahead
            of the tank origin [I]; whether the men stay in place; whether all added rounds fit the tank
            (the engine drops what does not fit without a message: look at the ammo panel).
            Canister reaches 95 m (pattern to 193 m); rows past about 90 m are mainly for shrapnel (burst
            at 89 m); the last two rows (182.5 and 185 m) are past the 180 m range end.
            Rebuild order: post.js and gridgen.js rewrite the unit block of 0.mi and drop the lane: run
            build/lane76.js last (README updated).
2026-11-30  OPEN. Owner: "Deploy the test and restart as well" (this answers Set 69.1: yes).
            Done 14:45: the test range in the game is the same as the loose tree (263 files compared, none
            differ; the map folder left out because the lane job was still writing). The editor was not
            running; started as64_ed.exe (log: mod "robz blast test range" mounted, 251 entries). So the
            editor now has: 37 mm canister second build, 76 mm canister (gun file 76mm_f34), 76 mm shrapnel
            with the drag-corrected delays, harmless canister shell, ring look.
            NOT in yet: the lane with the 76 mm unit and the infantry field (job still running at 14:45).
            A mission file needs no restart: copy it in, then load the mission again.
            Until then a 76 mm unit with the F-34 gun and men can be placed by hand in the editor.

2026-11-30  OPEN. Q-87  Owner: "Have all the entities, especially armored vehicles had their armor models and
            modules like body and such fixed to be realistic?" Answer given: no, only part.
            Count by the split mark in the unit folders of entity/-vehicle (rough: a folder counts when a
            def or inc in it carries an armour split comment): tank_heavy 19 of 30, tank_medium 21 of 95,
            tank_light 11 of 48, btr 2 of 54, car 0 of 36, cannon 2 of 88. About 51 of 173 tank folders.
            Done on those: real plates by the Gates of Hell figures, cast factor, layered mantlets, inner
            faces, skirts, gun barrels, tracks; small plates study fixes; spall only from body, turret and
            engine; HE wear breaks parts; rifle-calibre branch for soft vehicles (T-50, Set 59).
            Not done: the other about 120 tank folders and nearly all half-tracks, armoured cars, trucks
            and guns keep one class value per side (L-07); Marder III M (no model found); some turret side
            areas on Panzer IV G / H, Tiger I, Tiger II; the new wear system for small arms (59.2, plan
            only); crew injuries (W6). None of it has run in the game; the packed copy in the game holds
            only what was in the tree at the 12:54 pack.
            Asked as Set 70: do the rest now in waves (70.1), and in which order (70.2).
2026-11-30  OPEN. Owner, while the second canister build was being made: "Setup the 76 cannisters and shrapnel
            in the test. With a big group of enemy infantry to target", "Blasts feel good although sometimes
            the father out damage seems a bit trivial? Not sure", "Also what would be a realistic blast knock
            down range based on filler?".
            BUILT, test range only (build/canister_v2.js, same run as the 37 mm):
            - 76 mm canister (Shch-350, gun file 76mm_f34): the same build as the 37 mm: two carriers
              (canister_near_76 60 m/s to 22.5 m, canister_carrier_76 150 m/s), 39 blasts per shot, pattern
              to 193 m (range end 95 m), harmless shell at 150 m/s, dirt kicks on every ring. Model chances
              centre / edge: 10 m 0.94 / 0.94, 30 m 0.74 / 0.74, 50 m 0.47 / 0.19, 95 m about 0.22 / 0.10.
            - 76 mm shrapnel (Sh-354, shrapnel_carrier_76): the stage 1 block had the same drag error (burst
              and rings fired short). Test copy: tail speed 200 (was 100), every delay remapped to
              t = -2 x ln(1 - d / 400): burst at 0.505 s (was 0.892), last ring 0.860 s, end 0.900 s; gravity
              1.0796 (was 0.3182) for the same drop at the burst. Rings, radii, chances unchanged.
            - test copy of set/stuff/gun/76mm_f34 (the loose file: it has the tail bone fix the packed game
              copy lacks). Other 76 mm guns (ZiS-3 and so on) still read the packed main mod: no rings there.
            - the lane with the 76 mm unit and the infantry field: see the next entry.
            Open rows:
            T-58  Shrapnel rings near the burst are 0.6 to 2.5 m wide and the carrier does 7.8 m per 50 ms
                  step there: holes on the line, as the first canister had. Needs the canister_v2 treatment
                  (one ring per step, radius floor) in the shrapnel generator. Not built.
            T-59  The shrapnel head still kills the man it strikes (healthDamage 500). The owner's "the actual
                  bullet should not be killing stuff" was said of canister; asked as Set 69.4.
            L-12  The other seven shrapnel carriers and the 45 mm canister keep the old timing everywhere.
            N-57  Blast feedback: "Blasts feel good although sometimes the father out damage seems a bit
                  trivial? Not sure". Nothing changed. To settle: which shell, at what distance (Set 69.5).
            Q-86  Knock-down range by filler. Answer given 2026-11-30 [I, from blast scaling laws as Claude
                  remembers them, not checked against a source]: a standing man in the open is thrown off his
                  feet out to about 5 x W^(2/3) m (W = kg of TNT) for fillers up to about 10 kg (limit: the
                  push, about 60 Pa s side-on), and about 11 x W^(1/3) m for bigger ones (limit: pressure,
                  about 10 kPa). Real m: 37 mm 0.04 kg 0.6; hand grenade 0.06 kg 0.8; stick grenade 0.17 kg
                  1.5; 81 mm mortar 0.5 kg 3; 75/76 mm 0.7 kg 4; 105 mm 2.2 kg 8.5; 122 mm 3.7 kg 12;
                  150-155 mm 6.5 kg 17; 203 mm 16 kg 28; 250 kg bomb (125 kg) 55; 500 kg bomb (250 kg) 70.
                  Prone about half. Blast alone kills only to about 1.3 x W^(1/3) m (76 mm 1.2, 105 mm 1.7,
                  155 mm 2.5). Open: check against a source; how it maps into the blast test range bands.
2026-11-30  OPEN. Canister, second test build (37 mm, test range only). Owner after the first working test:
            "seems to work. a bit inconsistent even into a group and long range. Also needs to keep going
            passed max range The actual bullet should not be killing stuff. You can drop the smoke trail.
            All the subzones need to look like an array of bullets fx".
            Log of that test [V by the log]: 3 shots, each fired all 19 rings x 2 layers (114 blast lines),
            so no early contact delete (T-52 did not bite). Men were touched only by rings 17 to 19; rings
            1 to 16 touched nobody. Men at 60 m fit exactly a carrier that is slowed by drag: ring 16 would
            end at 54.5 m, ring 17 at 60.9 m. Without drag ring 16 would have reached them.
            CAUSES of the inconsistency, read in the engine code by Claude:
            1  Air drag [V code]: a flying body loses speed with a time constant of 2 s
               (eRigidBody.cpp:25 sets it; CRigidBody.cpp:920-941 applies it; 0.2 s in water,
               eBodySimulator.cpp:160-165). No data key changes it. Place at time t = v0 x 2 x (1 - exp(-t/2)):
               the old last ring fired at 64.8 m, not 78.3 m; every ring was short, more so with range.
            2  Time step [V code]: multiplayer steps every 50 ms (mp_quantjob.cpp:175); the editor steps
               per frame. A ring fires on the first step after its time, so ring points sit a step of
               flight apart (5 m at 100 m/s). Near the gun the rings were 0.6 to 2.5 m wide: holes of
               up to half the line in multiplayer [I].
            3  The first ring was at 8 m; nearer men were left to the shell itself.
            4  By design the far chances are low (real pattern: 0.17 centre at the range end).
            BUILT, test range only, by build/canister_v2.js (run after canister_test.js and fuze_test.js):
            - ring times with the drag in them: t = -2 x ln(1 - d / (2 x v0));
            - two carriers from the one tail: canister_near_37 (60 m/s, rings 3.5 to 28 m) and
              canister_carrier_37 (150 m/s, rings 32 to 136 m); one ring per 50 ms step where the pattern
              is narrow, radius at least 0.6 of a step of flight (about 1.7 m near the gun);
            - the pattern runs on past the range end (78.3 m) to 149 m, where the real centre chance
              falls under 0.05; 23 rings, 43 blasts per shot;
            - the shell is harmless: healthDamage 0 in the canister block of the gun copy, and the copy of
              human.inc does nothing on a bullet hit by a round with the word canister;
            - the shell flies at 150 m/s in the test copy (was 762), see T-54;
            - no smoke trail; each ring shows dirt kicks and puffs scattered over its disk (8 size classes,
              canister_balls_2 .. _24, made from the small bullet strike ex_bul_sm);
            - test copies: set/interaction_entity/dummy.inc (37 mm block replaced), human.inc (patched),
              set/stuff/gun/37mm_m3 (patched), entity/fx/weapon/canister_tail_37.def (rewritten).
            Copied to the game (loose). Needs an editor restart (gun file). NOT run in the game [T].
            Model chances centre / edge by game m: 10 m 0.94 / 0.94, 20 m 0.93 / 0.48, 30 m 0.52 / 0.52,
            40 m 0.60 / 0.19, 60 m 0.23 / 0.10, 78 m 0.15 / 0.05, 110 m 0.10 / 0.05.
            NOT in the main mod: 37, 45 and 76 mm there still have the old rings, the killing shell and
            the 8 m start; the packed copy in the game also lacks the tail bone fix. To do after the
            owner has seen this build: the same generator for 45 and 76 mm, into the main mod, new pack.
            New open rows:
            T-54  Start point of the carriers: where the shell is on the first step of its tail, up to one
                  step of shell flight past the muzzle (38 m at 762 m/s in multiplayer) [I]. The test copy
                  slows the shell to 150 m/s (at most 7.5 m). To see: where the first dirt kicks appear.
            T-55  Carrier start speed: generator speed taken as m/s [I by stock white phosphorus pieces,
                  speed 12.5 for a reach of 10 to 15 m]. To see: dirt kicks of the last rings near 136 m.
            T-56  The ring look is spawned at the carrier (bore height), not on the ground, and has no
                  direction. A cone of tracer streaks from the muzzle is the other candidate (not built).
            T-57  stuff "canister" for the shell on bullet_hit goes by the file name words [I]; if it is
                  false the guard is skipped and healthDamage 0 alone must hold.
            L-10  Dip at the hand-over of the two carriers (30 m: centre 0.52, real 0.72).
            L-11  Over water the drag is ten times stronger (0.2 s): a carrier in water stops short [I].
            Q-85  Pattern width: the game keeps the real cone angle on the shortened range, so the pattern
                  is 2.55 times narrower than the real one at the same real range (asked as Set 69.3).
2026-11-30  OPEN. Canister zones do not work. Owner, after a mission restart with blast debug on and only
            canister fired: "it no longer acts as he, you were right there. But the zones are not working".
            So the entry below is settled in its first part: the HE-like shots were HE rounds, loaded by the
            panel click acting as next ammunition (Set 66 stays open for the click itself).
            Log of that session [V by the log]: after "dbg_blast 1" not one blastwave line (no ring
            0.000105 to 0.000195, no HE triple), no robz_canister_carrier_not_deleted alert (the carrier
            script prints it 1.5 s after its spawn if the carrier still lives), no other ROBZ alert, no
            script error; one man dead in the session (fits the shell itself, healthDamage 500).
            So with a real canister round fired the chain breaks between the shell's tail effect and the
            ring script. Candidates, none confirmed yet:
            1  the tail's entity generator never runs on a shell in flight: tail views are copied onto
               the tracer and only shown (game/entity/eBullet.cpp:331-347), not started as the generator's
               own fx path does; the tail lives 0.05 s [I];
            2  the carrier is made, but "on spawn" is not raised for an entity made by an effect's entity
               generator (gem/render/eParticleGeneratorEntity.cpp:60-134 makes a real game entity and
               sets a "delete" timer; where the engine raises the spawn event is not found yet) [I];
            3  the script block does not bind (the carrier def has no props, binding goes by the entity
               name), or the carrier is pushed along the wrong axis (angle 0 = the generator's local Z
               axis); the second alone would still log rings [I].
            Visible check, asked of the owner as Set 67: the test range's copy of the tail gives the
            carrier a smoke trail (rocket_smoke_rp3); a trail leaving the muzzle = the carrier is made and
            the script fails; no trail = the generator does not run on the shell.
            A code-read job traces the three candidates: notes in E:/arsenal-tmp/wave16/canister/trace2.md.
            Owner: "you should know how all of this can work based on the code, actually look at it
            yourself". Done; the code read by Claude, the job's report agrees.
            CAUSE [V by the code and the model file]: every canister and shrapnel block hung its tail on a
            bone "basis": {bullet_view "howitzer_shell" {tail "<fx>" "basis"}}. At the shot the engine makes
            the flying shell from the model "bullet" and then swaps its skeleton for the shell model
            (eBullet.cpp:339-340; eEntityAPI.cpp:89-118 SetSkeleton replaces the model). The vanilla
            howitzer_shell.mdl (e1.pak) has one bone, "howitzer_shell", under the skeleton root, which the
            engine names "root" (eSkeleton.cpp:98, eBone.cpp:67). "basis" exists only in piece.ext of the
            model "bullet", which is gone after the swap. CopyTaggedViews looks the bone up and returns
            without a message when it is missing (eEntityAPI.cpp:171-187). So no tail, no generator, no
            carrier, no ring: all design C canister (37, 45, 76 mm) and all stage 1 shrapnel never worked.
            Candidates 1 to 3 above are all wrong in their detail: showing a tail is the same call as
            starting it (eEntityAPI.cpp:216-219); "on spawn" is raised for every game entity that is
            created (eEntitySpawn.cpp:196-198 Spawn, eGameEntity.cpp:653-654); the entity name is in the
            tag list, so the script block binds (eGameEntity.cpp:363-367). The push goes along the bone's
            world x axis = the flight line (eParticleGenerator.cpp:319-340; eEntity.cpp:436-438).
            FIX, data only, done 2026-11-30: the bone is now "root" (the engine default when no bone is
            named, eStuffBullet.cpp:35-40; 600mm_gun uses it too). 23 lines in 17 main mod gun files
            (105mm_type91_2, 37mm_m3, 37mm_m5, 45mm_20k, 45mm_m42, 75mm_m75_27, 75mm_type90, 76mm_1909,
            76mm_f32, 76mm_f34, 76mm_f34_vet, 76mm_kt26, 76mm_l11, 76mm_m43, 76mm_zis3, 76mm_zis3_vet,
            76mm_zis5_vet), 5 lines in the test range copy of 37mm_m3 (canister, 3 fuze test tails, grid)
            and the generator build/fuze_test.js. Script: E:/arsenal-tmp/wave16/canister/tailbone.js.
            The test range is copied to the game (loose, 2 files); the main mod in the game is the packed
            build of 12:54 and does NOT have the fix: 45 and 76 mm canister and all shrapnel need a new
            pack. The 37 mm test guns read the test range copy, so they have it after an editor restart.
            NOT run in the game [T]. To see after the fix: a smoke trail from the muzzle along the shot
            (test copy of the tail), and with blast debug about 38 lines per shot, energies 0.000105 to
            0.000195.
            Still open after this fix:
            T-52  The carrier deletes itself on any contact, and contact is on from its first tick. If it
                  appears inside the gun's own volumes it dies before ring 1 at 0.08 s [I]. Sign: the trail
                  stops at the muzzle and no ring line is logged. Prepared fix: as the old "canister"
                  block (dummy.inc:430), {volumes "body" disable contact} at spawn and on again after
                  0.05 s (5 m blind for walls). Not built: one change at a time, and it needs a pack or a
                  test copy of dummy.inc. The canister carriers have no alert for an early contact yet.
            T-53  Where the carrier appears: at the shell's place on the first tick of the tail, which may
                  be some metres past the muzzle; the ring distances shift by that much [T].
            L-09  The same silent drop for tracer tails: 13x96.ammo has {view "flaergun_ammo" {tail
                  "tracer_red" "basis"}} and flaergun_ammo.mdl has the bones "ammo_flaergun" and "tail",
                  no "basis". That tracer tail is never shown [V code, T game]. Left as it is: a change of
                  look nobody asked for; the other 27 such lines are commented out.
            The grid tail line of the test copy (cgrid) was written by gridgen.js outside the repo; a
            rebuild from that script would bring "basis" back.
2026-11-30  OPEN. Owner, from the editor run of the test range: "The canister round seems to just be an he
            round in effect". First reading of log/game.log of that run (dbg_blast 1 was on) [V by the log]:
            not one canister ring was logged in the whole session (no blast below 0.002, the rings are
            0.000105 to 0.000195), no canister alert, no carrier message; the only 37 mm blasts are 17 x the
            37 mm HE round's three layers, several on the men of canister lane c25. So either no canister
            round left the barrel or its carrier never fired a ring. One cause candidate found in the engine
            code [I]: a click on a round in the vehicle panel is sorted only into HE, AP and APCR by the
            item name; any other round sends "next ammunition" (game/control/eActorVehicleBar.cpp:107-135),
            so a click on canister may load HE. A code-read job traces every link (loading, the gun's
            canister block, tail effect, carrier, its script, the test range's own copies, the shell's
            impact): notes in E:/arsenal-tmp/wave16/canister/trace.md.
            Owner the same hour: loaded by a click in the vehicle panel; "it was absolutely canister and
            acted just like he"; "Its a canister round load, but is acting like he and not like the
            described canister".
            Result of the trace (job on Opus, key steps read again by Claude):
            a  [V code] A click on a round in the vehicle panel never loads "that round". The item name
               is searched for the words fg, ap, apcr; with none of them the click sends value 2 = next
               ammunition (eActorVehicleBar.cpp:107-133; interface/eIC.cpp:745-777 HandleAmmo, :875
               LoadNextAmmo: the next stack after the loaded one whose tag list differs). With AP in the
               barrel the next stack of the m3cannon is HE (def order AP 6, HE 4, canister 1) [I for the
               order of the cells in the game]. A second click from HE should reach canister [I, T].
            b  [V code] The fired shell is the round in the barrel itself (eWeaponShooterBullet.cpp:131,
               156); there is no look-up by the gun's filling at fire time. The canister file has no
               blast, and the three blast layers in the log exist only in the 37 mm HE files. So every
               HE-like burst in the log was a real HE round.
            c  [V log] 21 such bursts in the session; the first 12 fall as 4 + 4 + 4 on the lanes c25,
               c50, c100, and each gun holds 4 HE. No ring blast, no canister alert in the whole log.
            d  [V code, T game] With canister really in the barrel: the gun's "canister" block applies,
               the tail is read and copied onto the shell; whether its entity generator runs on a shell
               in flight is NOT known [T]. The carrier script binds by the entity name; the test range's
               soldier script still has the ring kill roll. The shell itself makes no ground effect and
               no blast: a real canister shot whose carrier fails would look like a dud, not like HE.
            e  The canister shell uses the HE shell's model (shell_canister_37.def: shell_fg_37.mdl), so
               the two rounds look alike in the panel [I].
            The owner's reading and this result do not agree yet: the owner is sure canister was loaded.
            Deciding test [T]: with blast debug on, load by next ammunition until the canister stack
            (11 rounds) is the one that counts down, fire once: an HE triple (1.44 / 1 / 0.006) in the
            log = this result is wrong; ring lines 0.0001xx = canister works; no line = carrier fails.
            Fix options, data only, not built (Set 66 / Q-85): a word "apcr" in the canister tag list
            makes the click load it on guns without real APCR (US 37 mm; the canister block must then
            stand before the apcr block in the gun file); no clean way for the 45 and 76 mm guns, which
            carry real APCR; own model or picture for the canister shell.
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
