Last updated: 2026-11-30

This file is a short summary of all work on RobZ Realism 1.31.0 since the import of the original mod; it is kept up to date with every change to the mod.

# RobZ Realism 1.31.0: changes

Baseline: the imported mod (git "Start (part N/28)"). Covered: 2026-11-16 to 2026-11-19, up to commit 2566d233a, plus the not yet committed work of 2026-11-19 evening (small shovel for every breed, 60 mm call-in price).
Every balance and gameplay value is listed in BALANCE.md. Nothing has been tested in the game yet.

## Blast test range: mission load fix (2026-11-30, sub-mod only, load after the fix not yet seen in the game)
- The test mission stopped the game on load with "unexpected token" (0.mi line 50). The placed anti-personnel
  mine carried the keys Player and MID, which only men, vehicles and guns may carry in a mission file.
- Fixed in resource/map/single/robz_blast_test/blast_range/0.mi and in the generator build/post.js (a plain
  entity gets Position, xform and its tags only). No main mod file changed.

## Small arms against soft vehicles, MG mounts and gun shields (2026-11-30, loose tree only, not run in the game)
- Owner: "the old robz damage script system was not setup to handle rifle caliber bullets, it specifically raised
  armor to prevent this. So that needs to be realistically handled". Set 59 answered "59.1 b" (real plates on soft
  parts, a bullet branch, rifle calibre no longer wears truck bodies). [T]
- Scripts, 2 files (car.inc, moto.inc): a bullet through a truck, car or motorcycle engine stops it 10 in 100,
  repairable, no fire (owner "59.3 b"; was 30 in 100 kill plus fire on trucks and cars, nothing on motorcycles).
  Incendiary bullets add a fire 10 in 100. A worn fuel tank burns 10 in 100 for ball and AP bullets (was 50).
  Shells, 20 mm and AT rifles unchanged. New alert robz_smallarms_shell_tag; no flag, no tag added.
- Penetration tables, 27 in 25 weapon files (owner "59.4 a, also do all small arms bullet penetrations"): pistol to
  AT rifle from real figures [I] on the mod's gun scale (real 500 m = 62.5 m in the game, Claude's reading). Rifle
  ball 6 mm close, 3 mm at 62.5; MG 42 AP 13.5 close, 4 at 125. None longer; one value rose (Type 97 at 250, 5 -> 9).
- Plates, 64 files (car.ext, 2 moto includes, 61 unit defs), 120 units, 651 volume rows: truck and car body 4 mm,
  engine 6, cab 1.5, wheels 2 (motorcycles too); body takes no wear below calibre 12 (the interim for "59.2").
- MG tripods and stands 10 -> 3 mm with the calibre 12 gate, 38 units (owner "59.6 a").
- Gun shields per gun, 18 units (owner "59.7 a"): Pak 36 5, Pak 38 and Pak 40 8, 53-K 4.5, M-42 7, ZiS-3 and
  ZiS-2 4.5 mm [I].
- Set 56 / 57 values again (owner "59.8 a"): AS.42 deck 15 -> 4, GAZ-AA pedestal 8 -> 4, Sd.Kfz. 251/16 flame
  shields 15 -> 8, DShK barrel 7 kept.
- Tracks unchanged at 15 / 20 / 30 mm (owner "59.5 leave it dynamic now, add to notes").
- Wear system: owner "59.2 plan a new wear system on top of the rng": PLAN ONLY, not built (note section 12).
- Held for the owner: zgkw303f kept at 20 mm, Sd.Kfz. 7 / 8 tractors, field-gun wheels, shields without a source;
  questions Set 62 (Q-83) and Set 63 (Q-84).
- Tank family: the bullet part of "59.1 b" is in the safety block of the same day (BALANCE.md 0zzp).
- Details: BALANCE.md topic 0zzq; notes/robz-small-arms-vs-armour.md sections 11 and 12.

## Safety system: open tops and hatches, fire by cause (2026-11-30, loose tree only, not run in the game)
- Owner: "A" (start the safety packages that do not wait on the blast range test). tank.inc and two new script
  files under set/interaction_entity/tank/safeties/ (safety_open.inc, safety_fire.inc). [T]
- Open tops, a commander turned out and a man getting in or out can be killed or hurt by a near burst. Only an
  open-topped vehicle can be stunned 2 to 3 s by the pressure (owner "60.6 a"; E1 and E2 no longer). Wounds are a
  stand-in until the crew injury package exists; the 3 s stun stand-in stays (owner "60.5 b").
- The "opened" marker on 14 open-topped unit defs (M10, M36, M18, Achilles, Grille, M12 GMC, Crusader AA) (owner
  "60.4 a"); Bishop and ZSU-37 held (their defs are only in the base game paks, owner question open).
- Fire by cause: ammunition fire by rack zone (where the ammunition is) and load = knocked out and dead; 0.34 per
  pierce at a normal load (0.425 x share; was 0 to 0.5 by shell size). Owner "60.1 is it realistic not to factor
  shell size/type/hit location? Should half it for now": halved from the first build (0.68); instant detonation
  0.3 not halved. A shell size / type factor is proposed, not built (owner decision open).
- Owner "60.2 c for now, note it": AT rifle, 20 mm and small APCR rounds keep their old ammunition fire chance;
  review fix by Claude, same reading: the armoured car bullet row (old 0.05) too. Noted for a second look with the
  size / type factor. Classes whose old chance was 0 still start none.
- Engine fire (owner "60.3 a"): petrol 0.10 per engine pierce for bullets, AT rifles and 20 mm, 0.25 for other
  rounds; diesel x 0.4 [I]; worn engine +0.05; half are put out. Electrical fire small, mostly put out.
- Owner "59.1 b": the AI-only crew loss on a worn-through plate no longer runs for bullets.
- 2026-11-30 owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the ammunition
  is for the most part" - the storage-type factor is removed; the rule goes by rack position and load.
- No blast size changed. 14 alerts robz_open_* and robz_fire_* plus robz_tank_break_bullet_shell; 42 new tags (was
  46; fire 26), no new flag.
- Details: BALANCE.md topic 0zzp.

## Damage model left-overs: AS.42 deck, mine rollers, DShK barrel (2026-11-30, loose tree only, not run in the game)
- Owner: "57.1 adjust it properly either direction / 57.2 add realistic shears and thicknesses to that and the t34m /
  57.3 a". 7 game files. [T]
- as423: the engine deck plate body4 belongs to the body (was the engine); a deck hit no longer breaks the engine by
  itself.
- Mine rollers (m4a3m, m4a3m_eng, m4a3m_eng_single, t34m, t34m_single): drums get real thickness (Sherman 76 mm,
  T-34 30 mm; were 1500 / 150 mm) and a part "roller" that breaks by a hit that goes through or by blast wear (1 in
  10 per strong blast); broken drums vanish, a repair puts them back. tank.inc block "mine_exploder"; three new
  alerts robz_roller_*. A broken roller still sets mines off (engine side, held).
- dshk_stank: barrel 0 mm -> 7 mm, part gun, as the other machine gun stands.
- Details: BALANCE.md topic 0zzo.

## Armour sheet pictures in the repo (2026-11-30, reference only, no game file)
- Owner: "Put all the armor split images you generated in a the high level folder if the robz repo."
- New folder armour-sheets at the repo root: 164 pictures of the armour volumes and plate values on the tank
  models, with a README. shown (59, as sent to the owner), first-30 (26), sheet-fixes (15), splits (64, before and
  after per split job).
- Not copied: the close-up working views of the first batches.

## Blast rework F-long in the blast test range (2026-11-30, blast test range only, not run in the game)
- Built ONLY in the sub-mod "robz blast test range": the RobZ mod's blast files are untouched. Sub-mod files:
  resource/properties/robz/weapon.inc, resource/set/interaction_entity/human.inc, 174 ammo files, build/blast_f/ (tool
  copies), README.md (F section and test plan); 4 alert rows in notes/robz-script-alerts.md. Static check only
  (fcheck.js ALL PASS). [T]
- Each round gets one ladder layer listed first; one shared table of 32 rungs decides one roll per man per burst (lock
  tag blast_f_lock, 0.05 s); strong events still go to blast_hit_main as today (owner "51.1 a", W2 on).
- 20-30 mm rounds get their own sure-kill core (owner: "Give 20mm itd own sure kill zone based on those around it"):
  0.79 m for all 13 rounds of the class, from a calibre fit of the 37-57 mm shells capped by the neighbours' core /
  radius ratio.
- Main mod: patch-mod.js only run on a copy (176 patched, 0 refused, fcheck ALL PASS); re-hashed after the plan 50
  renames, and the sub-mod copies of ptr.fg, 8cm_wurfgranate and bullet37.us.zenite.fg removed for the new names.
- Details: BALANCE.md topic 0zzn.

## Damage model fixes on nine vehicles (2026-11-30, loose tree only, not run in the game)
- Owner: "56.1 sure / 56.2 a / 56.3 a". Nine def files, lines added only. [T]
- GAZ-AA quad Maxim: the invisible 0 mm sideboard volume no longer takes shots (shots above the bed used to knock the
  truck out); the gun pedestal is an 8 mm body plate (was 0 mm, no part); the rear-rear wheels count as rear wheels.
- Wheels that could not be broken can now be shot out: Panhard (panhard_rom), Dodge WC-55, BA-11 (two wheels),
  Sd.Kfz. 250/7 (front wheels).
- Engine pierces now damage the engine: Pz.Kpfw. 756 (second engine volume), Type 93 scout car (engine doors).
- Breda 20 mm stand: the invisible 0 mm MG volume beside the gun no longer takes shots. Sd.Kfz. 251/16: flamethrower
  shields 0 -> 15 mm.
- Still open (model work or owner choice): as423 body plate, DShK stand barrel, long gun volumes, Fiat 35 engines,
  Isuzu and Daimler Mk II rear wheels, hull meshes with no volume.
- Details: BALANCE.md topic 0zzm.

## Shells: bouncing rounds, HE speeds, AP spall blast (2026-11-30, loose tree only, not run in the game)
- Owner: "54.1 default / 54.2 drop this question / 54.3 as suggested / 54.4 b". 23 places in 11 files. [T]
- 54.1: the Soviet 120 mm HE and fire bombs and the German fire rockets burst once where they land (tag fg on
  mortar120.rus.hefg, no_ricochet on mortar120.rus.inc and nebel.incendiary); the 120 mm HE bomb now bursts on a man
  or on water too.
- 54.2: dropped, no change.
- 54.3: HE of the KwK 37 / StuK 37 (570 -> 420 m/s), leIG 18 (380 -> 221), 4.5 inch howitzer (370 -> 308) and the
  Italian 47/32 AP (900 -> 630) at their real speed, gravity lowered so the longest range is kept; Skoda mountain gun
  arty mode 349 -> 115.17 m/s, gravity 49.6134 -> 5.40290, range 250 kept.
- 54.4 b: generic.inc: the AP spall blast on steel moved from {on bullet_hit} to a new {on pierce} block; a shell that
  bounces off no longer hurts men beside the tank. New alert robz_ap_steel_blast_smoke_round.
- 2026-11-30, tool file read by no game exe: resource/properties/robz/range_scale.rules.inc line 119, the why-text of
  the infantry_gun exception for skoda_75mm_gebirgskanone_2 now states the owner 54.3 change (speed_lowarc 115.17 m/s,
  gravity 5.4029, range 250, direct aim kept).
- Skoda mountain gun, taken back the same day. Owner, asked why the barrage speed changed, then:
  "Whatever the skoda should actually be". The 54.3 slow-down was Claude's suggestion and took the gun off the
  infantry-gun rule of 2026-11-28 (speed 1 x real muzzle velocity, gravity fitted). Arty mode
  (skoda_75mm_gebirgskanone_2) is back at speed 349, gravity 49.6134, range 250. Direct mode
  (skoda_75mm_gebirgskanone): HE speed 380 -> 349 (380 was a leIG 18 copy; the real muzzle velocity is 349), gravity
  fg 10 -> 8.434972 and wp 4 -> 3.373988 so the longest range is kept; AP and HEAT speeds unchanged (no real figure
  in the notes). The rule file exception text says so. Not run in the game [T].
