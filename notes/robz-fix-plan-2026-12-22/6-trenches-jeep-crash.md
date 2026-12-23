# Trenches, jeep without wheels, crash checks

Part of [the fix plan of 2026-12-22](../robz-fix-plan-2026-12-22.md). **State: BUILT 2026-12-22, not run in the game** (N-913, N-918). Item 4 is built with the approved table for all obstacles
(E:/arsenal-tmp/robzplan/out/crash.final.md), not the rocks-only text below. Not built: the second nudge for a live jeep.

Nothing was changed in the mod, engine or game. Mod root `E:/RobZ Realism/robz realism mod 1.31.0/resource/` = `R/`. 20 units = 1 m.
[V] = read or computed, [I] = inferred, [T] = needs a game run.

| # | Report | Verdict | Do |
|---|--------|---------|----|
| 1 | X / XX models do not line up | real, cause confirmed | built, see CHANGES.md |
| 2 | Floating trenches | real | built (30 edits) |
| 3 | Jeep without wheels | wreck: real. Live jeep: needs a run | script edits built |
| 4 | GAZ-67 and obstacles | partly real, not special to the GAZ | built after the yes, see State above |

---

## 1. X and XX models: BUILT 2026-12-22

See CHANGES.md. Do not run the old file list again, it would undo the work on the IS-1.

---

## 2. Floating trenches

Confirmed [V]. `eLandPatchExtender.cpp:61-78` only takes meshes whose bone has the word Land or Align. The 26 broken models have only `Ground`.
All 30 rows of `trench-edits.tsv` checked by script: old text is there on that line, each bone name exists in its .mdl, the live piece uses the same word.
`trench_sit_1_x.def` already has the same form and works as the model to copy.

Apply `trench-edits.tsv` (`<TAB>` = tab, `[new line]` = line break). Bottom row first in the four files with two rows.
Folder `R/entity/landscape/cut_entity/trench_/x/`. Example, `trench_ground_t_1_5_x/trench_ground_t_1_5_x.def`:

Old:
```
{game_entity
	{Extension "trench_ground_t_1_5_x.mdl"}
```
New:
```
{
	(include "/properties/trench.inc")
	{Extension "trench_ground_t_1_5_x.mdl"}
	("boneLand" args "trench_ground_t")	; 2026-12-22 owner: floating trenches when break; before: no boneLand, mesh stayed level
```
The look on a slope is [T]. Engine change: no.

---

## 3. Jeep floats without wheels

