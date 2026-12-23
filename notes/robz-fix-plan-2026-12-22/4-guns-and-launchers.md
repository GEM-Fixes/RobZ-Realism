# Rocket launchers, towing, paradrop, muzzle blast

Part of [the fix plan of 2026-12-22](../robz-fix-plan-2026-12-22.md). **State: the data edits are BUILT 2026-12-22, not run in the game** (N-917, N-851). Not applied: B-4 and Br-5 tow eyes.
Engine edits 1c and 1d: as2 pull request 213, not compiled. The empty launcher after a resupply: pull request 473.
Item 5 is built in another form: five weak layers that hurt only soldiers, not a blast that is off.

Checked against the mod files and the as2 1.3.0 engine code. Nothing was changed, nothing was run in the game.
All mod paths start at `robz realism mod 1.31.0/resource/`. Files are CRLF. Indents are tabs. Work each file from the bottom up.
[V] = read in code or data. [T] = needs a game run.

| item | verdict | what to do |
|---|---|---|
| 1. Launchers stop firing | real, several causes | repack, alert script, two engine edits; the test in the first report was wrong |
| 2. Soviet launcher trucks, collision and repair | footprint fault is real; the failed repair is [T] | 7 edits, all correct |
| 3. All cannons towable | real, 2 wheeled guns | 2 edits; leave B-4 and Br-5 out |
| 4. M8 paradrop crew far away | real, also the 57 mm | 8 edits, all correct |
| 5. Guns hurt by their own muzzle blast | real | 4 edits, all correct |

---

## 1. Launchers stop firing

**Causes**
- Old "any hit breaks the launcher" rule: the repo replaced it on 2026-12-17 (N-838). A game copy packed before that still has it. Repack first.
- Frozen salvo [V by reading, T in game]: when a launcher gets a new target beyond its range during a salvo, the shooter leaves early every tick
  with the trigger still held. The launcher cannot fire, move or take a new attack. as2 1.3.0 still has this code.
- Part load [V by reading, T]: when a salvo runs dry early, the reload starts while the trigger is held, so the vehicle is locked for the whole reload.
- Calliope [V by reading, T]: the automatic reload looks only at the weapon in use, and after an order that is the 75 mm.

**Corrections to the first report**
- Its test with a BM-13 and a far tank would probably not reproduce the freeze. Trucks refuse a target they have no firing solution for,
  and on flat ground the BM-13 reaches about 294 m, less than its 330 m range.
- Towed launchers freeze most easily (Nebelwerfer 41 and 42, sWG 41, Land Mattress): their attack order turns the gun to the target with no range check.
- "For good" is too strong: an aim order inside the range may free it [T].
- Its engine condition (`m_burstLeft == 0 &&`) could let a salvo start out of range after a resupply. Corrected below.

### Edit 1a. `set/interaction_entity/robz_rocket_launchers.inc` line 422 (do this one first)
Old:
```
		{delay 3 {tags remove "rl_shot"}}
```
New:
```
		; 2026-12-22 (owner: launchers "randomly break and not reload/stop firing"): shot count and short-salvo alert.
		;   was: {delay 3 {tags remove "rl_shot"}}
		("robz_rl_salvo_shot")
		{delay 3 {tags remove "rl_shot"} ("robz_rl_salvo_check")}
```

### Edit 1b. Same file, insert before line 415 (`(define "robz_rl_fired"`)
```
; 2026-12-22: short-salvo alert. New defines, was: none.
;   rl_c1 rl_c2 rl_c4 rl_c8 rl_c16 = shot count. It starts at 32 minus the salvo, so a full salvo ends with no tag.
;   salvo sizes = {burst {min N}} of the weapon: Calliope 20, Land Mattress 16, BM-13 16, 8 cm 48-rail 16, BM-8 24, BM-31 12,
;   Panzerwerfer 10, Nebelwerfer 41 6. One and two rocket launchers are not counted.
; ALERT robz_rl_salvo_short: a salvo ended before its last rocket. Normal causes: part load, launcher broken, crew lost.
;   None of these and the launcher takes no more orders = the frozen salvo of the engine (eWeaponShooterBullet.cpp:72-81).
(define "robz_rl_salvo_start"
	{if tagged "robz_rlt_400" {tags add "rl_c8 rl_c4"}
		else tagged "robz_rlt_330" {tags add "rl_c16"}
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
```
Checked by script: brackets balance; the count ends at zero on the last shot for salvos of 6, 10, 12, 16, 20 and 24.
It prints to the console only. It also reports normal part loads. Nebelwerfer 42, sWG 41 and the Stuka half-tracks do not run this script.
Add both alert names to the alert list in the notes.