- Details: BALANCE.md topic 0zzl.

## Resupply: missing ammo, captured ammo, limits (2026-11-30, loose tree only, not run in the game)
- Owner: Set 45 "45.1 a" (captured or lend-lease ammo at 10 x the cost), "45.2 raise or lower", "45.3 yes"; Set 49
  "49.1 normal", "49.2 cap to load", "49.3 a", "49.4 a"; Set 50 "50.1 a", "50.2 a", "50.4 fix", 50.3 "yes raise the
  limit"; "52.1 a"; "Set 53 default". Checked with the resupply simulator only. [T]
- Ammo trucks and boxes now refill 112 ammo types that no supply vehicle gave before (124 were missing). Infantry
  included: Italian tank crew pistols, Breda MG, German rifle grenades AP2 / AP3, Japanese Type 99 HE grenade, radio
  operator flares on every side.
- German trucks and boxes refill captured Soviet weapons (Kosaken and Ost troops: DP-27, Mosin, PPSh; captured
  T-34/76 and T-34/85 shells, DT drums). Soviet trucks and boxes refill captured German weapons (partisans and home
  guard: MG drums, MP40, Mauser) and lend-lease US / British kit (Grant, Sherman M4A2 and M4A2 76 shells, Browning
  belts, PIAT). US boxes refill the Boys rifle and the 76 mm smoke shell. Axis minor boxes refill Italian / Hungarian
  AA rounds, the 37 mm and 25 mm French gun of the Panhard, the Reibel MG and the special AP / HEAT rounds of Turan,
  Zrinyi, Semovente, BT-42.
- Captured and lend-lease ammo costs 10 x the home price; its lines stop at the largest start load of the units of
  that side that carry the round (60 lines, Set 49.2; each says its old limit in the comment). Axis minor German ammo
  lines (flare mortar, MG belt, Walther) stay at the normal price ("49.1 normal").
- Fixed 13 supply lines that gave nothing because of misspelt ammo names (axis minor KwK 37 short 75 mm, Soviet 20 mm
  and 85 mm, the APCBC line of the Resita gun).
- US bazooka supply lines ask for the bazooka AP rocket by name; before, they could pick the Italian Brixia mortar
  round first. Same for the small US ammo box (no rostered unit carries it).
- Box or truck limits raised where a unit could never get back to its start load: Obice 210 shells, Crusader AA,
  German 20 mm HE (Wirbelwind, Flakvierling, Sd.Kfz. 251/17, Pz I flak), Chi-Ri HE, Isuzu AA truck, T-60, Type 41
  mountain gun HE, DShK AP belts on IS-2 / ISU-152, M18 recoilless (Set 45). Set 49.4: Italian 20 mm AA plain 200 ->
  1720 (2 lines; 100 before Set 45), Hungarian 20 mm AA plain 200 -> 1354 (2 lines; 100 before Set 45), Japanese 75
  mm aphe3 10 -> 48, US art box 37 mm AP 10 -> 79 and HE 10 -> 55. Set 50.3, special ammo boxes: German HEAT 150 mm
  3 -> 9, Soviet WP 76 mm 10 -> 12, US WP 75 mm 10 -> 16, US WP 75 mm (M8) 10 -> 16. Set 52.1: Long Tom APHE 155 mm 3
  -> 6 in the US artillery box and the GMC artillery truck.
- Set 50.1 / 50.2 / 53 (patch50.js, 37 files, each re-read right before its write): 9 ammo files renamed with git mv
  (sniper_clip.mauser_fg, sniper_clip.mosin_fg, ptr_fg, bullet20_ita.zenite.ap, bullet20_hun.zenite.ap,
  bullet40_hun.zenite.ap, 8cm_wurfgranate.fg, bullet37.us_aa.zenite.ap, bullet37.us_aa.zenite.fg); 13 ammo file
  lines, 2 fillings, 13 kits, 3 price words, 11 mission lines, 18 text lines, 3 np_m15a1 def lines, 4 resupply word
  lines, 19 new resupply lines. Snipers and AT riflemen (held in Sets 45 and 49) now get their special rounds back;
  G41 and the other AT rifles no longer load them; Grant, Stuart and M3 37 mm guns no longer load US AA rounds; the
  Hungarian 40 mm round gains the ap tag [I]; old saves lose renamed stacks [I]. Comment notes that name the old files
  are not updated.
- Blast test range sub-mod still holds ptr.fg, 8cm_wurfgranate and bullet37.us.zenite.fg under the old names (to be
  rebuilt).
- Not changed: main guns end one loaded magazine short after a refill (39 rows, "Set 53 default": they stay); pak44
  (game test first), nebel41 (vanilla file), Goliath, 16 supply lines whose meant ammo can not be told.
- Details: BALANCE.md topic 0zzk.

## Accuracy on the move: class blocks, car guns, 20 mm guns (2026-11-30, loose tree only, not run in the game)
- Owner: "44.1 block of class", "44.2 down to tank settings", "44.3 b"; Set 48 "As suggested except / 48.5 the pz 2
  should probably be as no? / 48.6 the number was given worse abm on purpose / 48.13 fix the t19 to gun equivalent";
  Set 55 "55.1 a / 55.2 a". [T]
- Every gun now has the moving-accuracy block of its class (44.1). Guns that had no moving penalty now get one:
  Crusader AA 40 mm, T48 57 mm GMC (3 versions), T12 75 mm GMC, T19 105 mm HMC, Japanese towed 47 mm, 57 mm, Type 4
  75 mm (and elite).
- KV-1 1940, KV-1 1941, KV-1S, KV-1S 1942 main guns used the machine-gun block; now the KV-1 tank block. L3/35 C 20 mm
  and M15 Contraereo quad 20 mm used machine-gun blocks; now the anti-aircraft block.
- Same gun, same block: Jagdpanther (and SS) and Nashorn (and SS) as Elefant; SU-152 as ISU-152; Sd.Kfz.138/1 direct
  fire as Grille; Achilles as Archer; Ho-Ni III as Chi-Nu; Chi-He as Chi-Ha 47; Churchill V CS as the Cromwell 95 mm;
  TACAM T-60 as the SU-76 (48.1); Cromwell IV and VII as the Churchill VII (48.2); Hungarian Tiger as the German Tiger
  (48.3); Hungarian Panther as the Panther G (48.4).
- Guard, veteran and elite copies one step above their base: IS-1 guard, IS-122 guard, KV-85 guard, KV-1S guard,
  M90/53 veteran, PaK 38 elite, 25 pdr veteran, Resita elite. The Hungarian veteran Tiger stays one step up.
- Vehicle machine guns that had no moving penalty now have the machine-gun block: StuG III G (base, vet, ace), StuG
  IV (base, vet), StuH 42 (base, vet), sIG 33 B, M3 Grant, M4A1 76 W (and eng), M4A3E8, LCVP, M4 half-track,
  Sd.Kfz.250/1 and 251/1 W copies, AS 42, Schwimmwagen, M15A1 twin .50.
- Big guns on cars and half-tracks moved from the loose car block to the tank ladder (44.2): BA-11, M8, Daimler (3),
  Sd.Kfz.234/3, 234/4 (and copies), Sd.Kfz.250/10 and 251/10 copies, Sd.Kfz.8 88 mm, T19 direct fire, Staghound (3),
  Sd.Kfz.234/2 (2), 251/9 and Sd.Kfz.8 Flak copies; Sd.Kfz.250/11 28 mm too (48.7). armoredcar.ext gains the tank
  blocks abm_low_v4 and abm_medium.
- Towed anti-aircraft guns use the vehicle anti-aircraft figures while moving or traversing (44.3 b); the towed 40 mm
  Bofors and 37 mm 61-K join them (48.9).
- 20 mm guns: Set 44 put the Pz II L and the Sd.Kfz.234/1 (and its np copy) on the low tank block of the Pz 38(t)
  Aufklaerer and T-60; Set 48.5 took the Pz II L back to the anti-aircraft block, and Set 55.2 moved the Aufklaerer,
  T-60, 234/1 and its np copy there too. Every 20 mm gun on tanks and armoured cars is now on the AA block (tanks
  through tank_unarmed.ext, cars through armoredcar.ext); fiataa35 and isuzutx40_aa keep their own blocks.
- T19 (48.13): direct fire uses the direct howitzer block of the self-propelled 105 / 150 mm carriers (copied into the
  T19 file, since the car files have none); indirect keeps the howitzer block, as on the M7. The unused abm_medium_v2
  stays defined in the T19 file.
- 203 mm B-4 and 280 mm Br-5: the direct-fire place uses the howitzer block of the indirect place (48.8).
- No change: Humber 15 mm Besa (48.6), 48.10-48.12, 37 mm Bofors and Hungarian 20 mm Solothurn (anti-tank guns, 55.1
  a), 88 mm Flak 18 / 36.
- Details: BALANCE.md topic 0zzj.

## Canister and shrapnel carrier tails fixed (2026-11-29, loose tree only, not run in the game)
- Found by the canister grid job, fixed by Claude (T-49). The 11 tail files of the mod (fx/weapon/canister_tail_37 /
  45 / 76, shrapnel_tail_* x8) and 4 test range tails had {speed 0} in the emission area and no radius: rate 0 may
  never end the emit loop (an endless spawn, a freeze, on the first canister or shrapnel shot) [I], and the default
  radius 1 m started the carrier 1 m off the shell's line, often in the ground.
- Fix: {speed 0} removed (one carrier, then stop), {radius 0.01} added (0 is guarded in AS64 only). Generators
  wave1/canister/build.js and wave7/shrapnel/build.js patched; script E:/arsenal-tmp/wave10/grid/rate0fix.js,
  originals rate0fix_orig. First game test: one shot, watch for a freeze and where the carrier starts. [T]
- Details: BALANCE.md topic 0zzi.

## Armour split, more tanks; IS-2 nose (2026-11-29 / 2026-11-30, loose tree only, not run in the game)
- Owner: "40.1 approved"; "Assume goh is right"; IS-2 nose "46.1 a" (2026-11-30). Gates of Hell figures, cast
  formula, inner faces 0.1, layered mantlets; every changed line has a dated comment with the old value. [T]
- Panzer III J, L and Flammpanzer III split: glacis 25, roof and deck 16, belly and overhang floor 15 (J) / 16 (L,
  flame), inner faces 0.1; Flammpanzer nose 50 -> 80 (50 + 30 welded on); Panzer III L spaced front plates 30 -> 20;
  flame skirts 8 -> 5. New cupola (50, top 10), turret bin zip1 (5) and nose spare track detail6 (10) boxes on all
  three. 3 .mdl (3 volumes each), 6 .vol (8 SIDE bytes each).
