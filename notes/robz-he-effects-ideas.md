# HE hits that do not go through: what more could wear a tank down or cost it time

**State 2026-12-22: number 4 (turret stuck) and number 6 (engine stall, 10 s instead of the 4 s below) are built, open item N-869. The owner said the mod already has most of the others; they are not built (N-866).** Copy of E:/arsenal-tmp/robzplan/out/he-effects.md.

2026-12-22. Answer to the question "What more degradation or delay effects can be done?". Nothing in the mod was changed.

Nothing here was run in the game. Every number marked "estimate" is a proposal, not a measured figure.


## Short answer

Seven effects are worth building. They fall in two groups.

| # | Effect | What the player sees | Kind |
|---|---|---|---|
| 1 | Engine overheats later | Steam from the engine; about a minute later the engine stops. | delay |
| 2 | Limping tank | A tank with worn engine, gearbox or tracks drives slower. | degradation |
| 3 | Stuns last their full time | A shocked crew stays shocked; a small second hit no longer wakes it early. | delay (repair of a fault) |
| 4 | Turret stuck for a while | The turret stops turning, then the crew frees it. | delay |
| 5 | Sight knocked out | The main gun stays silent for some seconds, once per tank. | delay |
| 6 | Worn engine stalls | A worn tank halts for a few seconds when it is hit again. | both |
| 7 | Short daze from 75 to 128 mm | The tank freezes for a few seconds, more often than now. | delay |

My pick: build 3 first, because 4, 5 and 6 need it. Then 1 and 2, which add the most. Number 7 has the weakest historical support.


## Three facts that change the plan

1. **A worn part cannot be repaired.** The game repairs only parts that are already broken (tank.inc, comment above "on repair"). So a slow-down from wear stays until the part breaks and is repaired. An overheating engine also cannot be saved by a repair during the minute before it stops.

2. **A normal move order already runs at 0.67 of top speed.** Only a "run" order uses 0.92. A limit of 0.67 is therefore felt only on run orders. The next limit, 0.45, is felt on every order: about one third slower than a normal move.
   Source: s_movementModes in game/interface/eActions.cpp, line 146; speeds in game/entity/eChassisVehicle.cpp, lines 550-552.

3. **The speed limit does not hold a tank that the player drives directly.** In the AS64 source the limit is skipped for tracked vehicles in direct control (eChassisVehicle.cpp line 1090, eChassisTrack.cpp line 54). The existing "Drive Train Damaged: Top Speed Cut" has the same gap. Test this in both games.


## One change most of these need first

Today at least four separate places give the turret back after a stun, and more give the gun back. Each checks only its own case. A new turret freeze or gun hold would be ended early by the next stun that runs out.

The fix is one shared "may it work again?" check each for the turret, the gun and the tracks:

- Turret: add the new freeze and stun tags to the existing "update_turret" in tank.inc, and call it from every release.
- Gun: a new shared check, also used when the gun changes its firing mode.
- Tracks: the same, in front of the existing "update_moveable".

Places to change: crew_shock in tank/general_scripts_defines.inc (from line 346); tank.inc near lines 583-635, 841-875 and 1812-1866; robz_crash_stall in robz_crash.inc (line 111).


## The effects, best first

### 1. Engine overheats later

- **Player sees:** steam from the engine, then about a minute later the engine stops.
- **Trigger:** a direct HE hit on the engine plate that is not strong enough to destroy the engine at once (bands l2, l1 and f3). Any shell size; the plate thickness decides the band.
- **Size:** chance 0.25 in bands l2 and l1, 0.10 in f3. Stops after 60 s (estimate). The engine is red and can be repaired.
- **In reality:** well supported.
  - Splinters of a British 25-pounder shell holed a Tiger's radiator; the tank would overheat within five minutes. https://www.tankarchives.com/2023/02/tiger-tiger-burning-bright.html
  - A Tiger battalion lost 14 engines after shelling made the radiators leak, in one week of September 1943. https://irontime.substack.com/p/a-victim-of-propaganda-tigers-in
  - The 60 s is an estimate. The trial allows up to five minutes, which is long for a match.
