# Blast fix, build A: step 1 (engine highlight box) and step 5 (tracks)

| item     | value                                                                                    |
|----------|------------------------------------------------------------------------------------------|
| date     | 2026-12-10                                                                               |
| status   | built, not run in the game. Simulator probes only (light rows, 1 seed).                  |
| plan     | robz-blast-fix-plan.md, step 1 (B1) and step 5 (B2, B3, B9)                              |
| owner    | "Step 1 option b"; "5 option a, it should still require a direct hit with nothing not    |
|          | massive. Then shrapnel and very large blasts can hurt it"                                |
| files    | resource\properties\tank_unarmed.ext, armoredcar.ext, car.ext (nothing else)             |
| backup   | E:\RobZ Realism\backups\blastfix-2026-12-10\a\ (the three files before the change)       |
| probes   | E:\arsenal-tmp\wave26\blastfix\a\ (before\, after\, after_t70\: S1, S2, S3 .md and .json) |

## 1. Step 1: highlights_mto

The box sits on the engine bone of 145 models, has no plate (0 mm) and `{component "engine"}`. Its able list now
keeps touch only (NoWoundDecal is a flag, not a hit kind, and stays).

| file                        | line | old -> new                                                       |
|-----------------------------|------|------------------------------------------------------------------|
| properties\tank_unarmed.ext | 1787 | {able clear {touch} {bullet} {blast} {NoWoundDecal}}             |
|                             |      |   -> {able clear {touch} {NoWoundDecal}}                         |
| properties\armoredcar.ext   | 313  | same                                                             |
| properties\car.ext          | 329  | same                                                             |

Checked:
- No model overrides it: all 145 `Volume "highlights_mto"` blocks in .mdl files hold only Box or Polyhedron, Bone
  and Position or Matrix34. The 23 .def files that name it do so in comments only.
- No other `highlights_*` volume exists in the mod (models, defs, properties).
- Same fault on another part, NOT changed, for the owner: properties\cannon.ext:130-135, volume `turret_repair`,
  `{able clear {touch} {bullet} {blast} {NoWoundDecal}}` with `{component "turret"}` and no plate: any blast or
  bullet that reaches it breaks the gun's turret part. Same fix would apply (touch only).
- Not the same fault: `inventory1` / `inventory2` (0.1 mm, tag explosive, no component) and the `inbody*`,
  `inturret*`, `incasemate` boxes (2 mm, no component).

## 2. Step 5: tracks

How the engine decides (tools\armorsim\RULES.md rules 33, 38-42, read from the engine):
- Each blast layer hits each part once. The track is marked when 5 x E >= threshold (the setting's
  `threshold.blast` value). Damage = 5 x E / durability; it adds up over hits; the track breaks at 1.
- Durability was `koef (* %dur 2.5)` x plate, so it grew with the plate: light 37.5, medium 75, heavy 150.
- A direct HE hit bursts 0.3 units (1.5 cm) in front of the face it hits, so the track meets the shell's core
  layer at full energy. A burst on the ground beside it meets the same core layer at full energy as long as it is
  inside the core radius r0 (75 mm: 0.1 m, 88 mm: 0.4 m, 105 and 122 mm: 0.8 m, 150 mm: falls off over 0-2 m).
  The engine has no other term for "contact": data cannot tell a direct hit from a burst inside the core radius.
- Outside the core, every shell up to 122 mm leaves only rings of E 3.6 or less (5E 18). Old thresholds 15 / 18
  let those rings mark light and medium tracks (105 mm at 1 to 3 m beside).

What was set: threshold 18.5 for every tracked class (just above the 3.6 rings, below the 75 mm core 20.1, the
76 mm core 19.6 and the 81 mm mortar core 19.0); durability its own value per class.

