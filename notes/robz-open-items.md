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
Last updated: 2026-11-29 (late evening).

----------------------------------------------------------------------------------------------------------------

## 1. Questions waiting on the owner

### 1.1 Asked, no answer yet

Q-01  Rockets set, 1.  The Calliope Sherman's AI now ranks its rocket salvo above its 75 mm AP against tanks.
      Add a row to set/target/ammo.set so it uses AP first?                                    rec: yes

Q-02  Rockets set, 2.  A direct rocket hit now destroys armoured cars and light tanks outright (as 150 mm HE
      shells do). Keep it, or give rockets a weaker row of their own?                          rec: keep

Q-03  Design decisions set, 7.  The man who turns out (top MG seat, gunner2) has his own 90 degree view. It is on
      while the seat is filled, hatch up or down. Should going down take it away (data change, [T])?
                                                                                               rec: leave as is

Q-04  Alerts set, 1.  robz_damage_counter_no_row (the old ERROR 3) writes to game.log on every vehicle's first
      counted hit. Add a quiet first-hit branch so it shows only for a real fault?             rec: yes

Q-05  Design decisions set, 2 (reading).  "give it 10, death is not needed" was read as: the injury system itself
      never kills, and today's kill rows stay until it is built. Other reading: every old kill becomes level 10.
      Which one?                                                                               rec: first reading

Q-06  Mantlet set (scope).  "always considered the turret" is built for spall only. Should the hit report and the
      gun / mantlet damage rows also treat the mantlet as the turret?                          rec: spall only

Q-07  Class tags (beyond the 8).  bullet37.ger.apcr and bullet40lj.eng.apcr were changed from shell_minimum_apcr
      (a class nothing reads) to shell_minimum, though they were not among the 8 rounds asked about. Keep?
                                                                                               rec: keep

Q-16  Cast set, 1 (flat factor or the Gates of Hell formula).  Two build jobs found that Gates of Hell does not
      use a flat 0.8063. Its engine uses min(1, 0.8063 + 0.001238 T - 0.0002628 C + 0.02706 T / C), T = plate mm,
      C = shell calibre mm (gohweb damage/goh-plate-factors-wear:10). That is about 0.98 for a 130 mm mantlet hit
      by an 88, 0.87 for the 53 mm T-34 turret hit by a 75. The flat factor makes cast parts 7 to 19 percent
      weaker than Gates of Hell treats them (T-34 turret front 70 -> 42.7, Hetzer front 60 -> 48.4).
      Keep the flat 0.8063, or use the formula at one fixed calibre (data cannot vary by shell)?
      rec: the formula at 75 mm: factor = 0.7866 + 0.0016 x T, capped at 1. Every cast comment names the
      nominal figure and the factor, so one script can redo all of them.

Q-17  Cast set, 2 (cast turret roof).  Gates of Hell marks the whole T-34 turret volume cast, so the roof got
      the factor too (15 -> 12.1); the real roof was probably rolled plate. Keep?               rec: keep

Q-18  Mantlet set, 1 (mantlet with a turret front plate behind it).  On the Tiger I H the mantlet (104.8) has
      a separate 130 mm turret front volume behind it, as in Gates of Hell. Should such a mantlet carry the sum,
      or stay two plates? An engine read is running (what a shell, and a HEAT shell, does at the second
      volume).                                                  rec: decide once the read is back

Q-19  Mantlet set, 2 (turret drive box).  turret_drive is an internal box that reads turret armour (up to 102).
      The builds kept what it read before. Set it to 0 like other internal modules?            rec: 0

Q-32  Armour set, A2.  Mud guards, fenders, spare tracks, MG and wheel shields and a few unnamed 20-25 mm
      "shield" plates in Gates of Hell: leave them out of the split (not spaced armour)?   rec: leave them out

Q-33  Barrel pass, 1.  The shared class macros also fix the tracks at 6; Gates of Hell has 30. Not part of
      "change it" (that was the gun barrel). Change the tracks too?
      rec: no, it changes how easily tracks break; decide after a game test

Q-34  Shrapnel set (notes/robz-shrapnel-design.md section 7).  All recommended yes, except 7 (skip):
      S1  Follow real history by year (Gates of Hell has no shrapnel round to copy)?
      S2  One fixed fuze distance per round (about 90 m for 76 / 75 mm), no player setting?
      S3  Prone men keep only the blast shield factor, as with canister?
      S4  Howitzers (Type 91, Type 96, Type 89) in a second step with an arc carrier?
      S5  Add a "shrapnel" range-scale group that holds only the zone rule?
      S6  BT-7A gets 10 shrapnel rounds, plus the KT-28 canister of Q-20?
      S7  Guns no unit carries (2 of the 14): skip them?
      S8  Head pierce = 0.77 x the gun's own AP (the ratio from Gates of Hell, not its values)?

