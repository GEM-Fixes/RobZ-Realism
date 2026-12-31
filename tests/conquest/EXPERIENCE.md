# Conquest experience

The gameplay overlay is checked in. Use the mod as usual. Normal multiplayer purchase lists and breeds are unchanged.

## Skill, names and prices of the squads

The second pass works on the first experience overlay, with the base mod available in the same folder.
Use a fresh copy of the first pass (RobZ commit df0feae) as input. Do not apply it twice.
Run `python tests/conquest/experience.py --balance "$FIRST_PASS_MOD" "$CHANGES"`, overlay the generated as64
directory on a copy of that input and delete the files that `$CHANGES/unused_files.txt` lists.
Then run `python tests/conquest/check_balance.py "$FINISHED_MOD"`.

It keeps the card IDs, unit roles and head counts. Only Conquest changes: the lists of normal multiplayer,
44-45 included, never name a generated soldier, and check_balance.py verifies that.

- **One skill per squad.** Every man of a squad or team has the same starting skill (rank included) and its leader
  one more. This is the RobZ pattern: 275 of 350 RobZ leaders are exactly one above their squad. A card without a leader is level.
- **The RobZ card is the base.** A squad starts from the skill of the card it copies. The formation's experience
  and its place among sister cards move it by at most two levels, within 1 to 9.
- **Names are promises.** A card that RobZ calls Veteran, Elite or Ace has at least skill 5, 7 or 9. Guards count as
  Veteran: the Guards army and cards with Guard in the name, not the Home Guard or men who guard a place (rocket site, plant, village). Crews of such cards start at 6, 7 or 8
  with the first man; other crews keep their mix.
- **The name follows the skill:** `[Veteran | Skill 5]` from 5, Elite from 7, Ace from 9, no word below.
- **Equipment.** The first man on a gun or vehicle decides its make: Veteran from 6, Elite from 7, and never less than
  the RobZ card sells. `equipment.make` takes RobZ's own make or writes a copy with better guns, both mounts of a gun
  included. Vehicles with machine guns only have no better make.
- **Rifles.** `equipment.rifle_for`: a bolt rifle is the Veteran one from 6; a scoped rifle Veteran from 6 and Elite
  from 7; below 6 the standard one, unless the RobZ man carries a better one at that skill. Missing makes are written
  to `as64/resource/set/stuff/rifle`: 0.75 of the time per shot, 150 m and one second less aiming for a scope, a
  second one for Elite.
- **Price.** Each squad is priced again with price_model.inc: its men, transport and single buy factor. Conquest gives no
  special discounts (buy sequence, squad and side factors below 1, Japanese snipers). Surcharges stay, and so do hand
  prices. A squad on a vehicle without an add-on rule costs the RobZ card plus the changed cost of its men.
  Guns and vehicles keep the prices of the first pass.

A recruit for a higher-skilled position starts at the minimum effective skill of that card.
The generated tags follow the final expanded crew order. They refer to breeds with the same
loadout and role. If a starting rank would put the recruit over the minimum even with level 1
perks, the recruit uses the same rank table from its unpromoted start. The original squad
and survivors keep their starting ranks. Names use the base RobZ human descriptions.

Vehicle CP, score and weight come from a matching part, then its parent equipment or the
original non-captured model. If necessary the closest year with a complete entry supplies the values.
A preset with an existing weight-only stub uses the cq_hull wrapper for CP and score.
The base multiplayer lists remain unchanged.

## First pass coverage

The baseline is 28fb9bc2d8fe3c1829ff59f320e4aec70ca3cc50. Counting each original block once gives 669 battalions (628 named entries and 41 generic ones), 642 attached companies and 264 combat sections. Ten supply-only sections retain their old composition. Counting each eligible year separately gives 681 battalion, 707 company and 296 combat-section entries. Ten additional sector splits retain the same title and unit while distinguishing different experience profiles within a year.

The following counts include those sector splits. The last column counts lines on which at least one crewman or soldier has a changed breed. Original skills that already fit, fixed specialists and some heroes can remain unchanged.

| Role | Lines checked | Changed personnel |
|---|---:|---:|
| aa_gun | 354 | 354 |
| artillery | 479 | 470 |
| assault | 651 | 651 |
| assault_gun | 255 | 255 |
| at_gun | 811 | 811 |
| at_infantry | 952 | 944 |
| engineer | 969 | 968 |
| heavy_tank | 138 | 138 |
| infantry_gun | 322 | 322 |
| light_tank | 223 | 223 |
| light_vehicle | 530 | 530 |
| machine_gun | 1609 | 1609 |
| medium_tank | 722 | 722 |
| mortar | 2111 | 2105 |
| officer | 83 | 22 |
| rifle | 2393 | 2393 |
| sniper | 364 | 247 |
| tank_destroyer | 244 | 244 |
| transport | 476 | 476 |