| place (tank_unarmed.ext)               | line      | old threshold | new  | old durability    | new   |
|----------------------------------------|-----------|---------------|------|-------------------|-------|
| define armor_tank, durability          | 626       | -             | -    | koef dur x 2.5    | value %track_d |
| define armor_tank_advanced, durability | 727       | -             | -    | koef dur x 2.5    | value %track_d |
| armor_light, armor_light_custom        | 931, 955  | 15            | 18.5 | 37.5              | 18    |
| armor_medium, _advanced, _custom       | 980, 1006, 1031 | 18      | 18.5 | 75                | 25    |
| armor_heavy, _advanced, _custom        | 1056, 1082, 1106 | 20     | 18.5 | 150               | 40    |
| armor_spa_light (inline)               | 1148      | 15            | 18.5 | 20                | 20    |
| armor_spa_heavy (inline)               | 1263      | 15            | 18.5 | 25                | 25    |
| armor_spa_heavy_advanced (inline)      | 1351, 1359| 15            | 18.5 | 25                | 40    |
| armor_spa_heavy_sturmtiger (inline)    | 1482, 1490| 15            | 18.5 | 25                | 40    |
| armor_jagdpanzer (inline)              | 1672      | 15            | 18.5 | 20                | 20    |

Plates (15 / 20 / 30 mm and the per-def thickness lines) and the pierce durability 1000 are unchanged, so bullets
still stop on the track. The per-def `{armor {setting "track" {thickness N}}}` lines now change the plate only.

Not changed: armor_spa (define) is called only by armor_spa_medium, which no unit uses; armor_tank_v2
(spawner.ext) is the spawner's 7 mm; armor_btr (armoredcar.ext:165) gives half-track tracks no values at all.

Expected per hit (damage, 1 = break), from the energies and the values:

| shell, 5E at the track      | light 18 | medium 25 | heavy 40 |
|-----------------------------|----------|-----------|----------|
| 75 mm direct, 20.1          | 1.12 (1) | 0.80 (2)  | 0.50 (2) |
| 105 mm direct, 33.9         | 1        | 1.36 (1)  | 0.85 (2) |
| 150 mm direct, 53.5         | 1        | 1         | 1.34 (1) |
| 150 mm 1 m from the track, 26.8 | 1    | 1.07 (1)  | 0.67 (2) |
| 105 mm 1 m to 4 m, rings 18 | 0        | 0         | 0        |
| 150 mm 1.5 m and beyond     | 0        | 0         | 0        |

## 3. Probe results (simulator, OLD = 1.30.10, NEW before / after this build)

S3 part B, 75 mm burst behind the tank, engine broken (share of 20 runs):

| tank    | 3 m  before / after | 5 m  before / after | 8 m  before / after | OLD |
|---------|---------------------|---------------------|---------------------|-----|
| T-70    | 100 % / 0 %         | 100 % / 0 %         | 100 % / 0 %         | 0 % |
| Pz IV H | 0 % / 0 %           | 0 % / 0 %           | 100 % / 0 %         | 0 % |

Tracks, hit on which the left track breaks (no dice; ">" = not in 10 hits). Pz IV H distances are from the skirt.

| tank    | shell and place         | OLD | NEW before | NEW after | wanted              |
|---------|-------------------------|-----|------------|-----------|---------------------|
| Pz IV H | 75 mm direct (skirt)    | >   | >          | >         | 1-2 (skirt takes it)|
| Pz IV H | 105 mm direct (skirt)   | 1   | 2          | 1         | 1                   |
| Pz IV H | 150 mm direct (skirt)   | 1   | 2          | 1         | 1                   |
| Pz IV H | 105 mm 0.2 / 0.5 m      | 1   | 2          | 1         | none (see 4)        |
| Pz IV H | 105 mm 1 m / 3 m        | 2/> | 5/>        | > / >     | none                |
| Pz IV H | 150 mm 0.2 / 0.5 m      | 1   | 2 / 3      | 1         | 1-2                 |
| Pz IV H | 150 mm 1 m              | 1   | 4          | 2         | 1-2                 |
| Pz IV H | 150 mm 3 m              | >   | >          | >         | damage, no break    |
| Tiger E | 75 mm direct            | 2   | 8          | 2         | 2-3                 |
| Tiger E | 105 mm direct           | 1   | 5          | 2         | 1-2                 |
| Tiger E | 150 mm direct           | 1   | 3          | 1         | 1                   |
| Tiger E | 105 mm 0.2 / 0.5 m      | 1   | 5          | 2         | none (see 4)        |
| Tiger E | 105 mm 1 m / 3 m        | >   | >          | >         | none                |
| Tiger E | 150 mm 0.2 m            | 1   | 4          | 1         | 2-3                 |
| Tiger E | 150 mm 0.5 m / 1 m      | 1/2 | 4 / 6      | 2 / 2     | 2-3                 |
| T-70    | 75 / 105 / 150 direct   | 1   | -          | 1         | 1                   |
| T-70    | 105 mm 1 m / 3 m        | 1/1 | -          | > / >     | none                |
| T-70    | 150 mm 1 m              | 1   | -          | 1         | 1-2                 |
| all     | 75 mm 0.2 to 3 m        | >   | >          | >         | none                |

