; =====================================================================================================================
; robz_rocket_launchers.inc - rocket launchers: easy to break, loaded rockets cook off on a heavy hit (defines, blocks)
; =====================================================================================================================
; 2026-12-05 owner: "Rocket tube thicknesses should be adjusted and be easy to break. If hit by high energy very close
;   its ammo should cook off if loaded" (job gunrocket, part 2). New file, was: none.
; Included by entity.set after robz_gun_bighit_hits.inc (a level above the tank, car and gun blocks; no overload, so
;   every lower level still runs first). Notes: notes/robz-rocket-launchers.md. Values [E]; not run in the game [T].
;   2026-12-17 review fix (N-838): {on break} and {on repair} of both blocks are overload; they run the lower levels
;   first ({inherited}) on every break and repair but the mend of the engine's armour break (header below).
;
; 2026-12-17 owner (job launcherbreak, N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel
;   in terms of total damage needed to shift. It should also say launcher damaged. It also needs to give the right
;   damaged components. Things that do not have rials or tubes like the stuka should never suffer this since each ammo
;   is cased." ("shift" read as "break".) Not run in the game [T]. BALANCE.md 0zzzzzzzzX.
;   Was: any bullet_hit, and any blast over 0.0002, on a tube volume broke the launcher at once (lines kept below as
;   history), with the message of a main gun (component/gun_broken), and gun, gun2 and gun3 were switched off.
;   Now: (1) bullets and blast layers add points to a tally per launcher; the launcher breaks when the tally is full
;   (table below). A shell of round class 2 and up still breaks it at once, so does a blast layer over 2. (2) The
;   message is component/launcher_broken, "Launcher damaged". (3) Only the launcher part and the place gun are
;   touched (table "who" below). (4) Launchers that fire from the rockets' own packing crates are out of the rule:
;   def tag robz_rl_cased in place of robz_rl_on (table "who"). The cook-off on {on pierce} is unchanged for every
;   def still in the rule.
;   Engine break of a tube [V]: a round that pierces a thin tube, or a blast over the area's durability, makes the
;   engine break the part itself (eBullet.cpp:1002-1009, edamageblastwave.cpp:357-363: armour broken -> part broken).
;   That would skip the tally, so {on break} mends a launcher part that broke without this file's own break (tag
;   rl_own) at once; the hit was already counted by bullet_hit or blast (both run before the penetration [V]).
;   2026-12-17 review fix (N-838): was: every break of the launcher part not tagged rl_own was mended, so designed
;   breaks of other rules (cannon.inc AT rifle, near burst, near miss and red-to-black rows, tank/general_scripts_
;   defines.inc on bm_8_24 and sdkfz4, robz_crash.inc) were undone and their damage_report showed on a working
;   launcher. Now only the engine's own armour break is mended: the engine runs {on break_armor} (the part still
;   working, else break_armor_again) right before its SetDamage of the part, in the same call [V eBullet.cpp:1002-1008,
;   edamageblastwave.cpp:358-363, eGameEntityArmor.cpp:488-501]. {on break_armor} here (after every lower handler,
;   inherit) tags rl_eng when the hit volume is on the launcher part and that part still works; {on break} mends only
;   with rl_eng, the engine's sender ("pierce" or "blast", set by BreakArmor and copied into the break command [V
;   eActorComponent.cpp:171-175]) and no rl_own, and always takes rl_eng off. rl_eng is also taken off 0.1 s later
;   (a round stopped by bullet_detonate after the armour break gets no part break [V eBullet.cpp:1003]). The mend
;   overloads {on break} and {on repair}, so the lower handlers (tank.inc gun repair: robz_elev_jam; vehicle.inc
;   with_gun: gun_brake, update_gun) do not run for it; every other break and repair runs them as before
;   ({inherited}; overload and inherited [V eInteractionEntityInfo.cpp:155-168, eInteractionInfo.cpp:91-108]).
;   The same mend runs for the crate launchers (robz_rl_cased): the engine's armour break of their rack is undone,
;   so they never break from a tube hit; breaks by other rules of their part gun (cannon.inc and tank.inc gun rows)
;   are kept, as on any gun.
;
; ---- tally (2026-12-17, one labelled place) [E] ------------------------------------------------------------------
;   full tally = 24 points (tags rl_d1 .. rl_d23, one swapped up a point; the 24th point breaks)
;   direct hit on a tube volume ({on bullet_hit}, the round's stuff words, first match)        points
;     round class 2 and up (robz_rgb_ge2 of robz_gun_bighit.inc: shells of 50 mm class and up,    break at once
;       HEAT cumulative_small and up, rockets of size_small and up)
;     round class 1: shell_minimum size_minimum cumulative_tiny (20-47 mm shells)                 12
;     any other round tagged shell (no class word)                                                12
;     AT rifle (ptr) or 20mm without a class word                                                 8
;     AT rifle HE round (ptr20, the ptr_fg rounds tagged "fg ptr20"; 2026-12-17 review fix)         8
;     heavy MG (hmgun, bullet15: 12.7-15 mm)                                                      6
;     rifle / MG AP or incendiary (ap, inc)                                                       3
;     rifle / MG ball, carbine, kurz, a bullet of no known calibre                                2
;     pistol, SMG, shotgun pellet, bayonet (9_pistol 45_pistol 7-62_pistol 8_pistol pistol        1
;       shotgun stab)
;     flame, grenade or throwable body (their fire or blast counts on its own)                    0
;     anything else (alert robz_rl_round_unknown)                                                 2
;   blast layer on a tube ({on blast}: one event per layer and part [V edamageblastwave.cpp:303-313]); bands are the
;   g1 lines of robz_gun_wear.inc (min_energy is strictly above)
;     E 0.02 or less (canister rings, muzzle blast; 2026-12-22, was: 0.0002 or less)              0
;     E over 0.02 up to 0.1162 (g1 f1: the far fragment ring; 2026-12-22, was: over 0.0002)       1
;     E over 0.1162 up to 0.4141 (g1 f3)                                                          3
;     E over 0.4141 up to 0.9295 (g1 l2)                                                          6
;     E over 0.9295 up to 2 (g1 d, the one-blast line of armor_light)                             12
;     E over 2                                                                                    break at once
;   So: 12 rifle or MG ball hits, 4 heavy MG hits, 3 AT rifle hits, 2 small cannon shells, or 24 far fragment rings.
;   Own fire: a launch gives no bullet_hit on the launcher (the round's trace skips its owner, eBullet.cpp:731 [V]) and
;   no blast (no muzzle blastwave on these defs [V]); while the launcher fires (rl_shot, until 3 s after its last
;   shot) a blast with no source (a script blastwave) is not counted either. A rocket of the launcher's own that
;   bursts right next to it counts like any shell.
;   2026-12-17 review (N-838), as it was until 2026-12-22: a muzzle_maximum gun of another unit firing within 4 m of a tube (muzzle.inc
;   then {blastwave c4 0.5 r0 2 r1 4}) added blast points like any sourceless blast. No clean test: the script blastwave
;   carries no stuff and its blast command no instigator, so the script cannot tell it from another sourceless
;   blast [V eIA_GameEntity.cpp:335-346, edamageblastwave.cpp:318-325]. Rare (a heavy gun parked next to a launcher).
;   2026-12-22: closed. The muzzle blast of muzzle.inc is now five layers of c4 0.01 with a radius of 1.5 m around a point 1 m ahead of
;   the muzzle, and robz_rl_blast counts only blasts over 0.02: it adds no point.
;   The tally is cleared when the launcher breaks, when its part is repaired, and when it is wrecked. A broken or
;   destroyed launcher counts nothing. No chance anywhere in the break: the tally is deterministic.
;
; ---- who (2026-12-17): launcher places and parts, in or out of the rule ---------------------------------------
;   def (entity/-vehicle/...)            launcher place   launcher part   other places (never touched)       rule
;   car/bm13                             gun              gun             -                                  in: rails
;   car/bm8-48                           gun              gun             -                                  in: rails
;   tank_light/bm_8_24                   gun              gun             -                                  in: rails
;   car/np_bm31                          gun              gun             -                                  in: frame cells [I]
;   btr/zgkw303f (S 303(f), 8 cm RVW)    gun              gun             -                                  in: rails
;   btr/sdkfz4 (Panzerwerfer 42)         gun              gun             -                                  in: 10 tubes
;   cannon/nebelwerfer41, _2 (15 cm)     gun              gun             -                                  in: 6 tubes
;   cannon/land_mattress                 gun              gun             -                                  in: tubes
;   cannon/type4_200mm, _elite           gun              gun             -                                  in: tube [I]
;   cannon/44m_buzoganyveto              gun              gun             mgun (cannon_mgun.ext, no weapon)  in: rails
;   tank_medium/m4a3c (Calliope)         gun2             guns            gun (75 mm), mgun1, mgun2          in: tubes
;   tank_medium/m4a4_tulip, m4a4_firefly_tulip  gun2 guns           gun, mgun2                         in: rails (2026-12-30)
;   btr/sdkfz251_1_stuka (Wurfrahmen 40) gun              gun             mgun (MG 34)                       OUT: crates
;   btr/np_sdkfz251_1/np_sdkfz251_1w     gun              gun             mgun (MG 34)                       OUT: crates
;     (2026-12-17 review fix: places gun2, gun3 are commented out in this def; was: gun gun2 gun3 in this row)
;   car/np_sdkfz251_1/np_sdkfz251_1w     gun gun2 gun3    gun             mgun (MG 34)                       OUT: crates
;   cannon/nebelwerfer42 (28/32 cm NbW 41) gun            gun             -                                  OUT: crates
;   cannon/swg41 (sWG 41)                gun              gun             -                                  OUT: crates
;   OUT = def tag robz_rl_cased in place of robz_rl_on: this file never breaks or cooks it off, and mends the engine's
;   armour break of its rack (2026-12-17 review fix, header above) (the 28/32 cm
;   Wurfkoerper were fired from their own packing crates on the frame [H]; notes/robz-rocket-launchers.md section 7).
;   Every def still in the rule has its launcher on the place gun alone (the Calliope: gun2), so the break switches
;   off only that place; was gun, gun2 and gun3 on every launcher (a no-op on places a def does not have [V
;   eIA_Actor.cpp:951-956]). A launcher with more places that joins the rule needs a def tag and a line here.
;
; ---- who ----------------------------------------------------------------------------------------------------------
;   block "robz_rl"     launcher defs with {props "robz_rl"}: tube volumes tagged gun, component "gun", weapon places
;                       gun gun2 gun3
;   block "m4calliope"  T34 Calliope: tube volumes guns1-5 (tag guns), component "guns", weapon place gun2. The tank
;                       itself keeps its normal rules; the rack is the launcher. Both Tulips (2 rockets on
;                       rails, volumes guns1 and guns2) are in since 2026-12-30: "How would you handle the other items that lack wear".
;                       Was: no robz_rl_on tag, so the first round or fragment that went through a rail broke it.
;   Def tags: robz_rl_on (this file acts), robz_rlt_<s> (reload time of the weapon in s), robz_rln_<n> (rockets in a
;   full load, cook-off events, at most 24), robz_rlck (cook-off armed: the rocket has an item blast row in
;   robz_cookoff_gen.inc robz_ck_blast_s, through the def tag robz_cki_s_<item>), robz_rl_nock (no item blast row:
;   the launcher only breaks).
;
; ---- one labelled place: lines and chances [E] -------------------------------------------------------------------
;   what                         value                     note
;   break                        any hit                   bullet_hit (bullets, fragments, shells) or blast over
;                                                          0.0002 (the ring guard of robz_gun_wear.inc) on a tube
;                                                          volume breaks the launcher: repairable, cannot fire
;                                                          2026-12-17 N-838: replaced by the tally above
;   cook-off, direct hit         round class 2 and up      class ladder of robz_gun_bighit.inc: shells of 50 mm class
;                                that pierces the tube     and up, HEAT of cumulative_small and up; chance 1. Tested
;                                                          in {on pierce} of the tube volume: the round passed the
;                                                          tube wall or rail into the loaded rockets. HE (fg) rounds
;                                                          never pierce (detonationThickness 2): no direct-hit
;                                                          cook-off, their blast line below still applies
; 2026-12-06 owner (N-511, launcherfix): "yes but it should require penetration of the ammo if it is loaded as the cutoff for the no explosion cook off"
;   (it is written out). Was: the class test ran in {on bullet_hit}, before the pen test, so any class 2 round
;   that touched a tube cooked the rockets off, pierced or not. Bullets, fragments and every other hit still only
;   break the launcher. Casing of the rocket: no own volume in the models (bm13.mdl has none), so the tube volume
;   is the only plate the round must pass [I]; no casing figure added. Chances unchanged.
; 2026-12-06 owner (N-513, launcherfix round 2): "yes" to: the penetration cutoff covers both parts. So ANY round that pierces
;   the tube of a loaded launcher cooks it off, class under 2 too (rifle, MG, fragments): the class 2 test is
;   commented out in robz_rl_hit_round (was: class 2 and up only; the lines above about class 2 and "bullets only
;   break" are kept as history). And a blast on a tube no longer cooks it off by itself: the min_energy 4 line is
;   commented out in both blocks (was: cook-off chance 1); the blast break stays. A fragment of a burst that pierces
;   the tube goes through {on pierce} like any round. Only the engine bullet code raises pierce (eBullet.cpp:890,
;   always with a bullet; a quoted {call "pierce"} is a different, custom event), so no guard is needed. Chance 1.
;   cook-off, blast              min_energy 4              blast energy on a tube volume (the line the nebelwerfer
;                                                          block of cannon.inc already uses on the body); chance 1
;                                                          2026-12-06 N-513: OFF, line commented out (see above)
;   loaded                       not tagged rl_fired       rl_fired is set by the first shot of a salvo; it is taken
;                                                          off robz_rlt_<s> + 5 s after the last shot if any explosive
;                                                          is still aboard (the crew reloads from it)
;   events                       one per loaded rocket     at most 24, 0.3 s apart (+-0.15); each: 0.5 motor flare
;                                                          (fire), else 0.6 warhead blast (the own blast row of the rocket,
;                                                          robz_ck_blast_s, unchanged), else burn: the kind r odds of
;                                                          robz_cookoff.inc
;   after the cook-off           launcher destroyed        the rockets burst in the rails; Calliope: rack torn off
;                                                          (the old tear_guns)
;   No new blast figure: each warhead event is the own blast of the rocket. No explosion from contact (only bullet_hit,
;   pierce and blast act). An empty launcher (rl_fired) never cooks off. Nothing here throws a turret or starts a fuel
;   fire. (2026-12-06 launcherfix: pierce added to the list, was: only bullet_hit and blast act.)
;
; ---- runtime tags --------------------------------------------------------------------------------------------------
;   rl_fired    fired since the last reload (counted empty)        rl_cooked   the load has cooked off (once)
;   rl_hi       one test: the round is over the direct-hit line    rl_s1..rl_s24  cook-off event slots still to run
;               (rl_hi not used since 2026-12-06 N-513: the class test is commented out)
;               (2026-12-17: rl_hi used again, one test: the round of a direct hit is class 2 and up, robz_rl_round)
;   2026-12-17 (N-838):
;   rl_d1..rl_d23  the tally, one tag (no tag = 0 points)          rl_brk   one hit: the tally is full or the hit
;                                                                           breaks at once; the break runs next
;   rl_own      the launcher part is being broken or destroyed     rl_mend  a part the engine broke is being mended
;               by this file (on break keeps it)                            (on repair keeps the tally)
;   rl_shot     the launcher fired in the last 3 s                 rl_go    one blast layer: it is counted
;   2026-12-17 review fix (N-838):
;   rl_eng      the engine is about to break the working launcher part after an armour break ({on break_armor});
;               taken off in {on break} and 0.1 s later
;
; ---- alerts --------------------------------------------------------------------------------------------------------
; ALERT robz_rl_no_component: a launcher tube was hit but the launcher component is missing (neither working, broken
;   nor destroyed); the launcher cannot break. Add {component "gun"} to the def.
; ALERT robz_rl_clock_missing: a launcher fired but its def has no robz_rlt_ row here; it stays counted empty.
; ALERT robz_rl_count_missing: a launcher cooked off but its def has no robz_rln_ row here; no rocket events.
; ALERT robz_rl_cook_unarmed: a loaded launcher took a cook-off hit but its def has neither robz_rlck nor robz_rl_nock;
;   it only breaks. Land Mattress and Type 4 20 cm carry robz_rl_nock (no item blast row, they only break, silent).
; ALERT robz_rl_pierce_fg (2026-12-06 launcherfix): an fg (HE) round gave a pierce event on a tube volume. The engine
;   stops fg rounds on any plate of 2 mm and up and gives them no pierce (eBullet.cpp detonationThickness test), so
;   this should never show; the cook-off test then runs for it as for any round. Costs one stuff test per pierce.
; 2026-12-17 (N-838):
; ALERT robz_rl_no_component (now also in robz_rl_up): a hit was counted but the def has no launcher part (gun, or
;   guns on the Calliope). The break chains now test the part with a count ({if work "gun" 1}); was {if work "gun"},
;   which holds on a def with no such part [V eIA_If.cpp:836-860], so this alert could not show.
; ALERT robz_rl_round_unknown: a direct hit on a tube by a round no row of the tally knows (not a bullet, shell,
;   flame, grenade or throwable); counted as 2 points. Free (the last else of the round chain).
; ALERT robz_rl_mend_failed: the engine broke the launcher part, {on break} mended it, but it still reads broken; the
;   launcher shows broken while it can still fire. Free (one test after a mend, which is rare).
;   2026-12-17 review fix: a mend now follows only the engine's own armour break (rl_eng), not other rules' breaks.
; =====================================================================================================================

; ---- break -------------------------------------------------------------------------------------------------------
; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift. It should also say launcher damaged. It also needs to give the right damaged components."
;   The break clears the tally, marks its own part break (rl_own, kept by {on break}), says "Launcher damaged" and
;   switches off only the launcher place. Was: {if work "gun"} (holds on a def with no part gun, so the alert below
;   could not show), {damage_report "gun" "component/gun_broken"} (Main gun damaged), and gun, gun2, gun3 switched off.
(define "robz_rl_break_gun"
	{tags remove "rl_brk rl_d1 rl_d2 rl_d3 rl_d4 rl_d5 rl_d6 rl_d7 rl_d8 rl_d9 rl_d10 rl_d11 rl_d12 rl_d13 rl_d14 rl_d15 rl_d16 rl_d17 rl_d18 rl_d19 rl_d20 rl_d21 rl_d22 rl_d23"}
	{if work "gun" 1
		{tags add "rl_own"}
		{components "gun" break}
		{tags remove "rl_own"}
		; 2026-12-17 review: the report and the switch-off run only if the part is still broken (a near-miss cap mend,
		;   robz_nearmiss_cap.inc {on break overload}, can undo the break at once). Was: both ran unconditionally.
		{if broken "gun" 1
			;{damage_report "gun" "component/gun_broken"}	; was, 2026-12-17 N-838: the launcher has its own line
			{damage_report "gun" "component/launcher_broken"}
			{weapon_work "gun" 0}
		}
		;{weapon_work "gun2" 0}	; was, 2026-12-17 N-838: no def in the rule has a launcher on gun2 or gun3 (header, table "who")
		;{weapon_work "gun3" 0}	; was, 2026-12-17 N-838
		else broken "gun" 1
		else destroyed "gun" 1
		else
		{con "ROBZ-ALERT robz_rl_no_component: a launcher tube was hit but the def has no component gun, in robz_rocket_launchers.inc robz_rl_break_gun"}
	}
)
(define "robz_rl_break_guns"
	{tags remove "rl_brk rl_d1 rl_d2 rl_d3 rl_d4 rl_d5 rl_d6 rl_d7 rl_d8 rl_d9 rl_d10 rl_d11 rl_d12 rl_d13 rl_d14 rl_d15 rl_d16 rl_d17 rl_d18 rl_d19 rl_d20 rl_d21 rl_d22 rl_d23"}
	{if work "guns" 1
		{tags add "rl_own"}
		{components "guns" break}
		{tags remove "rl_own"}
		; 2026-12-17 review: only if the part is still broken (see robz_rl_break_gun). Was: unconditional.
		{if broken "guns" 1
			;{damage_report "guns" "component/gun_broken"}	; was, 2026-12-17 N-838: the launcher has its own line
			{damage_report "guns" "component/launcher_broken"}
			{weapon_work "gun2" 0}
		}
		else broken "guns" 1
		else destroyed "guns" 1
		else
		{con "ROBZ-ALERT robz_rl_no_component: a Calliope rack tube was hit but the def has no component guns, in robz_rocket_launchers.inc robz_rl_break_guns"}
	}
)

; ---- tally (2026-12-17, N-838): points per hit, the header table "tally" --------------------------------------
; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift. It should also say launcher damaged. It also needs to give the right damaged components."
;   New defines, was: none (every hit broke the launcher at once).
; robz_rl_up: one point on the tally of the launcher part %c; the 24th point sets rl_brk (the caller then breaks it).
;   A broken or destroyed launcher counts nothing.
(define "robz_rl_up"
	{if work "%c" 1
		{if tagged "rl_brk"	; the tally is full: the break runs after this hit
			else tagged "rl_d23" {tags remove "rl_d23"} {tags add "rl_brk"}
			else tagged "rl_d22" {tags remove "rl_d22"} {tags add "rl_d23"}
			else tagged "rl_d21" {tags remove "rl_d21"} {tags add "rl_d22"}
			else tagged "rl_d20" {tags remove "rl_d20"} {tags add "rl_d21"}
			else tagged "rl_d19" {tags remove "rl_d19"} {tags add "rl_d20"}
			else tagged "rl_d18" {tags remove "rl_d18"} {tags add "rl_d19"}
			else tagged "rl_d17" {tags remove "rl_d17"} {tags add "rl_d18"}
			else tagged "rl_d16" {tags remove "rl_d16"} {tags add "rl_d17"}
			else tagged "rl_d15" {tags remove "rl_d15"} {tags add "rl_d16"}
			else tagged "rl_d14" {tags remove "rl_d14"} {tags add "rl_d15"}
			else tagged "rl_d13" {tags remove "rl_d13"} {tags add "rl_d14"}
			else tagged "rl_d12" {tags remove "rl_d12"} {tags add "rl_d13"}
			else tagged "rl_d11" {tags remove "rl_d11"} {tags add "rl_d12"}
			else tagged "rl_d10" {tags remove "rl_d10"} {tags add "rl_d11"}
			else tagged "rl_d9" {tags remove "rl_d9"} {tags add "rl_d10"}
			else tagged "rl_d8" {tags remove "rl_d8"} {tags add "rl_d9"}
			else tagged "rl_d7" {tags remove "rl_d7"} {tags add "rl_d8"}
			else tagged "rl_d6" {tags remove "rl_d6"} {tags add "rl_d7"}
			else tagged "rl_d5" {tags remove "rl_d5"} {tags add "rl_d6"}
			else tagged "rl_d4" {tags remove "rl_d4"} {tags add "rl_d5"}
			else tagged "rl_d3" {tags remove "rl_d3"} {tags add "rl_d4"}
			else tagged "rl_d2" {tags remove "rl_d2"} {tags add "rl_d3"}
			else tagged "rl_d1" {tags remove "rl_d1"} {tags add "rl_d2"}
			else {tags add "rl_d1"}
		}
		else broken "%c" 1
		else destroyed "%c" 1
		else
		{con "ROBZ-ALERT robz_rl_no_component: a launcher hit was counted but the def has no launcher part (gun, Calliope guns), it cannot break, in robz_rocket_launchers.inc robz_rl_up"}
	}
)
(define "robz_rl_add1"
	("robz_rl_up" c(%c))
)
(define "robz_rl_add2"
	("robz_rl_up" c(%c)) ("robz_rl_up" c(%c))
)
(define "robz_rl_add3"
	("robz_rl_up" c(%c)) ("robz_rl_up" c(%c)) ("robz_rl_up" c(%c))
)
(define "robz_rl_add6"
	("robz_rl_add3" c(%c)) ("robz_rl_add3" c(%c))
)
(define "robz_rl_add8"
	("robz_rl_add6" c(%c)) ("robz_rl_add2" c(%c))
)
(define "robz_rl_add12"
	("robz_rl_add6" c(%c)) ("robz_rl_add6" c(%c))
)
; robz_rl_round: the round of a direct hit on a tube of part %c ({on bullet_hit}): class 2 and up sets rl_brk, the
;   rest add their points
(define "robz_rl_round"
	{tags remove "rl_hi"}
	("robz_rgb_ge2" t(rl_hi))
	{if tagged "rl_hi"
		{tags remove "rl_hi"}
		{tags add "rl_brk"}
		else stuff "shell_minimum" ("robz_rl_add12" c(%c))
		else stuff "size_minimum" ("robz_rl_add12" c(%c))
		else stuff "cumulative_tiny" ("robz_rl_add12" c(%c))
		else stuff "ptr" ("robz_rl_add8" c(%c))
		else stuff "ptr20" ("robz_rl_add8" c(%c))	; 2026-12-17 review fix (N-838): the ptr_fg rounds ("fg ptr20", no ptr or 20mm word) fell to the unknown row (2 points and an alert). New line, was: none
		else stuff "20mm" ("robz_rl_add8" c(%c))
		else stuff "bullet"
		{if stuff "hmgun" ("robz_rl_add6" c(%c))
			else stuff "bullet15" ("robz_rl_add6" c(%c))
			else stuff "ap" ("robz_rl_add3" c(%c))
			else stuff "inc" ("robz_rl_add3" c(%c))
			else stuff "9_pistol" ("robz_rl_add1" c(%c))
			else stuff "45_pistol" ("robz_rl_add1" c(%c))
			else stuff "7-62_pistol" ("robz_rl_add1" c(%c))
			else stuff "8_pistol" ("robz_rl_add1" c(%c))
			else stuff "pistol" ("robz_rl_add1" c(%c))
			else stuff "shotgun" ("robz_rl_add1" c(%c))
			else stuff "stab" ("robz_rl_add1" c(%c))
			else ("robz_rl_add2" c(%c))	; rifle / MG ball, carbine, kurz, no known calibre
		}
		else stuff "shell" ("robz_rl_add12" c(%c))
		else stuff "flame"	; no points: the fire rules of the vehicle act
		else stuff "grenade"	; no points: its burst comes as a blast
		else stuff "throwable"	; no points: as a grenade
		else
		("robz_rl_add2" c(%c))
		{con "ROBZ-ALERT robz_rl_round_unknown: a direct hit on a launcher tube by a round no tally row knows, counted as 2 points, in robz_rocket_launchers.inc robz_rl_round"}
	}
)
; robz_rl_blast: one blast layer on a tube of part %c ({on blast}): over 2 sets rl_brk, the rest add points by band.
;   While the launcher fires (rl_shot) only a blast with a source counts (the source words of robz_gun_wear.inc).
(define "robz_rl_blast"
	{tags remove "rl_go"}
	; 2026-12-22: floor 0.02 (as robz_frag.inc and robz_nearmiss.inc): the weak muzzle blast of a heavy gun next to the launcher
	;   (muzzle.inc, layers of 0.01) adds no point. Was: {if min_energy 0.0002
	{if min_energy 0.02
		{if tagged "rl_shot"
			{if stuff "weapon" {tags add "rl_go"}
				else stuff "gun" {tags add "rl_go"}
				else stuff "mrl" {tags add "rl_go"}
				else stuff "fg" {tags add "rl_go"}
				else stuff "grenade" {tags add "rl_go"}
				else stuff "throwable" {tags add "rl_go"}
			}
			else
			{tags add "rl_go"}
		}
	}
	{if tagged "rl_go"
		{tags remove "rl_go"}
		{if min_energy 2 {tags add "rl_brk"}
			else min_energy 0.9295 ("robz_rl_add12" c(%c))
			else min_energy 0.4141 ("robz_rl_add6" c(%c))
			else min_energy 0.1162 ("robz_rl_add3" c(%c))
			else ("robz_rl_add1" c(%c))
		}
	}
)
; robz_rl_mend: {on break} of part %c that this file did not break (the engine's armour break of a thin tube, or
;   another rule): mended at once, the tally decides. "component/empty" takes the place of the engine's hit line.
; 2026-12-17 review fix (N-838): the test of which break is mended moved to robz_rl_eng_break (only the engine's own
;   armour break, rl_eng); this define is the mend alone. Was: {if tagged "rl_own" else broken <the lines below>}
;   (every break not tagged rl_own, other rules' designed breaks too).
(define "robz_rl_mend"
	;{if tagged "rl_own"	; this file's own break or wreck: kept
	;	else broken
		{tags add "rl_mend"}
		{component repair}
		{tags remove "rl_mend"}
		{damage_report "%c" "component/empty"}
		{if broken
			{con "ROBZ-ALERT robz_rl_mend_failed: the engine broke a launcher part, it was mended but still reads broken, in robz_rocket_launchers.inc robz_rl_mend"}
		}
	;}
)
; 2026-12-17 review fix (N-838): new defines, was: none.
; robz_rl_eng_mark: {on break_armor} on a tube volume of the launcher part %c that still works, for a def in the rule
;   (robz_rl_on) or a crate launcher (robz_rl_cased): rl_eng marks the engine's part break that follows in the same
;   call. Taken off by {on break} and, if no break follows (bullet_detonate), 0.1 s later.
(define "robz_rl_eng_mark"
	{if tagged "robz_rl_on" ("robz_rl_eng_mark_part" c(%c))
		else tagged "robz_rl_cased" ("robz_rl_eng_mark_part" c(%c))
	}
)
(define "robz_rl_eng_mark_part"
	{if component "%c"
		{if work
			{tags add "rl_eng"}
			{delay 0.1 {tags remove "rl_eng"}}
		}
	}
)
; robz_rl_eng_break: the body of {on break overload} for launcher part %c. With rl_eng (always taken off here), the
;   engine's sender and no rl_own, a break of part %c is mended and no lower handler runs; any other break runs the
;   lower handlers ({inherited}) as before.
(define "robz_rl_eng_break"
	{if tagged "rl_eng"
		{tags remove "rl_eng"}
		{if tagged "rl_own" {inherited}	; this file's own break or wreck: kept
			else component "%c"
			{if name "pierce" ("robz_rl_mend" c(%c))
				else name "blast" ("robz_rl_mend" c(%c))
				else
				{inherited}
			}
			else
			{inherited}
		}
		else
		{inherited}
	}
)

; ---- loaded state: first shot counts the launcher empty, the reload clock gives it back ---------------------------
; 2026-12-22: short-salvo alert. New defines, was: none.
;   rl_c1 rl_c2 rl_c4 rl_c8 rl_c16 = shot count. It starts at 32 minus the salvo, so a full salvo ends with no tag.
;   salvo sizes = {burst {min N}} of the weapon: Calliope 20, Land Mattress 16, BM-13 16, 8 cm 48-rail 16, BM-8 24, BM-31 12,
;   Panzerwerfer 10, Nebelwerfer 41 6. One and two rocket launchers are not counted.
; ALERT robz_rl_salvo_short: a salvo ended before its last rocket. Normal causes: part load, launcher broken, crew lost.
;   None of these and the launcher takes no more orders = the frozen salvo of the engine (eWeaponShooterBullet.cpp:72-81).
(define "robz_rl_salvo_start"
	{if tagged "robz_rlt_400" {tags add "rl_c8 rl_c4"}
		else tagged "robz_rlt_480" {tags add "rl_c16"}	; 2026-12-24 owner: "Increase the land mattress reload time": Land Mattress, was robz_rlt_330
		else tagged "robz_rlt_190" {tags add "rl_c8"}
		else tagged "robz_rlt_290" {tags add "rl_c8"}
		else tagged "robz_rln_24" {tags add "rl_c16"}
		else tagged "robz_rln_16" {tags add "rl_c16"}
		else tagged "robz_rln_12" {tags add "rl_c16 rl_c4"}
		else tagged "robz_rln_10" {tags add "rl_c16 rl_c4 rl_c2"}
		else tagged "robz_rln_6" {tags add "rl_c16 rl_c8 rl_c2"}
		else
		{con "ROBZ-ALERT robz_rl_salvo_unknown: a launcher fired but no salvo size is known for its tags, in robz_rocket_launchers.inc robz_rl_salvo_start"}
	}
)
(define "robz_rl_salvo_add"
	{if tagged "rl_c1" {tags remove "rl_c1"}
		{if tagged "rl_c2" {tags remove "rl_c2"}
			{if tagged "rl_c4" {tags remove "rl_c4"}
				{if tagged "rl_c8" {tags remove "rl_c8"}
					{if tagged "rl_c16" {tags remove "rl_c16"}
						else {tags add "rl_c16"}
					}
					else {tags add "rl_c8"}
				}
				else {tags add "rl_c4"}
			}
			else {tags add "rl_c2"}
		}
		else {tags add "rl_c1"}
	}
)
(define "robz_rl_salvo_shot"
	{if tagged "robz_rln_1"
		else tagged "robz_rln_2"
		else
		{if tagged "rl_c1"
			else tagged "rl_c2"
			else tagged "rl_c4"
			else tagged "rl_c8"
			else tagged "rl_c16"
			else ("robz_rl_salvo_start")
		}
		("robz_rl_salvo_add")
	}
)
(define "robz_rl_salvo_alert"
	{tags remove "rl_c1 rl_c2 rl_c4 rl_c8 rl_c16"}
	{con "ROBZ-ALERT robz_rl_salvo_short: a rocket salvo stopped before its last rocket (part load, broken launcher, lost crew, or a frozen salvo), in robz_rocket_launchers.inc robz_rl_salvo_check"}
)
(define "robz_rl_salvo_check"
	{if tagged "rl_c1" ("robz_rl_salvo_alert")
		else tagged "rl_c2" ("robz_rl_salvo_alert")
		else tagged "rl_c4" ("robz_rl_salvo_alert")
		else tagged "rl_c8" ("robz_rl_salvo_alert")
		else tagged "rl_c16" ("robz_rl_salvo_alert")
	}
)
(define "robz_rl_fired"
	{if tagged "robz_rl_on"
		{tags add "rl_fired"}
		; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": own-fire window
		;   of the tally (robz_rl_blast): until 3 s after the last shot a blast with no source is not counted. The delay
		;   restarts with every shot (one timer per action, eInteractionEntity.cpp:73-91 [V]). New lines, was: none
		{tags add "rl_shot"}
		; 2026-12-22 (owner: launchers "randomly break and not reload/stop firing"): shot count and short-salvo alert.
		;   was: {delay 3 {tags remove "rl_shot"}}
		("robz_rl_salvo_shot")
		{delay 3 {tags remove "rl_shot"} ("robz_rl_salvo_check")}
		{if tagged "robz_rlt_400" {delay 405 ("robz_rl_reloaded")}
			else tagged "robz_rlt_480" {delay 485 ("robz_rl_reloaded")}	; 2026-12-24 owner: "Increase the land mattress reload time": was robz_rlt_330, 335
			else tagged "robz_rlt_300" {delay 305 ("robz_rl_reloaded")}
			else tagged "robz_rlt_290" {delay 295 ("robz_rl_reloaded")}
			else tagged "robz_rlt_250" {delay 255 ("robz_rl_reloaded")}
			else tagged "robz_rlt_240" {delay 245 ("robz_rl_reloaded")}
			else tagged "robz_rlt_210" {delay 215 ("robz_rl_reloaded")}
			else tagged "robz_rlt_190" {delay 195 ("robz_rl_reloaded")}
			else tagged "robz_rlt_180" {delay 185 ("robz_rl_reloaded")}
			else tagged "robz_rlt_75" {delay 80 ("robz_rl_reloaded")}
			else tagged "robz_rlt_45" {delay 50 ("robz_rl_reloaded")}
			else tagged "robz_rlt_20" {delay 25 ("robz_rl_reloaded")}
			else tagged "robz_rlt_60" {delay 65 ("robz_rl_reloaded")}	; 2026-12-30 owner: "How would you handle the other items that lack wear": Tulip rails, reload 60 s (tulip.weapon). Was: none
			else
			{con "ROBZ-ALERT robz_rl_clock_missing: a launcher fired but its def has no robz_rlt_ row, it stays counted empty, in robz_rocket_launchers.inc robz_rl_fired"}
		}
	}
)
(define "robz_rl_reloaded"
	{if tagged "rl_cooked"
		else explosive_amount 0
		{tags remove "rl_fired"}
	}
)

; ---- cook-off ------------------------------------------------------------------------------------------------------
(define "robz_rl_event"
	{if rand 0.5
		{spawn "fire_cooking_explosion" "basis"}
		{fire radius 2 time 5 heating 0.3}
		else rand 0.6
		{spawn "ex_grenade_big" "basis"}
		("robz_ck_blast_s")
		else
		{spawn "fire_cooking_explosion" "basis"}
		{fire radius 1 time 10 heating 0.3}
	}
)
(define "robz_rl_count"
	{if tagged "robz_rln_24" {tags add "rl_s1 rl_s2 rl_s3 rl_s4 rl_s5 rl_s6 rl_s7 rl_s8 rl_s9 rl_s10 rl_s11 rl_s12 rl_s13 rl_s14 rl_s15 rl_s16 rl_s17 rl_s18 rl_s19 rl_s20 rl_s21 rl_s22 rl_s23 rl_s24"}
		else tagged "robz_rln_16" {tags add "rl_s1 rl_s2 rl_s3 rl_s4 rl_s5 rl_s6 rl_s7 rl_s8 rl_s9 rl_s10 rl_s11 rl_s12 rl_s13 rl_s14 rl_s15 rl_s16"}
		else tagged "robz_rln_12" {tags add "rl_s1 rl_s2 rl_s3 rl_s4 rl_s5 rl_s6 rl_s7 rl_s8 rl_s9 rl_s10 rl_s11 rl_s12"}
		else tagged "robz_rln_10" {tags add "rl_s1 rl_s2 rl_s3 rl_s4 rl_s5 rl_s6 rl_s7 rl_s8 rl_s9 rl_s10"}
		else tagged "robz_rln_6" {tags add "rl_s1 rl_s2 rl_s3 rl_s4 rl_s5 rl_s6"}
		else tagged "robz_rln_2" {tags add "rl_s1 rl_s2"}
		else tagged "robz_rln_1" {tags add "rl_s1"}
		else
		{con "ROBZ-ALERT robz_rl_count_missing: a launcher cooked off but its def has no robz_rln_ row, no rocket events, in robz_rocket_launchers.inc robz_rl_count"}
	}
)
(define "robz_rl_slots"
	{if tagged "rl_s1" {tags remove "rl_s1"} {delay 0.3 0.15 ("robz_rl_event")}}
	{if tagged "rl_s2" {tags remove "rl_s2"} {delay 0.6 0.15 ("robz_rl_event")}}
	{if tagged "rl_s3" {tags remove "rl_s3"} {delay 0.9 0.15 ("robz_rl_event")}}
	{if tagged "rl_s4" {tags remove "rl_s4"} {delay 1.2 0.15 ("robz_rl_event")}}
	{if tagged "rl_s5" {tags remove "rl_s5"} {delay 1.5 0.15 ("robz_rl_event")}}
	{if tagged "rl_s6" {tags remove "rl_s6"} {delay 1.8 0.15 ("robz_rl_event")}}
	{if tagged "rl_s7" {tags remove "rl_s7"} {delay 2.1 0.15 ("robz_rl_event")}}
	{if tagged "rl_s8" {tags remove "rl_s8"} {delay 2.4 0.15 ("robz_rl_event")}}
	{if tagged "rl_s9" {tags remove "rl_s9"} {delay 2.7 0.15 ("robz_rl_event")}}
	{if tagged "rl_s10" {tags remove "rl_s10"} {delay 3.0 0.15 ("robz_rl_event")}}
	{if tagged "rl_s11" {tags remove "rl_s11"} {delay 3.3 0.15 ("robz_rl_event")}}
	{if tagged "rl_s12" {tags remove "rl_s12"} {delay 3.6 0.15 ("robz_rl_event")}}
	{if tagged "rl_s13" {tags remove "rl_s13"} {delay 3.9 0.15 ("robz_rl_event")}}
	{if tagged "rl_s14" {tags remove "rl_s14"} {delay 4.2 0.15 ("robz_rl_event")}}
	{if tagged "rl_s15" {tags remove "rl_s15"} {delay 4.5 0.15 ("robz_rl_event")}}
	{if tagged "rl_s16" {tags remove "rl_s16"} {delay 4.8 0.15 ("robz_rl_event")}}
	{if tagged "rl_s17" {tags remove "rl_s17"} {delay 5.1 0.15 ("robz_rl_event")}}
	{if tagged "rl_s18" {tags remove "rl_s18"} {delay 5.4 0.15 ("robz_rl_event")}}
	{if tagged "rl_s19" {tags remove "rl_s19"} {delay 5.7 0.15 ("robz_rl_event")}}
	{if tagged "rl_s20" {tags remove "rl_s20"} {delay 6.0 0.15 ("robz_rl_event")}}
	{if tagged "rl_s21" {tags remove "rl_s21"} {delay 6.3 0.15 ("robz_rl_event")}}
	{if tagged "rl_s22" {tags remove "rl_s22"} {delay 6.6 0.15 ("robz_rl_event")}}
	{if tagged "rl_s23" {tags remove "rl_s23"} {delay 6.9 0.15 ("robz_rl_event")}}
	{if tagged "rl_s24" {tags remove "rl_s24"} {delay 7.2 0.15 ("robz_rl_event")}}
)
; robz_rl_cook_try: a cook-off hit; only a loaded, armed launcher that has not cooked off yet goes
(define "robz_rl_cook_try"
	{if tagged "rl_cooked"
		else tagged "rl_fired"
		else tagged "robz_rlck"
		{tags add "rl_cooked rl_fired"}
		; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 4, G4): rl_ckw marks the cook-off for 8 s (robz_rl_wreck at 7.5 s); the black-gun watch of cannon.inc stays
		;   quiet only inside it. Was: the watch read rl_cooked, which is never removed
		{tags add "rl_ckw"}
		{delay 8 {tags remove "rl_ckw"}}
		("robz_rl_count")
		("robz_rl_slots")
		{delay 7.5 {call "robz_rl_wreck"}}
		else tagged "robz_rl_nock"
		else
		{con "ROBZ-ALERT robz_rl_cook_unarmed: a loaded launcher took a cook-off hit but has neither robz_rlck nor robz_rl_nock, it only breaks, in robz_rocket_launchers.inc robz_rl_cook_try"}
	}
)

; ---- hits on a tube volume ----------------------------------------------------------------------------------------
; robz_rl_hit_round: the round that pierced a tube (called from {on pierce}); class 2 and up tries the cook-off
;   2026-12-06 launcherfix (owner N-511, see the header): was called from {on bullet_hit}, the round of any direct hit
(define "robz_rl_hit_round"
	{if stuff "fg"
		{con "ROBZ-ALERT robz_rl_pierce_fg: an fg (HE) round pierced a launcher tube, read as never possible, the cook-off test runs for it, in robz_rocket_launchers.inc robz_rl_hit_round"}
	}
	; 2026-12-06 owner (N-513, launcherfix round 2): "yes": any round that pierces the tube runs the cook-off, also class under 2.
	;   Was: the class 2 test below (robz_rgb_ge2), now commented out, not deleted.
	;{tags remove "rl_hi"}
	;("robz_rgb_ge2" t(rl_hi))
	;{if tagged "rl_hi"
	;	{tags remove "rl_hi"}
		("robz_rl_cook_try")
	;}
)

{"robz_rl"
	{on bullet_hit
		{if tagged "robz_rl_on"
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": flag 2, a hit on any tube volume of the part gun (gun1 ..,
			;   any capitals) runs the tube row, not only a volume named gun (bullet_hit). Was: {if volume "gun"
			{if component "gun"
				; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": the hit adds to the tally, the launcher breaks when it is full
				;   (header table "tally"). Was: ("robz_rl_break_gun") on every hit
				;("robz_rl_break_gun")
				("robz_rl_round" c(gun))
				{if tagged "rl_brk" ("robz_rl_break_gun")}
				;("robz_rl_hit_round")	; 2026-12-06 owner (N-511, launcherfix): "yes but it should require penetration of the ammo if it is loaded as the cutoff for the no explosion cook off": the cook-off test moved to {on pierce} below. Was: active here
			}
		}
	}
	; 2026-12-06 owner (N-511, launcherfix): "yes but it should require penetration of the ammo if it is loaded as the cutoff for the no explosion cook off"
	;   (it is written out): a loaded launcher cooks off only when the round pierces the tube volume into the rockets.
	;   New handler, was: none (the test ran in bullet_hit).
	{on pierce
		{if tagged "robz_rl_on"
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": flag 2, a hit on any tube volume of the part gun (gun1 ..,
			;   any capitals) runs the tube row, not only a volume named gun (pierce). Was: {if volume "gun"
			; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 5, M1): a plain bullet (stuff bullet) starts the cook-off only through a volume named gun, as before
			;   review 3 (44m_buzoganyveto: its 2 mm rocket_a00 / rocket_a01 and gun2 volumes were new reach for one rifle
			;   bullet); other rounds keep the part test. nebelwerfer42 (volume gun) is unchanged.
			;   Was: {if component "gun" ("robz_rl_hit_round")} for every round
			{if stuff "bullet"
				{if volume "gun" ("robz_rl_hit_round")}
				else component "gun"
				("robz_rl_hit_round")
			}
		}
	}
	{on blast
		{if tagged "robz_rl_on"
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": flag 2, a hit on any tube volume of the part gun (gun1 ..,
			;   any capitals) runs the tube row, not only a volume named gun (blast). Was: {if volume "gun"
			{if component "gun"
				; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": the blast layer adds to the tally by its band (header table
				;   "tally"). Was: {if min_energy 0.0002 ("robz_rl_break_gun")} (every layer over the ring guard broke it)
				;{if min_energy 0.0002 ("robz_rl_break_gun")}
				("robz_rl_blast" c(gun))
				{if tagged "rl_brk" ("robz_rl_break_gun")}
				;{if min_energy 4 ("robz_rl_cook_try")}	; 2026-12-06 owner (N-513, launcherfix round 2): "yes": a burst on a tube no longer cooks it off by itself, only a piercing fragment does (on pierce). Was: active, chance 1
			}
		}
	}
	{on fire "gun"
		("robz_rl_fired")
	}
	{on fire "gun2"
		("robz_rl_fired")
	}
	{on fire "gun3"
		("robz_rl_fired")
	}
	; 2026-12-17 review fix (N-838): overload. The repair of a mend (rl_mend) runs nothing, no lower handler either
	;   (tank.inc took robz_elev_jam off, vehicle.inc with_gun took gun_brake off and ran update_gun); every other
	;   repair runs the lower handlers first ({inherited}) and then this one, as before. Was: {on repair (inherit)
	;   with the tally line {if tagged "rl_mend" else <remove the tally>}.
	{on repair overload
		{if tagged "rl_mend"	; a mend of the engine's armour break: the tally and every handler stay as they were
			else
			{inherited}
			{if component "gun"
				; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": "The total resets on repair" (brief). A part the engine broke and
				;   {on break} mended (rl_mend) keeps its tally. New line, was: none
				; 2026-12-17 review fix: a near-miss mend (nm_mend, robz_nearmiss_cap.inc {on break overload}) keeps it too.
				;   Was: {if tagged "rl_mend" else <remove the tally>} (rl_mend now tested above)
				{if tagged "nm_mend" else {tags remove "rl_brk rl_d1 rl_d2 rl_d3 rl_d4 rl_d5 rl_d6 rl_d7 rl_d8 rl_d9 rl_d10 rl_d11 rl_d12 rl_d13 rl_d14 rl_d15 rl_d16 rl_d17 rl_d18 rl_d19 rl_d20 rl_d21 rl_d22 rl_d23"}}
				{if work "gun"
					{tags remove "gun_brake"}{weapon_work "gun" 1}	; 2026-12-22: the tag set in {on break} goes with the repair. Was: no tag
					{weapon_work "gun2" 1}
					{weapon_work "gun3" 1}
				}
			}
		}
	}
	; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": a launcher part broken by anything but this file (the engine's armour
	;   break of a thin tube on a pierce or a blast, a fragment or AT rifle row of another file) is mended at once: the
	;   hit is already on the tally (bullet_hit and blast run before the penetration, eBullet.cpp:915-1009,
	;   edamageblastwave.cpp:336-363 [V]). Its own break and the wreck carry rl_own and stay. New handler, was: none.
	; 2026-12-17 review fix (N-838): was the handler below (inherit): it mended every break of the part not tagged
	;   rl_own (other rules' designed breaks too) and the lower handlers ran on the mend.
	;{on break
	;	{if tagged "robz_rl_on"
	;		{if component "gun" ("robz_rl_mend" c(gun))}
	;	}
	;}
	; Now: only the engine's armour break (rl_eng, set below), for robz_rl_on and robz_rl_cased; overload, so a mend
	;   runs no lower handler; every other break runs them ({inherited}).
	{on break overload
		("robz_rl_eng_break" c(gun))
		; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": a launcher broken by any rule stops
		;   firing; the tag gun_brake keeps a stun end from giving it back. A break mended just above still works: nothing.
		;   np_sdkfz251_1w (car folder) has launchers on gun2 and gun3 too. Was: no row
		{if component "gun"
			{if work "gun" 1
				else
				{weapon_work "gun" 0}
				{weapon_work "gun2" 0}
				{weapon_work "gun3" 0}
				{tags add "gun_brake"}
			}
		}
	}
	; 2026-12-17 review fix (N-838): marks the engine's part break that follows (robz_rl_eng_mark). Inherit: every lower
	;   handler runs first, so a lower rule that breaks the part here is not mended (the part no longer works). New
	;   handler, was: none.
	{on break_armor
		("robz_rl_eng_mark" c(gun))
	}
	{on "robz_rl_wreck"
		{tags remove "rl_brk rl_d1 rl_d2 rl_d3 rl_d4 rl_d5 rl_d6 rl_d7 rl_d8 rl_d9 rl_d10 rl_d11 rl_d12 rl_d13 rl_d14 rl_d15 rl_d16 rl_d17 rl_d18 rl_d19 rl_d20 rl_d21 rl_d22 rl_d23"}	; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": the tally ends with the launcher. New line, was: none
		{tags add "rl_own"}	; 2026-12-17 (N-838): {on break} keeps this destroy (it runs through broken). New line, was: none
		{if work "gun" {components "gun" destroy}
			else broken "gun" {components "gun" destroy}
		}
		{tags remove "rl_own"}	; 2026-12-17 (N-838). New line, was: none
		{weapon_work "gun" 0}
		;{weapon_work "gun2" 0}	; was, 2026-12-17 N-838: no def in the rule has a launcher on gun2 or gun3 (header, table "who")
		;{weapon_work "gun3" 0}	; was, 2026-12-17 N-838
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F2): a towed launcher (prop cannon: nebelwerfer42, 44m_buzoganyveto) whose gun is now black goes to
		;   robz_cf_out (rule D) by the cannon.inc event robz_cf_black; vehicle launchers have no such event: unchanged. Was: black gun, unit alive
		{call "robz_cf_black"}
	}
}

{"m4calliope"
	{on bullet_hit
		{if tagged "robz_rl_on"
			{if volume "guns"
				; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": the hit adds to the tally of the rack, which breaks when it is full
				;   (header table "tally"). Was: ("robz_rl_break_guns") on every hit
				;("robz_rl_break_guns")
				("robz_rl_round" c(guns))
				{if tagged "rl_brk" ("robz_rl_break_guns")}
				;("robz_rl_hit_round")	; 2026-12-06 owner (N-511, launcherfix): "yes but it should require penetration of the ammo if it is loaded as the cutoff for the no explosion cook off": the cook-off test moved to {on pierce} below. Was: active here
			}
		}
	}
	; 2026-12-06 owner (N-511, launcherfix): "yes but it should require penetration of the ammo if it is loaded as the cutoff for the no explosion cook off"
	;   (it is written out): the rack cooks off only when the round pierces a tube volume into the rockets.
	;   New handler, was: none (the test ran in bullet_hit).
	{on pierce
		{if tagged "robz_rl_on"
			{if volume "guns"
				("robz_rl_hit_round")
			}
		}
	}
	{on blast
		{if tagged "robz_rl_on"
			{if volume "guns"
				; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": the blast layer adds to the tally by its band (header table
				;   "tally"). Was: {if min_energy 0.0002 ("robz_rl_break_guns")} (every layer over the ring guard broke it)
				;{if min_energy 0.0002 ("robz_rl_break_guns")}
				("robz_rl_blast" c(guns))
				{if tagged "rl_brk" ("robz_rl_break_guns")}
				;{if min_energy 4 ("robz_rl_cook_try")}	; 2026-12-06 owner (N-513, launcherfix round 2): "yes": a burst on a tube no longer cooks it off by itself, only a piercing fragment does (on pierce). Was: active, chance 1
			}
		}
	}
	{on fire "gun2"
		("robz_rl_fired")
	}
	; 2026-12-17 review fix (N-838): overload, as the robz_rl block. Was: {on repair (inherit) with the tally line
	;   {if tagged "rl_mend" else <remove the tally>}.
	{on repair overload
		{if tagged "rl_mend"	; a mend of the engine's armour break: the tally and every handler stay as they were
			else
			{inherited}
			{if component "guns"
				; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": "The total resets on repair" (brief). A mended engine break
				;   (rl_mend) keeps its tally. New line, was: none
				; 2026-12-17 review fix: a near-miss mend (nm_mend) keeps it too. Was: {if tagged "rl_mend" else <remove the tally>}
				{if tagged "nm_mend" else {tags remove "rl_brk rl_d1 rl_d2 rl_d3 rl_d4 rl_d5 rl_d6 rl_d7 rl_d8 rl_d9 rl_d10 rl_d11 rl_d12 rl_d13 rl_d14 rl_d15 rl_d16 rl_d17 rl_d18 rl_d19 rl_d20 rl_d21 rl_d22 rl_d23"}}
				{if not "roof_broken"
					{if work "guns" {weapon_work "gun2" 1}}
				}
			}
		}
	}
	; 2026-12-05 owner: "Rocket tube thicknesses should be adjusted and be easy to break": tank.inc m4calliope now calls
	;   this on an armour break of the rack (was: tear_guns, the rack torn off for good on any armour break)
	; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": an armour break of the rack is the same hit the tally already counted
	;   (bullet_hit or blast), and once a tube spot is worn every later hit there breaks the armour again, so it no
	;   longer breaks the rack by itself; the engine's own part break that comes with it is mended by {on break}.
	;   Was: ("robz_rl_break_guns") below, active
	{on "robz_rl2_armor"
		{if tagged "robz_rl_on"
			;("robz_rl_break_guns")
		}
	}
	; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": as the robz_rl block, for the rack part guns. New handler, was: none
	; 2026-12-17 review fix (N-838): was the handler below (inherit), as in the robz_rl block.
	;{on break
	;	{if tagged "robz_rl_on"
	;		{if component "guns" ("robz_rl_mend" c(guns))}
	;	}
	;}
	{on break overload
		("robz_rl_eng_break" c(guns))
		; 2026-12-24 (N-925): a rack broken by any rule (crash, flying stone) stops firing, as the robz_rl block. A break mended just above
		;   works again: nothing. Was: no row, the red rack kept firing until a save was loaded
		{if component "guns"
			{if work "guns" 1
				else
				{weapon_work "gun2" 0}
			}
		}
	}
	; 2026-12-17 review fix (N-838): as the robz_rl block, for the rack part guns. New handler, was: none.
	{on break_armor
		("robz_rl_eng_mark" c(guns))
	}
	{on "robz_rl_wreck"
		{tags remove "rl_brk rl_d1 rl_d2 rl_d3 rl_d4 rl_d5 rl_d6 rl_d7 rl_d8 rl_d9 rl_d10 rl_d11 rl_d12 rl_d13 rl_d14 rl_d15 rl_d16 rl_d17 rl_d18 rl_d19 rl_d20 rl_d21 rl_d22 rl_d23"}	; 2026-12-17 owner (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage needed to shift": the tally ends with the rack. New line, was: none
		{tags add "rl_own"}	; 2026-12-17 (N-838): {on break} keeps the tear (its destroy runs through broken). New line, was: none
		{call "tear_guns"}
		{tags remove "rl_own"}	; 2026-12-17 (N-838). New line, was: none
	}
}
