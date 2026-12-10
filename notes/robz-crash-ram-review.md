# RobZ Realism: crash rule and ram volumes (review and fix, job crashram)

| item      | value                                                                                         |
|-----------|-----------------------------------------------------------------------------------------------|
| date      | 2026-12-10                                                                                    |
| status    | not run in the game                                                                           |
| owner     | "Make sure the collision script is equipped to handle this." (this = ram volumes)             |
| file      | resource/set/interaction_entity/robz_crash.inc (only file changed), 699 -> 748 lines (+49)          |
| backup    | E:/RobZ Realism/backups/crashram-2026-12-10/robz_crash.inc (sha1 962b077c...)                 |
| engine    | E:/as64_unbuilt/as2/src (read only); facts also in E:/arsenal-tmp/wave26/ram/recon.md          |

Tags: [V] read in the engine source or the data, [I] inferred, [T] needs a game run.

## 1. What the engine sends on a contact

- Each collision pair loops over every volume of A against every volume of B that takes part in contacts
  (game/entity/eGameEntityPhysics.cpp:338-357). Every penetrating volume pair calls Collide, and Collide calls
  Contact(0) and Contact(1) (:380, :414-416). So ONE crash gives many `{on contact}` events: one per touching
  volume pair, every physics tick while they overlap [V].
- Contact (:621-643) runs `{on contact}` on the OTHER side of `side`: value = impact = dot(contact normal,
  relative velocity) (:414), instigator = this side, volume = the receiver's OWN touched volume
  (:635 SetVolume(m_current[otherSide])), position = the contact point, direction and normal set. Both sides run,
  each sees its own volume [V].
- The ram (`volume "ram"`, eUnitTags.cpp:43) gets the contact bit only on the side that moves, is not simulated,
  passes the other (PassesContactRules :131-159, pass flag :283) and whose useRamVolume list has the other group
  (FindRamVolume :565-578). In RobZ colliders.set only truck, armored, tank.light/medium/heavy and train ever pass a
  ram group (canPush / canPushBroken / noContactWith); cars, bikes and guns never do, so their rams never go live [V].
  The pushed side starts simulation (:435) and is shoved off the ram.
- So when a ram is the touching volume: the PUSHER sees volume "ram"; the PUSHED side sees its own normal volume [V].
- Script words (game/interaction/eIA_If.cpp):
  - `volume "x"` tests the tags of the command volume (:203-217); a ram has the one tag "ram" (no RobZ ram has
    {Tags} or {Component}: 344 files read), so `{if volume "ram"}` tells a ram contact apart [V].
  - `component "x"`, `{component break}` use the part of the volume (:272-297, eIA_Actor.cpp:806-824): a ram has no
    part, so they are false / do nothing, silently [V].
  - `min_speed` = abs(value) in km/h, the closing speed along the normal of the touching pair (:418-430) [V].
  - `effector_velocity` = the instigator own velocity toward the receiver centre (:583-599), no volume in it [V].
  - `hit_side front/back` = the contact point ahead of or behind the receiver centre (:922-953); works for a ram [V].
  - `components "t" break` breaks every part whose tags hold t (eIA_Actor.cpp:886-906); part tags = the component
    name first, plus its {tags} (eActorComponent.cpp:88-96, :125-126) [V].

## 2. What the script did with a ram contact (before)

All vehicle families call robz_crash_hit through robz_crash_chain (tank.inc 2241/2375/2536/2694, car.inc 312,
moto.inc 127, railway.inc 314); guns call robz_crash_gun_hit (cannon.inc 1477-1532). For the PUSHER (volume "ram"):

| step of robz_crash_hit       | with volume "ram"                                                              |
|------------------------------|--------------------------------------------------------------------------------|
| crew thrown (%7)             | works (no volume in it)                                                        |
| crush (%0)                   | {component destroy} nothing; {if volume "body"} false: no wreck                |
| wreck (%1)                   | works                                                                          |
| disable (%2)                 | wheels break; touched part: nothing                                            |
| any part (%3)                | nothing at all                                                                 |
| wheel or track (%4, chance)  | chance rolled, then nothing: neither wheel nor track                           |
| front (%6)                   | touched wheel: nothing; front half: engine roll 0.3 works (hit_side)           |
| stall (%9), push (%10)       | work                                                                           |

What went wrong, by live pairs: a tank pushing a truck or a gun of g2 or heavier above 20 real km/h never lost its
track (0.15); a heavy tank pushing an enemy light tank (or any tank pushing a broken tank) never broke its own
track from 20; an armoured car pushing a crewless or enemy g3 gun or a broken armoured car above 20 lost no part;
a truck pushing a broken car or a g1 gun above 40 lost no wheel. No alert said so. The PUSHED side saw its own
volume and worked as designed [V script, I in game]. The 169 old ram.vol vehicles have behaved like this all along.

Margin and double count: the ram reaches 0.2-0.6 m past the hull, so it touches first; the pushed side is judged
at that first touch with the same speeds (both speed words do not depend on the volume). Real plates touch later
only if the pusher keeps up with the shoved body; then those events run too, as for any two touching plates. Guards
that existed: tag robz_crash_rolled (one wheel-or-track roll per 2 s), destroyed (one wreck), a break on a broken
part is skipped by the engine, robz_crash_pushed (1 s), robz_crash_stall.