### Engine edit 1c. as2 `src/game/entity/eWeaponShooterBullet.cpp`, eBulletShooter::SetTrigger, lines 71-72
Old:
```
    // A noaiming weapon fires only while its target is within the weapon's range.
    if (CanFire() && m_weapon->GetStuff()->IsNoaiming()) {
```
New:
```
    // A noaiming weapon begins a salvo only while its target is within the weapon's range. A salvo that has begun goes on:
    // leaving here with shots left kept the trigger down (chassis locked, every later attack order dropped).
    const bool salvoRunning = m_trigger && m_burstLeft != 0;
    if (!salvoRunning && CanFire() && m_weapon->GetStuff()->IsNoaiming()) {
```

### Engine edit 1d. Same file, eBulletShooter::FireShot, lines 241-244
Old:
```
        if (m_weapon->GetOwner()->m_desc->m_tags.Has(Entity::g_tagVehicle)) {
            m_weapon->GetAmmo()->Reload();
            m_burstLeft = 0;
        }
```
New:
```
        if (m_weapon->GetOwner()->m_desc->m_tags.Has(Entity::g_tagVehicle)) {
            m_burstLeft = 0;
            // The trigger cannot be released while the weapon reloads: a salvo that ran dry early would lock the chassis
            // for the whole reload.
            if (m_weapon->GetStuff()->IsNoaiming()) {
                eShooter::SetTrigger(false);
            }
            m_weapon->GetAmmo()->Reload();
        }
```

### Engine idea 1e (Calliope, not written as an edit)
`src/game/entity/eActorWeaponry.cpp` lines 494-559: try the reload for every empty weapon of the vehicle, not only the one in use.
Do it for the others only when their crew seat is free, or the rack competes with the 75 mm.

The engine edits change the simulation: all players need the same build. Vanilla 3.262 keeps the fault; no safe data edit removes it.

**Test:** Nebelwerfer 41 or Land Mattress, salvo at the ground, and during it an attack click on ground far beyond range.
Before the engine edit the salvo stops and the alert shows. After it, all rockets go.

---

## 2. Soviet launcher trucks: collision and repair

The engine makes one flat rectangle around all obstacle volumes of a vehicle, at any height. A turned launcher makes it much bigger:
BM-13 from 5.94 x 2.13 m to 6.62 x 3.38 m, so repair points end up inside it [V, computed again]. That this is why repairs fail in play is [T].
All 7 edits were checked by script: text, line and brackets are right, and `{able {visible 0}{obstacle 0}}` is already used in the mod.

Side effect: route planning no longer sees a turned launcher. It sticks out 0.5 to 1.6 m, at 1.2 m height or more, so another vehicle can
drive against it. Contact and damage rules stay as they are.

File `entity/-vehicle/car/bm13/bm13.def`

Line 41, old:
```
		{component "turret"}
```
new:
```
		{component "turret"}
		{able {obstacle 0}} ; 2026-12-22 repair access: the launcher no longer widens the footprint that blocks soldiers and routes (still hit by bullets, blast and vehicles); was no able line
```

Line 46, old:
```
		{able {visible 0}}
```
new:
```
		{able {visible 0} {obstacle 0}} ; 2026-12-22 repair access: the launcher no longer widens the footprint that blocks soldiers and routes (still hit by bullets, blast and vehicles); was {able {visible 0}}
```

File `entity/-vehicle/car/np_bm31/np_bm31.def`

Line 37, old:
```
		{able {visible 0}}
```
new:
```
		{able {visible 0} {obstacle 0}} ; 2026-12-22 repair access: the launcher no longer widens the footprint that blocks soldiers and routes (still hit by bullets, blast and vehicles); was {able {visible 0}}
```

File `entity/-vehicle/car/bm8-48/bm8-48.def`

Line 80, old:
```
		{component "gun"}
```
new:
```
		{component "gun"}
		{able {obstacle 0}} ; 2026-12-22 repair access: the launcher no longer widens the footprint that blocks soldiers and routes (still hit by bullets, blast and vehicles); was no able line
```

Line 85, old:
```
		{component "gun"}
```
new:
```
		{component "gun"}
		{able {obstacle 0}} ; 2026-12-22 repair access: the launcher no longer widens the footprint that blocks soldiers and routes (still hit by bullets, blast and vehicles); was no able line
```

