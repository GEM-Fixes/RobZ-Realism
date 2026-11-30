# RobZ Realism: the damage system at a glance

| item    | value                                                                                   |
|---------|-----------------------------------------------------------------------------------------|
| date    | 2026-11-29, wave 3 part `design2`                                                       |
| for     | a reader who has not read the other notes; short lines for a phone                      |
| status  | overview only. Nothing here was run in the game.                                        |

Status words: BUILT = in the loose mod tree, not run in the game. DECIDED = the owner said yes. PLANNED = designed,
not built. OPEN = waits on the owner or a test.

## 1. The whole path in one picture

```
gun fires
  |
shell flies --- canister: carrier entity, rings of chance ............ BUILT
  |
burst or hit
  |-- men nearby: kill layer, then a far ring by chance ............. PLANNED
  |-- open tops, open hatches: pressure + falling fragments ......... PLANNED
  |
  +-- on armour: burst strength against the plate (ratio r)
        |-- r >= 1      plate defeated
        |-- 0.15 - 1    fittings break, hidden wear by chance ........ PLANNED
        |-- below 0.15  nothing
        |
        +-- not through: spall (body, engine, turret only) .......... BUILT
        +-- through:     penetration, crew roll, fire roll .......... PLANNED
              |
              +-- crew injuries: ten levels, no kill by the system ... PLANNED
              +-- fire: ammunition by hit place, engine, electrical .. PLANNED
              |
crew notices ("bad spot"): bail score from casualties, fire, wear .. PLANNED
  |
tank lost (pool full, fire, explosion) or repaired (modules only;
hidden wear and some modules never come back) ...................... PLANNED
```

## 2. The pieces

**Burst parts.** An HE burst has a core, a ring and a kill layer, sized from the filler by a cube root. The v2 blast
spec sets them. PLANNED (spec v2 decided, values being written).

**Men in the open.** Inside the kill radius the burst kills by layer. Beyond it, today a fixed 60 health hits every
AI soldier; the plan turns that into a chance per ring, through a dummy entity only, for every HE round. Its rings
are sized by the metal that becomes fragments: round mass minus filler (owner: "Dummy only for the fragment system,
it applied it all he based directly on their mass - filler"). More metal throws the rings farther; the chance per
ring is the same for all. The metal is the shell alone (owner: "projectile only"), not the round's {mass}.
Below 0.5 kg of metal no ring, 0.5-2 kg one ring, above three; bombs and off-map barrage are in. Of 197 HE
rounds: 8 none, 21 one ring, 100 three rings, 68 lack an input (49 to find). DECIDED, PLANNED.

**Canister.** A carrier entity flies ahead and sets off rings that roll per man. BUILT. Owner 2026-11-29: "This is
just soft code for now": canister stays data and scripts only.

**Armour by burst strength.** The plate rule is t_def = c x W^(1/3): the plate an HE filler of W kg can defeat.
The ratio r = t_def / plate picks a band. Thick armour now takes damage from r 0.15: 105 mm HE on a 180 mm front
(r about 0.2) and 75 mm HE on a Panther (r about 0.3) both wear the tank. PLANNED.

**Hidden wear.** Each hit in a band may add a hidden step to a pool per component and half. Small rounds stop at
step 8 of 10, so a single small shell never kills; many hits wear a tank down. Hidden wear is not repairable. PLANNED.

**What cannot be repaired.** Hidden wear, and the permanent modules (barrel and recoil, sight, ring distortion,
transmission, engine, torsion suspension, structure). OPEN (S5 list as proposed).

**Spall.** Only on body, engine and turret hits that did not go through; one crew seat per event. The volume limit
is in the mod data: no spall from hits on the gun, tracks, wheels, skirts or spaced plates; a mantlet hit counts
as a turret hit, always (owner 2026-11-29). BUILT (volume limit, not run in the game), PLANNED (the full roll).
Ricochets on those three parts still roll spall today.

**Crew injuries.** Ten levels; the injury system never kills (owner: "give it 10, death is not needed"). Levels
1-2 do nothing, then the man's job slows (reload, driving, the commander cannot turn out); at 10 he is out of
action and his seat is off, but he lives. Each hit adds steps. It ends only when another man takes his seat; no
healing inside, no timer. Today's kill rows stay until this is built. DECIDED, PLANNED.

**Fire.** Three causes. Ammunition fire: did the hit reach a rack that holds rounds (where the ammunition is); more
explosives aboard means more racks loaded. Engine fire: engine hits, often put out. Electrical fire: small, mostly
put out. The explosion size comes from the live explosive total the mod already reads. PLANNED.
2026-11-30 owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the ammunition is
for the most part" - the storage-type factor is removed; the rule goes by rack position and load.

**Open tops and open hatches.** One exposure scale: closed, commander out, crew getting in or out, evacuated, open
top. A near burst can hurt exposed men by pressure (only within a few metres) and by falling fragments (the main
real cause, farther out). PLANNED.

**Penetration.** The engine decides it from the armour tables. The tables have errors (roof = belly, lower glacis =
side value, samples 20-65 % off); a fix path in steps is planned, in data and model volumes only. PLANNED.

**AS64 engine changes.** Dropped for now (owner 2026-11-29): every piece above runs on data that works on the
original game and on AS64 alike. The engine ideas are kept, described broadly, in robz-as64-engine-ideas.md.

**Crew notices and bails.** A bail score adds casualties, fire and wear; the crew bails at a threshold, for players
and bots by one rule. PLANNED. Who may re-board a tank bailed for severe damage: anyone of any side, if the tank is
not dead (owner 2026-11-29); that is what the game does today. DECIDED.

**Structures.** Walls and bunkers break too easily today. No decision yet. OPEN.

## 3. The formulas that carry it

```
plate defeated by HE:   t_def = c x W^(1/3)        c = 32 mm per kg^(1/3) (decided), W = filler kg
band of a hit:          r = t_def / plate          bands start at r 0.15
ammunition fire:        p = 0.425 x share of hits that find rounds (by load; 0.85 halved 2026-11-30)
fragment rings:         M_c = projectile - filler kg;  r_k = 3.188 x M_c^0.441 m;  rings 1.15-3 r_k, cut at 30 m
```
Corrected 2026-11-29, owner: "the amount of metal should make the chance of damage/kill rings larger. The overall kill
range was supposed to stay about the same as when filler was just being factored in". The metal figure is the reach of
the chance rings, not the kill radius; the blast rework waits for the owner's choice of option (robz-open-items.md
N-42).

