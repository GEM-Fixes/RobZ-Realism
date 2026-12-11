# Armour sheet findings: cannon-04

List: cannon-04 (E:\arsenal-tmp\wave27\R\lists\cannon-04.txt)
Date: 2026-12-10
Sheets looked at: 32 of 32 (all opened; none missing)
Review only. No game file, sheet, tool or note was changed. Values not looked up anywhere; judged from the
sheets and from sister guns in this list.

Kinds used below: value (a figure feels off), name (a part name gives a hit the wrong script role),
missing (no volume for a part that should take a shot), shape (size, place or mirror of a volume).
Sure = sure / likely / unsure. Severity = big / small / question.

## Summary

| Unit           | Turret gap         | Findings | Worst finding                                              |
|----------------|--------------------|----------|------------------------------------------------------------|
| np_pak40       | no turret          | 0        | -                                                          |
| obice14940     | no turret          | 2        | barrel 67 mm, same as the 210 mm gun, far above sfh18 48   |
| obice210       | no turret          | 2        | gun_rot 7 mm box wraps much of the 67 mm barrel root       |
| oerlikon       | no turret          | 1        | many thin gun_rot# bars stick out round the mount          |
| oerlikon_fix   | no turret          | 2        | barrel gun/gun1 7 mm, oerlikon reads 10 on the same mount  |
| pak36          | no turret          | 0        | -                                                          |
| pak36_41       | no turret          | 0        | -                                                          |
| pak36_ger2     | no turret          | 0        | -                                                          |
| pak38          | no turret          | 1        | gun2 (cradle box) carries the 26 mm barrel figure          |
| pak38_elite    | no turret          | 1        | as pak38                                                   |
| pak38_ger2     | no turret          | 1        | as pak38                                                   |
| pak40          | no turret          | 0        | -                                                          |
| pak40_ger2     | no turret          | 0        | -                                                          |
| pak43          | no turret          | 3        | shield 10 mm against 4 on pak40; gun2 cradle at 39         |
| pak43_vet      | no turret          | 3        | as pak43                                                   |
| pak44          | no turret          | 2        | no shield volume; the shield plate is named gun_rot        |
| pak47          | no turret          | 0        | (see pak57)                                                |
| pak57          | no turret          | 2        | barrel 18 mm on the same shape where pak47 reads 24        |
| pdr25          | no turret          | 1        | trail parts named turret1..3: trail hit = top carriage     |
| pdr25_vet      | no turret          | 1        | as pdr25                                                   |
| pz_turret      | no gap (post)      | 2        | side plates point-mirrored (45/52 front-rear swap)         |
| qf17           | no turret          | 0        | -                                                          |
| qf17_43        | no turret          | 0        | -                                                          |
| qf2            | no turret          | 1        | rear trail leg is a 10 mm box named body                   |
| qf2_40         | no turret          | 1        | as qf2                                                     |
| qf6            | no turret          | 0        | -                                                          |
| qf6_42         | no turret          | 0        | -                                                          |
| qf6_43         | no turret          | 0        | -                                                          |
| raketenwerfer  | no turret          | 2        | shield plate named turret (7 mm); trail named body         |
| resita         | no turret          | 0        | -                                                          |
| sfh18          | no turret          | 0        | (see obice14940)                                           |
| sfh18_ger2     | no turret          | 0        | -                                                          |

Turret gap counts: ring volume 0, uncovered gap 0, raised with no ring 0, no gap 1 (pz_turret, turret sits
on its emplacement post; the post is a known false alarm), no turret 31 (towed guns; "turret" on them is
the top carriage, not a turret on a hull).

Findings by kind: value 11, name 7, missing 3, shape 7. Total 28 (copies counted per sheet).

## Per unit

### np_pak40
no findings

### obice14940

| Sheet               | Volume | Face      | Seen  | Expected          | Source  | Sure   | Severity | Note       |
|---------------------|--------|-----------|-------|-------------------|---------|--------|----------|------------|
| cannon/obice14940   | gun    | all       | 67 mm | below 210 mm gun? | sister  | unsure | question | value      |
| cannon/obice14940   | -      | FRONT     | none  | shield?           | sheet   | unsure | question | missing    |

- gun: the 149 mm barrel reads 67, the same as obice210 (210 mm) and well above sfh18 (150 mm, 48). The
  barrel figure does not follow calibre here. Check in game: a light AT round on the barrel of each of the
  three howitzers; see if obice14940 shrugs it off where sfh18 does not.
- no shield volume in any view. May be right for this gun. Check: does the model show a shield plate at all.

### obice210

