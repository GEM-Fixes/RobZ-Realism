# Armour sheet review guide, part 5: the components explained

A glossary of the part names you see on the sheets in `current/`, and what each part does in the game.
Written 2026-12-10 for a person who knows WW2 vehicles, not the tool or the engine. Read parts 1 to 4 first.

Sources: the mod's `properties/tank_unarmed.ext`, `set/interaction_entity/tank.inc`, `tank/general_scripts_defines.inc`,
`car.inc`, `cannon.inc`, `vehicle.inc` (all read, not run); the engine notes in `modweb/` (damage, formats); 20 sheets
from every folder; a count of `{Volume "..."}` names in the 1243 `.mdl` files of the mod.
"Not confirmed" = read nowhere or only guessed from the name. Nothing in this part was tested in the game.

## 1. What a volume is

A volume is a simple shape the game uses to decide what a shot hits. It is not the visible model you see in the game;
it is a rough shell laid over it, made of a box, a cylinder, a sphere or a low-poly mesh (`.vol` file). It is fixed to
a bone, so a turret volume turns with the turret. Each volume has a name, and each of its six sides (front, top, left,
right, rear, bottom) has its own thickness in mm. A box face reads the side it faces. A mesh face reads the side
the modder marked on it. A cylinder or sphere reads its front value all round (part 4, section 1).

When a shell flies, the game finds every volume its path crosses, nearest first. At each one it takes the thickness of
the face it enters, makes it thicker for the slope of that face, and compares it with the shell's penetration at that
range. If the shell gets through, it goes on to the next volume behind; if not, it stops or bounces. A script then
reads the name and tags of the volume that was hit or pierced and rolls the damage: crew hit, fire, part broken.
So the mm on the sheet decide IF a shell gets in; the name and tags decide WHAT happens next.

Two words used below:

- **Part** (the engine says "component"): a thing that can be broken (yellow) or destroyed (red) and repaired: engine,
  turret, gun, trackleft. Several volumes can belong to one part (`body1` to `body5` all belong to part `body`).
- **Broken / destroyed**: both can be repaired; repair times per part are set in `tank_unarmed.ext`.

## 2. Tables by group

Thickness ranges are the ones printed on the sheets read; "Expect" says where and how big the part should be.

### 2.1 Hull

| Name on sheet    | Real part           | In game when pierced                       | Expect on the sheet            |
|------------------|---------------------|--------------------------------------------|--------------------------------|
| `body`           | Main hull box       | tank.inc: crew kill rolls (driver, loader, | The biggest shape; tanks       |
|                  |                     | gunner, commander); ammunition fire roll   | 10-150 mm front, halftracks    |
|                  |                     | by rack zone; electrical fire roll         | 5-15, trucks about 2           |
| `body1..n`       | One hull plate or   | As `body` only when the def tags it        | Glacis, lower nose, sides,     |
|                  | zone (glacis, nose, | `body`. Also: knock-out roll, transmission | deck, belly as separate        |
|                  | belly)              | roll by hit side, hull break (crew bail),  | shapes, each with its own mm   |
|                  |                     | short crew shock (stops, turret jams, guns |                                |
|                  |                     | silent)                                    |                                |
| `cabin`          | Truck cab           | car.inc: break turns the cab seats off,    | Front of a truck, about 2 mm   |
|                  |                     | smoke; a bullet breaks the glass           |                                |
| `bodyback`       | Truck bed           | A blast on it can wreck the truck          | Rear of a truck, about 2 mm    |
|                  |                     | (blast_body)                               |                                |
| `bay`,           | Open crew bay and   | Not confirmed (no script names them)       | Halftrack rear; floor 1-8 mm   |
| `bay_floor`      | its floor           |                                            |                                |
| `body_l`,        | Boat hull sides and | Not confirmed (no boat script read)        | `lcvp`: sides 6.4, stern 20    |
| `body_r`,        | stern               |                                            |                                |
| `body_rear`      |                     |                                            |                                |

Why hulls are split: one volume has only six thickness slots. A real hull has a thick glacis, a thinner lower nose,
a thin deck and a thin belly. The modder cuts the hull into `body1`, `body2` .. so each plate gets its own figure.
Spall (fragments inside when a shell does NOT get through) comes only from body, engine and turret hits.

### 2.2 Turret

| Name on sheet    | Real part           | In game when pierced                       | Expect on the sheet            |
|------------------|---------------------|--------------------------------------------|--------------------------------|
| `turret`         | Turret or casemate  | Crew kill rolls; turret drive damaged or   | On the hull top, middle or     |
|                  |                     | destroyed (cannot turn); vertical drive    | front; front 16-150 mm, roof   |
|                  |                     | (gun cannot elevate); gun break; turret    | 10-40                          |
|                  |                     | destroyed by chance; crew shock            |                                |
| `turret1..n`     | Turret plates       | As `turret` only when the def tags it so   | Parts of the same turret shape |
| `cupola`         | Commander's cupola  | No shell shatter roll; else by its tags    | Ring on the roof, pz4h 50/8    |
| `mgun_turret`,   | MG turret or MG     | Not confirmed                              | Small, 8-15 mm                 |
| `mgun_shield#`   | shield              |                                            |                                |

