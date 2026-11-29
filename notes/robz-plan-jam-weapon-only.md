# RobZ Realism 1.31.0: jam redesign - free soldier, only the jammed gun is blocked

Owner's goal: "Allow soldiers to do things but prevent them from firing that exact weapon until it's
fixed, resume from where they left off." Resume means **both** (owner's answer):
  (a) clearing progress is kept across interruptions and continues from the point reached;
  (b) after clearing, the soldier goes back to the same attack / fire order without a new order.

Scope:   design only, read-only investigation, no game run.
Paths:   MOD = E:\RobZ Realism\robz realism mod 1.31.0\resource
         HI  = MOD\set\interaction_entity\human.inc        SRC = C:\dev\as64\src
Tags:    [V] read in data or code   [I] inferred   [T] needs a game run
Before:  E:\arsenal-tmp\fixplan\jam.md (how today's jam works, HI:1308-1834)

## 0. Summary

| Requirement                                        | Mod alone                                 | Needs engine |
|----------------------------------------------------|-------------------------------------------|--------------|
| 1  soldier keeps full control (move, stance, cover, grenades, other weapon, vehicles, heal) | **Yes**: drop `chassis_work` and the loop animation; toggle the gun place by which gun is drawn | no |
| 2  only "that exact weapon" is blocked             | **Approximate**: per gun *model* (or per class). Not per item: a dropped jammed gun works for the next man, a second gun of the same model is blocked too | per-item jam state |
| 3a clearing progress kept                          | **Yes**: a 1 s tick that counts down "remaining" tags only while the soldier is free to work | no |
| 3b same order resumes after clearing               | **No, not reliably**: the mod's only block (`weapon_work 0`) makes fire sub-orders fail at once, so the order can be dropped [V/T] | block the shot, not the aim (`eShooter::CanFire`) |
| AI swaps to another gun while jammed               | **No**: no script action takes a weapon; the AI rates a jammed gun as before [V] | `RateWeapon` -> 0 for a jammed item |

Recommended path: ship the mod design (part B, model-bound) first. It removes the deaths from the freeze.
Then the engine change (part C) as a separate AS64 exe release that every player has to run.

-------------------------------------------------------------------------------

## A. What script and engine give us

### A1. Knowing which weapon is in the hand

| Fact | Where | Tag |
|------|-------|-----|
| A soldier has a single weapon place, `hand_right`. Every hand weapon (rifle, pistol, MG, grenade, bazooka) goes through it | MOD\properties\human.ext:167-177 (place), :37-38 (holders) | [V] |
| `{on "link_weapon"}` is sent each time a weapon item is shown in the hand: held -> `LoadWeapon` -> `PrepareWeapon` -> `SetItemShown(true)` -> `ShowItem` -> event. Source = the weapon's **stuff type** | SRC\game\inventory\eInventoryHolderHandRight.cpp:14-28; SRC\game\entity\eWeaponPlace.cpp:274-282, 296-305, 552-556, 319-355 | [V] |
| No event when the hand is emptied or holds a non-weapon (holster, medkit, binoculars). `HideItem` sends no script event. There is no `unlink_weapon` event | eWeaponPlace.cpp:357-380; event names list SRC\game\interaction\eInteraction.cpp:40-120 | [V] |
| `link_weapon` is also skipped if the weapon has no model or link bone (early return before the event) | eWeaponPlace.cpp:320-327 | [V] |
| `{if stuff "x"}` tests the event source's `m_allTags` | SRC\game\interaction\eIA_If.cpp:332-345 | [V] |
| A stuff's tags = its file name split on "." (e.g. `carcano_m91`) plus `{tag ...}` lines plus the tags of its `{from ...}` base, so a model name is unique per file but **variants inherit the base's name tag** (`em3_vet` also has `em3`) | SRC\game\entity\eStuffs.cpp:175-202, 77-112; eStuff.cpp:190-198; HI:1452 (comment on vets) | [V] name rule; [I] that `GetInstance` copies base tags |
| The `{on fire "hand_right"}` event has **no source**, so `{if stuff}` is false there; the jam must use tags set in `link_weapon` | SRC\game\entity\eWeaponShooterBullet.cpp:543-556 | [V] |
| Tags on the soldier (`{tags add/remove}`) are a free string set, not the 128-name flag table | SRC\game\interaction\eIA_GameEntity.cpp:749-781 | [V] |
| No script action reaches the gun item or its shown entity (`for_each_link` / `with_linked_entity` walk seats only). So the script cannot mark one item instance | eIA_GameEntity.cpp:876-880, 1160-1165 | [V] |
| Hand-weapon stuff files: rifle 78, smg 38, mgun 87 (some are vehicle MGs), pistol 24 | MOD\set\stuff\* (file count) | [V] |

Result: the script can tell **model** and **class** apart, never the **item instance**.

### A2. What `weapon_work "hand_right" 0` blocks

| Fact | Where | Tag |
|------|-------|-----|
| It clears the place's ENABLED flag. `eWeapon::IsAimable()` needs it | SRC\game\interaction\eIA_Actor.cpp:943-967; SRC\game\entity\eWeapon.cpp:150-152; eWeapon.h:62 | [V] |
| `IsAimable` false -> no aiming, no aim state, the fire / aim / wait orders return FAILED on their first step | SRC\game\entity\eOrderWeaponFire.cpp:58-65, 117-122, 150-155; eAimState.cpp:77; eActorWeaponry.cpp:399-420 | [V] |
| `eShooter::CanFire` also needs `IsAimable`, so no shot | SRC\game\entity\eWeapon.h:840-843 | [V] |
| The flag is per **place**, not per weapon: while it is off, a pistol or a grenade drawn into the same hand is blocked too | human.ext:167 (single place) | [V] |
| Weapon switching itself is not blocked (selector and switch code do not read the flag) | SRC\game\entity\eHumanBrain.cpp:576-640; eWeaponSelector.cpp:48-130 | [V] |
| The AI does **not** swap away from a blocked gun on its own: `RateWeapon` returns 0 only for an empty ammo-locked gun, else the usual rating | eWeaponSelector.cpp:201-224 | [V] |
| Reload and melee while the place is off | not traced | [T] |
| A player's attack order (`eAttack`) keeps itself alive while it can see the target (5 s rule) and re-checks weapons every 3-5 s; whether it survives its fire sub-orders failing is not proven | SRC\game\entity\eOrderItem.cpp (eAttack::Watch / Process / Step, around :840-912) | [I] -> [T] |
| The flag is only cleared by script or the console `g_place_work` | eWeaponPlace.cpp:574-623 | [V] |

### A3. Storing progress

| Fact | Where | Tag |
|------|-------|-----|
| `{set "x" 0/1}` is a boolean flag, max 128 names in the whole game (fatal error at load on the 129th). No numeric variables, no `add`, no compare action or condition | SRC\game\interaction\eIA_Generic.cpp:68-84; limits INT-10; action/condition list from REGISTER_INTERACTION / REGISTER_CONDITION | [V] |
| `{delay}` cannot be paused or read. Re-running the same `{delay}` restarts it; `kill_delay "name"` cancels it | SRC\game\interaction\eInteractionEntity.cpp:57-79, 97-111 | [V] |
| A handler can re-arm its own `{delay}` from inside that timer: the due timer is taken off the list before it runs, so the new one is added cleanly | eInteractionEntity.cpp:153-172 | [V] |
| Timers and tags survive save/load | eInteractionEntity.cpp:295-322 | [V] |

So progress is counted as **tags**: `jr15` ... `jr1` ("remaining ticks"), one step per free 1 s tick.

### A4. "Free to work on the gun" conditions and animations

| Item | Where | Tag |
|------|-------|-----|
| `{on move on}` adds tag `moving`, `{on move off}` removes it | HI:1901-1906, HI:1942-1946 | [V] |
| `lying` = chassis pose lying | eIA_If.cpp:822-828 | [V] |
| `senseless`, `dead`, `user_control` conditions | eIA_If.cpp:675-685, 709-719, 969-973 | [V] |
| `linked ["host tag"]` = boarded (vehicle seat, gun) | eIA_If.cpp:740-758 | [V] |
| `ani_play` only starts an animator on the skeleton; it sends no order and does not touch the order FSM. `loop` only makes it repeat. The movement lock today comes from `chassis_work`, not from the animation | eIA_Skeleton.cpp:209-262; jam.md section 1.3 | [V] |
| A script animation over a walking soldier looks wrong (author's note), so stop it on `move on` | HI:1339 | [V] note, [T] look |
| `stand_reload_piat`, `squat_reload_piat`, `lie_reload_piat` exist | gamelogic.pak properties/animation/human/ | [V] |
| `damage_report` shows text only to the unit's owner | eIA_Actor.cpp:985-990 | [V] |

### A5. `attack_save` / `attack_load`

They save and restore the **kill-credit damage source** in the stats collector
(`Scene::Stats::GetCollector()->SaveAttack/LoadAttack`). They have nothing to do with orders or targets,
so they do not give (b). [V] SRC\game\interaction\eIA_Actor.cpp:249-255, 286-293.
Their use in today's `jam_fix` (HI:1511-1515) is cosmetic at best; leave them or drop them.

-------------------------------------------------------------------------------

## B. Mod-side design

### B1. Binding: per model (recommended) or per class

| Mode | Tags | Text size | Works | Fails |
|------|------|-----------|-------|-------|
| M1 class | `jam_riflew`, `jam_smgw`, `jam_mgunw`, `jam_pistolw`, `jam_shotgunw` (reuses the class tags already set in `link_weapon`, HI:1386-1446) | ~40 lines by hand | pistol works while the rifle is jammed | any other rifle (picked up or second) is blocked too; sniper and rifle share `riflew` |
| M2 model | `cur_<model>` (current gun), `jam_<model>` (jammed) | ~700 lines, **generate** from the stuff file names with a small node tool | another model works; switching back finds the model still jammed | two guns of the same model; a dropped jammed gun works for the next man; the jam stays with the soldier, not the gun |

Neither mode can carry the jam on the dropped item. That needs part C.

M2 generation rule: one `{if stuff "<model>" ... else stuff ...}` chain, **longest / most specific names first**
(variants inherit the base's name tag, section A1), limited to stuffs whose class tag is jammable.

### B2. New tags (all on the soldier)

| Tag | Meaning |
|-----|---------|
| `cur_<model>` (M2) / class tags (M1) | gun now in hand, set in `link_weapon` |
| `jam_<model>` / `jam_<class>` | that gun is jammed |
| `jam_held` | the gun in hand is jammed (recomputed on every link and tick) |
| `jr1` ... `jr15` per jammed key (M1: `jr7_riflew`; M2: one shared counter, see B9) | remaining clearing ticks |
| `jam_ticking` | the 1 s tick is running (guard against two ticks) |
| keep `js`, `jamca`, `jamre`, `jamfi`, `hangfire`, `hfixed`, `winterjam` | unchanged meaning |
| drop `jam`, `fixed` | replaced by `jam_<key>` and the countdown |

### B3. Options (HI:1325-1344) mapped

| Option today | New meaning |
|--------------|-------------|
| `cant_move 1` | **removed** (set 0 and delete both `chassis_work` lines HI:1778, HI:1502/1507) |
| `jam_fix_animations 1` | a one-shot, stance-correct animation on a working tick while the soldier stands still; stopped on `move on` |
| `random_fix_timer 1` | the same random chain now picks the **start value** of the countdown: 15/6/7/8/9/10/4/4/15 ticks (3.7 rounded to 4) |
| `manual_fix_timer` (15 s) | start value 15 |
| `ingame_jam_modifiers`, jamca / jamre / jamfi | unchanged, rolled at the fix |
| `hangfire` | unchanged; `hangfire_pt2` must not re-enable a jammed gun (B7) |
| `winter_season`, `siberia_winter_season` (both 0), `terrain_influence` | unchanged |

### B4. Script - `link_weapon` (HI:1386-1446)

At the end of `{on "link_weapon"}` (after the class branches):

    ; --- jam: which gun is in hand, is it jammed ---
    ;   M2: generated chain, specific names first
    {tags remove "cur_carcano_m91 cur_kar98k ... (all generated cur_ tags)"}
    {if stuff "carcano_m91_scoped" {tags add "cur_carcano_m91_scoped"}
     else stuff "carcano_m91"      {tags add "cur_carcano_m91"}
     ... }
    {call "jam_recheck"}

Fix the class hygiene too: in the flamethrower branch and the final `else` (HI:1438-1446) add
`{tags remove "jammable pistolw smgw riflew sniperw shotgunw mgunw"}`, so grenades and bazookas never take
a rifle's state (jam.md path 5).

### B5. Script - `jam_recheck` (new)

    {on "jam_recheck"
        {tags remove "jam_held"}
        ; M2: one line per model, generated
        {if tagged "cur_carcano_m91" {if tagged "jam_carcano_m91" {tags add "jam_held"}}}
        ...
        ; M1 instead: {if tagged "riflew" {if tagged "jam_riflew" {tags add "jam_held"}}} x5
        {if tagged "jam_held"
            {weapon_work "hand_right" 0}
            else
            {if not tagged "hangfire" {weapon_work "hand_right" 1}}
        }
    }

The `weapon_work` call is explicit every time, because the place flag persists across switches (section A2).

### B6. Script - jam start (replaces HI:1775-1830)

    {if not tagged "jamfi" {if tagged "js"
        {tags remove "js"}
        {call "jam_mark"}               ; adds jam_<cur model or class> + start countdown, generated
        {call "jam_recheck"}            ; turns the gun off now
        ; keep the cosmetic clicks / "jammed" report / talk of HI:1780-1790, without chassis_work
        {if not tagged "jam_ticking" {tags add "jam_ticking"} {delay 1 "jam_tick" {call "jam_tick"}}}
    }}

`jam_mark` (generated, M2 shape):

    {on "jam_mark"
        {if tagged "cur_carcano_m91" {tags add "jam_carcano_m91"}}
        ...
        {call "jam_need"}               ; only if no countdown is running
    }
    {on "jam_need"
        {if not tagged "jr1" ... {if not tagged "jr15"      ; generated: no countdown yet
            {if "random_fix_timer"
                {if rand 0.1 {tags add "jr15"} else rand 0.2 {tags add "jr6"} else rand 0.3 {tags add "jr7"}
                 else rand 0.4 {tags add "jr8"} else rand 0.5 {tags add "jr9"} else rand 0.6 {tags add "jr10"}
                 else rand 0.3 {tags add "jr4"} else rand 0.2 {tags add "jr4"} else {tags add "jr15"}}
                else {tags add "jr15"}}
        }}
    }

### B7. Script - the tick (progress, pause, resume)

    {on "jam_tick"
        {if dead {tags remove "jam_ticking"}               ; stop for good
         else
         {call "jam_recheck"}
         {if tagged "jam_held" {if not tagged "moving" {if not senseless {if not linked
             {call "jam_step"}                              ; one step of work
             {if "jam_fix_animations"
                 {if lying {ani_play "lie_reload_piat" 1.0}
                  else tagged "cover_stand" {ani_play "squat_reload_piat" 1.0}
                  else {ani_play "stand_reload_piat" 1.0}}}
             {if rand 0.3 {start_sound "weapon/reload"}}
         }}}}
         {call "jam_any"}                                   ; sets/clears jam_ticking (generated: any jam_ tag left?)
         {if tagged "jam_ticking" {delay 1 "jam_tick" {call "jam_tick"}}}
        }
    }
    {on "jam_step"                                          ; generated countdown
        {if tagged "jr1" {tags remove "jr1"} {call "jam_fix"}
         else tagged "jr2" {tags remove "jr2"} {tags add "jr1"}
         ...
         else tagged "jr15" {tags remove "jr15"} {tags add "jr14"}}
    }

Pause = the tick does not step while the soldier moves, is senseless, is in a seat or holds another gun.
Resume = the next free tick steps from the tag where it stopped: requirement (a). [V mechanism, T feel]

In `{on move on}` (HI:1901) add: `{ani_stop "lie_reload_piat"}{ani_stop "squat_reload_piat"}{ani_stop "stand_reload_piat"}`.

### B8. Script - fix (replaces `jam_fix` HI:1496-1516)

    {on "jam_fix"
        {call "jam_unmark"}             ; generated: remove jam_<cur model> (the held one)
        {call "jam_recheck"}            ; gun back on if nothing else is jammed in hand
        {call "spawn_shell"}{start_sound "weapon/reload"}
        {damage_report "body" "<c(00ff00)>jam fixed"}{talk "jubilation"}
        ; keep the ingame_jam_modifiers block (jamca / jamre / jamfi), drop attack_save / attack_load
    }

`hangfire_pt2` (HI:1525-1533): change `{weapon_work "hand_right" 1}` to `{call "jam_recheck"}`.
`hangfire` (HI:1517-1524) may turn the place off for 0.1-0.5 s; `jam_recheck` already leaves it off while
`hangfire` is tagged.

### B9. Cleanup and corner cases

| Case | Behaviour | Tag |
|------|-----------|-----|
| death | tick stops (`dead`); tags stay on the body, harmless | [V] |
| knocked out | tick pauses (`senseless`), resumes on waking | [V] |
| enters vehicle / gun | pauses (`linked`); the gun is not in his hand anyway | [V] |
| vehicle open seat that fires hand weapons | `jam_recheck` still blocks that gun | [I] |
| drops the jammed gun | jam stays on the soldier (M1/M2 limit); a same-model pickup is blocked | [V] limit |
| two different models jammed | M2: one shared countdown, it runs only while one of them is in hand; clearing removes the jam of the held one, the other starts a new countdown on its next tick (`jam_need`). Exact per-model progress would need jr-tags per model (generated, ~15 x models) - not worth it | [I] |
| empty hand / medkit | no `link_weapon`; `jam_held` from the last gun stays, place has no weapon, harmless | [V] |

### B10. What the player sees

- Clicks and "jammed" text as today; no freeze; the soldier can run, go prone, throw grenades, draw a pistol.
- With the jammed gun in hand he stands and works on it (one-shot animation, reload sounds) only while he is not ordered to move.
- "jam fixed" text when done.
- (b) Not delivered: AI soldiers in fire-at-will pick targets again by themselves [I]; a player's explicit
  attack order may have been dropped when the fire step failed [T], so the player may need to re-order.

### B11. Side effects

- MP: all changes are script, all `rand` stays inside the same events on all machines -> in sync if all players have the same file. [I, modweb net/rng]
- Balance: jams no longer kill; a jammed gunner can still retreat or throw. Clearing under fire now takes as long as he stands still.

-------------------------------------------------------------------------------

## C. Engine-side design (AS64, C:\dev\as64\src)

### C1. Per-item jam state

| Step | Where | Change | Tag |
|------|-------|--------|-----|
| State | `Inventory::eItemDesc` SRC\game\inventory\eInventory.h:169-193 | add `uint8 jamLeft;` (0 = not jammed, N = ticks left). It travels with the item: `eItem::Clone` / `Split` copy `m_desc` | [V] copy path eInventoryItem.cpp:36-46, 222-227 |
| Compare | `eItemDesc::operator==` SRC\game\entity\eStuffObject.cpp:72-80 | include `jamLeft`, so a jammed item is saved even if its prototype is not | [V] use eEntityStuff.cpp:188-193 |
| Text save | `eItemDesc::Read/Write(eSDLReader/Writer)` eStuffObject.cpp:100-130 | after the filling, optional identifier `jammed <n>`. Read must loop over identifiers (it errors on unknown ones today, :108) | [V] |
| Binary stream | `eItemDesc::Read/Write(IO::eStream)` eStuffObject.cpp:132-140 (used by `eItemCursor::Write`, eInventoryLocation.cpp:412-442, inside order packets) | **leave unchanged**: every machine sets the state by the same script, so it need not cross the network | [V] use, [I] packets |
| Who reaches the item | `eWeapon::m_item` (`GetItemDesc`, eWeapon.cpp:134-136); place -> `m_weapon` (eWeapon.h:86) | - | [V] |

### C2. Script action and conditions (next to `weapon_work`, eIA_Actor.cpp:943-967; register at :1340-1345)

    {weapon_jam "hand_right" set <n>}     ; jam the held item, n ticks to clear (no-op if already jammed)
    {weapon_jam "hand_right" work [<n>]}  ; n ticks of clearing (default 1); reaching 0 sends {on "weapon_unjammed"}
    {weapon_jam "hand_right" clear}
    {if weapon_jammed ["hand_right"]}     ; held item jammed
    {if weapon_jam_left <n>}              ; held item has at most n ticks left (for messages)

Implementation: `actor->m_weaponry->FindPlace(tag)->m_weapon->m_item->m_desc.jamLeft`. Conditions go into
SRC\game\interaction\eIA_If.cpp next to `able` (:178-189).

### C3. Where the shot is refused - gives (b)

`Weapon::eShooter::CanFire` (SRC\game\entity\eWeapon.h:840-843): add `&& !m_weapon->IsJammed()` with
`IsJammed()` = `m_item && m_item->m_desc.jamLeft`. Same in `eFlameShooter::CanFire` (eFlameShooter.h:25).
`IsAimable` stays true: the soldier keeps aiming, the fire / attack orders keep running
(eOrderWeaponFire.cpp:58-110 does not fail while the gun is merely not firing) and the first free shot after
clearing goes to the same target with no new order. [V code path, T behaviour]
Do **not** gate `IsAimable` (that is what `weapon_work` does and why orders fail today).

### C4. AI

`RateWeapon` (eWeaponSelector.cpp:201-224): return 0 for an item with `jamLeft`, so `SwitchWeapon`
(eHumanBrain.cpp:620-640) draws another gun on its next check (0.25-1 s, then 5-10 s) and `eAttack::Step`
re-checks weapons every 3-5 s. With no other gun the AI keeps aiming the jammed one until cleared. [V code, I behaviour]
For AI clearing, add `{weapon_jam inventory work}` (all jammed items carried), so a holstered gun clears too;
the mod decides per `user_control` which rule applies.

### C5. UI (local only, no sync risk)

Panel / ammo counter shows "JAMMED" or a red icon: SRC\game\control\eAmmoCounter.h, eGC_PanelActor.cpp:178 area. Optional.

### C6. Risks

| Risk | Note |
|------|------|
| Lockstep | New sim state. All players need the same exe **and** the same mod; mismatched exe -> script parse error `unknown action 'weapon_jam'` at load (loud, not a silent desync). [I, VIS-18] |
| Saves | New saves with a jammed item do not load on an old exe (unknown identifier). Old saves load fine |
| Replays | Old replays: unchanged as long as the old mod (no `weapon_jam`) is used. New replays need the new exe |
| Item merging | Weapons are not stackable; if a stackable item ever gets `jamLeft`, `CanMerge` must refuse unequal descs | [I] |

### C7. Pausable / readable script timer

Not worth it: the tag countdown (B7) gives pause and resume already, and with C2 the count lives on the item.

-------------------------------------------------------------------------------

## D. Balance knobs (owner decides)

| Knob | Current value | Where | Options |
|------|---------------|-------|---------|
| Clearing time | 3.7-15 s, mean about  8.6 s, 13 % at 15 s | HI:1811-1828 | keep, or 3-8 ticks |
| Clearing needs standing still | today: forced | B7 | still only (default) / also while walking (drop `moving` test) / also prone-crawling |
| Clearing needs the gun in hand | - | B7 | in hand (player) / also holstered (AI, needs C4 inventory work for exactness) |
| AI soldiers jam | yes, every unit with a jammable gun | HI:1750 | all / only `user_control` / AI at half rate |
| Jam chance per shot | pistol/smg 0.0007, rifle/sniper 0.0009, shotgun/mgun 0.001 | HI:1485-1490 | |
| Prone terrain extra | snow 0.0055, sand/swamp/mud 0.0045, shallow water 0.0025 | HI:1360-1364 | |
| Hangfire | 0.0002 (0.0021 with `jamre`), 20 % hand damage 50 | HI:1769-1770, 1526 | |
| Modifiers at fix | 10 % `jamca`, 10 % `jamre`, 5 % `jamfi` (never jams again) | HI:1509-1515 | |
| Winter | off (0.0065 / 0.0155) | HI:1328-1330 | |

-------------------------------------------------------------------------------

## E. Test list (all [T])

Test-only build: `riflejam` rate 0.0009 -> 0.2 (HI:1487) so jams come fast. Read game.log after each run;
expect no `unknown action`, `unexpected token`, `Number of tagged flags overflow`.

| # | Do | See |
|---|----|-----|
| 1 | Rifleman fires until "jammed", then order a move | he runs at once; no loop animation |
| 2 | Same, give a grenade throw | grenade is thrown (`link_weapon` for the grenade turns the place on) |
| 3 | Switch to pistol, fire | pistol fires |
| 4 | Switch back to the jammed rifle | it does not fire; working resumes when he stands |
| 5 | Stand 3 s, move 5 s, stand again | progress continues from where it was (count the reload sounds / time to "jam fixed") |
| 6 | Knock out (blast) while jammed, wait | resumes after waking |
| 7 | Enter a vehicle while jammed, exit | still jammed, resumes |
| 8 | Drop the jammed rifle, another man picks it up | **mod**: it works for him (known limit); **engine**: still jammed |
| 9 | Pick up a second rifle of the same model | **mod M2**: blocked (known limit); **engine**: works |
| 10 | Give an attack order on a far target, get a jam, let it clear without touching | **engine**: fires again at the same target; **mod**: note whether the order survived |
| 11 | AI squad in a long fight | **engine**: jammed AI soldiers draw pistols; **mod**: they stand and clear |
| 12 | Save during a jam, load | jam and progress kept |
| 13 | MP 2 players, same mod (+ same exe for engine), 15 min fight with many jams | no desync message; jams look the same on both screens |

-------------------------------------------------------------------------------

## F. Open questions for the owner

1. **Binding in the mod release**: per model (M2, generated, ~700 script lines) or per class (M1, small; any other rifle is blocked too)?
2. **Clearing rule**: only standing still with the gun in hand / also while walking / also while holstered (AI)?
3. **AI soldiers**: jam as now / only the player's men / AI at a lower rate?
4. **Engine release**: also do part C (true per-item jam, same-order resume, AI weapon swap), which requires every player to run the new AS64 exe?