| Sheet             | Volume  | Face       | Seen          | Expected     | Source | Sure   | Severity | Note        |
|-------------------|---------|------------|---------------|--------------|--------|--------|----------|-------------|
| cannon/obice210   | gun_rot | LEFT/RIGHT | 7 mm box      | smaller box  | sheet  | likely | small    | shape       |
| cannon/obice210   | -       | FRONT      | none          | shield?      | sheet  | unsure | question | missing     |

- gun_rot is a large box (about 1.7 x 0.8 m in side view) round the barrel root, so a side shot there meets
  7 mm of gun_rot before or instead of the 67 mm gun. Check in game: side shot at the breech end of the
  barrel; see which part takes the hit.
- no shield: may be right. Same check as obice14940.

### oerlikon

| Sheet            | Volume      | Face | Seen            | Expected      | Source | Sure   | Severity | Note  |
|------------------|-------------|------|-----------------|---------------|--------|--------|----------|-------|
| cannon/oerlikon  | gun_rot#    | all  | many thin bars  | one mount box | sheet  | unsure | question | shape |

- many thin gun_rot# bars spread round the mount, some sticking out to the rear and above (gun_rot5). Crude,
  hits on empty air near the mount may register. Check in game: shots just past the mount edges.

### oerlikon_fix

| Sheet                | Volume    | Face | Seen  | Expected         | Source  | Sure   | Severity | Note  |
|----------------------|-----------|------|-------|------------------|---------|--------|----------|-------|
| cannon/oerlikon_fix  | gun, gun1 | all  | 7 mm  | 10 (as oerlikon) | sister  | likely | small    | value |
| cannon/oerlikon_fix  | gun_rot#  | all  | bars  | one mount box    | sheet   | unsure | question | shape |

- the fixed copy uses the same mount shape but its barrels read 7 where oerlikon reads 10. One of the two is a
  slip. Check: compare the two defs; in game, small arms or 20 mm fire on the barrel of each.
- gun_rot# bars as on oerlikon.

### pak36, pak36_41, pak36_ger2
no findings (each). Wheels 0.5 here against 4 on pak38/pak40: see patterns.

### pak38, pak38_elite, pak38_ger2 (same finding on each sheet)

| Sheet          | Volume | Face       | Seen  | Expected             | Source | Sure   | Severity | Note  |
|----------------|--------|------------|-------|----------------------|--------|--------|----------|-------|
| cannon/pak38*  | gun2   | LEFT/RIGHT | 26 mm | cradle figure, lower | sheet  | unsure | question | value |

- gun2 is a box under the barrel (cradle or recoil part) but reads the barrel figure 26. Check: what gun2
  stands for in the model; in game, side shot under the barrel.

### pak40, pak40_ger2
no findings (shared 7/4/10 carriage pattern, see patterns)

### pak43, pak43_vet (same findings on each sheet)

| Sheet          | Volume         | Face       | Seen     | Expected           | Source | Sure   | Severity | Note  |
|----------------|----------------|------------|----------|--------------------|--------|--------|----------|-------|
| cannon/pak43*  | shield, shield1| FRONT      | 10 mm    | near pak40 4?      | sister | unsure | question | value |
| cannon/pak43*  | gun2           | LEFT/RIGHT | 39 mm    | cradle figure      | sheet  | unsure | question | value |
| cannon/pak43*  | standl, standr | TOP        | 2 legs   | 4 legs (cross)     | sheet  | unsure | question | shape |

- shield 10 against 4 on pak40 and pak38; at the top of the guide's 6 to 10 range. May be meant. Check: same
  small round on pak40 and pak43 shields.
- gun2 cradle at the barrel figure, as on pak38.
- only two rear trail legs are drawn; the cross mount should show four. Front legs give no hit volume.
  Check: shots at the front legs.

### pak44

| Sheet         | Volume               | Face  | Seen          | Expected     | Source  | Sure   | Severity | Note  |
|---------------|----------------------|-------|---------------|--------------|---------|--------|----------|-------|
| cannon/pak44  | gun_rot, turret1     | FRONT | 7 mm plate    | named shield | sheet   | likely | big      | name  |
| cannon/pak44  | standl, standr, pivot_front, pivot_back, body2 | all | 10 mm | 7 | sister | likely | small | value |

- no volume named shield. The big sloped front plate is gun_rot (and turret1), so a shot on the shield runs
  gun_rot/turret rules (top carriage: crew and gun out) instead of shield rules. Check in game: AP and MG fire
  on the shield face; see what part the hit message names.
- trail and pivot parts read 10, above the shared trail 7 on every other gun in this list.

### pak47
no findings on its own; see pak57.

### pak57