On a towed gun `turret` is the top carriage that turns, about 7 mm (`pak40`). It is not a tank turret.

### 2.3 Gun, mantlet, barrel

| Name on sheet    | Real part           | In game when pierced                       | Expect on the sheet            |
|------------------|---------------------|--------------------------------------------|--------------------------------|
| `gun`, `gun#`    | Barrel              | Gun broken, or destroyed after a big hit.  | Long thin cylinder forward;    |
|                  |                     | No spall                                   | one mm all round (tanks 26-54, |
|                  |                     |                                            | guns 5-33)                     |
| `mantlet`,       | Gun mantlet         | Gun broken or destroyed; no turret damage  | Block round the barrel root at |
| `mantlet1`,      |                     | by itself (owner 2026-12-06). `mantled` is | the turret front; 10-180 mm,   |
| `mantled`        |                     | an old spelling the scripts treat the same | often one figure on all faces  |
| `plate_mantlet`  | Thin plate behind   | A shell that goes on through it runs the   | Dashed `i#`, 0.1 mm all sides  |
|                  | the mantlet         | turret rows                                | (16 tanks)                     |
| `gun_rot#`       | Gun cradle or mount | Not confirmed                              | Block at barrel root, 7 mm     |
| `gun_breech`     | Breech              | See 2.5                                    | Dashed `i#`                    |

### 2.4 Engine, fuel

| Name on sheet    | Real part           | In game when pierced                       | Expect on the sheet            |
|------------------|---------------------|--------------------------------------------|--------------------------------|
| `engine`         | Engine and its room | Tank: fire roll (petrol chance 0.10 small  | Tank: hull rear, often a       |
|                  |                     | rounds, 0.25 others); engine broken or     | dashed `i#`; truck: front,     |
|                  |                     | destroyed, the tank stops. Truck: break    | about 1.5 mm                   |
|                  |                     | 3-60 % by calibre, fire chance             |                                |
| `engine#`        | Extra engine plates | As `engine` only if tagged so              | Rear deck parts                |
| `fuel`           | Fuel tank           | Alerts only, no fire (owner rule: fuel     | Trucks 2 mm, boats 1 mm        |
|                  |                     | tanks start no fire)                       |                                |
| `highlights_mto` | Engine room marker  | Belongs to part `engine`, no armour, no    | Grey, 0 mm, over the engine    |
|                  | (MTO: Russian for   | bullet or blast hits. Exact job not        | deck                           |
|                  | engine room)        | confirmed                                  |                                |

### 2.5 Interior boxes (dashed `i#`, INTERIOR PARTS table)

| Name on sheet    | Stands for          | What it does in game                       | Expect on the sheet            |
|------------------|---------------------|--------------------------------------------|--------------------------------|
| `internal_`      | Ammunition, radio,  | Multiplayer damage system. A body pierce   | 0 mm, in the fighting room     |
| `components`     | fittings            | may knock the tank out                     |                                |
| `turret_drive`   | Turret traverse     | A pierce may damage or destroy it: the     | 0 mm on every tank (owner      |
|                  | gear                | turret cannot turn                         | 2026-11-29)                    |
| `vertical_drive` | Gun elevation gear  | A turret pierce may break it: the gun      | 0 mm                           |
|                  |                     | cannot elevate                             |                                |
| `gun_breech`     | Breech              | Small break chance on a pierce. Effect on  | 25-52 mm; 0 on 13 tanks        |
|                  |                     | firing not confirmed                       |                                |
| `transmission`   | Gearbox, final      | Body pierce roll, most likely from the     | 0 mm, hull front or rear       |
|                  | drives              | front: damaged or destroyed, the tank      |                                |
|                  |                     | cannot drive                               |                                |
| `inventory#`     | Ammunition, stowage | Tagged `explosive` on tanks: a pierce may  | Tanks 0.1 mm, others 0.2-5     |
|                  |                     | set off an explosion                       |                                |
| `inbody#`,       | Crew room of hull,  | Marker boxes; no script names them. Effect | Dashed, 2 mm, where the crew   |
| `inturret#`,     | turret, casemate    | of a hit not confirmed                     | sits                           |
| `incasemate`     |                     |                                            |                                |
| `crew`           | Crew room           | 1 mm marker. Effect of a hit not confirmed | Inside; `su152` has it outside |