## Soviet assignments

The Guards now receive the 48th Guards Heavy Tank Regiment in the Volga and 1943 settings, the 3rd Guards Airborne in 1943 and 9th Guards Airborne in 1944 and 1945. The Volga window includes January 1943. Their supplies follow them. The Guards also receive the grain elevator garrison, the Guards airborne company, Pavlov's House, the partisan drop with Guards airborne troops and the Graudenz advance section. The mixed grain elevator garrison and partisan drop are assigned by their Guards component. A Guards parent army alone does not change the designation of the 32nd Tank Brigade.

## Assumptions

[experience.json](experience.json) maps 760 formation and sector matches across 30 sectors to a profile, evidence type, source keys and interpretation. Study covers 100 distinct formations. Roster uses role estimates. Hold uses the fallback in [experience.py](experience.py), as do generic formations and independent companies and sections without a study. Profiles are design estimates. No historical record establishes exact weapon-skill percentages.

Samples are deterministic within each card. A squad repeated twelve times uses the same mix twelve times. The lowest band uses 3 and the highest uses 8. Snipers have a target floor of 6. Starting rank bonuses come from the mod's veterancy tables. Base skill has a floor of 1. Gun crews vary in tankgun, machine gun and cannon proficiency. Kits, skins, rank tables, equipment families and head counts are preserved. The base-game Japanese jap_kanoeshidan_type38rifle is retained if the separate game breed file is absent.

The generator uses price_model.inc and the source buy annotations. For an unchanged loadout it adds the difference between the old and new effective weapon tier values to the live MP and CP, respecting fixed CP and class factors. It then totals members and applies team, transport, sequence and squad rules. Equipment, hand-priced specialists and hero budgets retain their separate prices. Old comments can differ from the live member sum. The copied SVT squad in particular now uses its own loadout and the Soviet discount.

## Equipment and card text

The equipment pass covers mounted weapons, including direct-fire support. The first listed crew member on each mount supplies the tier target. Level 6 requests Veteran and 7 or higher requests Elite. This is a design choice. The game may put another crew member in the gunner seat. Troops listed on a tow vehicle do not set the tier of its gun.

Matching RobZ entities take precedence. Where only a Veteran version exists the card may still use that version with a higher-skill crew. For a gun without a complete matching vehicle, the generator copies the model-bearing definition, preserving its original crew positions, protection, inventory and secondary weapons. It selects an existing matching gun when available. Additional gun files inherit their parent and adjust reload time. The default Veteran and Elite factors of 0.85 and 0.70 follow the ZiS-S-53 example. When inheriting an existing Veteran gun, Elite recharge is at most 90% of that Veteran value. These are gameplay assumptions. Existing hand prices remain in force. Unsupported mounts keep their equipment and use crew skill variation.

There are 130 new definitions, 62 new gun files and 6,588 unique English card keys across the presets. Titles show the equipment tier when resolved and mean starting skill. For example, a Veteran 75mm PaK 40 with a level 4 and a level 6 crew member displays Crew 5.0. Its description shows both levels. Four supply cards explicitly retain their original crews. The audit checks both English lookup paths, original equipment family, generated definitions and gun references. In-game text fitting, card icons, wrecks, weapon switching, AI purchases and spawn tests still require AS64.

The game finds much by the name of a vehicle, so each new definition also gets (equipment.publish):

* the AS64 copy of its source where one exists, because that file holds the drive keys (Power, DriveGears and others)
* the name of its source in {props}, so that the script blocks of that vehicle apply: sounds, smoke launchers, hatches
* wrecks (_x, _xx), a name in #robz_experience_vehicles.lng and its damage picture in resource/set/registry/unit.reg

A later change to a vehicle or gun does not reach its copies until this pass runs again. The source snapshots in hardware.json and card_names.json represent this baseline. Refresh them when the underlying gun definitions or names change. Rebuild into a fresh destination to avoid stale files.

## Rebuilding and testing

Use a pristine source mod directory from the baseline and a separate working copy of the mod as the destination. Run from the repository root. The generator replaces the destination Conquest lists, so reconcile any subsequent roster edits first. Run this pass after the standard list generator. Clean out obsolete generated cx_ breeds when profiles change.

```sh
python tests/conquest/experience.py "$PRISTINE_MOD" "$OUTPUT_MOD"
python tests/conquest/check_experience.py "$PRISTINE_MOD" "$OUTPUT_MOD"
python tests/conquest/check_conquest_data.py "$OUTPUT_MOD"
```