| Sheet          | Volume | Face | Seen  | Expected          | Source | Sure   | Severity | Note  |
|----------------|--------|------|-------|-------------------|--------|--------|----------|-------|
| cannon/pak57   | gun    | all  | 18 mm | not below pak47 24| sister | likely | small    | value |
| cannon/pak57   | all    | all  | pak47 shape | own shape?  | sister | unsure | question | shape |

- same geometry as pak47 from a second model file; the 57 mm barrel reads 18, below pak47 (24) and pak36 (19).
  Shield 4 against pak47 4.5. Check the two defs side by side.
- check that pak57 is not using pak47 as a donor shape by mistake.

### pdr25, pdr25_vet (same finding on each sheet)

| Sheet          | Volume                  | Face | Seen      | Expected       | Source | Sure   | Severity | Note |
|----------------|-------------------------|------|-----------|----------------|--------|--------|----------|------|
| cannon/pdr25*  | turret1, turret2, turret3 | all | trail parts | standl/standr | sheet | likely | big      | name |

- the trail is built from turret1..3 (turret3 a big box at the trail end), not standl/standr. A trail hit runs
  top-carriage rules (crew 50 %, gun out) instead of only a chance to tear off. Check in game: AP hit on the
  trail end; see if the gun goes out.

### pz_turret

| Sheet            | Volume | Face       | Seen               | Expected        | Source | Sure   | Severity | Note    |
|------------------|--------|------------|--------------------|-----------------|--------|--------|----------|---------|
| cannon/pz_turret | turret | LEFT/RIGHT | 45/52 swap         | mirrored        | sheet  | sure   | small    | shape   |
| cannon/pz_turret | -      | FRONT      | gun cylinder only  | mantlet volume? | sheet  | unsure | question | missing |

- side plates point-mirrored (known from first-finds): left side front 45 / rear 52, right side front 52 /
  rear 45. Check: side shot at the front of each side.
- no mantlet volume; the gun cylinder (26) sits on the 52 front plate. Check: shot on the mantlet area.
- turret on its post: no gap; the 4 mm post is the emplacement (false alarm per guide).

### qf17, qf17_43
no findings

### qf2, qf2_40 (same finding on each sheet)

| Sheet         | Volume | Face | Seen          | Expected           | Source | Sure   | Severity | Note |
|---------------|--------|------|---------------|--------------------|--------|--------|----------|------|
| cannon/qf2*   | body   | all  | 1.3 m trail at 10 mm | trail name, 7 | sister | likely | small | name |

- the rear trail leg is a box named body (10 mm). A hit runs body rules (crew 50 %, gun out) and reads above
  the trail 7. Check: AP hit on the trail end.

### qf6, qf6_42, qf6_43
no findings

### raketenwerfer

| Sheet                 | Volume | Face  | Seen           | Expected        | Source | Sure   | Severity | Note |
|-----------------------|--------|-------|----------------|-----------------|--------|--------|----------|------|
| cannon/raketenwerfer  | turret | FRONT | shield at 7 mm | named shield    | sheet  | likely | small    | name |
| cannon/raketenwerfer  | body   | all   | single trail 10 mm | trail name, 7 | sister | likely | small  | name |

- the large front plate is the shield but is named turret, so a shield hit runs top-carriage rules.
- the single trail (and body2 block) is named body, so a trail hit runs body rules. Check both in game as for
  pak44 and qf2.

### resita
no findings

### sfh18, sfh18_ger2
no findings (barrel 48 compared with obice14940 under that unit; wheels 4 like pak38/pak40)

## Patterns across units

- Trail and shield parts under the wrong name: pdr25 (turret1..3), qf2 (body), raketenwerfer (turret, body),
  pak44 (gun_rot as shield). Names decide script effect, so these hits act like top or lower carriage hits.
  Worth one scan of all cannon defs for trail parts not named standl/standr and shields not named shield#.
- Shared carriage figures (known, reported once): trails 7, body 10, top carriage 7 on almost every gun.
  pak44 alone uses 10 on its trails.
- Wheel values split: 4 on pak38, pak40, sfh18; 0.5 on the rest. No sign this follows the real gun.
- Barrel figures do not follow calibre: pak57 18 < pak36 19 < pak47 24; obice14940 67 = obice210 67 while
  sfh18 is 48.
- Second barrel volumes (gun2 on pak38, pak43) carry the full barrel figure although they sit under it.
- Copies (_ger2, _vet, _elite, _41, _42, _43) match their base exactly, except oerlikon_fix (barrel 7 vs 10).

## Not covered by the guide

- No rule on what figure a cradle or recoil volume (gun2) should read relative to the barrel.
- No rule on naming for gun trails built from several parts (more than standl/standr), as on pdr25 and pak44.
- Howitzers without shields: the guide flags np_ml20 for a missing shield but gives no list of which towed
  guns should have one.