The breaks above come from chance rolls in the body and turret pierce scripts. No script tests whether the shell
passed through the box itself, so whether the box's place matters is **not confirmed**.

### 2.6 Running gear

| Name on sheet    | Real part           | In game when pierced                       | Expect on the sheet            |
|------------------|---------------------|--------------------------------------------|--------------------------------|
| `trackleft`,     | Track and its run   | Track broken; more likely from front or    | Long low shapes along both     |
| `trackright`     |                     | rear hits than from the side. No spall     | sides                          |
| `wheelleft#`,    | Road or front       | Car or gun: a shell tears the tyre off, a  | Cylinders at the wheel places; |
| `wheelright#`,   | wheels, tyres       | bullet makes a hole; broken = flat tyre.   | cars 0.5, halftracks 0.5-2,    |
| `wheel#`         |                     | Halftrack wheels: rule not confirmed       | guns 3-4                       |
| `wheel`,         | Mine roller drums   | Part `roller`: breaks on a pierce or 1 in  | Big discs ahead of the hull,   |
| `wheel_work`     | (`m4a3m`; `roller`  | 10 on a strong blast; the drums are then   | 76 mm                          |
|                  | on t34m)            | hidden and turned off                      |                                |
| `roll`           | Front roller (M3)   | Not confirmed                              | Drum at the nose, 15 mm        |
| `support#`       | Roller arms, gun    | Not confirmed                              | Thin arms, about 15 mm         |
|                  | supports            |                                            |                                |

### 2.7 Shields, skirts, add-on plates

| Name on sheet    | Real part           | In game when pierced                       | Expect on the sheet            |
|------------------|---------------------|--------------------------------------------|--------------------------------|
| `shieldl#`,      | Side skirts         | Report "Hit: Shield"; a big shell tears    | Thin plates beside hull and    |
| `shieldr#`       | (Schuerzen)         | the plate off. No shatter roll, no spall   | turret, 4-10 mm, same count    |
|                  |                     |                                            | both sides                     |
| `shield`,        | Gun shield          | As other gun parts (2.8); a blast can tear | Plate before the gun, 4-8 mm   |
| `shield_left`,   |                     | it off                                     |                                |
| `shield_right`   |                     |                                            |                                |
| `shield_front`   | Truck canvas cover  | Not confirmed                              | `gmc`: 0.5 mm over the bed     |
| `zip#`, `zipl#`, | Stowage or spare    | No shatter roll; other effects not         | Small thin boxes on the sides, |
| `zipr#`          | part boxes (ZIP is  | confirmed                                  | 5-6 mm                         |
|                  | Russian for spares) |                                            |                                |
| `armor1`,        | Added plates        | No shatter roll                            | Engine deck sides, 25-32 mm    |
| `armor2`,        | (Cromwell deck      |                                            |                                |
| `armor#`         | sides)              |                                            |                                |
| `armor_hull`,    | Add-on plates       | A big shell tears them off                 | Plates on hull or turret front |
| `armor_turret`   |                     |                                            |                                |
| `box`, `box#`    | Stowage box         | Not confirmed                              | Small, few mm (`sdkfz222` 6)   |

### 2.8 Towed guns, mounts, mortars (cannon.inc)

| Name on sheet    | Real part           | In game when pierced                       | Expect on the sheet            |
|------------------|---------------------|--------------------------------------------|--------------------------------|
| `standl`,        | Trail legs          | Nothing but a chance to tear the trail off | Two legs to the rear, 7 mm     |
| `standr`         |                     |                                            |                                |
| `body`           | Lower carriage,     | AP shell: crew die 50 %, crew thrown off,  | Block under the shield, about  |
|                  | axle                | gun out 2 s, gun break 30 %. A blast break | 10 mm                          |
|                  |                     | wrecks the gun                             |                                |
| `turret`         | Top carriage,       | As `body`                                  | Small, about 7 mm              |
|                  | cradle              |                                            |                                |
| `turret_repair`  | Repair box          | Part `turret`; no bullet or blast hits.    | Near the cradle, 7 mm          |
|                  |                     | Exact job not confirmed                    |                                |
| `gun`            | Barrel              | Gun broken, or destroyed after a big hit   | Long cylinder, the barrel wall |
| `lafet#`,        | Carriage, limber,   | Not named in the script; inferred: as      | Low, thin (part 3)             |
| `peredok#`,      | trail (Russian      | `body`. Not confirmed                      |                                |
| `stanina`        | words)              |                                            |                                |
| `stan#`,         | Tripod or bipod     | Not confirmed                              | Thin rods, about 5 mm          |
| `noga_l/r`,      | legs, post (Russian |                                            |                                |
| `stoika`         | words)              |                                            |                                |
| `pivot_front`,   | AA gun cross base   | Not confirmed                              | Cross feet; 0 on some sheets   |
| `pivot_back`     | feet                |                                            |                                |