- Panzer III M (pz3_m_body.inc) split as the J / flamer: glacis 30 -> 25, overhang floor 16, inner faces 22 -> 0.1;
  pz3_m__body1/2.vol 8 SIDE bytes each (now the same files as the flamer's).
- Jagdpanzer IV L/48 (both defs, body .inc): early 60 mm figures; lower nose 50, gun housing 75, mantlet 80 -> 68.0
  (cast, layered), casemate rear 30, engine rear 22, roof and belly 20, skirts 5.
- Hungarian Tiger I E (and veteran): the pz6e figures: driver plate and nose 102, glacis 62, sides 82 / lower 62,
  roof 26, turret roof 40, mud guards 4.
- Pz 38(t) Aufklaerer: hull as the 38(t) Ausf G (glacis 12, lower side 15, rear 15 / 8, roof and belly 8, engine
  8 / 15 / 15 / 10); body2.vol 4 bytes re-tagged; mantlet stays 0 (inside the turret).
- IS-1 and IS-122 (and guard): driver plate 60 -> 117.4, glacis 90 -> 53.0, lower nose 120 -> 94.7, cast turret 94.7
  all round, mantlet layered at 100.
- ISU-152 (and guard): split as the ISU-122 (upper nose 60, roof strip 30, sides 90, superstructure nose 65), mantlet
  60 -> 94.7; isu152/body2.vol 2 faces re-tagged. ISU-152 and ISU-122 (6 defs): macro front 90 -> 0, so the gun
  housing reads 65 (was 90) and the engine bulkhead 20.
- IS-2 (6 defs): upper nose 117.4 -> 94.7, the straight-nose glacis at cast 100 ("46.1 a"; the first check of
  2026-11-29 had kept 117.4).
- Details: BALANCE.md topic 0zzh.

## Armour sheet fixes: IS-122, Hetzer tracks, Aufklaerer barrel (2026-11-29, loose tree only, not run in the game)
- IS-122 (owner: "is122 ... is all messed up on the armor views"): the armour boxes of the hull, turret and gun shield
  now sit on the tank as on the IS-1 (5 volume transforms in is122.mdl, no .vol written); before, the hull armour was
  upside down and back to front (front read 60 mm, rear 120 mm) and the turret armour floated above it. Its gun barrel
  volume moved 6.5 units back onto the barrel, length unchanged (owner: "you arent lenthening it, just moving it to the
  right place"). IS-122 guard uses the same model.
- Hetzer, Hetzer SS, Flammpanzer 38, Hetzer ger2 (owner: "hetzer tracks look off"): the track hit areas follow the
  shape of the track instead of a square block (4 new .vol outlines, 2 .mdl); shells under the nose and behind the
  rear wheels no longer hit a track that is not there.
- Aufklaerungspanzer 38(t) (owner: "the aufk is missing its gun"): the 2 cm barrel can be hit now. Its barrel hit
  volume was a short stub hidden inside the turret; it now has the barrel volume of the Sd.Kfz. 234/1, whose turret it
  carries.
- Sweeps for the owner (list only): shared .vol placements (47 wrong by a box test) and 25 sheets with square track
  blocks. [T]
- Details: BALANCE.md topic 0zzg.

## Canister grid test round, design D (2026-11-29, blast test range only, not run in the game)
- Test range: a second 37 mm canister round "cgrid" (design D): 5 carriers on a level fan that grow their catch box
  with set_skeleton at 15, 30 and 50 m and delete on the first thing they touch; kills stay as chance discs through
  the unchanged human.inc canister_ring dispatcher. Two new lanes: dhouse (house corner) and dhull (Pz II F hull).
  Every 37 mm lane gun carries 10 cgrid beside 10 canister. The mod itself is unchanged.
- Found on the way, for the owner: C's tails use emissionarea {speed 0} (possible endless emission) and no
  {radius 0} (the carrier starts up to 1 m off the line). D's tail avoids both. Study section 13. Fixed in the mod
  the same day (block "Canister and shrapnel carrier tails fixed").
- Details: notes/robz-canister-study.md section 13; test steps: notes/robz-shrapnel-fuze-test.md section 8. No BALANCE
  topic: nothing in the mod changes.

## Blast scale write taken back (2026-11-29, loose tree only, not run in the game)
- W10 blastscale: written into the RobZ mod on 2026-11-29 (run1, run2, run3) and taken back the same day; blast files =
  originals. Undo sets kept: robz realism mod 1.31.0.arsenal-undo/blastscale-20261129-run{1,2,3}. No BALANCE topic.

## HE wear breaks parts; burst inside the plate (2026-11-29, loose tree only, not run in the game)
- HE hits that wear the armour can now also damage parts, with a report line for each: fittings (vision blocks,
  periscopes, hatches), the turret ring (jammed or bent), the gun barrel, the gun sight, the transmission, the
  torsion bars and the engine. Bent rings, barrels, transmissions and engines lost this way are not repaired by a
  repair truck. Chances other than the fittings are the job's own [I], for the owner to check.
- A heavy HE shell that bursts inside the plate no longer adds spall on top of its own heavy wear.
- Set 41 (owner "41.1 raise it / 41.2 take them"): a near miss by a medium or large HE shell no longer wears a tank
  through its outer ring; only the core of the burst does (wear pool guard 3.5 -> 3.6). The module chances stand for
  the first game runs.
- Details: BALANCE.md topic 0zzf.

## HE wear pool replaces the old blast counter (2026-11-29, loose tree only, not run in the game)
- Armour wear (HE): the old blast counter and blast safety are replaced by a hidden wear pool, one for the
  front and one for the rear of each vehicle. Hits from the side, roof or rear wear the rear pool. A vehicle
  worn through is knocked out: the crew bails out and the vehicle is destroyed ("Knocked Out From Armor Wear"). [T]
- Knocked Out From Total Damage (pierce counter) now also destroys the vehicle after the crew has left. [T]
- Until the unit rung tags arrive (W13) every tank uses the median armour of its class.
- The two blast counter fixes of BALANCE.md topic 0zzb stay in the retired files but no longer run; the old
  "Armor Fatigue" knock-out is gone with the counter.
- Shell shatter: the Cromwell engine-deck side plates armor1 / armor2 are named on the no-roll side of rule R1
  (they already got no roll).
- Five new named alerts (robz_pool_*, robz_blast_counter_retired_call, robz_pierce_ko_twice).
- Details: BALANCE.md topic 0zze.

## Spall only from hits that do not go through (2026-11-29, loose tree only, not run in the game)
- Owner: "31.4 drop" and "31.1 keep".
- Tank damage: a shell that goes through the armour no longer rolls spall, HE seat kills or the spall knock-out on
  top of its own penetration damage. Spall and its crew losses come only from hits that stay outside. [T]
- The old armour-hit steps are gone (1st hit a report, 2nd a hull or turret break, 3rd the tank dead), with their
  extra spall rolls for 100 mm and bigger shells. The penetration counter and early bailing are unchanged.
- A shell that shatters (BALANCE.md topic 0zzb) went through, so it gives no spall either.
- Frees 7 script flag names (flag table 120 of 128). Four new named alerts (robz_spall_*).
- Details: BALANCE.md topic 0zzd.

## Multiplayer set-up audit fixes (2026-11-29, loose tree only, not run in the game)
- Names: 147 soldier types on buyable cards got a name line (audit F1); wording from the same role on the same side,
  every word capitalised; 5 are guessed [I]. Files: localization/desc/mod/human/<side>.inc.
- Names: 4 vehicle names added (audit F2): mg42_lafette_ss, mg34_lafette_ger2, mg42_lafette_ger2, m149_vet (the
  last guessed [I]).
- Set-up: 4 misspelt soldier roster names corrected in soldiers.set (eng_elite_tankman,
  jap_elite_vehicle_supporter, axm_rom_vet_tankman2_single, axm_hun_tankmancommander_single); the
  years_soldiers.set copy of mp/eng/elite_tankman commented out (same macro, figures unchanged).
- Set-up: 6 soldier entries added in soldiers.set (rus_guard/elite_tankman, elite_tankman2, usa/elite_tankman,
  elite_tankman2, rus/rus_tankman2_single, jap/elite_ig1h); ger/flamer and ger_ss/vehicle_supporter written into
  units_44-45.set (that list does not read years_soldiers.set).
- Set-up: 10 vehicle entries added (vehicles_x.set 6, rus/vehicles_43 2, rus/vehicles_44-45 1, ger/vehicles_44 and
  _45 1 each) with the twin figures; 3 twins guessed [I].
- Capitals (F5): Botond, Resita, axm_ita_tankCommander (4 lines), ger_pzgren_mg42Assist lowercased so card CP and
  score totals find them (the engine compares exactly). No file rename needed. [T]
- Details: BALANCE.md topic 0zzc.

## Name texts: capitals, one spelling per thing, variants, layout (2026-11-29, loose tree only, not run in the game)
- Case pass: capital on every word of 1170 name lines in desc/human, desc/entity and desc/squad (owner 36.1 a, link
  words too: W/, Di, De, Zu, Of, With). Units, calibres, model codes (sFH, leFH, sIG) and (t) / (r) suffixes kept.
  Check: verify, 4885 keys kept, 0 lost.
- Forms pass: one spelling per thing on 210 lines (owner 36.2): SdKfz, PzKpfw, "Ausf. X", 75mm / 15cm, 2x for Dual,
  "Mod. 1943", 'Nickname', "W/ X", typos (Ammunition, Gvardeets, sIG, D.Kfz. -> SdKfz). [T] in game.
- Variant words (owner 36.3 a): units "X [Veteran]" / [Elite] / [Ace], cards "Veteran X"; 37 lines, incl. the 15
  ger2 Fallschirmjaeger soldiers. [T] in game.
- 293 name lines moved from vanilla parts to their mod parts (text now differs from the game); 2 mod lines moved to
  vanilla parts (text now equals the game). Context line [vanilla] -> [changed]. Check: lnglayout 24 = 24.
- New parts with include lines in desc.lng: desc/mod/human/special.inc, desc/mod/entity/unlisted/inventory.inc,
  desc/mod/entity/unlisted/marine.inc. Check: verify.
- Layout: role groups in human parts, side blocks in desc.lng human/mp, side groups in squad/unlisted.inc and
  entity/unlisted/*.inc. Buy-list parts kept. Check: layout re-run = no change.
- Texts only; no gameplay value changed, no BALANCE topic. Tools, lists and undo: E:\arsenal-tmp\wave9\names\
  (node apply.js --undo undo/layout2, then undo/forms, then undo/case, in that order).

## Blast counter typos fixed, shell shatter only on main plates (2026-11-29, loose tree only, not run in the game)
- Blast counter (owner: "fix"): the +1 step no longer leaves a stray total 3 on the vehicle (a wrong tag name in the
  remove), and the step for a second 8-class blast on the same face now finds its row (the test named a tag nothing
  adds): 8 + 8 = 16, past 10, so a medium tank is knocked out by armour fatigue instead of staying at 80 %. [T]
  Later the same day the whole blast counter was retired for the wear pool (W12, BALANCE.md topic 0zze): these two
  fixes stay in the retired files but no longer run.
- Shell shatter (owner: "the shatter chance only happens to uncapped, and only thick plates"; "28.1 do R1 for now is
  fine"): uncapped rounds now roll shatter only on the main plates (hull body, turret, mantlet volumes). Skirts,
  spare tracks, stowage bins, MG shields, cupolas, tracks, engine decks, gun barrels and all other volumes cost
  only their millimetres. R2 (thickness by round class through per-face tags) is the later rule. [T]
- Details: BALANCE.md topic 0zzb.

## Japanese HE rifle grenade (2026-11-29, loose tree only, not run in the game)
- Owner: "use mace as reference". New Type 99 HE rifle grenade (Type 99 hand grenade, 300 g, 58 g picric) and a
  new launcher, Type 99 rifle with the Type 100 grenade discharger: range 95 m (real max on the Type 99 rifle),
  blast of the Type 99 hand grenade. Names in the English desc parts; range scale group "grenade". [T]
- Carriers: a new HE rifle grenadier (6 rounds) replaces one rifleman in the two 1942-43 Japanese rifle squads;
  squad size 15 and cost 160 unchanged. The 1944-45 squads keep the Type 2 HEAT grenadier for now. [T]
- Details: BALANCE.md topic 0zza.

## Blast values after corrected fillers, three mod fillers (2026-11-29, loose tree only, not run in the game)
- Owner: "yes" / "one ring" / "take the mods" (fragment inputs 21.1 to 21.3).
- Blast values recomputed by the mod's filler lines: Japanese 12 cm 7.3 -> 6.7, Japanese 15 cm 11.9 -> 14.2,
  Japanese 37 mm 1.8 -> 1.9, Soviet 120 mm OF-843A 4.0 -> 6.8, 5 cm Type 89 grenade 1.0@3-6 -> 1.2@2.8-5.0 with
  a 0.1 outer layer. Two {mass} comments now name the projectile of the fragment seed. [T]
- Fillers from MACE (Gates of Hell mod): Japanese 105 mm Ho-Ri 2.3 -> 2.52 kg (6.5 -> 6.6), 90 mm mortar 1.0 ->
  1.5 kg (5.7 -> 5.9), 15 cm mortar 4.07 -> 7.0 kg (7.9 -> 10.2). [T]
- Japanese 37 mm HE takes the 0.058 kg filler of the second MACE file: 0.537 kg of metal, one fragment ring in the
  rules seed (the fragment system is not built). Ranges unchanged.
- Details: BALANCE.md topic 0zz.

## 3.7-inch rows, KwK 30 speed, two masses, Littlejohn price (2026-11-29, loose tree only, not run in the game)
- Owner: "use gohs" / "yes" / "set 1130", "Keep" / "match its price to staghound 1".
- QF 3.7-inch AA: AP shot and SAP penetration now the Gates of Hell figures: shot 170/159/143/126/110 mm
  (was 150/137/123/109/97), SAP 153/136/117/101/87 mm (was 135/117/101/87/77); shot damage 150 -> 170.
- 20 mm KwK 30 (defs pz2f, sdkfz222, np_sdkfz231, np_sdkfz250_9; also the KwK 38 L/55 that inherits it: pz2l,
  pzkpfw38t_aufk, sdkfz234_1, np_sdkfz234_1): muzzle velocity 780 -> 800 m/s, as the Flak 38.
- 28/32 cm Nebelwerfer 41 launcher: mass 800 -> 1130 kg (real empty weight); crew and reload kept.
- Type 4 Ha-To: mass 24 t -> 14.3 t (real).
- Daimler Littlejohn: price as the Staghound I, 210 -> 250 (1943-44) and 250 -> 300 (1945).
- Details: BALANCE.md topic 0zy.

## Small armour plates: study fixes and new hit boxes (2026-11-29, loose tree only, not run in the game)
- Owner: "if they have a hit box and or armor then they need to be in the split"; new boxes (def comments): "if they
  can stop an he shell or affect pen keep them"; cupolas count as turret: "yes". Figures from Gates of Hell; spare
  tracks at half the steel value; cast parts by the cast formula ("4.1 As recommended"). [T]
- List A fixes (21 files, 26 replacements, each with a dated comment): StuG III G (3 defs) and StuH 42 (2) nose spare
  track detail7 0 -> 10 (it had no armour entry); Panzer IV H and G (6) turret bin zip1 6 -> 5; T-34/76 (3) detail5
  15 -> 10; Panzer III N (3) and J (2) zip1 6 -> 5, detail6 7.5 -> 10; Valentine III (2) zipr1 6 -> 4; Matilda II
  shield1 / shield2 22 -> 25. Cromwell track-guard ends stay 10.
- Cast values the formula pass missed: T-34/76 turret2 top 12.1 -> 12.2 (3 defs); Hetzer (ger2) mantlet rear 48.4
  -> 53.0.
- New hit boxes (.mdl box + def line; no .vol written): cupolas on Tiger I E and H (73.2), Tiger II H (150.0),
  Panther G (80), Panzer III J / N / M (50), StuG III G / StuH 42 (30, counted as body), Panzer IV H / G (50), Panzer
  II F and 38(t) B (15), IS-2 (83.8), Matilda II (68.0); Tiger I exhaust guards and Tiger I H front / rear mud guard
  pieces (4); T-34/76 and OT-34 fenders and fuel tanks (5); IS-2 and ISU-122 fuel tanks (5), ISU-122 front mud guards
  (4); Cromwell IV / VI / VII / VIII engine side plates (25, front 14, bottom 32); Tetrarch tail fuel tank (4);
  Panzer IV H and both Brummbar models spare road wheels (20); spare tracks on Panzer I B (7.5), Panzer III M (10),
  Jagdpanther both sides (10), Hetzer ger2 (7.5), Brummbar early nose (7.5); Luchs front spaced plate (20); Hetzer
  family roof MG shield (10); Panzer III M turret bin (5).
- Fixed volumes: Tiger I E bin zip1 6 -> 5; Tiger I H turret2 box renamed zip1 (bin, 5 all, no longer a turret hit),
  shieldl4 on its own bone (was hung on shieldr4); Tetrarch track guards zipl1 / zipr1 6 -> 4.
- Files per pass (.mdl / .def / .inc; some files in more than one pass): List A 21 (+ 4 follow-up), pilot 23,
  Panzer III 16, Panzer IV 10, light 12, Allied 23, last group 14. CRLF and cp1251 bytes kept, braces balanced.
  Static proof only: armour tables (0 unexpected), ray tests, looked-at sheets, ialint unchanged.
- Details: BALANCE.md topic 0zx.

## Card data faults fixed, six hero cards rebuilt (2026-11-29, loose tree only, not run in the game)
- Owner: "Just fix the mod data reader and we will regenerate them later". 91 card faults, all in the data (the game
  builds the same broken name); 84 fixed in the first pass, the held cards settled in a second pass with the owner's
  answers. Every changed line carries a dated comment with the owner's words and the old text.
- Phantom members dropped: 14 card lines (31 Banzai steps in one row) moved to the macro with one slot less, so no
  "mp/<side>/NNN" entity is asked for; the same men spawn. [T]
- Misspelt breed names fixed (side prefix added or removed, one candidate each): usa radioman_105 / radioman_155
  (1942 cards that spawned nobody), the Jumbo hero's para3 assistant, a Bersaglieri MG slot (count 0), the eng elite
  tankman on the Cometa and Achilles elite cards, the jap elite vehicle supporter on two hero guns. [I] by name. [T]
- Typo fix: define v229 "%9" -> "%n9" and a count on the Sturmkampfgruppe's Panzerschreck pioneer: each halftrack
  now carries one. [T]
- Second pass (owner answers): Volksgrenadier Sturm platoon gets a Panzerschreck pair ("its multiple volks grens plus
  a pznershreck"); Beutepanzer T-34/85 crew only ("they should be tank crew"); Wasp 2 crew in both year files ("wasp
  should just have to the two tank crew"); AT rifle grenade squad 4 grenadiers + 4 assistants + 4 riflemen ("it
  should just be rifle men, riflegrenadiers, and the rifle grenadier assts. I dont know the specifics"); PTR
  detachment 1 PTRS + 2 PTRD + 3 assistants ("it should be one with a ptrs, 2 with a ptrd, and 3 assistants");
  Paratrooper platoon 34 men in both year files, 1945 card cost 6 -> 7 ("27.1 go with 34 men, increase its price by
  1"; "29.1 yes"). [T]
- New breeds: rus_at_rifle_ptrs (PTRS) and jap_rifle_grenadier_asst, with roster keys and name texts; no price line
  yet [I].
- Held: 47 defines that glue ")" to the last member (game run of sturmkampfgruppe_hero first); imperial guard c2
  question. Hero card price comments are stale until pricecalc is run again.
- Details: BALANCE.md topic 0zw.

## Shrapnel rounds, KT-28 speeds, canister follow-ups (2026-11-29, loose tree only, not run in the game)
- New shrapnel rounds with a fixed time fuze (burst 89 m, zone to 180 m), stage 1: Soviet 76 mm divisional, tank and
  regimental guns, Finnish 76 K/02, Italian 75/27, Japanese Type 90 75 mm and Type 91 105 mm direct fire (owner D
  "yes"). New set/stuff/shell bullet76.rus / bullet76.rusreg / bullet76_rus / bullet75_ita / bullet75.jap /
  bullet105.jap .shrapnel.ammo (6); carriers entity/service/slicer/shrapnel_carrier_{76,76l11,76reg,76reg43,76mtn,
  75ita,75jap,105jap}.def and tails entity/fx/weapon/shrapnel_tail_*.def (8 each). [T]
- set/interaction_entity/dummy.inc: 8 carrier scripts {"shrapnel_carrier_*"} (19 rings x 2 layers, end 1.45 s);
  human.inc:719 alert robz_shrapnel_ring_with_source in the blast_hit dispatcher. [T]
- set/stuff/gun: {parameters "shrapnel"} in 76mm_zis3, _zis3_vet, _f32, _f34, _f34_vet, _zis5_vet, _l11, _kt26,
  _m43, _1909, 75mm_m75_27, 75mm_type90, 105mm_type91_2 (13), range / speed / gravity = the gun's HE values.
- Fix: shrapnel block gravity is the HE gravity of the gun's preset (1.5 or 4; was 10) and the carrier arcs follow.
- Fix: shrapnel rings burst 1 m (0.5 m regimental KT-28 / 105 mm) over the carrier line, not 5 cm (offset in engine
  units, 266 ring lines).
- Unit loads, shrapnel out of HE by year (owner S1 "yes"), totals kept: 29 defs (ZiS-3 x4, SU-76 x2, T-34 x7, KV-1
  x8, BT-7A 10, M1943, 76 K/02, 75/27, Type 90, Ho-Ni I, Ho-Ni II, Type 91 105 mm).
- properties/resupply_generic.inc: 12 rows (rus / rusreg shrapnel, rusreg canister, ita, jap 75 and 105 shrapnel);
  properties/robz/range_scale.rules.inc: group "shrapnel" {aim zone}; set/target/ammo.set:433-434 shrapnel kept
  against men once loaded by hand.
- Text: localization/desc/mod/ammo rus/shell.inc (3 shrapnel keys + "bullet76 rusreg canister"), ita (1), jap (2).
- KT-28 (76mm_kt26) speeds from Gates of Hell (owner "use goh"): HE 390, HEAT 290 m/s (was 370 for all), shrapnel
  370; gravity 4.4441 / heat 2.4573 keep the 45 degree range; range 180 kept.
- Regimental canister (owner "add canister data"): new bullet76.rusreg.canister.ammo; KT-28 block at 390 m/s, 95 m;
  KT-28 tank now carries 4 canister rounds (taken from HE, owner 30.4 "as reccomended").
- Soviet 76 mm tank and divisional guns: canister muzzle speed raised to the HE speed (680, L-11 615; was 550); the
  F-34 and ZiS-5 veteran guns now carry the parent's canister block (they had range 200 and the AP table).
- Canister removed from the ZiS-3 (and SU-76), M1943 regimental gun and Italian 37/40 (owner Set 32), rounds back to
  HE; 45 mm canister faster (20-K 640, M-42 735 m/s; was 550).
- Fix: US 37 mm guns (M3, Stuart, Grant, Greyhound, WC-55) get canister from supply again
  (bullet37.canister.ammo renamed bullet37.us.canister.ammo, text key "bullet37 us canister").
- Horten's canister speed not applied (owner "use hortens speed"): no usable muzzle velocity in it.
- Blast test range sub-mod only: fuze test set (build\fuze_test.js, robz_test_fuze.inc, 4 test rounds on 37mm_m3,
  test sheet notes/robz-shrapnel-fuze-test.md). No RobZ file.
- Tools repo tools/rangescale: new aim "zone" (lib.js, rangescale.js, seed group, test section 11).
- Details: BALANCE.md topic 0zv.

## Calliope rocket below its AP, Goliath charge class (2026-11-29, loose tree only, not run in the game)
- Calliope rocket ranked below its 75 mm AP against tanks, light tanks and armoured cars (owner: "lower calliope
  rocket below its ap specifically"): a {disable} row sends it out of each class block, a one-row block at the end
  gives it priority 0. The Sherman Calliope now fires AP (and HE) at armour first; the rockets when the gun has no
  usable round or is busy. Other rockets, and the Calliope against men, cars and guns, are unchanged. [T]
- Goliath charge gets the class shell_maximum (owner: "fit it into where it would fit"): 100 kg charge, the top HE
  class. Its direct hit on a vehicle now runs the shell_maximum fg blocks (armoured car and light tank destroyed,
  medium / heavy tank spall, crew, fire rolls), tank.inc spall cook-off rows, cannon.inc turret tear; the AI ranks it
  with "shell_maximum fg" against armour. Blast and mass unchanged. [T]
- Details: BALANCE.md topic 0zu.

## Armour split into real plates, cast factor, mantlets, gun barrels, tracks (2026-11-29, loose tree only, not run in the game)
- Owner: "split them"; "Assume goh is right"; "If versions are different and the only option in robz then just
  bring the info over and note it"; "Spaced plates are their own thing."; "Build the cast factor in but comment it".
- Armour split, form (a) data only, some form (b) .vol re-tags: the class macro's side (and top) argument set to 0 in
  the def so each volume's own plate values are read (proof: E:\arsenal-tmp\wave5\armour\MACRO0.md), those values
  set to the Gates of Hell figures of the same tank or a named other version. Tanks: Panther G, Jagdpanther, Tiger II
  H (with veteran and ace), Tiger I E and H, T-34/76 1942, Panzer IV H and G, Hetzer, Jagdpanzer IV, Panzer II F and
  Luchs, M5A1 Stuart, Tetrarch, StuG III G, StuH 42, Valentine III, Matilda II, Panzer I B and I, Cromwell IV / VI /
  VII / VIII, Brummbar (both models), 38(t) B, T-60, Panzer III N / M / J, IS-2, ISU-122.
- Cast parts: first nominal x 0.8063 (Cromwell: the volume's own factor); then the Gates of Hell cast formula at a
  75 mm shell on 43 split defs / incs (owner "As recommended"): heavy cast plates go up (130 mm 104.8 -> 129.3,
  120 mm 96.8 -> 117.4), thin ones barely move (8 mm 6.5 -> 6.4).
- Roofs, bellies, engine decks and inner walls mostly go down; some fronts and sides go up (pz6e driver plate 62 ->
  102, M5A1 lower front 29 -> 63.5); skirts and mud guards mostly 8 or 10 -> 5 (Tiger I 4). turret_drive first pinned
  at its old values, then set to 0 on 38 split defs / incs ("3.2 0"; old value kept on the line, "0 for now store
  otherwise"); pz4g / pz4h x6, pz6e x5, pz6h, pz6bh x2 still read some turret area sides.
- Mantlets: "The mantlet should assume the full thickness over both sections ..." gave Jagdpanther 250 and Tiger II
  161.3 (200 cast); superseded the same day by the layered rule ("... there is a plate behind the mantlet then use
  layered plates ..."): Panzer III 50 -> 30, IS-2 100, ISU-122 80.6 (94.7 by the cast formula). Mantlet job:
  mantlets with a plate behind them use layered armour: Jagdpanther 250 -> 120 mm, Tiger II 161.3 -> 88.7 mm (105.9
  by the cast formula), StuG III G / StuH 42 80 -> 50 mm (the plate behind still counts). Brummbar mantlet (both
  defs) 88.7 -> 250.0, the Gates of Hell nominal 250 ("3.3 as the rules declared").
- A pierced mantlet on these tanks (Tiger E/H, Panther G, Pz IV G/H, Pz III, Hetzer, T-34, IS-2, ISU-122, Brummbar,
  Jagdpanzer IV, and others) damages the gun only: no internal spalling, no crew loss, no turret break. Mantlets with
  no plate behind: "3.1 it should be treated as turret", decided, not built yet.
- Gun barrel pass (owner: "4 change it"): 12 class macro lines in properties/tank_unarmed.ext, gun barrel to the
  Gates of Hell figure (most classes 35 -> 25 or 45 -> 30, Sturmtiger 45 -> 80), each with a dated comment.
- TRACKS ON EVERY TANK: track thickness 6 -> 15 / 20 / 30 per class macro in properties/tank_unarmed.ext ("5.2 change
  to gates"): 15 light, 20 medium and most assault guns, 30 heavy and heavy tank destroyers; every tank in the mod.
- T-60 hull rear 25 -> 15 ("5.5 rec"). 17 hidden inner faces to 0.1 (Brummbar 14, Panzer IV G x3 body1 top) ("5.9
  remove inner wall if pen is the same").
- Left: form b / c work (new or re-tagged volumes) listed per tank; shared engine values unchanged.
- Later the same day (Wave 7b; owner "3.1 it should be treated as turret", "3.2 0", "2.3 yes"): mantlets with no armour
  plate behind them now count as turret: a pierce can hurt turret crew, start a fire, tear or break the turret, and
  counts toward the vehicle's damage total. The internal turret drive box no longer carries turret armour (0 mm on every
  tank). The damage counter no longer logs "No Row For This Total" on a vehicle's first counted hit.
- Later the same day (mantletB; owner "fix it", "yes"): four tanks (OT-34, Panzer III J, Panzer III L, Panzer III M
  flame) had a mantlet with no armour; it now has its real thickness (45 / 30 mm) and a pierce damages the gun only, as
  on the other layered mantlets. The Hungarian Tiger E mantlet is 129.3 mm like the other Tiger E (was 120). Tracks
  follow Gates of Hell per vehicle where it differs from the class: 15 mm on the M5A1, M24, Marders, Hetzer, SU-76 and
  Wespe; 20 mm on the KV family, the Panthers and the Jumbos; 30 mm on the ISU-122, ISU-152, SU-152 and Elefant.
- Later (wave 11, owner "40.1 approved"; "46.1 a"): Panzer III M glacis 30 -> 25 and inner faces 0.1; IS-2 upper nose
  117.4 -> 94.7; ISU-122 macro front 90 -> 0 (gun housing 65). See the block "Armour split, more tanks; IS-2 nose".
- Details: BALANCE.md topic 0zt (tracks: section 17; later pass: section 18; Wave 7b and mantletB: section 19).

## Class tags for the classless rounds, big HE, HE rockets, AZh ampoule (2026-11-29, loose tree only, not run in the game)
- Owner: "2 yes" (class tags for the classless rounds); then "Big he set / 1 Add as needed / 2 it's fire only".
- 3.7-inch APDS now carries shell_big_apcr; 30 mm, 37 mm German and 2-pdr Littlejohn APCR carry shell_minimum (each
  had a class name nothing read).
- 21 cm Italian, 28 cm F-674 / F-674K and 60 cm heavy shells get the HE type tag fg; every HE shell of 183 mm and up
  (7.2-inch, 203 mm B-4 and M1, 21 cm German and Italian, 28 cm Br-5 both, 290 mm petard, 60 cm Karl both) carries
  shell_maximum, as the 150-170 mm HE: a direct hit on a vehicle does what a 15 cm HE hit does.
- AZh ampoule: fire only; it never pierces now and bursts into fire where it hits (no class).
- 120 mm Soviet incendiary bomb unchanged (incendiary type, its tag is incendiary_med).
- HE rockets carry damage classes like the HE shells (owner: "Rockets are added to the classrrs"): shell_maximum for
  the Type 4 20 cm, Type 3 30 cm, M-31, 28 cm and 21 cm Nebelwerfer, 15 cm Nebelwerfer and Panzerwerfer, Sturmtiger;
  shell_verybig for the Calliope 4.5-inch M8 and the M-13 Katyusha. Kept: RS-82, Land Mattress, RP-3 Tulip, 32 cm
  incendiary rocket.
- Details: BALANCE.md topic 0zs.

## Named error alerts in scripts (2026-11-29, loose tree only, not run in the game)
- Owner: "Also add to rules and for this to add error alerts to any scripts where something unexpected could
  happened. All named and described, be thorough."
- Standing rule: error alerts in every RobZ script, named and described; rule, mechanism, naming, tester use and the
  list in notes\robz-script-alerts.md (new). Mechanism: `{con "ROBZ-ALERT <name>: ..."}`, a game.log line, no flag name.
- Run-time alerts: robz_canister_ring_no_band (human.inc), robz_pierce_class_missing (penetration_safety.inc, logs the
  ERROR 2), robz_spallgate_no_volume (tank.inc spall gate). Static checks: 8 rounds without a penetration class found.
- Second pass, low-cost alerts (owner: "1 yes"): robz_canister_carrier_not_deleted, robz_canister_ring_with_source,
  robz_canister_ring_code_above_band, robz_ring_guard_sourced (8 guards), robz_pierce_class_both_big.
- Damage-check reports renamed (owner: "3 yes but give them more appropriate names") and logged: ERROR 1 -> "Damage
  Check: No Total Damage Tag" (robz_damage_check_no_total), ERROR 2 -> "Hit Check: Round Has No Damage Class",
  ERROR 3 -> "Damage Counter: No Row For This Total" (robz_damage_counter_no_row, 30 places in 12 files).
- Details: BALANCE.md topic 0zr.

## Spall limited to body, turret and engine hits (2026-11-29, loose tree only, not run in the game)
- Owner: "Spall should be limited to body, engine, and turret hits"; then "For the mantlet set / 1 yes" (a mantlet
  hit counts as a turret hit).
- Tank damage: spall and the crew kills of non-penetrating shell hits (including the HE seat kills) now happen only on
  hull (body), turret and engine hits; a hit on the gun mantlet counts as a turret hit. Tracks, wheels, gun, skirts
  and spaced plates no longer kill crew this way. Chances unchanged. One gate block in tank.inc (entity tag
  "spall_zone", no flag name).
- Owner: "The mantlet is not excluded it should be always considered the turret". The older turret spall rows now
  also run on every mantlet hit, not only on the 13 units whose mantlet is tagged turret. Chances unchanged.
- Details: BALANCE.md topic 0zq.

## Canister rounds (2026-11-29, loose tree only, not run in the game)
- Canister for the US 37 mm M3 / M5 / M6 and the Soviet 45 mm and 76 mm guns (design C): a real bullet plus one
  invisible carrier that fires timed chance rings sized to the real ball pattern, ending at 78 / 87 / 95 m.
- Taken from the HE count of each unit that carries it (totals kept); resupply rows; localization; range-scale group "canister".
- Targeting: kept against men in the open or in bushes, HE for men in cover, AP / HE for vehicles; never loaded by
  itself, bots never use it.
- Ring-energy guards in blast_safety, fortify, cannon, dummy and flora. Rings duck tank commanders and break windows
  on purpose (owner), no guard there.
- Details: BALANCE.md topic 0zp.

## Masses of shells, ammunition and weapons (2026-11-29, loose tree only, not run in the game)
- Owner: "Use the 100 kg Goliath load", "Fill correct shell masses"; then "3 handle ALL weapon and ammo masses to the
  best of your ability through the established pipe".
- Goliath blast from the spec curve for the 100 kg charge (63.5 / 28.6), soldier kill radius held at 31.1 m.
- Ammunition: 225 shell, mortar and rocket masses, then 213 items in a second pass, set to the complete round / one
  cartridge / the grenade as thrown; hand grenades get their own line instead of the pattern's 1 kg. Several heavy
  rounds now over 110 kg (no pickup by one man).
- Weapons: 173 items carry their real empty mass; mounted weapons left (no effect). 44 breed sets cross a stamina band.
- Tables: notes\robz-shell-masses.tsv, notes\robz-weapon-masses.tsv. Details: BALANCE.md topic 0zo.

## Duplicate rounds merged, AA speeds, short Soviet 76 mm and 3.7-inch rounds (2026-11-29, loose tree only, not run in the game)
- Owner: "Merge the rounds if they are the exact same gun and rounds"; then "it probably had its own rounds check
  goh"; "3.7-inch APCBC to solid and semi then".
- 5 duplicate round files folded into their twins (pz1 and one ground model repointed); towed 3-inch M5 fires the
  3-inch rounds; one real-based M93 HVAP row; Nimrod 36M speed 881; ammo strings of the BT-7A, T48 GMC and 155 mm GPF
  narrowed.
- AA speeds at the real AP muzzle velocity: Flak 38 (and quad) 800, Type 2 830, Scotti quad 830.
- KT-28 (BT-7A) and the 1943 regimental gun fire their own 76.2x167R rounds (new tag rusreg, HE and HEAT).
- QF 3.7-inch: the APCBC round (no source) replaced by the solid AP shot and a new SAP round; loads and resupply split.
- Details: BALANCE.md topic 0zn.

## Big-calibre no-filler class (2026-11-29, loose tree only, not run in the game)
- Owner: "Add the big caliber no filler and fit it in design".
- New class tag `shell_big_no_filler` (85-105 mm solid shot): pierce odds in the four tank files, safety counter step
  6, treated like shell_big by the size readers. The 25-pdr AP and the 3.7-inch AP shot carry it.
- Details: BALANCE.md topic 0zm.

## Rounds audit follow-up (2026-11-29, loose tree only, not run in the game)
- Owner: "Add a new little John armored car"; "yes and add a duplicate for 44 with slightly adjusted pricing"; "For
  the little John and other remember goh used its own scales".
- Littlejohn Daimler (mk2daimler_lj, 1944-45): APSV Mk II only (52), cost 210 / 250, gun on the RobZ scales (range
  tier 170, 1189 m/s, 124 / 103 / 86 / 71 / 59). Hero cards isu_122_hero and elite_is_2_hero 1945 only; new 1944
  copies isu_122_hero_44 (7.0 SP) and elite_is_2_hero_44 (19.0 SP) with BR-471.
- Italian 75 mm EP 70 mm on every 75 mm gun (75/34 was 72); 7.5 cm smoke for the KwK 37 / StuK 37 / K51 on six units;
  t34_3_fin_vet ammo strings fixed; 57mm_type2 in the range scale rules (exception).
- Details: BALANCE.md topic 0zl.

## Blast test range and notes (2026-11-29, no mod data changed, not run in the game)
- New sub-mod `robz blast test range`: one single-player mission on a flat map, lanes of targets and a gun line per tier.
- Notes: blast redesign spec (notes\robz-blast-redesign-spec.md, plan only, being revised); canister study (notes\robz-canister-study.md).
- Details: BALANCE.md topic 0zk.

## Captured equipment: one rare round (2026-11-29, loose tree only, not run in the game)
- Owner: "Limit all captured equipment to 50 percent chance of one rare round."
- Captured equipment (TACAM T-60, TACAM R-2, Finnish T-34-85 and its veteran) carries one rare round instead of
  five; the four rounds went to plain AP (totals kept). New shared macro `properties/robz/captured.inc`
  (`captured_rare`).
- The owner's 50 % chance is not possible in the engine; only the one-round limit is in.
- Details: BALANCE.md topic 0zj.

## Rounds audit, Axis side (2026-11-29, loose tree only, not run in the game)
- Owner: "Add the other shells. Gates of hell base is a great reference to what shells were available at what time.
  If there are differences then split the model by year."
- 20 mm HE for the Italian, Hungarian and Polish 20 mm guns; Italian EP hollow charge for the 47/32, 47/40, 75/18,
  75/32 and 75/34 (the 75/34 EP that the P40 already loaded now exists); BT-42 HEAT; I Gr 39 Hl/A on both Grille;
  Finnish 37 mm Bofors loses its APCR; nation tags on four gun fillings; 1941 PaK 36 card (pak36_41) without the
  Stielgranate 41.
- Details: BALANCE.md topic 0zi. Audit: notes\robz-rounds-audit-axis.md.

## Rounds audit, Allied side (2026-11-29, loose tree only, not run in the game)
- Owner: "Add the other shells. Gates of hell base is a great reference to what shells were available at what time.
  If there are differences then split the model by year." Then: "Do the 2lb he then"
- M61 on eight 75 mm units, M62 on two 76 mm units, 95 mm smoke on three CS tanks, 2-pdr APCBC + HE from 1943 (new
  mk2daimler_43, mk7_43; mk3_43 APCBC only), no M112 on the M114 howitzer, no HEAT on the 1942 ZiS-3.
- New units split by year: 1942 KV-1 / KV-1S, 1944 IS-2 / ISU-122 (BR-471) and 1941-42 M-30 without the later
  rounds. Totals kept.
- Details: BALANCE.md topic 0zh.

## Nebelwerfer 41 (28/32 cm) and Ha-To muzzle blast (2026-11-29, loose tree only, not run in the game)
- Owner: "Nebelwerfer 42 is actually the 28/32 so change it and its name and local as such." Ha-To: "Muzzle blast
  no smoke"; "Correct wrong shell masses".
- nebel42 weapon (unit nebelwerfer42) is now the 28/32 cm Nebelwerfer 41: speed 47.85, gravity 0.686887, range 230
  (was 105.6 / 3.34541 / 250); names "28/32 cm Nebelwerfer 41" on the unit, SS card and weapon; new info text; rocket
  rule exception removed. Identifiers stay.
- Ha-To: heavy-mortar muzzle blast (muzzle_maximum_nodust) instead of rocket launch smoke, death blast kept; 30 cm
  bomb mass 170 kg (was 60).
- Details: BALANCE.md topic 0zg.

## Blast values by filler (2026-11-29, loose tree only, not run in the game)
- Owner: answers to the blast proposals ("Change the Goliath to 47 and such.", "Adjust", "12 per item"), then "For
  sturmtiger and others adjust to fit cubic then".
- Filler fixes from robz-blast-proposals.md sections 2-6: 8 cm R-Sprgr, Tulip, 32 cm Flamm (burster only), Goliath
  47 / 18.6; tier fixes for 13 small-calibre files and 114 mm fin, 100 mm and 95 mm; value fixes 76 mm (US both 2.0,
  Soviet art 3.4), 50 mm, 47 mm Type 1, 75 mm Type 5, Stielgranate ring, 75 mm HEAT, 85 mm, 15 cm Gr 19, 120 mm
  F-843, BL 4.5, leFH 18, 122 / 120 mm HEAT; small mortars ordered by filler.
- Grenades OTO, Breda, Hungarian, Kasapanos 2 / 4 kg, No. 73, Type 3, Hafthohlladung; mod copies of base
  antitank.mine (40) and type3at.grenade (5.0); OF-843A ring now "add"; dead apcr layers removed; dated notes under
  the design tables; house comments corrected.
- Large blast blocks on the cube-root curve from the 28 cm block: Sturmtiger, 60 cm Karl light and heavy, M-31,
  Type 4 20 cm, 210 mm ita, 290 mm Petard, off-map 240 mm. The Type 4 20 cm rocket and the 210 mm ita were first set
  by the filler lines (13 and 24.7), then refitted to the cube root (27.5 and 27.2) the same day.
- Details: BALANCE.md topic 0zf.

## Ha-To: real muzzle velocity and range, heavy mortar (2026-11-29, loose tree only, not run in the game)
- Owner: "Also update the hato with the following real information to be converted - Muzzle Velocity. 189.3 m/s
  (621 ft/s) - Maximum Range. 3,000-3,145 meters. It was also a heavy mortar not a rocket"
- Type 4 Ha-To 30 cm mortar: speed 100 -> 62.469 (0.33 x 189.3 m/s), gravity 3.84275 -> 1.49959 (265 m at 45 deg).
  Range stays 265 m, now from the heavy-mortar line (226.5 + 12.33 per real km of 3145 m).
- Heavy mortar, not rocket: fire sound katyusha_burst -> mortar_heavy, no rocket smoke trail on the bomb, names
  "300mm Type 3 heavy mortar" and "300mm Type 3 mortar bomb", class line and card text say mortar.
- File and key names (t4_30cm, 30cm_rocket) are historical and kept. Mass, tags and the def prop are left (reasons in
  the balance file).
- Details: BALANCE.md topic 0ze.

## Calliope rocket and Ha-To filler (2026-11-29, loose tree only, not run in the game)
- Owner: "use the heavier rocket for the calliope. Ha-to is to be 50kg of filler."
- Calliope 4.5-in rocket: blast value 5.0 -> 5.9 (M8A3 with 2.31 kg of filler in place of the plain M8 with 1.95 kg).
- Type 4 Ha-To 30 cm: blast energies 35 -> 40 and 16 -> 18 (50 kg of filler, the mod's own figures for the
  28 cm rocket with 49.9 kg). Radii unchanged.
- Details: BALANCE.md topic 0zd. Audit that found both: notes\robz-filler-audit-other.md.

## Vehicle damage schemes filled in (2026-11-29, loose tree only, not run in the game)
- Owner: "Copy near identical units in robz. Check valour for axis minors missing structs. Generate the rest."
- Of 168 units with no damage picture under the unit card (or a broken one), 136 now have a working one:
  24 use the picture of the same vehicle in RobZ (registry line only), 16 Italian, Hungarian, Bulgarian
  and Finnish units use the Valour mod's picture (9 folders copied unchanged), 96 got a generated picture.
- Left as before: 29 props and spawners (ammo boxes, crates, kitchen, trailer, airdrops, off-map smoke,
  303_bren_tripod_aa with no unit file);
  besa_stan and zb53_stan (the generator drew no parts; they keep the mg42 tripod picture).
- type92_stan: the old 24-bit scheme.bmp (no part mask, it won over any .tga) is deleted and a generated
  picture with body and shield parts takes its place (owner's order, 2026-11-29).
- Some parts on 22 generated units still never light (listed in the note).
- Details, scores and lists: notes\robz-structure-scheme-fill.md.

## Weapon jam: gun only, legs free (2026-11-28, loose tree only, not run in the game)
- Owner: "Allow soldiers to do things but prevent them from firing that exact weapon until it's fixed resume from where they left off." Resume: "Both". Then: "per gun model, only still with jammed gun in hand".
- Weapon jam reworked (owner approved 2026-11-28): a jam no longer locks the soldier's legs or
  plays a looping animation. He can move, go prone, take cover, throw grenades and draw another
  gun; only the jammed gun model will not fire until it is cleared.
- Clearing takes the same time as before (4-15 s, mean about 8.6 s) but only counts while he
  stands still with the jammed gun in hand; moving, switching guns, a vehicle seat or a knock-out
  pause it, and it goes on from where it stopped.
- Fixed: an interrupted jam could leave a soldier with no gun and no legs for the rest of the
  match, and a stuck "fixed" tag could stop all later jams.
- Fixed: flamethrowers, grenades and bazookas kept the last gun's "jammable" tag and could jam.
- The jam is shown: "jammed" and a dry click at the moment it happens and when he draws the
  jammed gun; "jammed - keep still to clear" every 3 s while he holds it and cannot work;
  "clearing jam" when he starts or goes on; the clearing animation keeps going while he works
  (the script starts it again, so it can never hold him) and stops at once when he moves.
  Switch jam_loop_animation in the jam options: 1 = keeps going (default), 0 = one-shot.
  No marker above the head: none of the game's markers means a jam.
- New file set\interaction_entity\human_jam_models.inc (generated by
  notes\tools\jam-models-gen.js, 232 gun models); jam chances per shot are unchanged.
- Known limit: the jam stays with the soldier and the gun model, not the gun item.
- Known limit: the order is not given back; after clearing, click the target again.
- Anti-tank rifles (PTRD, PTRS, PzB 39) count as rifles and can jam, as before.
- Every value and file: BALANCE.md section 0zc. What to try in the game: notes/robz-test-bleed-bandage-jam.md.

## At least 5 bandages on every breed (2026-11-28, loose tree only, not run in the game)
- Owner: "All breeds should have at least 5 bandages".
- Bandages: every soldier carries at least 5 bandages (owner ruling 2026-11-28). 697 breeds changed in 696 files
  (resource\set\breed\mp\**, plus the shared include mp\ger\_body\jager_rifle.inc).
- 109 breeds that had none (tankmen and tank commanders, sappers and engineers, miners, flamers, officers,
  kamikaze, two AT riflemen, one squad leader) now carry `{item "bandage" 5}`, placed last in their kit.
- 588 breeds with 2, 3 or 4 bandages now carry 5. Breeds with 5 or more (492) are unchanged.
- No price or card cost changes (the price model prices bandages at 0). Soldiers are 0.3 to 1.5 kg heavier.
- Undo: robz realism mod 1.31.0.arsenal-undo\bandage5-20261128.
- Every value and file: BALANCE.md section 0zb. What to try in the game: notes/robz-test-bleed-bandage-jam.md.

## Bleeding: self-stop, shown at once; fire mode after crew shock (2026-11-28, loose tree only, not run in the game)
- Owner: "if soldier is still, has not fired, and is not hit then bleeding will stop."
- Bleeding shows at once: red "bleeding" report and the wound voice at the hit, not 5 s later.
- Bleeding takes 7 HP at the hit, so the Heal order is always offered for a bleeding man.
- Drain unchanged: 10 HP every 5 s. New bleed rolls on a man who already bleeds no longer
  delay the next tick.
- Any heal that starts stops the bleeding at once ("bleeding stopped - bandaged").
- Bleeding stops by itself when the man has been still (any stance), has not fired and has
  not been hit for 6 s ("bleeding stopped - kept still"). No bandage used, no health back.
  The 6 s is one number in human.inc, {on "bleed_quiet_reset"}.
- Death, boarding a vehicle and AI control end bleeding through one handler; no tag or timer
  is left behind. AI men and men in vehicles still do not bleed.
- Fix: after crew shock, cannons and SP guns came back in the "gun" fire mode whatever the
  player chose (tank/general_scripts_defines.inc tested a variable instead of the tag).
- Console lines for counting: robz_bleed start / bandaged / quiet / died.
- Undo: .arsenal-undo\bleedfix-20261128 and .arsenal-undo\gunmodefix-20261128.
- Every value and file: BALANCE.md section 0za. What to try in the game: notes/robz-test-bleed-bandage-jam.md.

## Small shovel: name, mass and model (2026-11-28, loose tree only, not run in the game)
- Owner: "replace the small_shovel entity with this model, localize it, set mass to 1kg."
- The small shovel now has a name in the inventory, "Small shovel", with a second tooltip line ("Infantry entrenching tool, 1 kg. Digs a shallow scrape to lie in."). Before, the game had no text for it and showed the raw key.
- It weighs 1 kg instead of 16 kg; each of the 844 breed files that carries it is 15 kg lighter. No price changed (the shovel is free).
- Model: the shovel is now a spade on its own, the model `inf_spade_rus` of GodnyMod (author Igetfer), in place of the vanilla shovel-and-sandbags kit. The item now points at the `small_shovel` entity and the entity at the item, so the model shows in the inventory, on the ground and in the hand. The eight files of the old kit copy were removed from the entity folder.
- Every value and file: BALANCE.md section 0z. Undo tag shovel-20261128.

## Gun elevation at the real limits of the gun on its mount (2026-11-28, loose tree only, not run in the game)
- Owner: "Yes, all four". Only elevation limits changed; ranges, speeds, gravity and traverse are as they were.
- M7 Priest (both entities): barrel -5/+50 -> -5/+35 (Mount M4); the aim bone `foresight1`, which added +-15 deg to the shot, fixed at 0. Shot -20/+65 -> -5/+35.
- Grille SdKfz 138/1: -3/+42 -> 0/+73. Grille Ausf. M (`tank_light/grille`, not one of the four, same vehicle and gun; owner: "Keep it"): -5/+60 -> 0/+73.
- 76 mm M1943: -8/+28 -> -8/+25. Skoda 75 mm M.15: -15/+25 -> -10/+50 (the first line had the wrong sign and was corrected the same day).
- Reach: the M7 howitzer mode no longer reaches 380 m without 8.7 deg of hull tilt (about 357 m on flat ground); M1943 about 203 of 265 m. The SdKfz 138/1 and the Skoda now reach their file range.
- Every value: BALANCE.md section 0y; sources: notes/robz-elevation-history.md. Undo tag elevhist-20261128.

## Every adaptive-aim weapon now on direct aim (2026-11-28, loose tree only, not run in the game)
- Owner: "make all of the adaptive aim howitzers direct"; infantry guns and the Type 4 30 cm mortar: "Yes they should be direct as well".
- 34 howitzer files: direct aim, `speed` 0.33 x the real muzzle velocity, `gravity` fitted so the range is reached at 45 deg (as the barrage group); seven sky box guns reach their range at 32.9 to 35.3 deg. Range unchanged.
- 6 infantry gun files: direct aim, speed 1 x real muzzle velocity kept, gravity fitted to 45 deg. Type 4 30 cm mortar: new group `mortar_direct`, range 265 and speed 100 kept.
- Rules: groups `howitzer` and `infantry_gun` on direct aim, new group `mortar_direct`, macros regenerated; the five howitzer presets now `{aimtype direct}`. Adaptive-aim files left: 0.
- Five units cannot elevate to the 43.71 deg the full range needs (worst: Skoda 75 mm, 250 -> about 192 m; 76 mm M43, 265 -> about 220 m), computed.
- Every value: BALANCE.md section 0x. Undo tag howdirect-20261128.

## Rocket artillery at one third of the real muzzle velocity (2026-11-28, loose tree only, not run in the game)
- Owner: "the rocket artillery feels really fast" and "Okay set them to 1/3 for the rocket artillery". Now in line with the barrage mode of the field guns (0.33 x real muzzle velocity).
- 19 rocket launcher files: `speed` 0.33 x the real muzzle velocity (47.85 to 117.15 m/s, was 145 to 355); `gravity` multiplied by 0.33 squared, so range, launch angle and the top of the arc stay and the flight takes about 3 times as long (Katyusha at 330 m: 1.18 -> 3.58 s, computed).
- Rules: group `rocket` `speed_scale` 1 -> 0.33; `scale_rocket` regenerated. AT launchers not changed.
- Every value: BALANCE.md section 0w. Undo tag rocketthird-20261128.

## Cannons hold a fixed traverse arc (2026-11-28, loose tree only, not run in the game)
- Rule (owner): no cannon turns in place on its own; each holds a fixed arc, set up like its related guns.
- 20 defs changed, traverse only: 21 cm Moerser 18 and 17 cm Kanone 18 (+-10 deg), 25-pdr and veteran (+-10 deg), Land Mattress (+-30 deg), Nebelwerfer 42 and sWG 41 (+-27 deg), Type 4 20 cm and elite (+-30 deg), Brixia 45 mm mortar (+-25 deg, every mode); carriage locked, own turret arc kept: Nebelwerfer 41 (2 defs), Raketenwerfer 43, Solothurn, 37 mm Bofors AT; carriage locked, mount keeps 360 deg or its model arc: 40 mm Bofors, 3.7 cm Flak 36, Breda 35, 2 cm Flak 38 on wheels, Type 98/2.
- Moerser, 17 cm and Land Mattress also got `{Rotate}` on the place `gun`, so the crew re-lays past the arc by itself as on the related guns.
- Still turning in place in single player and coop: 76 cannons whose lock is multiplayer only, as in the stock game. Owner decision 2026-11-28: the lock stays multiplayer only.
- Table in BALANCE.md (0v); survey and engine reading in notes/robz-cannon-traverse.md. Undo tag cannonarc-20261128.
- Second pass, same day (undo tag cannonarc2-20261128): owner "Make the model changes required. Light mortars can rotate 360." Seven models got a new vertical bone `traverse` above the carriage, so the carriage stays still in multiplayer and only the gun or launch frame turns: 21 cm Moerser 18 and 17 cm Kanone 18 (+-10 deg), 7.5 cm leIG 18 (+-12), Type 41 mountain gun (+-15), 76 mm M1909 (+-12, had no traverse before), Land Mattress (+-30), Nebelwerfer 42 (+-27), sWG 41 (+-27). Six animations re-based so their motion is unchanged; no mesh edited.
- Brixia 45 mm mortar: the +-25 deg lock of the first pass was taken out again (360 deg).
- Not changed: Skoda 75 mm Gebirgskanone (needs a mesh split) and Type 4 20 cm (needs two animations rebuilt); both keep their arc on the whole carriage. Open owner call: sWG 41, the real frame had no traverse.

## Hero cards: named after their titles, price lines above the squad heroes (2026-11-28, loose tree only, not run in the game)
- Rename: 161 of 171 hero cards are now `<title>_hero(<side>)`, e.g. `hero_tiger_ace(ger_ss)` -> `tiger_ace_hero(ger_ss)`, `hero1(usa)` -> `paradropped_m8_howitzer_hero(usa)`. The 31 Banzai cards share one title: `banzai_hero(jap)`, `banzai_2_hero(jap)` to `banzai_31_hero(jap)`. 10 cards named after an entity model are left.
- With the names: the text keys in `localization/desc/mod/hero` and `localization/info/mod/hero`, 591 picture files (moved, none copied), the Banzai pattern in `price_model.inc`, card names in comments. No value of a card changed. Undo tag heronames-20261128.
- Price lines: 84 `;{price {rule hero_squad} ...}` comment lines above the squad-based hero cards in the vehicles files (member sum from the breed prices; the cost stays in special points and is not compared). 19 lines carry a note on what is missing: breeds without a file, a breed without a price, vehicles outside the sum, member slots with count 0. Comments only. Undo tag heroprice-20261128.
- Full lists: notes/robz-hero-names.md.

## Buy card pictures: renamed cards find their picture again (2026-11-28, loose tree only, not run in the game by the tools)
- Fault: the cards renamed to `<name>(<side>)` (and `hero_...`) asked for a picture under the new name; the pictures were still under the old names, so 138 cards showed the stub picture. Seen by the owner in the SS hero menu.
- Fix: 582 picture files added to `interface/scene/unit_icon/` under the new card names for 147 cards (390 files copied inside the mod, 192 from the stock game). Old files kept. No card value changed.
- 9 of the 147 showed the stub before the rename too: a picture made for them sat under a name the card never used.
- 13 cards still have no picture; they had none before either. Full lists: notes/robz-card-pictures.md.
- Undo tag cardicons-20261128.

## 17 cm Kanone and 21 cm Moerser: barrel tube in line with the shot (2026-11-28, not run in the game)
- `entity/-vehicle/cannon/morser18/morser.mdl`: the `gun` bone held a yaw of 0.066 deg that its child bones undid, so the front tube pointed 0.87 m to the side of the shot line at 760 m. The bone is square now; the shot line and the volumes did not move. `recoil.anm` and `gun_r.anm` re-keyed to match. BALANCE.md section 0u.
- Undo tag gunline-20261128.

## Howitzer presets: the fixed upward tilt of every shot removed (2026-11-28, not run in the game)
- `set/stuff/gun/.presets`: `SpreadYadjust` 0.5 -> 0 in the five `range_*_howitzer` presets (38 weapons). The key tilted every shot up by 0.5 degrees on top of the aim solution, so shells landed long (17 cm Kanone: about 6 m at 760 m, about 10 m at 380 m). BALANCE.md section 0t.
- The random spread is unchanged.
- Undo tag spreadtilt-20261128.

## Rockets and launchers at their real muzzle velocity, three weapon fixes, PIAT arc (2026-11-28, not run in the game)
- Owner order: fix the three off weapons, drop the unused, give rockets their real muzzle velocity and adjust gravity to keep the scale, lower the PIAT arc by half the difference to the bazooka. Every value: BALANCE.md section 0r.
- 19 rocket launcher files: `speed` is the real muzzle velocity (145 to 355 m/s, was 100, 60 or 200); `gravity` multiplied by (new speed / old speed) squared, so range, launch angle and the top of the arc stay and only the flight time gets shorter. calliope and nebel were first put on the group gravity 3.
- 5 anti-tank launcher files the same way: bazooka 105 -> 81 (bazooka_m9 and doublebazooka follow), Panzerschreck 130 -> 110, Raketenwerfer 43 130 -> 140, Type 4 120 -> 160, Faustpatrone 30 -> 28.
- PIAT: new file `set/stuff/bazooka/piatrocket.weapon` (the mod had none, the stock file was used): gravity 2.5 -> 1.5246, launch angle at 75 m 9.29 -> 5.60 degrees.
- Zrinyi II gun `105mm_40_43m`: range 220 240 -> 190 190, speed 835 -> 448, damage values of the StuH 42 in place of those of the 10.5 cm K 18.
- Dropped: `nebel2.weapon`, `nebel3.weapon` (no unit fires them; undo tag unused-20261128).
- Rules: group `rocket` in `range_scale.rules.inc` now reads speed = real muzzle velocity, gravity = the arc of speed 100 with gravity 3 (`scale_rocket` takes the real range and the velocity). Tool: tools/rangescale, gravity mode `arc`.
- Undo tag rocketmv-20261128.

## Weapon scales by class, scale groups and scale macros (2026-11-28, not run in the game)
- Every weapon file (635, now 633) was put in a class and compared with real data: notes/robz-weapon-scales.md (13 groups, how each sets its range, speed and gravity, and every exception with its reason), data in notes/robz-weapon-scales-real.tsv.
- The groups are now a file in the mod that anyone can edit: `resource/properties/robz/range_scale.rules.inc` (no game exe reads it). Tool: tools/rangescale (`groups`, `calc`, `check`, `set`, `apply`, `doc`, `undo`), also as a card in the ARSENAL GUI and as MCP tools.
- New macros in `resource/properties/robz/range_scale.inc` (generated from the rules, included by the gun and reactive `.presets`): `("scale_barrage" real_m(13290) mps(680))` gives range, speed and the gravity that reaches the range at 45 degrees; `scale_howitzer`, `scale_infantry_gun`, `scale_mortar_heavy`, `scale_rocket` take the real max range.
- No weapon value changed, so BALANCE.md has no new entry. No weapon file calls the new macros yet. MACROS.md was made again.
- Two barrage files that no unit used were dropped from the mod (owner: drop the unused): `set/stuff/gun/90mm_m90_53_2` and `set/stuff/gun/155mm_long`. Undo tag unused-20261128.
- README.md (the Workshop page text) has a new block "Range scales": artillery 1/30 of the real max range at 45 degrees, tank and anti-tank guns about 1/8 of the real effective direct fire range, mortars about 1/10, rockets about 1/15, small arms and launchers by class.
- Four weapons are off their group rule and not changed yet (raketenwerfer43, 105mm_40_43m, calliope, nebel); proposed fixes are in notes/robz-weapon-scales.md.
- Undo tag rangescale-20261128 (the two `.presets` lines are marked `RANGESCALE`).
- Wording (owner, 2026-11-28): outside artillery a game range stands for the effective range against the weapon's typical target, not its maximum range. The group titles in `range_scale.rules.inc`, the Range scales block of README.md and notes/robz-weapon-scales.md say this now. No weapon value changed.
- Real data read from sources for 105mm_40_43m (448 m/s, 10.4 km; the file carries the values of the 10.5 cm K 18), calliope (M8 rocket, 3.7 to 4.2 km, 270 m/s) and nebel (28/32 cm rocket, 1.9 to 2.2 km, 145 m/s): notes/robz-weapon-scales.md, section State. The fixes are proposed there, not applied.

## Launch below 45 degrees for the units that hit the sky box (2026-11-28, not run in the game)
- Owner decision: "launch angle below 45 degrees only for sky box hitting units". The engine removes a shell above 204.8 m of world height, and gravity cannot lower an arc launched at 45 degrees (its top is a quarter of the range).
- Cause of the lost shells: near a 45 degree launch part of the spread rolls leave at 54 to 55 degrees and top out about 30% higher than the aimed arc. 20 howitzer places lost shells on the worst roll with the gun on ground up to 40 m (8 of them on ground at height 0).
- Howitzers: 18 weapon files in `set/stuff/gun` got a larger default aim range (`{range A R}`, max range unchanged), from the Long Tom (760 -> 1040) down to the 155 mm M114 (500 -> 565). The engine then fires the far shots at 32 to 40 degrees instead of 45. Per-ammo lines keep the old aim range for range marks, AI and damage falloff.
- Direct barrage guns: 128mm_pak44_2 gravity 8 -> 9.51 (max range at 31.13 degrees), 75mm_type90_2 gravity 10 -> 10.25 (max range at 43.39 degrees). This is the largest launch angle that keeps the worst roll under the ceiling.
- After the change the rescan finds no place that loses a shell. Five maps have ground above 40 m and are not covered.
- Every changed line is marked `SKYFIX`; revert list: notes/robz-skyfix-revert.md; values: BALANCE.md topic 0s; undo tag skyfix-20261128.

## Gravity of the direct barrage guns (2026-11-28, not run in the game)
- Owner ruling: a gun reaches its max range at 45 degrees, max ranges do not increase, only gravity is adjusted.
- 19 direct barrage weapons (`gun1_2`) got a fitted gravity, one marked line per file (`GRAVFIT`): for example ZiS-3 10 -> 11.66, Sherman 75 mm 6 -> 6.99, 88 mm Flak 12 -> 15.23, su122 8 -> 7.54. Range and launch speed are unchanged. Values: BALANCE.md topic 0g; revert list: notes/robz-gravfit-revert.md; undo tag gravfit-20261128.
- Two more guns would go over the shell ceiling at 45 degrees and were fitted below it (entry above).

## Gun aim chain audit and vehicle quirks (2026-11-28, audit only, not run in the game)
- Every weapon place on the vehicles, cannons, MG tripods and mortars (1196 places of 562 defs) was measured against the Panther G: aim bone, joints, tilt, limits, range. List: notes/robz-gunaxis.md, tables notes/robz-gunaxis.tsv, notes/robz-gunaxis-arty.tsv and notes/robz-vehicle-quirks.tsv.
- Owner rule (2026-11-28): max range is the scaled range at a 45 degree launch, reached by gun elevation plus tilt of the whole unit; short elevation limits are historical and by design. Against that rule: 41 places, mostly the `gun1_2` barrage guns, have a range of 71 to 92% of their 45 degree range (su122: 106%); 39 arc places and 15 flame throwers need tilt or cannot reach their range on level ground (by design for the guns).
- Shell ceiling: the engine removes a shell above 204.8 m of world height. The aimed arcs of the Long Tom (760 and 790 m) and the 17 cm Kanone (760 m) topped out 5 to 13 m under it on ground at height 0; with spread they went over it (entries above).
- Also found: all four gun patterns use an aiming tolerance of 0.1 degrees (the game uses 2); 63 places have a tilted aim chain the game does not have; 12 MG places name a foresight bone the model lacks; 15 places take their foresight from another weapon. The 17 cm Kanone shares its model with the 21 cm; three small things are out of line on it (a 0.066 degree yaw between barrel and shot line = 0.87 m at 760 m, a fixed 0.5 degree upward spread tilt on all howitzer presets, and a recoil animation that moves the cradle off the bore). They show only as drift at long range. Not fixed.
- Barrage guns against real data: range and muzzle velocity mostly are the real ones at a scale of 1/30; what is off for the direct barrage guns is gravity (range reached at 25 to 30 degrees, not 45). A few ranges and velocities differ. Per case: note, Finding 5, and notes/robz-barrage-real.tsv. Gravity was fitted (entry above); the ranges and velocities were not changed.
- Shots more than 2 degrees off the aim: causes are in the note, Finding 6.
- The gravity fit and the lower launch for the sky box units were applied (entries above). Other choices are in the note.

## Owner rulings of 2026-11-28: prices, veteran rifles, sequences, year folders (not committed, not run in the game)
- Price model: Panzerfaust add-on prices quartered; StG 44 family in carbines high; MG 42 in MG high; FG 42 in a new high auto rifle tier (owner confirmed); 7 new veteran rifles and the 1940-43 officers added. The model file is read by no game exe.
- Card rules in the model: scalings per card (ger2 elite Jaeger and elite Fallschirmjaeger 0.8, mechanized Gebirgsjaeger 0.9 with the Sd.Kfz. 250 add-on at the 251 price, Soviet partisans 0.88, sappers 1.2), buy sequences as percent of buy 1, one-man multipliers unchanged.
- New macros card_price / card_price_bare (units/_macros.inc): a card's pricing inputs inside (mod "price" ...), for the GUI and a later engine function. Three sample lines (elites_para, storm_mech_ost, smgsv4). No gameplay change intended; both exes must skip them [T].
- Veteran rifles: every bolt-action main weapon on a breed that starts at rank 2, 3 or 5, or has rifle skill 6 or higher, is the veteran rifle (17 + 48 breeds). 7 new veteran rifles. Each veteran rifle has one bolt class. svt40_s_vet made faster than its base.
- SS: the 7 breeds that had a free rank 1 (table ss, start 1) moved to the standard or elite table; higher start ranks kept.
- Infantry buy sequences: all 7 are now 5 buys of buy 1's squad, discount averaged over the 5. 9 new cards. The Type 89 discharger section is a stand-alone card. Texts and bot lists updated.
- 1940-43 officer cards cost 0 (were 200).
- soldiers.set: 21 duplicate price rows removed (first of each pair); prices unchanged.
- Year folders pilot: mp/ger/grenadier_stg_43 moved to mp/ger/43/; mp/ger/jager_rifle copied into mp/ger/42/ and mp/ger/43/ from a shared body. The full move is planned, not applied.
- Every value is in BALANCE.md, topic 0.

## Veteran and elite vehicles and cannons (2026-11-19)
- 16 veteran and elite tanks and cannons now follow the owner's rules: faster reload, start and turn, better gears, turret speeds.
- 13 gun files changed and 3 new vet / elite guns were added.
- Elite cannons have their own, harder-to-see vision terms and turn macros.

## Sniper rifles (2026-11-19)
- mosin_s bolt cycle 2.8 s -> 1.4 s.
- m1903a4_vet is now built on the real Springfield instead of a generic pattern (it had the Mosin model and no sound).

## Price model, small shovels and the 60 mm call-in (2026-11-19)
- A price model file and price comment lines were added for the price calculator. The game does not read the model file.
- Owner rules in the model: throwable CP a fifth of before, small shovel free, Panzerfaust charged by the chance of carrying it, Panzerfaust 100 in the high tier, fg42_sc an auto rifle, m3_carbine a special carbine. The 60 mm call-in keeps CP 5 (the earlier change to 2 is withdrawn).
- Every priced breed now carries exactly one small shovel: 800 breeds got one, and two Sturmgrenadier breeds that listed it twice now carry one. The shovel is free, so no price changed.
- One real price change: the 60 mm mortar call-in radioman (usa_devil_brigade_radio) now costs 20 MP instead of 75, as on the owner's sheet.
- Hero (SP) cards no longer get a computed MP comment line.

## Soldier breeds (2026-11-18 / 2026-11-19)
- All MP breeds (about 1200) were remapped to the owner's rules: skills, health and stamina by role and level, crew ladders, charge troops, leaders and assistants.
- 1159 breeds changed values. A second pass levelled squads, moved tank gun skill to crews, set stamina regeneration and split the Kaukopartio flamer.
- Kit bugs were fixed: wrong pistol ammo, wrong rifle on a Japanese MG assistant, odd ammo counts.
- Grenade items now use one naming form ("grenade X").

## Bug fixes in cards, vehicles and props (2026-11-17 / 2026-11-18)
- Squad cards: broken members removed, wrong breed names fixed, Japanese 1944-45 rifle squads use the Type 99 MG team.
- Price rows: two breeds that had no price got one; bogus rows removed.
- Vehicles: Fiat 35 trucks and crate8 supply boxes now resupply; wrong MG ammo and grenade names in some vehicle boxes fixed; Nimrod driver boarding fixed.
- 23 jungle and palm trees got their missing include back.
- Game presets: the super_persh unit limit now uses the right separator.
- SDK auto fixes changed the ricochet tables of ground, ice and water and the environment of three maps.

## Cleanup and file structure (2026-11-17 to 2026-11-19, no value change)
- Text files were reformatted and repeated blocks moved into shared macros (breeds, kits, guns, volumes, squad cards).
- Vet and elite guns now inherit from their base gun with `{from}`.
- Squad cards got unique names with the side in brackets; the bot scripts follow the new names.
- Each step was checked against a full macro expansion: no value changed.

## Localization (2026-11-16 to 2026-11-18)
- README added. Localization files split into smaller files and many texts fixed.
- Some card titles fixed, for example "Guards Bazooka team".

## Open
- Gravity fit and lower launch for the sky box units: not run in the game; to check, fire a ZiS-3 barrage at max range from a slope, and a Long Tom at max range from high ground while watching for lost shells. Open owner points for the guns: the few ranges and velocities off the real values, the three 17 cm fixes, ground height to design for (40 m used).
- Nothing of 2026-11-28 has been loaded in the game: starting the game from the tools was switched off. Open owner points: percent-list rule for sequences, 1940-43 officer cooldown and CP, type89_section cost, knee mortar first buy 40 against model 20, em3_vet priced below em3, split of shared card files per year.
- Nothing is verified in the game yet.
- Some effects are not determined (ricochet tables, map look, unit limit, two old prices, bolt tags). See BALANCE.md, "Not determined".
- One paratrooper breed (usa_elite_101st_para4) has a full kit, so its new shovel may be dropped in the game; this needs a test.
- The 60 mm call-in radioman still has CP 2 in the game, while the model says 5.