## 4. What is built today

| piece                          | where                                            | status                    |
|--------------------------------|--------------------------------------------------|---------------------------|
| canister carrier (37, 45, 76)  | entity/service/slicer, dummy.inc, human.inc      | BUILT, not run in the game|
| spall volume limit             | set/interaction_entity/tank.inc (part spallgate) | BUILT, not run in the game|
| armour tracer and table tool   | tools/armorsim (MCP mow_unit_armor)              | BUILT (tool)              |
| explosive load reading         | explosive_amount steps in general_scripts_defines.inc | in the mod already   |
| error alerts list              | robz-script-alerts.md (part alerts)              | BUILT: 3 alerts, 3 checks |

## 5. Decisions

Decided by the owner, 2026-11-29:

| #  | decided                                                                                     |
|----|---------------------------------------------------------------------------------------------|
| 1  | plate constant c = 32 ("Plate constant, lets go with 32"); 28 considered, not chosen       |
| 2  | ten injury levels; the injury system never kills                                            |
| 3  | if the game cannot read a wound back from the man, it is kept on the seat until tested      |
| 5  | split the model volumes (roof, belly, lower glacis); outlines in robz-armour-split-outlines.md |
| 6  | dropped: not relevant                                                                       |
| 8  | electrical fire at a small chance, marked unsupported                                       |
| 9  | shells can burst in trees; no timed or proximity fuze, so air bursts happen by chance       |
| 4  | fragment ring by dummy entity only, all HE, sized from casing mass (projectile - filler)    |
| F1 | no ring below 0.5 kg of metal, one ring for 0.5-2 kg, three rings above                     |
| F2 | the mass is the projectile alone, not the complete round                                    |
| F3 | air bombs and off-map barrage are in, with the 30 m cap                                     |
| 10 | after a severe-damage bail anyone may re-board if the tank is not dead (today's behaviour)  |

Still open:

| #  | question                                                                 | recommendation              |
|----|--------------------------------------------------------------------------|-----------------------------|
| 7  | The man who turns out (top MG seat) has his own wide view, but it stays  | accept it as it is for now  |
|    | on while his seat is filled, up or down. Should going down take it away  |                             |
|    | (a data change that needs a game test), or is it fine as it is?          |                             |

## 6. Where the detail is

| note                                   | what                                                    |
|----------------------------------------|---------------------------------------------------------|
| robz-safety-redesign-plan.md, Part 2   | A1 injuries, A2 fire, A3 armour fix, A4 far ring, A5 thick |
|                                        | armour, A6 spall, A7 alerts, A8 decisions, A9 open tops |
| robz-safety-redesign-plan.md, Part 1   | hidden wear pool, modules, bail, first spall design     |
| robz-blast-redesign-spec.md            | blast curve v2: core, ring, kill layer, caps            |
| robz-deep-dive-review.md               | the ten findings and ranked changes                     |
| robz-canister-study.md                 | the carrier entity, built                               |
| robz-as64-engine-ideas.md              | AS64 engine changes: ideas only, dropped for now        |
| robz-script-alerts.md                  | every alert by name                                     |
| E:\arsenal-tmp\wave2\*.md              | the twelve source reviews with evidence tags            |

Not run in the game.