Guns do not burn. An anti-tank rifle round has no effect on a gun's parts.

### 2.9 Aircraft and boats

Names seen: `body`, `body_back`, `cabin`, `cockpit`, `fuselage`, `engine`, `propeller#`, `wingl#`, `wingr#`, `aileron#`,
`elevator#`, `rudder`, `flap#`, `tail`, `wheell`, `wheelr`, `wheelback`, `gearl/r`, `rocket#`, `lamp#`; boats `door`
(ramp), `body_l/_r`, `body_rear`, `fuel`, `ballast#`, `place#` (seats). These name the real part plainly.
What a hit on each does is **not confirmed**: no aircraft or boat script was read for this part. Expect skin 0.5 to 5,
`ballast#` and `place#` "no hit".

### 2.10 Small helpers (grey hatch, "no hit")

| Name           | What it is                                                                            |
|----------------|---------------------------------------------------------------------------------------|
| `ram`          | Contact box for ramming and crushing. Not hit by shells                               |
| `hole_man`     | Open hatch: a shot into it goes to the crew (engine note); spall scripts count it     |
| `hole_bod#`,   | Other openings (bay, turret ring, cab, open top). Exact rules not confirmed           |
| `hole_tur`, .. |                                                                                       |
| `sticky`       | Floor box so grenades stick and do not fall through (comment in a def). No armour     |
| `mesh_cap`     | Grenade screen on the `sdkfz222` turret, by the name. Not confirmed                   |
| `detail#`      | Small fittings (hatches, lights, tools); 7.5-20 mm seen. Read them as small plates    |
| `part#`        | 1471 small cylinders on `part` bones across the models. Role not confirmed            |

## 3. Names that mean nothing special

A name is only a label. A volume gets a role in three ways:

1. **Its tags and part in the def.** `kv1.def` gives `body1` `{tags "body"} {component "body"}`; only then do the
   hull scripts run for it. A volume named `body7` without those lines reads armour but runs no hull rows.
2. **A script that tests the exact name.** `trackleft`, `trackright`, `gun`, `mantlet`, `mantlet1`, `engine`,
   `plate_mantlet`, `shieldl1..9`, `cupola`, `armor1`, `zip1`: the tank script names these directly.
3. **A class value that matches the start of the name.** `body*`, `turret*`, `gun*`, `track*`, `engine*`, `shield*`,
   `mantlet*` pick up the class thickness (part 4), unless a more exact area is set for that name.

How to tell from the sheet: you cannot see tags. Trust the place and the size, not the name. If a name sits where
another part should be (a `body` label on the turret roof, a `gun` label on a hull plate), write it as a question.
Interior parts show their rule in the table (`own` or `area <name>`). For an outer part, check the def text.

## 4. Where each part should sit

Views as printed on the sheet: FRONT and REAR are seen end-on, LEFT SIDE and RIGHT SIDE from the side, TOP and BOTTOM
from above and below.

**Typical tank** (`tank_medium/pz4h.png`, `tank_heavy/kv1.png`):

- FRONT: the hull front plates fill the lower middle (`body1`, `body2`); tracks either side, low; turret on top with
  the mantlet and the barrel end in its centre; cupola a small block on the roof edge.
- SIDE: tracks a long low band along the whole length; hull sides above them; turret over the middle or front; barrel
  sticking out front; skirts as thin strips over the tracks and turret sides; mirror image in the other side view.
- TOP: deck and turret roof thin; barrel a long strip forward; engine deck at the rear; tracks both edges.
- BOTTOM: one or two belly plates, thin; tracks both edges.
- Dashed boxes: engine at the rear, transmission front or rear, crew and ammunition in the middle, breech in turret.

**Halftrack** (`btr/sdkfz251_1.png`, `btr/m3.png`):

- FRONT: narrow engine hood in the middle, wheels at the outer corners, track ends behind them, MG shield on top.
- SIDE: front wheels under the hood; track run from the middle to the rear; hull a long box angled at the front.
- TOP: bay open (0.1 mm) over the rear half; hood and cab roof forward.
- BOTTOM: floor thin (1 to 8 mm); tracks along both edges of the rear part.

**Towed gun** (`cannon/pak40.png`, `cannon/zis3.png`):

- FRONT: shield the largest plate, at the centre; barrel end through it; wheels at both sides; trail ends low outside.
- SIDE: barrel long and forward; shield an edge-on line; wheel a circle under the shield; trails a long line to the
  rear on the ground.
- TOP: trails spread in a V to the rear; barrel forward; shield across the front.
- BOTTOM: as TOP, mirrored; small carriage `body` under the shield.

A part far from these places, or one that no view shows where the real vehicle has it, is worth a line in your notes.