Checkers (sdllint, ialint, check --fast) before and after: the same findings, none in the changed files.

## 4. What data cannot do

- Inside a shell's core radius a near burst is the same as a direct hit to the engine. So 105 mm within about
  0.8 m of the track (88 mm 0.4 m) still breaks it like a direct hit; 150 mm within 0.2 m breaks a heavy track in
  one. Changing the core radii would change shell blast values, which stay.
- 150 mm at 3 m: no damage at all (its outer layer is 5E 10.7, under the 18.5 that keeps the 105 mm rings out).
  "Damage, no break" there would need a lower threshold, which lets the 105 mm rings back in.
- Fragments: the fragment system is not built; nothing done.
- A strict "direct hit only" for shells that are not massive needs a script (section 5), in the files of the
  other job. Not done.

## 5. Script branch, if the owner wants the strict rule (text only, not built)

Idea: the engine stops breaking tracks from blasts of shells that are not massive; a direct hit breaks the track
by script. Needs both parts together:
- Data (this file, later): raise the track durability so one core of a shell up to 122 mm cannot break a track
  on its own (light 45, medium 45, heavy 60); 150 mm within 1 m then takes 2 (heavy 3) hits.
- Script, safety_pool.inc robz_pool_direct (called first in {on bullet_hit} of the class files), before the
  `{if stuff "fg"` line, a new define call `("robz_track_direct")`:

```
(define "robz_track_direct"
	{if stuff "fg"
		{if volume "trackleft" {tags add "rt_l"}
			else volume "trackright" {tags add "rt_r"}
		}
		{if tagged "rt_l" ("robz_track_hit" side("left"))
			else tagged "rt_r" ("robz_track_hit" side("right"))
		}
		{tags remove "rt_l rt_r"}
	}
)
; heavy: two hits of size_small, else one; light and medium: one
(define "robz_track_hit"
	{if work "track%side"
		{if tagged "heavy"
			{if stuff "size_small"
				{if tagged "rt_%side_1" {components "track%side" break}{damage_report "track%side" "component/track_broken"}
					else {tags add "rt_%side_1"}
				}
				else {components "track%side" break}{damage_report "track%side" "component/track_broken"}
			}
			else {components "track%side" break}{damage_report "track%side" "component/track_broken"}
		}
	}
)
```

  The class tag name ("heavy" above) must be the one the class files set; the counter tag rt_<side>_1 must be
  removed on track repair ({on repair} of the track). Alert to add (naming as robz-script-alerts.md):
  robz_track_direct_unknown_size, "a direct HE hit on a track carried no size tag: one break, in safety_pool.inc
  robz_track_direct". Not added: owner decision first.

## 6. Open

- Owner: accept the core-radius limit (section 4), or the script route (section 5).
- Owner: cannon.ext turret_repair, the same 0 mm fault on the turret part (section 1).
- In the game: 105 mm direct and 1 m beside a Pz IV H track; 75 mm 8 m behind a T-70 (engine intact); rifle fire
  on a Pz IV H engine deck (engine intact).
- Pz IV H 150 mm at 0.2 / 0.5 m beside: the probe shows "out" at hit 2 (was 3 / 4); the track is not the cause of
  "out"; that is the floor rule of step 4 (other job).
- armor_btr half-track tracks have no blast values; not looked at.
