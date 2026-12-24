# RobZ Realism: rocket launchers and rocket filler groups (job gunrocket, parts 2 and 3)

Written 2026-12-05. Loose tree `robz realism mod 1.31.0` only. Nothing here has run in the game: every result is
[T]. Tags: [G] Gates of Hell file, [M] mod or measured file, [H] historical source, [W] web reference,
[E] estimate, [I] inferred, [V] read in a file or the engine source, [T] needs a game run.
Open items N-241 (part 2) and N-242 (part 3); BALANCE.md 0zzzzzl and 0zzzzzm.
Strength, reload and price of the launchers against each other: notes/robz-rocket-launcher-strength.md.

Owner 2026-12-05, word for word:

    part 2: "Rocket tube thicknesses should be adjusted and be easy to break. If hit by high energy very close its
            ammo should cook off if loaded"
    part 3: "rockets should be counted in their correct filler groups"

## 1. Part 2: what the scripts can read

| need                    | what the engine gives                                | used                              |
|-------------------------|------------------------------------------------------|-----------------------------------|
| loaded or not           | none: no ammo count condition; explosive_amount sums | tags: spawn = loaded; first shot  |
|                         | inventory items only, rockets in a weapon are not    | sets rl_fired (empty); the reload |
|                         | counted (eIA_GameEntity.cpp GetExplosiveAmount) [V]  | clock clears it (below)           |
| high energy, very close | blast min_energy on a tube volume; direct bullet_hit | blast E 4 on a tube, or a direct  |
|                         | with the stuff words of the round [V]                | hit of round class 2 and up       |
| rockets aboard          | def tags only                                        | robz_rln_<n> per def (cap 24)     |

Reload clock: rl_fired is taken off robz_rlt_<s> + 5 s after the last shot (s = rechargeTime of the weapon), only
if any explosive is still aboard (explosive_amount 0, strict greater [V eIA_If.cpp:1154]). Limits [I]: a partial
salvo counts as empty; the error window is the salvo length; a reload from a supply truck after the clock ran out
empty is missed until the next shot; for the Calliope the reserve test counts the tank shells.

## 2. Part 2: rules (all in robz_rocket_launchers.inc, one labelled header) [E]

| what                | value                                   | note                                           |
|---------------------|-----------------------------------------|------------------------------------------------|
| break               | any bullet_hit on a tube volume, or a   | component "gun" (Calliope "guns") broken,      |
|                     | blast over 0.0002 on it                 | weapons off; repair turns them back on         |
| cook-off, direct    | round class 2 and up (50 mm class and   | class ladder of robz_gun_bighit.inc            |
|                     | up, HEAT cumulative_small and up)       |                                                |
| cook-off, blast     | min_energy 4 on a tube volume           | the line the nebelwerfer block already uses    |
| chance              | 1.0 when loaded and armed               |                                                |
| events              | one per loaded rocket, at most 24,      | each event: 0.5 motor flare (fire), else 0.6   |
|                     | 0.3 s apart (+-0.15)                    | own warhead blast row (robz_ck_blast_s, no new |
|                     |                                         | figure), else burn: kind r odds of cook-off    |
| after the cook-off  | launcher component destroyed at 7.5 s   | Calliope: the old tear_guns (rack torn off)    |
| Calliope armour     | break_armor of the rack now breaks it   | was tear_guns (rack torn off for good)         |