### Cause
- Wreck: confirmed [V]. The wreck model has all wheels again. CopyPose only switches off the bone of a torn wheel. Its volume stays active
  (`eVolume.h:156` looks at the volume's own flag only) and the body rests on it (`eBodySimulator.cpp:29-50`).
- The hull volume that the refit lowered: confirmed for the Willys. Item 1 fixes it.
- Live jeep: unproven [T]. The tilt recovery (`eChassisVehicle.cpp:1985`) does use the stored wheel points, so it can lift a jeep that leans over 10 degrees.

### Final edits
**a)** `R/set/interaction_entity/robz_tear.inc`, insert after line 302 (the `)` that ends `robz_tear_death_wheels`):
```

; robz_tear_ghost_wheel: a wheel torn off before death comes back on the wreck model as a hidden bone whose volume still holds the
;   wreck up (floating wreck). Cuts that hidden bone and with it the volume. A wheel that is still there is visible and stays.
;   2026-12-22 owner: "floating when losing all wheels on us jeep". Was: nothing, the hidden wheel volumes stayed.
;   No alert: a missing bone is the normal case here. %0 wheel bone, bare word.
(define "robz_tear_ghost_wheel"
	{if bone "%0"
		{if not bone "%0" visible
			{bone cut "%0"}
		}
	}
)

; robz_tear_ghost_wheels: every wheel bone name of cars, trucks and armoured cars. Call after set_skeleton "_xx" and after cut_parts.
(define "robz_tear_ghost_wheels"
	("robz_tear_ghost_wheel" args wheell)
	("robz_tear_ghost_wheel" args wheelr)
	("robz_tear_ghost_wheel" args wheell1)
	("robz_tear_ghost_wheel" args wheell2)
	("robz_tear_ghost_wheel" args wheell3)
	("robz_tear_ghost_wheel" args wheell4)
	("robz_tear_ghost_wheel" args wheelr1)
	("robz_tear_ghost_wheel" args wheelr2)
	("robz_tear_ghost_wheel" args wheelr3)
	("robz_tear_ghost_wheel" args wheelr4)
	("robz_tear_ghost_wheel" args wheelleft1)
	("robz_tear_ghost_wheel" args wheelleft2)
	("robz_tear_ghost_wheel" args wheelleft3)
	("robz_tear_ghost_wheel" args wheelleft4)
	("robz_tear_ghost_wheel" args wheelright1)
	("robz_tear_ghost_wheel" args wheelright2)
	("robz_tear_ghost_wheel" args wheelright3)
	("robz_tear_ghost_wheel" args wheelright4)
)
```
**b)** `R/set/interaction_entity/vehicle.inc`, bottom up. After line 1510 and after line 1481 (both `{call "cut_parts"}`) add:
```
			("robz_tear_ghost_wheels")	; 2026-12-22 owner: "floating when losing all wheels on us jeep". Was: no line
```
After line 1302 (`{set_skeleton "_xx" sync}`) add:
```
				("robz_tear_ghost_wheels")	; 2026-12-22 owner: "floating when losing all wheels on us jeep". Was: no line
```
**c)** `robz_tear.inc` line 342 (do this BEFORE edit a, or the line number moves). Old:
```
		{if bone "%0" visible
			{bone cut "%0"}
```
New:
```
		{if bone "%0"	; 2026-12-22: was visible; the swapped model hides the torn bone, so the cut never ran
			{bone cut "%0"}
```
**d)** Second nudge at line 215: leave it out for now. It is a guess for the unproven live case. Test first.

All words are old engine words. `not` goes before any condition (`eIA_If.cpp:156`), `bone ... visible` and `bone cut` are used in the same file.

Side find, confirmed: `robz_tear_death_wheels` does not know the names wheelleft1 / wheelright1 (GAZ-67B, Kuebelwagen): no thrown wheel and a false alert. Separate small job.

### Engine, better in the long run
`src/game/entity/eEntityAPI.cpp`, `Entity::SetSkeleton`: after `game->m_volumes.Build(game)`, when `keepState` is set, mark each volume `m_flags.disabled` whose
bone is not enabled. `ShowBone` in the same file (line 187) already does exactly this. Simpler and safer than dropping the volumes, as the first report wanted.
Needs a feature switch and the same setting on all machines. The script edits stay for the original game.
The wheel point change (`ProcessSupportPoints`) only after the live test.

Test [T]: Willys, tear all four wheels, look at the height; destroy it; repeat with a GAZ-67B and a six-wheel truck.

---

## 4. GAZ-67 and crash checks

Confirmed [V]: `robz_crash.inc:320-327` gives a row only to a construction that is not small and is concrete or steel. This holds for every car, not only the GAZ.

**Old text, kept as a record; built since in another form (see State above).** It adds damage. On 2026-12-17 the owner had obstacle damage changes taken back ("every crash, contact and damage rule is as before",
CHANGES.md:55-59), and obstacle work is for avoiding only. The new text in the first report is valid and its braces balance, so it can be used as written after a yes.
One thing the first report missed: "windowed" also marks single window pieces of houses (604_window1, 106c_win1), and "small steel" also marks pipes and
elevator tubes that cars simply crush. Those would start to break wheels above 40 km/h.

Question: should rocks, small concrete or steel fences and wooden houses damage a fast car? Advice: rocks yes, the rest no.
For rocks only, replace line 327 (the `}` that closes `{if not effector "small"`) with:
```
						}
						; 2026-12-22 owner: "gaz67 not making speed collision checks against some obstacles?": rocks use the wall row. Was: nothing.
						else effector "stone"
						("robz_crash_hit" args %wall)
```