- **How it is built:**
  - A new event in tank/safeties/safety_modules.inc, called from the engine rows of robz_modules_rear, _side and _front.
  - Words: tags add, view start "smoke1" (white steam, already on tanks), delay 60, then "if work engine" and components "engine" break.
  - A second hit while it runs does nothing, so the clock is not reset.
  - An engine repair (tank.inc, "on repair") clears the tag. This matters when the engine broke for another reason and was mended meanwhile.
- **Risk:** low. It must not call the "full engine pool" event at the end, because that turns an already broken engine black. In 121 of 174 tank folders the main file names an engine volume; the others may inherit one or may never roll this. Check before building.
- **Overlap:** none. Engine wear and engine destruction stay as they are.

### 2. Limping tank

- **Player sees:** a battered tank drives slower.
- **Trigger:** wear of the engine, gearbox or a track: steps 5-7 = first level, steps 8-9 = second level.
- **Size:** first level 0.67 of top speed, second level 0.45 (the game's own fixed levels; the steps are an estimate). It stays until the worn part breaks and is repaired.
- **In reality:** running gear was the most common damage: 21 Tigers in that same week. https://irontime.substack.com/p/a-victim-of-propaganda-tigers-in . The size of the speed loss is an estimate.
- **How it is built:**
  - One new event "robz_speed_update" in safety_pool.inc, run after each wear step and after a part's pool is emptied.
  - Words: movement_limit normal, slow or fast. The original game uses normal and fast (car.inc 325-333); the mod already uses slow.
  - A tank with the permanent suspension damage (tag mod_susp_gone) must always stay at slow.
- **Risk:** medium.
  - Direct driving probably escapes the limit (fact 3).
  - When the limit is lifted, the tank speeds up only at the next move order.
  - Leave out vehicles with wheel parts: car.inc sets their limit itself and would undo it.
- **Overlap:** partly with "Drive Train Damaged: Top Speed Cut", which comes at once from a hard hull hit. This one comes from wear.

### 3. Stuns last their full time

- **Player sees:** a crew that is badly shocked stays shocked for the full time.
- **Trigger:** two stuns that overlap. Today a 1 s stun from a near burst can end a 15 s stun from a 150 mm hit.
- **Size:** no new numbers. All stun lengths stay; the longest one running wins.
- **In reality:** a rule repair, no source needed. The stun lengths themselves are estimates.
- **How it is built:**
  - One named event per stun length, so the same length restarts instead of running twice.
  - Each event holds its own tag. The crew is released only when no such tag is left.
  - Change crew_shock, the near-burst stun (blast_damage_contusion, tank.inc from line 1790) and the two stuns after a penetration (tank.inc near 583 and 841).
  - Words: tags, delay, call. All are already in use.
- **Risk:** low to medium. Rapid fire can hold a tank longer than today. Look at fast-firing guns in a test. The waiting smoke launch follows the stun tag and must still start.
- **Overlap:** it corrects the existing stun, it does not add one.

### 4. Turret stuck for a while

- **Player sees:** the turret stops turning, then works again without a repair truck.
- **Trigger:** a direct HE hit on the turret in bands l2, l1 and f3. These are the hits that today roll 0.4 for "Turret ring jammed".
- **Size:** split that 0.4 into 0.25 for a 30 s freeze and 0.15 for the present jam that needs a repair (estimate). The total stays the same, and lasting turret breaks become rarer.
- **In reality:** a 1945 trial found that shells from 6-pounder size up, AP or HE, that strike low on the Panther's mantlet may jam the turret. https://tankandafvnews.com/tag/panzer-v/ . The 30 s is an estimate; no source gives a time.
- **How it is built:** a new event beside robz_mod_ring_jam in safety_modules.inc. Words: ik_enable "turret" 0 (original tank.inc line 70), delay 30, then update_turret. A repair of the turret drive ends it early.
- **Risk:** low once the shared turret check exists. Without it, any stun that ends would free the turret. The 90 s gun elevation jam does not have this problem, because stuns do not touch elevation; so it cannot simply be copied.
- **Overlap:** it replaces part of the existing ring jam.

### 5. Sight knocked out

- **Player sees:** the main gun stays silent for some seconds while the crew changes to the spare sight.
- **Trigger:** the existing hidden sight roll: a front turret hit, chance 0.3 in band h and 0.6 in band d. Today it does nothing.
- **Size:** main gun off for 25 s, once per tank (estimate).
- **In reality:** partly supported. A post-war column on 155 mm tests says bursts near a tank often damaged its outside sighting parts. https://www.strategypage.com/htmw/htmurph/articles/20030905.aspx (taken from the earlier research, not reopened). The week of the Tiger battalion lists 9 broken driver's vision parts, but no gun sights. The time is an estimate.
- **How it is built:** in robz_mod_sight, safety_modules.inc. Its tag already allows it only once per tank. Words: weapon_work "gun" 0, delay 25, then the shared gun check. Machine guns keep working.
- **Risk:** medium. The gun is switched on again in about 20 places in the tank and vehicle scripts, some of them for guns with two firing modes. All that can run during the hold must use the shared check. Loading goes on during the hold, so 25 s is not added on top of a reload.
- **Overlap:** hits of 149 mm and up already stop the guns for 12 to 15 s, so there only about 10 s are new.

### 6. Worn engine stalls

- **Player sees:** a worn tank halts for a few seconds when it is hit again.
- **Trigger:** a direct HE hit on the engine or gearbox when that part is at wear step 5 or more.
- **Size:** chance 0.3, halt 4 s (estimate).
- **In reality:** estimate. No source was found for a short stall from a hit.
- **How it is built:** copy robz_crash_stall (robz_crash.inc line 111), the 3 s stall after ramming. Words: chassis_work 0, delay 4, then the shared track check.
- **Risk:** low. The ramming stall does not look at the near-burst stun (tag stopped1), so it can end that one early. Fix that in the same step.
- **Overlap:** hidden while a stun runs. It adds to effect 2, so build 2 first and see if this is still wanted.

### 7. Short daze from 75 to 128 mm

- **Player sees:** the tank freezes for a few seconds after a hard hit.
- **Trigger:** a direct HE hit of 75 to 128 mm that reaches the plate hard: bands l2, h and d. Thick plates stay in the lower bands and give nothing.
- **Size:** chance 0.15 / 0.30 / 0.50 for l2 / h / d; 3 s for 75 to 94 mm, 4 s for 95 to 105 mm, 6 s for 114 to 128 mm (estimate).
- **In reality:** estimate. The evidence is thin:
  - One source tells of a 210 mm hit that killed or wounded three of six men and burned the tank. Its two "contused" men came from near misses. https://tankarchives.com/2019/06/big-caliber.html
  - No source gives a time, or shows a daze from 75 to 128 mm.
- **How it is built:** one call of crew_shock per class in safety_pool.inc, robz_pool_direct, while the band tag is still set.
- **Risk:** medium for balance. Quick-firing 75 mm guns could hold a medium tank in place. It needs effect 3 and a pause of about 15 s between two dazes.
- **Overlap:** the stun exists but is rare at this size: 0.08 per hit at 105 mm against 1.00 at 150 mm (robz-heavy-he-final-compare.md). This fills the step between them.


## Rules that hold for all seven

- **Original game 3.262:** the action words are in the 3.262 program file, and the mod already uses them. The details of how they behave come from the AS64 source and are assumed to be the same in 3.262.
- **Multiplayer:** hits, chances and delays run on every machine in the same step with one shared random number, so they should not cause a desync. No effect uses a per-player roll. Still needs one test with two PCs.
- **Several hits:** each delay must sit in one named event. Written into several places it would run several times over.
- **Vehicle dies meanwhile:** every ending tests that the part still works and that the vehicle is not marked destroyed.
- **Crew changes meanwhile:** effects on the machine carry on, which is right. A stun also carries on for a new crew, as today.
- **No new flags:** the notes count 120 of 128 used. Use tags.
- **Only direct hits** at first, not near bursts. Then an engine or turret is never touched by a burst that has no clear path to it.
- **Text:** one line when a real effect starts, none for wear itself.
- **The owner's fixed rules are kept:** no gun is destroyed by small HE near bursts, the mantlet plate is not touched, no part is torn off, no stowage factor, no class words for wear, no tree contact.


## Looked at and dropped or parked

| Idea | Why not |
|---|---|
| Slowly turning turret | The script can only stop or free the turret. Repeated short stops would jerk and keep a timer running on every tank. |
| Slower loading with a worn gun | Only possible as a stop after every shot, set for each gun, against about 20 places that switch the gun on. Effect 5 gives most of it. |
| Hull machine gun knocked out | Real: 122 mm HE tore the ball mount bolts off a Tiger II (https://www.tankarchives.com/2013/03/is-2-vs-german-big-cats.html). Parked: the hull gun has a different name per unit, and each stun ending switches all machine guns on. |
| Panther driver's roof blown in | Real, but it kills the driver, so it is damage and not a delay. Needs a roof value per unit. |
| Dust cloud that blinds the crew | It would also hide the tank from the enemy. |
| Repair blocked for a time | Works, but there is no source, and it may be switched back on for a vehicle whose crew has bailed out. |
| Orders dropped by a stun | Works, but it only annoys the player. |
| Seat switched off for a time | Same result as a stun with more risk for the crew's behaviour. |
| Radio or intercom out | Common in reality (17 Tigers in that week), but the game has nothing that depends on it. |
| Fuel leak | Would lead to fire; the notes say fuel tanks never start one. |
| Later gearbox failure | No source. Effects 2 and 6 cover the gearbox. |


## Already in the mod

- Crew stun from a direct HE hit (5 to 11 s by shell size; 12 or 15 s for 149 mm and up).
- Crew stun from a near burst (1, 5 or 6 s).
- Pieces of armour flying off inside: crew killed, ammunition fire, knock-out.
- Hidden wear for each part; a full pool breaks the part or knocks the tank out.
- Turret ring jammed (repairable) or bent (for good).
- Gearbox and engine destroyed by hard hits.
- Suspension damage: top speed cut for good.
- Gun barrel damaged or destroyed.
- Gun elevation stuck for 90 s when the mantlet is worn.
- Tracks and wheels broken.
- Electrical and engine fires.
- Damage to parts from near misses of 150 mm and up.
- A small worn-tank fire roll at step 8, and a slightly higher engine fire chance from step 6.


## Not possible without an engine change

- Turret turning at half speed.
- A longer reload time or a wider aim spread as a value.
- Shorter sight range, or a darkened sight, for one vehicle.
- A plate that gets thinner in play. Raising wear or chances is the only stand-in.
- A part that is half damaged. A part is whole, red or black.
- Repairing a part that is worn but not broken.
- Any speed limit other than 0.45, 0.67 and 0.92 of top speed.


## Checks to run in the game before calling any of this done

1. Does a speed limit hold a directly driven tank, in 3.262 and in AS64?
2. Two overlapping stuns: does the longer one win?
3. Break and repair the engine while the overheating clock runs: does it stay mended?
4. Two PCs: no desync after ten hits with these effects.


## Limits of this check

- safety_pool.inc was being edited by another job while this was written, so its places are named, not numbered.
- The three trial and unit report pages under effects 1, 2 and 4, the Tiger II page and the 210 mm page were reopened through a summarising tool. Check a figure on the page before quoting it in the notes.