Line 90, old:
```
		{component "gun"}
```
new:
```
		{component "gun"}
		{able {obstacle 0}} ; 2026-12-22 repair access: the launcher no longer widens the footprint that blocks soldiers and routes (still hit by bullets, blast and vehicles); was no able line
```

Line 95, old:
```
		{component "turret"}
```
new:
```
		{component "turret"}
		{able {obstacle 0}} ; 2026-12-22 repair access: the launcher no longer widens the footprint that blocks soldiers and routes (still hit by bullets, blast and vehicles); was no able line
```

Better in the engine later: `eOrderBind.cpp` lines 687-704, eBindVolume::MakeApproachOrder compares a distance with a squared distance.
Compare squared with squared, and when no point can be reached take the nearest reachable place.

**Test:** BM-13 beside a house wall, launcher turned to the side, break a wheel, order a repair.

**Question for the owner:** the BM-13 launcher turns 90 degrees each way in `bm13.def` line 91, but its model says 40. Should it be cut to the real arc?
I believe that was about 10 degrees each way, but this needs a source.

---

## 3. All cannons towable

A gun can be hooked only if its model has the bone `link1`. Two real wheeled guns have none: the Type 89 150 mm and the DShK on its wheeled mount.
The Japanese card that brings the Type 89 with a tractor cannot hook it today. Mass, the tag "heavy tow" and the tractor class never block hooking.
In Enhanced the towed weight only slows the tractor; the Type 89 (13 t) behind a light tractor will be slow uphill.
In Classic only the BS-3 is dropped by weak tractors.

### Edit 3a. `entity/-vehicle/cannon/155gpf/155gpf.mdl`, insert after line 184
Lines 182-184 are the bone `support2`; line 185 closes `basis`.
```
		; 2026-12-22 owner: "All cannons should be towable": tow eye at the tip of the closed trails (closed rear about -121). Was: no bone link1, the gun could not be hooked
		{bone "link1"
			{Position -120	0	12}
		}
```
Corrected: the first report's comment gave the trail rear as -115.1, which is the open position. The value -120 is right.

### Edit 3b. `entity/-vehicle/cannon/dshk_stank/dshk_stan.mdl`, insert after line 202
Lines 195-202 are the bone `visor2`; line 203 closes `basis`.
```
		; 2026-12-22 owner: "All cannons should be towable": tow eye at the trail end (mesh rear -35.7). Was: no bone link1
		{bone "link1"
			{Position -36	0	5}
		}
```

### Not applied: B-4 and Br-5 (T3 of the first report)
They are tracked and drive themselves. The code that makes a towed gun follow is in the track chassis class, and I could not prove that these two
use it. They might hook and not follow. Try it only with a game run.

Also left alone: `maxson_fix` and `oerlikon_fix` do have wheels (the first report said no), but they are the fixed versions of guns that can be towed.
Crew-carried weapons and static guns stay as they are.

After the edits: run the clearance scripts tb1 to tb3 for these two guns, then hook, drive and unhook both in game. No earlier ruling is against this.

---

## 4. M8 howitzer paradrop: crew lands far away

The card brings 2 men. They take the first free seats, and those use drop paths 1 and 2, which end about 122 m and 112 m from the gun [V, computed again].
Paths 23 and 22 end at 8 m and 18 m. The 57 mm M1 has the same fault. The edits swap the paths; every path is still used once.

File `entity/-vehicle/airdrop/airborne_spawner/airborne_spawner_m8_howitzer.def`

Line 156, old:
```
("crew_human_no_turnoff" place(driver) bone(human1) door(human1) animation(1))
```
new:
```
("crew_human_no_turnoff" place(driver) bone(human23) door(human23) animation(23)) ; 2026-12-22 owner: "m8 at gun paradrop crew spawns very far away": drop path 23. Was: human1, animation 1
```

Line 157, old:
```
("crew_human_no_turnoff" place(passenger2) bone(human2) door(human2) animation(2))
```
new:
```
("crew_human_no_turnoff" place(passenger2) bone(human22) door(human22) animation(22)) ; 2026-12-22 owner: "m8 at gun paradrop crew spawns very far away": drop path 22. Was: human2, animation 2
```

Line 177, old:
```
("crew_human_no_turnoff" place(passenger22) bone(human22) door(human22) animation(22))
```
new:
```
("crew_human_no_turnoff" place(passenger22) bone(human2) door(human2) animation(2)) ; 2026-12-22 owner: "m8 at gun paradrop crew spawns very far away": drop path 2. Was: human22, animation 22
```