Q-35  Card set (notes/robz-card-description-plan.md).  All recommended yes:
      C1  Layout B: labelled lines (Men, Skill, Rifles, Automatic, AT, Grenades, Smoke, Tools, Builds), no
          colours until a game shot?
      C2  The 689 texts that exist become flavour text; their fact sentences are dropped after your review?
      C3  Year copies: one "1942:" line on the card now, no card split?
      C4  Skill words Militia .. Elite+ for levels 1-7?
      C5  Lift the README 240-character rule for generated keys?
      C6  Chance items shown as "37%" and "~N"?
      C7  English only for now (the mod ships one language; the glossary is built for more)?

### 1.2 Older questions, never decided

Q-20  Canister: 76mm_m43 (m43.def) and 76mm_kt26 (BT-7A) can be handed canister by resupply but have no canister
      block, so those rounds fly with the gun's own values and no rings. Add a block or change the filling?
Q-21  Canister: 45 mm and 76 mm canister speed is assumed (550 m/s); real muzzle velocity not documented.
Q-22  3.7-inch: the 3 shot / 2 SAP split, and a ratio-based SAP row.
Q-23  KT-28 speed, BR-350A, BT-7A shrapnel round.
Q-24  Prices: Littlejohn and 1944 hero price steps; buy group d3.
Q-25  20 mm KwK 30 to 800.
Q-26  Captured units: the 50 percent roll for one rare round. Needs an engine action that is dropped for now;
      no data-only way found yet.
Q-27  Launcher questions (from the rounds passes).
Q-28  Deep-dive findings 5 to 8 and 10: no decision.
Q-29  Safety plan S1 to S10 and blast spec D10 to D13, where the Design decisions answers do not settle them.
      Includes the component list (S5) and "walls and bunkers break too easily" (structures).
Q-30  Goliath: left out of the damage classes (it is not a shell or a rocket). Put it in?
Q-31  Spall on ricochets: a ricochet on body, turret or engine still rolls spall, because the hit event runs
      before the armour test. Fixing it needs a tag-capture design. Wanted?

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
N-06  Fire by hit location and stowage, engine and electrical; explosion size from the live explosive total.
N-07  Air bursts by chance in trees, no fuze model (A9.3).
N-08  Re-boarding: anyone can re-board a tank that is not dead. Already what the game does; nothing to build.
N-09  The no-roll HE seat kills and the after-penetration crew rows: wait for the injury system (N-01).
N-10  Wave 2 builds not started: blastscale tool, safety rework, safetygen.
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
N-18  Armour split, state: built on pz5g, jagdpanther, pz6bh, pz6e, pz6h, t34_2 (T-11..T-13). Running: pz4h,
      hetzer, 11 jobs for the other 22 tanks, the mantlet follow-ups, the pz6bh_vet / ace split, the gun barrel
      pass. Left for form b or c: pz6h lower nose plate (reads 102, Gates of Hell 82), T-34 hull MG port and
      rear belly (13), cast parts with no RobZ volume (cupolas, MG ports, visors), pz6e_hun / pz6e_hun_vet.
N-19  Data defect, not fixed: volksgrenadier_sturm_platoon_hero(ger) names breeds mp/ger/volksgren_at and
      volksgren_at2; neither file exists (units/ger/vehicles_44.set:159). Found by the card plan job.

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

----------------------------------------------------------------------------------------------------------------

## 4. Edge cases and known risks

E-01  Flag table is at 127 of 128 flag names. No script may add a flag name; state lives in tags.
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

----------------------------------------------------------------------------------------------------------------

## 5. Left out on purpose

L-01  Goliath, bombs, smoke, HEAT launchers, the flare: no damage class (see Q-30 for the Goliath).
L-02  BM-8 (82 mm) and Land Mattress (76 mm): no class, because HE shells of that size carry none.
L-03  Nebelwerfer incendiary round: not HE, no class.
L-04  AZh ampoule keeps its "ap" tag (the AI rows that fire it look for it) and projectileDamage 27.
L-05  Hybrid far ring (shell layer plus dummy): considered, not chosen (owner: dummy only).
L-06  Plate constant 28: considered, not chosen.
L-07  Open-topped vehicles and gun tractors: not in the armour split list of 30.

----------------------------------------------------------------------------------------------------------------

## 6. Housekeeping

H-01  Nothing is committed or pushed, in the mod repo or the tools repo. The owner has not asked for it.
H-02  The static check script lives in scratch (E:\arsenal-tmp\wave3\alerts\static.js). Move it into the tools
      repo with a test.
H-03  The dropped engine change is kept as a diff: E:\arsenal-tmp\wave3\canister-engine\ring-owner.patch.
H-04  Every open item that needs a game run needs someone to run the game; Claude's tools do not start it.
H-05  armorsim shot mode is broken: pen 0 and "missed" on every shot, also on untouched tanks (found by the
      T-34 build). Tool fault in the tools repo; the armour tables are the proof until it is fixed.
H-06  Armour build records wait in E:\arsenal-tmp\wave5\armour\*.records.md and wave6\armour\; they go into
      BALANCE.md and CHANGES.md in one merge when the builds are in.

----------------------------------------------------------------------------------------------------------------

## 7. Closed (latest first)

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