Change 2026-12-06 (job launcherfix, owner N-511: "yes but it should require penetration of the ammo if it's
loaded as the cutoff for the no explosion cook off"): the direct-hit cook-off also needs the round to pierce the
tube volume ({on pierce}, was {on bullet_hit}); HE (fg) direct hits only break. Blast line unchanged (N-513).
Round 2 2026-12-06 (owner N-513 "yes"): ANY round that pierces the tube cooks a loaded launcher off (class test
commented out), and the blast cook-off line (E over 4) is off; a blast only breaks. BALANCE 0zzzzzzzL.
Consequence [I from the tables, T game]: 7.92 / 7.62 / .303 rifle and MG ball pierce 6.1 mm close in, 4.6 at real
300 m, 3 at 690 m, 0 past game 165 (rifle.pattern, mgun.pattern); AP rounds 12-13.6 mm. So ball pierces the 2 mm
rails (BM-13, BM-8-48, BM-31, Calliope tubes) and 2.5 mm (BM-8-24) at every range it reaches, the 3 mm tubes
(Nebelwerfer 41) out to about real 690 m, the 5 mm crates and tubes (28/32 cm Nebelwerfer, SdKfz 251 Stuka, swg41,
zgkw303f) out to about real 200 m; AP pierces all of them. A square hit is the best case; a slanted hit needs more.
Most SMG and pistol rounds (1.9 mm and less) do not pierce 2 mm. So one rifle or MG round on the rack can now set
off every loaded rocket launcher that carries robz_rlck; Land Mattress and Type 4 (robz_rl_nock) still only break.

No explosion from contact. Nothing here throws a turret or starts a fuel fire. A carrier vehicle follows its own
rules (Calliope tank, Katusha truck); the launcher is only its rack.

## 3. Part 2: launchers, tube walls and tags

| def                     | tube wall old -> new       | source                                    | rlt | rln | armed |
|-------------------------|----------------------------|-------------------------------------------|-----|-----|-------|
| m4a3c (Calliope)        | 26 -> 2                    | [E] 110.4 note: plastic, light alloy or   | 400 | 24  | yes   |
|                         |                            | thin steel tube; the 26 was the 75 mm     |     |     |       |
|                         |                            | barrel wall taken by mistake              |     |     |       |
| nebelwerfer41, _2       | 6 -> 3                     | [E] thin rolled steel tubes; 6 was the    | 180 | 6   | item  |
|                         |                            | GoH figure taken raw                      |     |     |       |
| nebelwerfer42           | 6 -> 3                     | [E] as above                              | 250 | 6   | item  |
| sdkfz4 (Maultier)       | 8 -> 3                     | [E] ten thin sheet steel tubes            | 240 | 10  | yes   |
| np_sdkfz251_1w btr, car | 15 -> 5 (gun01..gun32)     | [E] rocket in its packing crate on the    | 250 | 6   | yes   |
|                         |                            | frame, wood or light steel                |     |     |       |
| sdkfz251_1_stuka        | 15 -> 5 (gun1..gun6)       | [E] as above                              | 210 | 6   | yes   |
| swg41                   | class area 7 -> own area 5 | [E] crates on the frame; placed before    | 250 | 6   | item  |
|                         |                            | armor_light (first area wins)             |     |     |       |
| land_mattress           | 6 -> 2                     | [E] thin sheet steel tubes; 6 was GoH raw | 330 | 24  | no    |
| 44m_buzoganyveto        | class area 7 -> own area 2 | [E] rails and tubes                       | 20  | 2   | item  |
| bm13, bm8-48, np_bm31   | kept 2                     | [G] rails, already thin                   | 300 | 16  | yes   |
|                         |                            |                                           | 290 | 24  | yes   |
|                         |                            |                                           | 300 | 12  | yes   |
| bm_8_24                 | kept 2.5                   | [G]                                       | 190 | 24  | yes   |
| zgkw303f                | kept 5                     | [M] measured                              | 300 | 24  | yes   |
| type4_200mm, _elite     | kept 5                     | [G]                                       | 75  | 1   | no    |
|                         |                            |                                           | 45  | 1   | no    |

armed: yes = the def already had its robz_cki_s_ item tag; item = robz_cki_s_ tag added with the launcher tags;
no = no item blast row exists for its rocket (lm_ammo, 20cm_rocket): tag robz_rl_nock, it only breaks.
bm13 and np_bm31: the rail volume was {able {bullet 0}} (could not be hit); now it can. bm13, np_bm31 and
44m_buzoganyveto got a launcher component {component "gun" {RepairTime 20}} [E] (they had none).
2026-12-24 (N-925): m4a3c (Calliope) got its rack part {component "guns" {RepairTime 20}} [E]; without it the rack could not break.
Not covered (no own tube volume): toldi1_rocket, m4a4_tulip, m4a4_firefly_tulip, staghound_e1. Out of scope:
Sturmtiger, Ha-To (guns, not launchers).
Correction 2026-12-05 (job answers193), owner: "I thought we already established that it is supposed to the the
nebel 28/32?": nebelwerfer42 wall 3 -> 5 [E]. The 28/32 cm Wurfkoerper fire from their packing crates on the
frame, as on swg41 and the Wurfrahmen 40 (5); the 3 was set as thin tubes of a tube launcher. Still breaks on any
hit. Its crash / wear class g1 comes from the 21 cm weight (550 kg), the def mass is 1130 kg: question in N-242.

## 4. Part 3: rockets in their filler groups

What the group tag drives [V]: it is not a blast figure. It drives the direct-hit wear figure of the safety rungs
(safety_rungs.inc class filler masses: shell_maximum 5.9 kg, shell_verybig 3.6, shell_big 1.73, size_small 0.76,
size_minimum 0.11), the tank bullet_hit rows of tank.inc (verybig and maximum rows), the shield cut for shell_big,
the spall class, the stand tear of robz_tear.inc, the pierce safety, the hit sounds, the Karl big hit, the part 1
round class and the part 2 cook-off line. Blast rows, blast sizes and the slope table are unchanged.

Lines, the midpoints between the class masses (same as the shells): size_small below 1.25 kg, shell_big 1.25 to
2.67, shell_verybig 2.67 to 4.75, shell_maximum over 4.75.

| rocket file                 | rocket                   | filler kg         | group before    | group now      |
|-----------------------------|--------------------------|-------------------|-----------------|----------------|
| katusha.ammo                | M-13 132 mm              | 4.9 [G][M]        | shell_verybig   | shell_maximum  |
| calliope.ammo               | M8 4.5 in                | 2.31 [G][M]       | shell_verybig   | shell_big      |
| lm_ammo.ammo                | Land Mattress 3 in       | 3.18 [M][W]       | none            | shell_verybig  |
| tulip.ammo                  | RP-3 60 lb head          | 5.45 [M]-6.35 [W] | shell_verybig   | shell_maximum  |
| nebel41.fg.ammo             | 15 cm Wgr 41             | 2.5 [G][M]        | shell_maximum   | shell_big      |
| panzerwerfer42.ammo         | 15 cm Wgr 41 (orphan)    | 2.5 [G][M]        | shell_maximum   | shell_big      |
| bm8.ammo                    | M-8 82 mm                | 0.64              | size_small      | kept           |
| 8cm_wurfgranate.fg.ammo     | 8 cm Wurfgranate         | 0.6               | size_small      | kept           |
| nebel42.ammo                | 21 cm Wgr 42             | 10.17             | shell_maximum   | kept           |
| nebel.fg.ammo               | 28/32 cm Wurfkoerper     | 50                | shell_maximum   | kept           |
| m31.ammo                    | M-31 300 mm              | 28.9              | shell_maximum   | kept           |
| 20cm_rocket.ammo            | Type 4 20 cm             | 16.2-16.5         | shell_maximum   | kept           |
| 30cm_rocket.ammo            | 30 cm                    | over 4.75         | shell_maximum   | kept           |
| sturmtiger.ammo             | 38 cm                    | 125               | shell_maximum   | kept           |
| goliath.ammo                | charge                   | over 4.75         | shell_maximum   | kept           |
| buzoganyveto215             | 21.5 cm HEAT             | HEAT              | heat_big        | kept           |
| nebel.incendiary, *.sm      | incendiary, smoke        | no HE             | none            | kept           |

Aircraft RP-3 is a script blastwave with no stuff (explosive.inc rp3_rocket_dropping): no group to set.
Finding: nebelwerfer42 (21 cm) fires "ammo nebel" (the 28 cm round), not nebel42. Not changed; question in N-242.
NOT A FAULT, owner 2026-12-05: "I thought we already established that it is supposed to the the nebel 28/32?".
The unit nebelwerfer42 is the 28/32 cm Nebelwerfer 41 since 2026-11-29 (owner: "Nebelwerfer 42 is actually the
28/32 so change it and its name and local as such."; BALANCE.md 0zg; CHANGES.md "Nebelwerfer 41 (28/32 cm) and
Ha-To muzzle blast"): "ammo nebel" is its right round, the nebel42 switch is withdrawn. Do not raise it again.
Checked for the 28/32 cm weapon: nebel.fg shell_maximum (28 cm Wurfkoerper Spreng, about 50 kg) fits;
nebel.incendiary (32 cm Flamm) no group fits; item row robz_cki_s_nebel_fg and 6 rockets fit.

Effects followed:
- Karl (robz_karl.inc): the big hit keyed on the word "bomb" (set on M-13, Wgr 41 of panzerwerfer42, 20 and 30 cm,
  Sturmtiger, Goliath, whatever the filler). Now the filler group: direct hit shell_maximum only (the bomb line
  is a comment); the blast line (E over 10) keys on shell_maximum. The M-13 stays a Karl big hit (4.9 kg); the
  15 cm Wgr 41 is no longer one. Line 193 (size_he catch-all on "bomb") is harmless and kept.
- Wear pools: direct-hit wear figure of the M-13 and RP-3 3.6 -> 5.9 kg class, M8 3.6 -> 1.73, Wgr 41 5.9 -> 1.73,
  Land Mattress none -> 3.6. Blast wear by energy is unchanged.
- Part 1 round class: M-13 and RP-3 class 6, Land Mattress 5, M8 and Wgr 41 class 4.
- Part 2 cook-off line: all rockets above are class 2 or more, so any rocket direct hit on a loaded launcher cooks
  it off; M-8 and 8 cm (size_small, class 3) too.

## 5. Alerts

| alert                    | where                                      | means                                      |
|--------------------------|--------------------------------------------|--------------------------------------------|
| robz_rl_no_component     | robz_rl_break_gun / _guns, final else      | a tube was hit but the def has no launcher |
|                          |                                            | component: it cannot break                 |
| robz_rl_clock_missing    | robz_rl_fired, final else                  | a launcher fired without a robz_rlt_ row:  |
|                          |                                            | it stays counted empty                     |
| robz_rl_count_missing    | robz_rl_count, final else                  | cook-off without a robz_rln_ row: no event |
| robz_rl_cook_unarmed     | robz_rl_cook_try, final else               | a loaded launcher took a cook-off hit with |
|                          |                                            | neither robz_rlck nor robz_rl_nock         |

The cook-off events also reach robz_ck_item_row_missing of robz_cookoff_gen.inc if an item tag has no row.

## 6. Game checks [T]

1. Katusha (bm13), loaded: fire one rifle bullet at the rails: launcher broken, repair turns it back on.
2. Katusha, loaded: 50 mm or larger direct hit on the rails, or a 105 mm HE burst next to them: 16 events over
   about 5 s (flare, blast or burn), launcher destroyed at 7.5 s; the truck follows its own rules.
3. Katusha after a full salvo (empty): the same hit only breaks it. About 305 s later it counts as loaded again.
4. Nebelwerfer 41 towed, loaded, 75 mm HE direct hit on the tubes: 6 events; the old body cook-off line still
   works on the carriage.
5. Calliope: hit the rack with an HMG: rack broken (repairable), not torn off. Cook-off: rack torn off after the
   events; the tank itself keeps its normal fire and ammunition rules.
6. Land Mattress or Type 4: heavy hit only breaks the launcher, no alert.
7. game.log: no robz_rl_clock_missing, robz_rl_count_missing, robz_rl_no_component.
8. Part 3: M-13 on a Karl: big hit (wreck); 15 cm Wgr 41 on a Karl: no big hit, wear only.

## 7. 2026-12-17: hits add up, "Launcher damaged", crate launchers out (job launcherbreak, N-838)

Owner 2026-12-17, word for word: "Rocket launchers rails should be more resistant to bullets and shrapnel in terms
of total damage needed to shift. It should also say launcher damaged. It also needs to give the right damaged
components. Things that do not have rials or tubes like the stuka should never suffer this since each ammo is
cased." ("shift" read as "break".) BALANCE.md 0zzzzzzzzX. Not run in the game [T]. Section 2's "break on any
hit" and the game check 1 above are replaced by this (kept as history).

Tally: every direct hit and every blast layer on a tube adds points; 24 points break the launcher (table "tally" in
the header of robz_rocket_launchers.inc [E]). A round of class 2 and up, or a blast layer over E 2, still breaks it
at once. The tally is tags rl_d1..rl_d23 on the vehicle (one at a time), cleared on the break, on a repair of the
launcher part and on the wreck. A broken or destroyed launcher counts nothing, so the tags stop at rl_d23.
Own fire: the launch gives no hit on the launcher [V eBullet.cpp:731] and no blast (no muzzle blast props on these
defs [V]); a sourceless blast within 3 s of a shot is not counted.
Engine break [V]: a round that pierces a 2-5 mm tube (or a blast over its durability) breaks the part in the engine
(eBullet.cpp:1002-1009, edamageblastwave.cpp:357-363). {on break} mends that at once (component repair), so only the
tally breaks it. Side effect: a break of the launcher part from another rule (robz_frag.inc fittings roll,
cannon.inc AT rifle and class 1 rows on gun parts) is mended too and counted only by the tally [I].
Review fix (2026-12-17), replaces the side effect above: only the engine's own armour break is mended. The engine
calls {on break_armor} (part still working; break_armor_again if not) right before its SetDamage of the part, in the
same call [V eBullet.cpp:1002-1008, edamageblastwave.cpp:358-363, eGameEntityArmor.cpp:488-501]. {on break_armor}
of both blocks (inherit, after every lower handler) tags rl_eng when the hit volume is on the launcher part and the
part still works, for robz_rl_on and robz_rl_cased; {on break} mends only with rl_eng, the engine's sender ("pierce"
or "blast", copied into the break command [V eActorComponent.cpp:171-175]) and no rl_own, and always takes rl_eng
off; a delay takes it off 0.1 s later when no break follows (a round stopped by bullet_detonate [V
eBullet.cpp:1003]). Breaks from cannon.inc (AT rifle, near burst, near miss, red-to-black), tank/
general_scripts_defines.inc (bm_8_24, sdkfz4) and robz_crash.inc stand, with their messages. {on break} and
{on repair} are overload: the mend runs no lower handler (tank.inc robz_elev_jam, vehicle.inc gun_brake and
update_gun), every other break and repair runs them first ({inherited}) [V eInteractionEntityInfo.cpp:155-168,
eInteractionInfo.cpp:91-108]. A near-miss mend (nm_mend, robz_nearmiss_cap.inc) keeps the tally. Crate launchers
(robz_rl_cased) get the same mend: an engine armour break of their rack is undone; other rules' breaks of their part
gun stay, as on any gun. ptr20 rounds (the ptr_fg rounds, "fg ptr20") count 8 like ptr. Known gap: a muzzle_maximum
gun of another unit firing within 4 m adds blast points (sourceless blastwave, no instigator on the blast command:
no script test) [V eIA_GameEntity.cpp:335-346].

Message: component/launcher_broken, "Launcher damaged" (localization/dlg_ingame/mod/component.inc; the mod has one
language). It is shown after the engine's own part line and overwrites it (same entity and part within 1 s [V]).

Right components (places and parts per def; the "who" table in the header): every def in the rule has its launcher
on place gun and part gun, except the Calliope (place gun2, part guns). The break now switches off only that place;
was gun, gun2 and gun3 everywhere (a no-op on places a def does not have). MGs (mgun, mgun1, mgun2) and the
Calliope's 75 mm (gun) were never touched and still are not.

Out of the rule (def tag robz_rl_cased in place of robz_rl_on; robz_rlt_, robz_rln_, robz_rlck kept):

| def                                   | why out                                                        |
|---------------------------------------|----------------------------------------------------------------|
| btr/sdkfz251_1_stuka                  | Wurfrahmen 40: 28/32 cm Wurfkoerper fired from their own       |
|                                       | packing crates (schwere Wurfgeraet) on side frames [H]         |
| btr and car np_sdkfz251_1w            | as above (Wurfrahmen on the 251/1)                             |
| cannon/nebelwerfer42                  | 28/32 cm Nebelwerfer 41: frame takes the crates (section 3     |
|                                       | correction, 2026-12-05 owner) [H]                              |
| cannon/swg41                          | schweres Wurfgeraet 41: crates on a ground frame [H]           |

Sources [H] (general knowledge, not fetched for this job): the 28 cm Wurfkoerper Spreng and 32 cm Wurfkoerper
Flamm were issued and fired in their wooden or steel packing crates (Packkiste) from the sWG 40/41, the Wurfrahmen
40 and the 28/32 cm Nebelwerfer 41; each crate held one rocket. Those defs fall out of the file entirely: no break
and no cook-off from robz_rocket_launchers.inc (the owner's "never suffer this"); the vehicle keeps its own rules.
Whether a crate should still cook off when pierced is asked in N-838.

Game checks [T]:
1. Katusha empty (after a salvo), rifle rounds on the rails: no break for 11, "Launcher damaged" on the 12th;
   repair clears it (the next round does not break). Loaded, a rifle round that pierces still cooks it off
   (0zzzzzzzL, N-513, unchanged): see N-838.
2. Katusha empty, heavy MG: break on the 4th hit. One 37 mm shell: no break; a second: break.
3. Stuka zu Fuss, 251/1 Wurfrahmen, 28/32 cm NbW 41, sWG 41: any hit, no launcher break, no cook-off from this file.
4. Calliope: HMG on the rack, 4 hits: rack broken ("Launcher damaged"), 75 mm still fires.
5. Fire a full salvo of each in-rule launcher: no tally (no break after many salvos).
6. game.log: no robz_rl_round_unknown, robz_rl_mend_failed, robz_rl_no_component.
7. (review fix) Katusha empty, AT rifle rows of cannon.inc or a near miss break the rails: "Launcher damaged" or the
   rule's own line stays and the rails stay broken (no mend). A pierced tube, few hits: no break, no extra repair
   line, a BM-8-24 elevation jam stays.
8. (review fix) Stuka zu Fuss: rifle rounds that pierce a crate: no launcher break (the engine break is mended); a
   PTRS HE (ptr20) on a Katusha counts 8 (3 hits break it), no robz_rl_round_unknown.