Line 178, old:
```
("crew_human_no_turnoff" place(passenger23) bone(human23) door(human23) animation(23))
```
new:
```
("crew_human_no_turnoff" place(passenger23) bone(human1) door(human1) animation(1)) ; 2026-12-22 owner: "m8 at gun paradrop crew spawns very far away": drop path 1. Was: human23, animation 23
```

File `entity/-vehicle/airdrop/airborne_spawner/airborne_spawner_m1_57mm.def`

Line 156, old:
```
("crew_human_no_turnoff" place(driver) bone(human1) door(human1) animation(1))
```
new:
```
("crew_human_no_turnoff" place(driver) bone(human23) door(human23) animation(23)) ; 2026-12-22 owner: "m8 at gun paradrop crew spawns very far away": drop path 23. Was: human1, animation 1
```

Line 157, old:
```
("crew_human_no_turnoff" place(passenger2) bone(human2) door(human2) animation(2))
```
new:
```
("crew_human_no_turnoff" place(passenger2) bone(human22) door(human22) animation(22)) ; 2026-12-22 owner: "m8 at gun paradrop crew spawns very far away": drop path 22. Was: human2, animation 2
```

Line 177, old:
```
("crew_human_no_turnoff" place(passenger22) bone(human22) door(human22) animation(22))
```
new:
```
("crew_human_no_turnoff" place(passenger22) bone(human2) door(human2) animation(2)) ; 2026-12-22 owner: "m8 at gun paradrop crew spawns very far away": drop path 2. Was: human22, animation 22
```

Line 178, old:
```
("crew_human_no_turnoff" place(passenger23) bone(human23) door(human23) animation(23))
```
new:
```
("crew_human_no_turnoff" place(passenger23) bone(human1) door(human1) animation(1)) ; 2026-12-22 owner: "m8 at gun paradrop crew spawns very far away": drop path 1. Was: human23, animation 23
```

**Test:** drop both guns; both men should land within 20 m.

---

## 5. Guns hurt by their own muzzle blast

The engine does not leave the shooter out of its own blast. The two largest muzzle effects still have an active blast; the smaller ones had it
switched off before. Computed again: the Type 89 can break its left wheel in every firing position, the Pak 44 its wheels in 13 to 14 of 84,
the ISU-122 and Brummbar a thin plate in a few. The 21 cm Morser is not hurt.

Side effect: these guns no longer hurt men or light objects near the muzzle, the same as all smaller guns today.
In the file each line starts with two tabs; keep them. The notes and comments that warn about this blast can be closed.

File `set/interaction_entity/muzzle.inc`

Line 313, old:
```
{blastwave c4 0.5 r0 2 r1 4 offset 0 0 -05 bone 	"Foresight1"}
```
new:
```
;{blastwave c4 0.5 r0 2 r1 4 offset 0 0 -05 bone 	"Foresight1"} ; 2026-12-22 owner: "Some guns damage themselves from their own muzzle blast": off like the smaller guns; the shooter is not excluded. Was: active
```

Line 325, old:
```
{blastwave c4 0.5 r0 2 r1 4 offset 0 0 -05 bone 	"Foresight1"}
```
new:
```
;{blastwave c4 0.5 r0 2 r1 4 offset 0 0 -05 bone 	"Foresight1"} ; 2026-12-22 owner: "Some guns damage themselves from their own muzzle blast": off like the smaller guns; the shooter is not excluded. Was: active
```

Line 402, old:
```
{blastwave c4 0.5 r0 2 r1 4 offset 0 0 -05 bone 	"Foresight1"}
```
new:
```
;{blastwave c4 0.5 r0 2 r1 4 offset 0 0 -05 bone 	"Foresight1"} ; 2026-12-22 owner: "Some guns damage themselves from their own muzzle blast": off like the smaller guns; the shooter is not excluded. Was: active
```

Line 414, old:
```
{blastwave c4 0.5 r0 2 r1 4 offset 0 0 -05 bone 	"Foresight1"}
```
new:
```
;{blastwave c4 0.5 r0 2 r1 4 offset 0 0 -05 bone 	"Foresight1"} ; 2026-12-22 owner: "Some guns damage themselves from their own muzzle blast": off like the smaller guns; the shooter is not excluded. Was: active
```

An engine option to leave the shooter out is possible, but vanilla needs this data edit anyway.

**Test:** fire the Type 89 and the Pak 44 ten times at several angles; the wheels must stay whole.