The comparison test passed. It checks every original year, troop order by source breed, equipment, army, card price against the roster, company, strength and platoon size. The regular checker passed the roster and English localization checks. The partial checkout lacked maps, artwork and the complete entity library. The standard MP pricecheck --check --no-calc output matched baseline exactly, including five price comment differences and thirteen orphan comments. The separate full calculator and AS64 game were unavailable.

The bot tables refer to original cards. The checker flags 487 named battalion-year entries with three or more heavy cards and no direct bot name match. Current AS64 documents Match::standIn for same-button substitutions. Smoke-test AI artillery, tank and gun purchases, lobby selection in Volga, portraits and actual spawns in the intended AS64 build before merging.

## Campaign availability audit

The sector year in atlas.set or atlas_pacific.set selects a purchase preset. A formation must match the army, year, road and sector filters in the force book. Its roster then specifies the actual cards. A preset can carry units that no named force buys. The dates on an organisation table describe a template. Model names and table dates alone do not establish local combat availability. A 445 preset covers the 1944-45 transition.

The audit compared armour in named battalions, attachments and sections across all 30 sectors, then examined gaps against service evidence. This was a targeted review, not verification of every existing assignment. Historical months on the new choices describe their intended context. There is no monthly gate inside a sector.

The 1943 Kharkov setting already includes the July Kursk fighting. The Dnieper includes late 1943 and the KV-85s of the 34th Guards Heavy Tank Regiment. The SU-76 was available in the generic Soviet list but missing from the named Dnieper choices. The Guards shop has an early T-34-85 named t34_3_43, but its purchase tags are 44 and 45. [Early T-34-85 fielding](https://battlefield.ru/content/view/85/lang%2Cen/) and [KV-85 fielding](https://www.tankarchives.com/2019/12/kotins-bobtail.html) support keeping this boundary.

[Reinforcement sources and settings](reinforcements.py) add three company-slot detachments and five sections. They are optional, using the preset MP and existing experience rules. Vehicle counts are gameplay estimates. The new options add six cards, bringing the English card total to 6,594. The comparison test checks these separately from the baseline and the ten sector splits.

## Optional specialists and mixed equipment

The [specialist roster](specialists.txt) adds 46 company-slot choices and five sections across the 30 sectors. The existing battalions, companies and sections keep their composition, manpower, quantities, platoon sizes and prices. No formation condition or strength tiers are introduced. Each line in the catalogue identifies the army, year, sectors, experience profile, display text and purchases for a separate attachment.

The titles describe tactical roles. Each group is a representative game detachment. The composition and counts are design estimates using equipment available to the army and period. A crossing party fights on foot, and a bunker detachment brings the defenders and weapons. Neither adds map structures or new crossing mechanics. No horse team was available in the loaded presets. The catalogue uses foot columns, trucks, carriers and existing towed units.

The mixed Guards group pairs three T-34-76s with four T-34-85s and distinguishes tank crews from the SMG riders. The mixed Sherman section adds a choice of one rocket-equipped Tulip, two standard Shermans and a Firefly, alongside the existing three-Tulip section. Other examples include rear-area security squads with captured guns, an American patrol with captured transport and a combined infantry and AVRE breach team.

The new cards use the experience generator's RobZ infantry calculation and preserve fixed equipment prices. The five special ammunition loads trade existing rounds one for one. The ZiS-3 and PaK 40 gain armour-piercing rounds. The leIG 18, Type 41 and M4A3 (75 mm) gain high explosive. These use the standard gun and preserve the starting chamber. The checker compares each new definition with its source and verifies total ammunition counts.

The English card total is now 6,718. Run both checks above after rebuilding. The specialist checks include all 30 sector/year and army combinations represented by the catalogue, crew manifests, offer IDs, referenced equipment families and ammunition loads.

### Selected historical references

* [German motorized reconnaissance battalions in North Africa](https://www.generalstaff.org/NAF/Pt_I_1941-1942/942gimc.pdf#page=1)
* [Soviet tank formations and equipment](https://cgsc.contentdm.oclc.org/digital/api/collection/p15040coll6/id/5358/download#page=13)
* [Terrain Factors in the Russian Campaign](https://history.army.mil/Portals/143/Images/Publications/Publication%20By%20Title%20Images/T%20PDF/CMH_Pub_104-5.pdf#page=31)
* [Sherman with RP-3 rockets in Germany, IWM BU 3158](https://commons.wikimedia.org/wiki/File%3ASherman_tank_with_RP-3_rockets_Germany_06-04-1945_IWM_BU_3158.jpg)
* [Australian War Memorial, 2/3rd Independent Company](https://collection.awm.gov.au/U56148)
* [US Marine Corps, Victory and Occupation](https://www.marines.mil/portals/1/Publications/History%20of%20U.S.%20Marine%20Corps%20Operations%20in%20WWII%20Vol%20V_Victory%20and%20Occupation%20%20PCN%2019000262800.pdf#page=63)