## 3. What was changed (robz_crash.inc, new line numbers)

A ram contact counts as a hull contact of the pusher: the body for a touched-part step, one track for a wheel or
track step, once per 3 s per vehicle. Contacts on any other volume run exactly as before.

| line    | change                                                                                              |
|---------|-----------------------------------------------------------------------------------------------------|
| 35-40   | header: how a ram contact is handled                                                                |
| 77-78   | header alert list: two new alerts                                                                   |
| 157-186 | new defines robz_crash_ram_part (`{if volume "ram"}`: `{components "body" break}`) and              |
|         | robz_crash_ram_track (`{if rand 0.5}` trackleft else trackright); both guarded by tag               |
|         | robz_crash_ram_hit for 3 s                                                                          |
| 211-214 | crush step: `{if volume "ram"}` alert robz_crash_ram_crush + quiet wreck, as a body touch           |
| 220     | disable step: ("robz_crash_ram_part") after the wheels                                              |
| 223     | any-part step: ("robz_crash_ram_part")                                                              |
| 233-234 | wheel-or-track step: `else volume "ram" ("robz_crash_ram_track")` inside the existing chance roll  |
| 595-597 | robz_crash_gun_hit: `{if volume "ram"}` alert robz_crash_gun_ram, nothing else                      |

Speed bands, weights, chances and tables are untouched. The front step needed no change (hit_side works on a ram).
Left or right is a coin: the engine gives a contact only front or back (limits INT-07), never a side.

Checks (run from C:/dev/as64/src): ialint on the mod with --game AS2, before and after: identical output
(8 findings, all old; FLAG_TABLE 118 of 128, no new flag: only a tag was added). ide check on the file: 0 findings
before and after. sdllint on the file alone: 0 findings before and after. iasim (patched in memory so speeds are
numbers and con lines are kept; script in the job scratchpad):

| case                                                   | old                  | new                            |
|--------------------------------------------------------|----------------------|--------------------------------|
| medium tank pushes g3 gun, 25 km/h game, volume ram     | nothing              | one track broken (roll 0.15)   |
| same, volume trackleft / body (not a ram)              | trackleft / nothing  | same as old                    |
| heavy tank pushes light tank, 30, volume ram           | stall only           | stall + one track              |
| armoured car pushes g3 gun, 20, volume ram             | nothing              | body broken                    |
| truck hit on its own ram by a medium tank, 10          | nothing              | wrecked + robz_crash_ram_crush |
| g3 gun touched on its own ram                          | as before            | as before + robz_crash_gun_ram |
| medium tank pushes g3 gun below the band, volume ram   | nothing              | nothing                        |

## 4. Old ram, new box, no ram

- Old ram.vol (169) and new text box (167): the same volume name, the same rule, no difference to the script.
- No ram (guns, planes, boats, wrecks, cars without one): the touched volume is never "ram"; every line runs as
  before. Wrecks are skipped by the chain (tag destroyed). Guns: never live, alert only.
- Pushed side of any pair: unchanged.
- Cars and bikes have a ram but never pass a ram group, so their ram never touches; trains have the nothing table.
- Original AS2 and AS64: script words only (volume, tagged, tags, delay, rand, components, con); no engine change.

## 5. Alerts added

robz_crash_ram_crush and robz_crash_gun_ram, rows in notes/robz-script-alerts.md (section "Ram contacts in the
crash rule, crashram").

## 6. In-game checks to do [T]

1. Medium tank at full speed into an enemy crewless 76 mm or heavier gun (g3): about 1 in 7 crashes a track of the
   tank breaks; the gun is wrecked as before. Console: no ROBZ-ALERT.
2. Heavy tank into an enemy light tank above 20 real km/h: both lose a track (striker one at random), both stall
   above 40.
3. Armoured car into an enemy crewless light gun above 20: the car body breaks (it stops).
4. Two friendly tanks passing: nothing (ram not live).
5. game.log: no "Invalid volume", no ROBZ-ALERT robz_crash_ram_crush / robz_crash_gun_ram.

## 7. Open points

- Track part tags: properties/vehicle.ext gives trackleft / trackright the tag "track", but tank_unarmed.ext
  components_tank does not. On a tank built from components_tank a real (non-ram) track touch fails
  `{if component "track"}` and breaks nothing; the ram path names the parts and works. Not changed here [I].
- Body break on the pusher (armoured car, truck) stops the vehicle: that is the existing "any touched part" rule
  for a body touch, but it is harsher than a bumper hit. Owner call whether a ram should map to the body.
- Wheeled pusher, wheel step: nothing (a body touch does nothing in that step; one wheel cannot be named
  generically). Owner call.
- One crash may still count twice when a real plate touches more than 2 s after the ram roll (robz_crash_rolled
  lasts 2 s, robz_crash_ram_hit 3 s): only for a long push above the band.
- No alert for a ram step on a vehicle with no body or track part: over the alert cost rule (note in the alerts
  file).
