Last updated: 2027-01-02

This file is a short summary of all work on RobZ Realism 1.31.0 since the import of the original mod; it is kept up to date with every change to the mod.

# RobZ Realism 1.31.0: changes

Baseline: the imported mod (git "Start (part N/28)"). Covered: 2026-11-16 to 2026-11-19, up to commit 2566d233a, plus the not yet committed work of 2026-11-19 evening (small shovel for every breed, 60 mm call-in price).
Needs AS64 1.3.0 or newer, or the original game. Entries from before 2026-12-27 that name AS64 1.2.31 or older are history.
Every balance and gameplay value is listed in BALANCE.md. Nothing has been tested in the game yet.

Wave 23 (2026-12-03 evening to 2026-12-04 morning) follows, newest first. Nothing built since the 2026-11-30 pack
has run in the game. Reasons and owner answers: notes/robz-open-items.md (N-89 to N-161). Not in these entries
yet: the map picture batch, still running.

## Version 1.31.10 (2027-01-02, not run in the game)

Everything since 1.31.9, the biggest first. The entries below and in the sections Conquest have the details.
- Conquest, High Command: 77 maps with new open ground at both ends, `high_command.set`, AI players that take the nearest flag first.
- Close attacks: explosives placed by hand on tanks and guns, in an AS64 with close assaults. New items for every version of the game: sticky bomb No. 74, thermite grenade AN-M14.
- Close combat: levels, bayonets, swords, spears and shovels of the soldiers for the AS64 with the new close combat.
- Conquest, custom units: the player changes the soldiers and the equipment of his own squads in Battlegroup and High Command.
- AS64's own tunnels: the Japanese Tunnel Diggers dig them. The tank obstacles have their own tab in the Dig tool.
- Real crew sizes of tanks and other vehicles. A whole barrage in one resupply. Conquest: base versions of Veteran and Elite vehicles and guns.
- Corrected: Dig in in the Spread rule wheel, the price of the German flamethrower man of 1944, the sandbag position of the mortars.
- Version number in mod.info, as64/mod.info and the version line of the main menu.

All players of a match need the same version. Values in BALANCE.md 0zzzzzzzzz_Y to 0zzzzzzzzz_ZC.

## Close combat of AS64 (2027-01-02, not run in the game)

- For the AS64 with the new close combat. Older AS64 and the original game get the new levels, the bayonet of the Mosin and the charger's rifle only.
- Every soldier has a close combat level by his training and his unit. Japanese soldiers are one level better than others.
- Most riflemen fight with a bayonet. It is fixed when they run at the enemy.
- Japanese officers and squad leaders carry a sword. The grenade chargers carry a long spear and two grenades.
- Knives, the small shovel and the trench shovels are weapons.
- Self-loading rifles and the shotgun fire single rounds in a fight, submachine guns and machine guns bursts.
- AI players: assault, parachute and landing troops, shock troops and all Japanese riflemen charge by themselves.
- A knife in the hand no longer kills a man who runs into it.
- New checks: tests/check_breed_look.py and tests/check_breed_melee.py.
- The Tunnel Digger and the man with sticky bombs have their levels too. tests/conquest/check_conquest_data.py reads the lists with "as64_close_combat".

## AS64's own tunnels: the Japanese Tunnel Diggers dig them; tank obstacles in the Dig tool (2027-01-01, not run in the game)

Owner: "only Japanese tunnel digger"; "Robz hedgehog and large hedgehig can go under the tunnels expansion as another obstacle tab".
Counts in an AS64 that has its own tunnels, in Enhanced with the switch tunnels on ((mod "as64_tunnels" ...)). Other versions of AS64, Classic and the original game read the other half and stay as they were.
- The card Tunnel Digger (1944 and later) has two men for 120 MP there, one for 150 MP elsewhere. Each has a Type 38 rifle, 2 anti-personnel mines and 1 trench shovel with 6 uses: together enough for one
  tunnel of 30 m with two entrances in open ground. They dig half as fast again as AS64's normal speed. No other soldier of RobZ digs tunnels. Everybody can use, defend and storm them.
- New soldier mp/jap/jap_tunneler: otsu_mg_ammo with the perk {"tunneling" 1.5} and without the tunnel shovel.
- The button Tunnel of the fortification page (the tunnel of 300 m) and the tunnel shovel of otsu_mg_ammo are gone there. Their files stay, for the other versions and for maps.
- New as64/resource/set/as64/tunnels.set: the kilograms of explosive of the rounds that only RobZ has. An explosion wears a tunnel down by them.
- New as64/resource/set/as64/works.set: RobZ's Deep Foxhole and Shovel Scrape on the tab Light of the Dig tool, the two hedgehogs on the tab Obstacles. They cost what their buttons cost, and the buttons stay.
- A man in a tunnel throws no auto smoke (interaction_entity/human.inc). Two script lines more in the middle of the file: timers that run in a save of an older version are lost once.
- Conquest: the seven Tunnel Digger cards and the ten lines of battalions.set and battalions_pacific.set that name them stand there in both versions. The copies of the soldier keep the perk. The Japanese formations with
  them have 1 to 3 men more and cost 30 to 90 MP less where the tunnels are.
- Checks: check_as64_lists.py knows the two new files and looks for missing brackets. check_conquest_data.py also reads the lists without "as64_tunnels" and compares the conditional perks of each copy with its soldier.

Values in BALANCE.md 0zzzzzzzzz_ZC.

## Close attacks on tanks and guns: sticky bomb, thermite grenade, AS64's close assault (2027-01-01, not run in the game)

Owner: "Both now" (sticky bomb and thermite grenade), "it's destroyed black" (a spiked gun).
- New for the British, 1941 to 1943: the sticky bomb No. 74. One man in Pioneer Section and Battalion Pioneer Section has two, in place of two satchel charges. It goes through 25 mm of armour.
- New for the Americans, 1942 on: the thermite grenade AN-M14. One man in the Combat Engineer squads has two, in place of two satchel charges, and the man with the mine detector in the Airborne
  Engineer squads has one more item. It ruins a gun without a blast.
- Both are in the normal lists and in Conquest. No price has changed.
- In an AS64 that has close assaults, soldiers put explosives on a tank by hand. Satchel charges, dynamite, grenade bundles, magnetic charges, anti-tank mines and the lunge mine each have
  their own places, fuse and depth of armour. On track, side, turret ring or gun they stop a medium or heavy tank. On the engine deck, under the belly, in a hatch or in an open top they
  work as before, and a charge destroys it.
- Magnetic charges do not hold on tanks with Zimmerit.
- A towed gun whose barrel is ruined becomes a black wreck and stays one. A tank with a ruined gun drives on.
- In the original game, in Classic and in an AS64 without close assaults, both new grenades are thrown. The Type 99 mine loses its certain kill of every man within 8 m in every Enhanced game. Everything else is as before there.

For modders: the attacks are in as64/resource/set/as64/assault, the events robz_as_low, robz_as_inside and robz_as_thermite in robz_late.inc. Values in BALANCE.md 0zzzzzzzzz_ZB.

## Mortars no longer build the round sandbag position (2027-01-01, not run in the game)

Owner: "Remove the round sandbag buildables that mortars have from robz".
- The button Fortify position is gone from the mortars that had it: Brixia 45 mm, Type 97, Type 94, 4.2 inch (British and American), PM-38 and sGrW 42 (all versions), Type 97 150 mm, and the
  base game's mortars bm37, m1mortar, ml3 and sgrw42. The button shows while the gun has the item sandbag_kit2 in its box; the item is out of these files.
- The prop round_sandbag, round_sandbag2 or round_sandbag3 (it picks the sandbags that are built) is out of all mortars, also of the 3 inch, 81 mm and 82 mm ones that had the prop without the item.
- Ten mortars that stand on maps had the item in the map file: it is out there too (4v4_stanlingrad_2 and nine skirmish maps).
- As before: towed guns, machine guns on stands and rocket launchers (also the 200 mm Type 4) keep the button. The sandbag entities and their models stay, so sandbags on maps are as they were.
  AS64's own trenches with their round pits stay.

## Dig in is back in the Spread rule wheel (2027-01-01, not run in the game)

Owner: "Fix the dig in issue on main. You can drop the old trench (have to look at the actual model it builds, as names are swapped) as it's been deperecated".
- Dig in was missing from the rule wheel in 1.31.8 and 1.31.9. as64/resource/set/as64/dig_in.set had a (mod not "as64_trenches" ...) block, and AS64 refuses a list with such a block as a whole. The file has plain entries only now.
- Out of the list: Big Foxhole (trench_bighole, builder spawner_trench_bighole, model trench_big). AS64's own trenches replace it. The entity, its model and its button in the original game and Classic stay.
- In the list, in this order: Deep Foxhole (hedgehog, builder eg_dig_in, model trench_sit_2), sandbag wall (barricade, sandbag3), Shovel Scrape (scrape, cover_skirmisher), and Shallow Foxhole (trench_low, cover_skirmisher), which is off.
- An order that a player has saved in the options stays, without the Big Foxhole.
- barrage.set, field_work.set and unit_info.set are read the same strict way and have no such block. New: tests/check_as64_lists.py, and the deploy tool stops when one of these files has one.

## German flamethrower teams of 1944 at their real price (2027-01-01, not run in the game)

- The flamethrower man of the 44-45 list kept 1 MP and 1.0 CP when the other years got 42 MP and 1.44 CP. He has the same price now.
- Conquest adds up the men of a team, so its German flamethrower teams of 1944 were almost free. They cost 50 to 61 MP now (was 9 to 20). Formations with them cost more.
- In the normal 44-45 list the team still costs 54 MP, as its card says, and 0.44 CP more.

Values in BALANCE.md 0zzzzzzzzz_ZA.

## A whole barrage in one resupply (2026-12-31, not run in the game)

Owner: "Weapons that fire barrage should resupply the entire barrage amount per resupply tick. Use the largest if it overlaps. Account for the calliope. Verify that units cannot get blocked from resupply if there is not enough supply points for a full draw, aka a partial draw of the amount is allowed."

- One resupply gives a rocket launcher its whole load: 60 rockets for the Calliope, 48 for the BM-8-48, 32 for the Land Mattress, 16 for the BM-13, 12 for the BM-31-12. It was one to four.
- Guns and howitzers with a barrage get all shells of it: 6 of 75 to 90 mm, 4 of 105 to 122 mm, 3 of 128 to 155 mm. Smoke and white phosphorus too.
- A truck or crate with too few points for the whole barrage gives the part that it can pay. A crate with 80 points gives a Calliope 20 rockets.
- Each round costs the same points as before, and trucks and crates hold as many points as before. A Calliope load costs 225 of the 500 points of an artillery truck.
- Aimed rounds (armour-piercing, HEAT) and mortars are as before.

Saves: old saves load. All players of a match need the same version of the mod, as always.
For modders: a new launcher needs several rows in properties/resupply_generic.inc, see the head of the file. Values in BALANCE.md 0zzzzzzzzz_Z. The copy of this file in the sub-mod
RobZ Shrapnel Canister was already older than this mod's file and still has the old rows: run its build/gen_copies.js before it is used.

## Real crew sizes: seats of tanks and other vehicles (2026-12-31, not run in the game)

Owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically"
and "44-45 can change for crew count".

- Every tank, gun carriage, armoured car and half-track was compared with the real crew. 114 vehicle files got one or two seats more. Examples: T-34-85, Panzer III,
  Jagdpanther, Brummbar and Churchill Mk IV 5, ISU-122 5, KV-2 and Elefant 6, Priest and M3 Grant 7, M8 Greyhound and Sd.Kfz. 234 4.
- 21 files lost a seat that no gun needs: Jagdpanzer IV, StuG III E, KV-8 and Tetrarch (8 files), Firefly (4), Crusader III (3), OT-34 and BT-42 (2 each), the Panzer III
  flame tank and the Humber, whose commander loads now.
- The cards of 1941 to 1945 bring the real crew (46, 86, 115, 173 and 158 cards), and so do 159 cards of the 44-45 mode and 717 cards of Conquest. Where a card had too many men it brings fewer: IS-2,
  Firefly and StuH 42 4, OT-34, Crusader III and Humber 3. Prices and command points are the same.
- IS-2, StuH 42, M5A1 and M4A3E2 (76) keep one seat more than the crew: it is the place at the roof machine gun. A man from inside goes there when the gun is needed.
- The hull gunner of the Hetzer, StuG III G, Turan and Panther D and every sixth or seventh man could not be hit. The damage scripts roll for them now, at the chance
  of the second gunner.
- Added afterwards (owner: "Fix the crusader and lvt"): Crusader AA Mk II 4 men (was 3), LVT(A)-4 6 men (was 4). The LVTs of the US Marine Raiders squad stay as they
  were; two of the four Raiders who had no place in each LVT get one.
- Texts: 283 descriptions show the new crew. The names and
  descriptions of 679 Conquest cards show the new number of men and their skill, and 11 formations the new number of personnel.
- Not changed: passenger places of half-tracks and the gun crews on tractors. The added men of open vehicles are not visible.

Saves: old saves load and the men keep their seats. In a battle saved with a Firefly, Crusader III, OT-34, BT-42, Humber or Panzer III flame tank the man of the removed
seat is no longer in the vehicle. Script timers that run in a save from 1.31.6 or older are lost once, as noted below for the fault search.
For modders: table with sources in notes/robz-crew-seats.md, values in BALANCE.md 0zzzzzzzzz_Y. The off-game tests count only the rolls that belong to a man.

Conquest, base versions (2027-01-01, owner: "veteran or elite units (tanks/cannons) go down to their base versions and lose their higher crew skill"; not played)
- `base_versions.set` tells AS64 what a Veteran or Elite vehicle or gun is once its whole crew is gone or it was lost and comes back: 233 vehicles and guns, 143 crewmen and
  597 cards. Examples: Jagdpanther [Veteran] becomes the Jagdpanther and costs 150 MP less, the PaK 40 of a Veteran or Elite crew the plain PaK 40, the Guards' IS-2 the IS-2.
- The new crew has a weapon skill of 3 or 4. The list is made by `tests/conquest/make_base_versions.py`. AS64 without this rule and the original game do not read it.

Conquest, custom units (2027-01-01, owner: "I think he wanted to be able to change their equipment as well", "Special and captured weapons should not be capped."; not played)
- `designer.set` switches the custom units of AS64's modes Battlegroup and High Command on: a player changes the soldiers and the equipment of his own squads. AS64 takes soldiers,
  weapons and prices from the squads of each formation. Without AS64 or with an older one nothing changes.
- `designer_lists.set` has what the lists do not say: the groups and prices of 39 kinds of equipment (an RPG-40 2 MP, an RPG-43 4, a Hohlladung 6, a Panzerfaust 60 8), 34 families of
  weapons that are one kind for captured weapons, 34 soldiers that are never on offer, and the men whose special weapon is not in their hands. `tests/conquest/make_designer.py` makes it.
- The sticky bomb No. 74 costs 4 MP there, as the Type 99 mine, and the thermite grenade counts as a charge. Tunnel Diggers are never on offer, with and without AS64's tunnels.
- No soldier, card or price of RobZ changed. `check_conquest_data.py --designer` checks the two files and looks for custom units that are better and cheaper than a normal card.

## Bullets against armour: fewer wrecks, more stun (2026-12-31, not run in the game)

Owner: "These rounds should mostly kill, crew, stun, and cause component damage. Rifle and lmg AP in particular are there to be more of a threat than a
killer", "They can still wreck, just reduced especially for small arms" and "Up the 50/dshk  it should only be a bit weaker than it was".
- Rifle and machine gun rounds that go through still wreck armoured cars and light tanks, but much later. In the simulation (armoured cars, side,
  50 m) machine gun AP wrecked 3 of 100 after 15 hits (was 20) and 19 of 100 after 90 hits (was 67). Pistol rounds no longer break or wreck a hull.
- .50 and 12.7 mm are a little weaker: .50 AP wrecked 61 of 100 armoured cars after 15 hits (was 88) and 92 after 20 (was 95).
- New: a bullet that goes through the hull or the turret can stun the crew for 2 seconds (rifle calibre) or 3 seconds (12.7 to 15 mm), at most once
  in 8 seconds. Crew kills and damage to engine, tracks and gun keep their chances.
- Medium and heavy tanks: hull chances of a bullet were 0 and stay 0; the stun, the damage count and the plate wear rule apply to them too.
- Saves: script lines in the middle grew, so running timers of older saves are lost once.
Values: BALANCE.md, section 0zzzk, "Bullets: hull break, wreck, damage count, wear and stun".

## Light tanks drive round thick trees (2026-12-31, not run in the game)

Owner: "Vehicles don't respect what they can actually drive through at times. Noticeable with light tanks". A thick tree has stopped a tank with the prop light since
the crushing rework, but the route search still took it for a tree that falls. Works in every AS64 from 1.3, in Classic and in the original game.
- obstacles.reg: new obstacle class "tree_big", as "tree" but blocked for the light profiles. The 38 thick trees with the prop big carry it.
- pather.set: new profile "tank.light_crush", last in the list: as "tank" (right of way, houses), but "tree_big" and "small_hedgehog" are blocked for it.
- 54 .def files, 23 in resource and 31 in as64, name the new profile: Crusader I to III, Chi-Ha 47, 57 and 120, Marder II and III, M18, Grille, TACAM T-60, Sd.Kfz. 138/1.
  They no longer break the armoured fence, which is for medium and heavy tanks. The wheeled Sd.Kfz. 231 plans as the other armoured cars.
- Medium and heavy tanks still fell these trees; trucks and armoured cars plan as before. No cost of an old profile changed.
- Left: the LVT-4 still plans through thick trees, Universal Carrier, Wasp and 3-inch gun carrier through small hedgehogs. SS-D, SS-Ki, Nimrod, T-20, K-50 and RSO go
  round thick trees that they could fell.

## Vehicles with a fixed gun start off Hold (2026-12-31, not run in the game)

Owner: "Have hold off on these vehicles by default in robz". Enhanced only, with an AS64 that has pull request 537 (a draft on this day). An older AS64, Classic and
the original game pass the tag over: there these vehicles start on Hold as before.
- 62 vehicles and 17 Conquest versions of them have the line {props "starts_off_hold"} in their .def, the as64 copies too.
- 30 on wheels and half-tracks: M4 81 mm, T15, T19, T48, Sd.Kfz. 234/3 and 234/4, 250/7, 250/10, 250/11, 251/9, 251/10, both 251/1 rocket half-tracks, Stuka zu Fuss,
  Zgkw. 303(f), BM-13, BM-8-48, BM-31, Dodge WC55, Willys with a gun.
- 32 on tracks: M7, M12, M149, Hummel, Wespe, Grille, Sd.Kfz. 138/1, Bishop, Ho-Ni II, Ho-Ro, Ha-To, SU-76, SU-122, SU-152, ISU-152, Jagdtiger, Sturmtiger, BM-8-24,
  3-inch gun carrier, B-4, Br-5, Karl.
- Off Hold such a vehicle turns for its gun by itself and never leaves its place. On Hold only an attack order turns it. A Hold that a player sets, or that a save has, stays.
- Not marked: every vehicle with a turret, and mounts that turn nearly all round (M15A1, Sd.Kfz. 7/2, Sd.Kfz. 8 Flak, Isuzu AA). Bots play as before.

## Fault search of 2026-12-31: repairs (2026-12-31, not run in the game)

Owner: "Fix all but the disabled maps". The fourteen maps that 1.pat switches off stay off. The cards of the normal 44-45 list are the same as before.

Points and buy lists
- 28 vehicles and guns that got a load of their own on 2026-12-28 had no entry for army points, score and flag capture; they count again. Among them, also in
  44-45: the issued Pak 40, the Hetzer, the Tiger ace and the Churchill Mk IV of an ally.
- Squads with more men than their vehicle has seats: the extra men now start beside it (Bersaglieri_Mot_41 and _43, the Japanese mechanized hero section of
  1943, the US mechanized combat engineers, and 17 Conquest cards of the motorised Bersaglieri).
- The captured gun how_pak3 has its picture.

Vehicles and wrecks
- 41 vehicles and guns had no wreck and kept their undamaged model when destroyed; they have one now. 190 more got the models for damaged parts.
- Machine guns that could not take the ammunition in their box: Centurion coaxial gun, Turan I of 1944, the Hungarian Tiger, Sd.Kfz. 251 and tank turret.
- Seats: the Humber's commander has a real seat inside and can get in and out. Riders can use all four places on an Ostwind. The fifth and sixth crew men of the
  M3 Grant can get in and out. The Universal Carrier and Sd.Kfz. 250/7 lose a seat that nobody could enter or leave. The GAZ-AAA with the 4M has its third door.
- The mission Huon seats its man at the carrier's gun; he had the removed seat.

Weapons
- HEAT penetration is the same at every distance for the guns that still had the falling values, and the HE shells of five small guns fall as all others do.
- Guns of 90 to 105 mm fire AP and HEAT that can hurt a tank before HE. The 122 mm of the IS-2 and the M-30 still take HE first.
- The Suomi m/31 of one kit had the magazine of the PPSh. The British squad leader of 2nd type has rounds for his rifle grenade launcher.
- The RS-82 rockets of the Il-2 have the blast class of the same rocket on a truck.

Effects and wear
- A charge or rocket whose blast has two core layers wore the same part twice; each part is worn once per burst now.
- Flares of the call-ins show on country roads, wooden bridges, shallow water and puddles. Flak that hits ice, and 20 and 23 mm aircraft guns on every ground, have
  a burst. The turning sound of one flak turret and the light of one lamp are back.

Bots
- In the modes that pay in large sums, and in every match whose budget is paid out, the income reads 0 and the bots bought no tank. They buy tanks there now.
- Japan 1941 and the Axis minors 1945 have their single rifleman, who takes empty flags. Two rows for cards that no year sells are gone.
- Conquest: every squad that a bot gets has an order; some stood at the spawn. New line in game.log: STAND_INS, this match is a Conquest battle.
- The bots ask once per second if the enemy has tanks; before, they asked in every tick.

Conquest (AS64)
- New road "Solomons and Borneo" (1944 and 1945), Commonwealth against Japan: Northern Solomons, Bougainville, Wewak, Tarakan, Balikpapan. New Zealanders and Fijians fight
  in the Solomons in 1943. 8 companies and 4 sections that nobody could choose are offered now, with 15 new formation entries for both sides.
- The names of five map flags are translated into the 8 languages.
- For modders: check_conquest_data.py reports a company or section that no road offers.

Texts and maps
- 16 caps and helmets and 9 other items showed a raw key; they have names. 45 gun descriptions show the figures of the gun file, 46 squad descriptions of AS64 the
  right men and weapons. The German 30 mm AP round is no longer called APCR.
- Burnt (3v3 and 4v4) has its four fallen guardsmen. Fuel and dirt puddles are back on nine maps. Bastogne Town and Rauray have their missing ground pictures.
- Three environments name a reflection picture that exists.

Saves: old saves load. Script timers that run in a save from 1.31.6 or older are lost once. This was so before these repairs too: the actions had moved already.
For modders: new checks tests/check_wrecks.py (every unit has a wreck) and tests/check_unit_entries.py (every sold unit has its entry). The off-game tests follow
the near-burst decisions of 2026-12-26 again.

## Burst size by explosive filler (2026-12-31, not run in the game)

Pictures, sounds and ground marks only; no damage value changed. All terrain files in set/interaction_terrain/effects, and the steel hits in generic.inc.
- 81, 82 and 90 mm mortars (and the light 120 mm bomb of 1.58 kg): the burst of a 75 mm shell; was about that of a hand grenade.
- Anti-tank mine (4 kg): the burst of a 107 to 150 mm mortar on every ground; was the smallest burst of all. Replaces the owner's small look of 2026-12-11.
- Nebelwerfer 41, Panzerwerfer 42, Calliope, Land Mattress (2.3 to 3.2 kg) and the 5 in aircraft rocket (3.4 kg): the same burst; was that of the
  82 mm rocket or of the aircraft bomb. It costs more to draw than the 82 mm one. The 82 mm rockets stay as they were.
- 114 mm guns (1.8 to 2 kg): the burst of the 105 mm; was that of the 150 mm.
- Aircraft bombs of 120 to 130 kg and the M-31 300 mm rocket (28.9 kg): the largest common burst; the bombs had that of a 2 to 3 kg satchel.
- 107 to 150 mm mortars keep their burst on rock, bridges and puddles, and get the medium hit on steel.
- Satchel and dynamite on country roads: their own burst; the "grenade" rule stood above theirs.
- On wooden bridges and puddles the 28 to 60 cm rounds no longer fall to a smaller burst.

## Conquest: maps for the mode High Command (2026-12-31, not run in the game)

Conquest only. Only an AS64 that has the mode High Command uses these files. The normal maps and lists did not change.
- 77 new maps in as64/resource/map/multi/high_command/: copies of the 21 Frontlines maps and of 56 normal maps, with new open ground at both ends.
- All start points are 230 m outside the original playable map, the same at both ends. Three low folds of ground hide units that arrive.
- The last position is just inside the defenders' edge of the original map. The first and the second one are at about a third and two thirds of it.
- In the first battle (Encounter) each side has a flag just inside its own edge, beside the one or two flags in the middle.
- Each map has one end that is always the defended one. On the 21 Frontlines maps it is the end that the Frontlines mission defends and the trenches and guns face from.
- The front edge of each deployment zone is at least 260 m from every start point of the attackers. It is also at least 260 m from the rearmost start point of the defenders.
- high_command.mi is for the first battle, high_command_a.mi for a defending Axis and high_command_b.mi for defending Allies. The normal map lists do not show them.
- bot.lua: in High Command an AI player knows where each flag is and takes the nearest one first. Other modes did not change.
- build/deploy puts these maps into one pak, as64/resource/map.pak (2.3 GB of files, 0.43 GB in the pak).
- For modders: tests/conquest/high_command_maps.md tells you how to make and check the maps.

## Conquest: ammunition for every company that needs it (2026-12-31, not run in the game)

Conquest only (AS64). Owner: "Allow unlimited lines per company, section, battalion. Then do it".
- AS64 gets lists of any length (its branch conquest-unlimited-lines). Only the limit of 40 points for a section stays.
- The 77 companies that had no room now bring ammunition, 22 more get the infantry crates that had no room beside their shells, and 24 of the 25 full
  sections bring a heavy truck or an artillery crate. The Guards' section of three captured Panthers is at 40 points and brings none.
- The new lines stand in (mod "as64_long_lists" ...). AS64 1.3.5 and older pass them over and play these companies as before.
- A running operation: a formation whose attached company or section got a line starts its next battle at full strength once, as after any change of a list.
- For modders: check_conquest_data.py checks both readings, with and without the longer lists; logistics.py and variety.py write them.

## Every soldier digs trenches (2026-12-31, run in the game)

Only in Enhanced with an AS64 that has the trenches. The times and the pace come with the AS64 change of the same day; an older AS64 with these files lets every soldier with a trench shovel dig.
- field_work.set no longer leaves the digging to the Trench Engineers (`{diggers "fw3_"}` is out): any soldier with a trench shovel can dig. Everyone but Trench Engineers takes 50% longer than a new one of them (AS64's default, not in the file), and two men at most work at one trench instead of four (`{men 2}`). Whoever helps needs a trench shovel of his own.
- Deep trenches, positions and sections that have caved in still need a trench shovel, walls and roofs Shovel and bags. Trench Engineers bring them, are faster with each level and the only ones who earn levels by digging.
- Royal Engineers and the Guards' Sapper Squad are RobZ's own again: price, men, packs, ranks and card text. The men made for them (`fw3_eng_saper2`, `fw3_saper2`, `fw3_saper3`, their Lee-Enfield versions, `fw3_guard_sapper_rifle1` to `4`) are gone. They carry trench shovels of their own, so they dig like every other soldier.
- The Soviet Guards have the Trench Engineers card of every other army instead: two men, 100 MP, from level 1 (`fw3_diggers(rus_guard)`, `fw3_diggers_43(rus_guard)`, man `fw3_rus_guard_saper`).
- The trench texts say so, and that a click with the Dig button on a trench opens its menu for any soldiers.
- The texts no longer name a large gun pit for 2 trench shovels: the matching AS64 change has one small gun pit for guns like the PaK 40, for 1 trench shovel. Blasts wear trenches 10% faster there.

## Conquest: support sections, right ammunition, platoon skills, year units (2026-12-30 and 31, not run in the game)

Conquest only (AS64). The normal lists, 44-45 included, did not change.

Support sections. Owner: "add sections that every army in every operation for 'Trench Diggers' and Engineering Trucks. Mine disposals are for
mine disposal now. We also need fuel trucks" and "the old engineering section can be renamed mine clearers. Also add mining sections as well".
- Every army has these in every sector and every year in which it fights, beside its ammunition section: Mine Clearers (the old engineering
  section, same id), Mine Layers (two anti-tank and two anti-personnel mine teams), Trench Diggers (four teams of two), Engineering Trucks (two)
  and Fuel Trucks (two). Trench Diggers are offered only by an AS64 that has trenches.
- New card "Fuel Truck" for all nine armies, every year: 6 barrels of 500 l, 5 jerrycans of 60 l, 1 repair kit. Put a barrel in a man's hands
  and click the vehicle. Vehicles of human players use fuel whenever they drive; those of AI players use none.
- New Conquest cards for the Guards: Trench Engineers 1942 to 1945, and in 1942 mine teams and an engineering truck.

Ammunition. Owner: "Some companies and sections bring infantry ammo when they need to bring heavy ammo for their primary units".
- Most lists of attached companies (634 of 757) and 24 sections bring supply units that fit their weapons: heavy trucks or artillery crates for tanks, guns of
  50 mm and more, rocket launchers and mortars from 107 mm; infantry trucks or crates for the rest. 39 lists had only infantry ammunition for such weapons.
- 77 companies had the six lines that the game allowed and 25 sections were full. They got theirs on 2026-12-31, see the entry above.

Platoon skills and replacements. Owner: "Would they realistically not have even more variation in skill?", "Replacements should arrive at the skill of
the lowest infantry card in the formation" and on squad equipment and researched values "where logical" and "yes now".
- 642 formation entries were researched one by one (384 with a source, 258 by estimate). Platoons of a company have their own skill, at most three
  different ones in a company. The gap between the weakest and the strongest squad is now usually 3 or 4 levels, it was 1.
- A replacement arrives at the skill of the weakest infantry squad of his formation, never above that of the man he replaces.
- More kinds of squad where history supports it, among them RobZ squads that no formation used before.
- Skill 9 is only for squads that are named Ace.

Units by shell year. Conquest now uses the year units of 30 December in every year. This also repairs 12 cards whose vehicle had no capture
points and no score in its year, among them the OT-34 of 1942.

For modders: new programs tests/conquest/logistics.py and variety.py with check_variety.py. Run logistics.py last, after every program that changes the lists.
"Rocket Site Guard Squad" and four other squads that guard a place no longer count as Guards (balance.py).

## Every human skin checked, 41 repaired (2026-12-30, not run in the game)

Owner: "load every single human skin and make sure none are "blue and distorted" from being setup with older human models".
- All 830 skins (765 of the mod, 65 of the game) were drawn in three poses, then every mesh was measured against the skeleton of the
  present human model (owner: "Are you sure you are fitting them to the newer human model?"). All fit: the worst is 1.6 off, a man is 36 tall.
- The Romanians were checked on their own: all 34 soldiers, their 4 skins (summer, winter, desert), helmet and beret. No fault found, and
  none in the installed 1.31.8. In 1.31.7 the Finnish, Estonian and Afrika Korps skins were distorted or blue; that was repaired on 27 December.
- 41 skins had other picture faults, now repaired:
  - the right half of the uniform picture was empty, so parts were black: Soviet coats (hands, collar, belt), US 82nd (collar, leg pockets),
    US 101st medic, German paratrooper officer and medic (trousers, collar);
  - a normal map was black or in the wrong format, so the light was wrong: Italian and Bulgarian tank crews, old Finnish and Estonian skins;
  - wrong boot or pouch picture: waffen-pe-smock-mgun, ita-re-mvsn-officer (desert), ita-mas-smg (new smg1_pouch.mtl);
  - 15 faces without a picture: six Waffen-SS paratrooper skins.
- New check: `node tests/skins/check_skins.js` (about 80 seconds, 0 faults now). It compares the bone paths as the game does and measures the fit
  of each mesh. Tried on the skins from before 27 December: it finds all eleven Finnish and Estonian ones and all three Afrika Korps ones.
- The separate Workshop mod "Skins for Robz Realism Mod" is made for the old human model. With it on, 32 skins used by 139 RobZ soldiers are blue.

## Units by shell year in every army (2026-12-30, not run in the game)

Owner: "Check shells by year for every unit and split where needed. Update buys and conquest." and
"44-45 is being left untouched remember. It gets its own units for now".
- Germany: PaK 38, PaK 38 Elite, sIG 33, Grille, StuG III G, Sd.Kfz. 251/9, StuIG 33B and PzKpfw 756(r) have units for their early years.
  In 1944 the Volksgrenadier Sturm Platoon, the Das Reich veterans and the Stosstrupp carry the Panzerfaust 60, not the 100.
- Britain: 2-pounder APCBC from 1943 (Matilda IIA), AP for the Crusader II of 1941 and 1942; 6-pounder APCBC in 1943 (Churchill IV,
  Crusader III); M72 AP for the Sherman II and V of 1942; 3-inch APCBC for the M10 and M61 for the M3 Lee from 1944; 3.7-inch gun with
  SAP to 1943 and AP from 1944. The Archer is no longer sold in 1943.
- USA: 57 mm M1 and T48 with AP only and the 60 mm mortar with HE only in 1942 and 1943; T15 GMC with AP and HE; M4 and M4A1 of 1942 with
  AP in place of M61; M36 of 1944 without HVAP. Bazooka soldiers of 1942 and 1943 carry HEAT rockets only, the same number. The M4A3 is
  no longer sold in 1943.
- Soviet Union, Axis minors, Japan: 19 year units (T-34-57, ZIS-2, M-37, SU-76, OT-34, SU-122, BT-42, KV-85, IS-1, SU-85 Guards,
  Semovente 75/18, Type 41, Chi-Ha, Type 91, Finnish KV-1 and PaK 38). The ZiS-30 loses its APCR.
- The normal Assault Zones list 44-45 is unchanged: 1113 cards compared with the last commit, the same cards, units, loads, soldiers and
  prices. The single years 41 to 45 and Conquest use the year units.
- Ammunition fire: loadgate_gen.js gave the new units their rows, and 36 captured, foreign and other units that had none now have their
  own tag (also the Bishop, whose tag named a round it no longer carries). Nine units of the 44-45 list would change too; they were left as
  they are (N-959).
- New units have their AS64 copies (499 pairs, 0 faults). The bot data test passes (96 of 96).

## HE wears every component it reaches; wear for mine rollers and Tulip rails (2026-12-30, not run in the game)

Owner: "How would you handle the other items that lack wear. Can we add handling for blast per component without compromising hitting weak points?"
- One burst wears each component that it reaches, once, by the energy left there and the plate of that component ({on blast}, safety_pool.inc). Was: only the first part met by each blast layer.
- A part that the shell itself hit is not worn again by its own burst. The body wear on heavy tank fronts is unchanged in the simulator.
- Floor rule: a floor that breaks wears the body unless this burst already wore the body by two steps or more. Was: any part met first cancelled it.
- Mine rollers (m4a3m, t34m): own pool of 10. An anti-tank mine is one step. Full pool: the drums come off, the tank lives, repair 30 s. Was: the first mine took them off.
- Shells of 149 to 170 mm on mine rollers or on rocket tubes no longer count as a hit on the hull.
- Tulip rails (both tanks): the launcher rules of the Calliope, repair 20 s, reload 60 s, no cook-off. Was: a rail could not be broken.
- No wear, on purpose: bumper, glass, windows, ram, roller arms. Track volumes without a side: a blast gives no left or right.
- New alerts: robz_wp_burst_no_side, robz_wp_roller_no_rung.
- Files: tank.inc, robz_mine.inc, robz_nearmiss.inc, robz_rocket_launchers.inc, safety_pool.inc, safety_bighe.inc, m4a4_tulip.def, m4a4_firefly_tulip.def (and as64 twins).
- Checked off the game: 12 tanks and half-tracks, 4 shells, 6 places. The share of knock-outs did not change; the roller tanks differ by less than chance.

## M18 recoilless and bazooka: HE and smoke rounds burst on armor (2026-12-30, not run in the game)

Owner: "No I meant the recoiless throws that error with its he" (alert robz_pierce_class_missing).
- Cause: three launcher rounds had no burst setting (detonationThickness). They kept the penetration of the launcher (M18 76 mm, bazooka 100 mm), went through the plate and had no damage class there.
- m18recoilless.fg, m18recoilless.wp and bazooka.wp now burst on any plate, as every gun HE and smoke round does.
- The M18 HE round also has the size tag of a 57 mm gun HE shell, so a direct hit wears the part it meets. Before, it wore nothing.
- All other rounds were checked: no other HE or smoke round of a gun, launcher or rifle has this gap.

## High explosive wears a vehicle through every plate; hull plate of the Sd.Kfz. 232 (2026-12-30, not run in the game)

Owner: "Trace it. Fix the plate" (alert robz_pool_volume_unknown, 183 times in the last match log) and "No I meant the recoiless throws that error with its he".
- Cause: robz_pool_part (safety_pool.inc) asked the engine for "volume_armored" when a hit part was in none of its lists. The engine answers that only for the worn armor of a man (helmet, vest), never for the plate of a vehicle. So every plate that was not named gave the alert and no wear.
- Not a fault of the M18 recoilless. It is every HE round and near burst: tank guns, mortars, rockets, grenades. The M18 shows it often because its small burst meets one part only.
- Affected: 71 part names on tanks, armored cars and half-tracks of the buy lists. Examples: skirt and detail plates (Panzer III and IV, StuG, T-34, IS-2, SU-85, SU-100), gun shields (251, 250, M10, Achilles, Ho-Ni), machine gun barrels, stowage boxes, extra plates of the Cromwell and Firefly.
- Now these parts wear the body, or the turret for three of them, as the rule was meant since 2026-12-10. The nose plates of the M26E4 wear its nose and mantlet for the first time.
- No wear, and no alert: rocket tubes of the Calliope and Tulip, mine rollers and their arms, bumpers, windows, the ram box.
- A name in no list wears the body too. The alert stays and tells only that the name should be added.
- Sd.Kfz. 232: the lowest hull box (body3) had no plate, so a hit on it did nothing. It has 5.5 mm now, as the belly beside it.
- Checked over 394 units of the buy lists: no part is left without a rule. The Bishop was not read (no model beside its file).

## Type 97 anti-tank rifle: no HE at armored vehicles (2026-12-30, not run in the game)

Owner: "the japanese 20mm at rifle is shooting he at armored vehicles".
- Cause: a soldier never changes the loaded round for a target. When the gunner had no AP left he loaded his own HE, although the assistants still had AP, and stayed with HE until it was gone, also after a resupply. The rule "zenite" of set/target/ammo.set let him fire it at armor, where it pierces 0.05 mm.
- set/target/ammo.set, armoredcar, light_tank and tank: the row "zenite" is now three rows (stackable, size_minimum, ptr) that hold every round but this HE. Compared for all rounds and classes: nothing else changed.
- The gunner carries 25 AP (was 15 AP and 20 HE), as the other two Type 97 gunners. The assistants keep 10 AP and 10 HE each. He loads HE only when the whole squad has no AP.
- The HE round is ptr20he.fg.ammo now (was ptr20.fg.ptr_fg.ammo, kept for older saves and maps). By its new name a crate gives it to the assistants only; it gave it to the gunner before, and never to them.
- Limit: with HE loaded he holds fire at armor until he has fired it at men, guns or trucks, or the player changes the round. No data can unload it.

## Separate rounds for the BESA, Boys, PzB 39 and Suomi; every resupply checked by the game's own rules (2026-12-30, not run in the game)

Owner: "Split ammo if there is an overlap like that.", "Fix the french ones", "Validate that allow weapons can resupply through the exact code.", then: "the split is only done for guns that were truly different or are across nations that would get a multiplier".
- Split, because the guns are different and a captured or imported gun got the price of another one:
  - BESA belt (mg_besa.belt.red). German MG 34, MG 42 and ZB 53 no longer draw it at 10 times the price, and the BESA no longer takes Mauser belts.
  - Anti-tank rifles: ptr is the 14.5 mm round of the PTRD and PTRS only; new ptr_boys (.55 Boys) and ptr_pzb (7.92x94 of the PzB 39). The captured PTRD of the Ostfront costs 10 times the home price now.
  - Suomi drum (suomi_drum, 9x19 mm). It was the PPSh drum with 7.62x25 mm rounds. The captured PPSh of the Axis minors costs 10 times the home price now.
- All other shared rounds stay shared: the guns fire the same cartridge, or no army has a wrong price from it.
- French 155 mm: 1 shell per hand-out for 150 points as captured ammunition (80 from a crate, which holds no more), 15 for the Axis minors. Was 3 shells for 20.
- Vehicles that carried a round their gun cannot fire: Black Prince, 3-inch Gun Carrier (Bren), P40 (Breda 38), ZSU-37 (it loaded the German 37 mm round and got nothing back), four spare half-track files.
- British 2-inch mortar: at most 16 rounds of each type. With more, the inventory was full, the truck still paid and the rounds were lost.
- New soldier ost_at_rifle_ptrd_asst: the assistant of the PTRD team, as the old one but with 14.5 mm rounds.
- Older saves: no name of a round is gone. The old belt stays as mg_mauser.belt.red.ammo for saves only, and old rounds still fit the Boys, PzB 39 and Suomi. New rounds come from the next resupply.
- New check: tests/conquest/check_resupply_exact.py. Values: BALANCE.md 0zzzzzzzzz_Q.

## Resupply for every weapon, British prices, missing names (2026-12-30, not run in the game)

Owner: "Check for missing locals in conquest there definitely is still some. Also some weapons recently added still can't reload in 44-45 mode, and I assume others like the m8 for the Commonwealth", "Britain is exempt from the 10x multiplier in cost", "The buzogany needs reuspllied now too".
- Britain pays the home price for lend-lease ammunition, no longer 10 times as much. The M8 Scott now gets a full hand-out from a crate.
  Captured ammunition stays at 10 times the price. Owner, asked if the exemption covers it: "2b" (lend-lease only).
- Axis minor heavy shells cost as much as those of the other armies: 210 mm 40 (was 5), 149 mm 15 (was 5), three French 155 mm 20 (was 2; changed later the same day, see above).
  Owner: "1a".
- US bazookas and the Willys with 2 bazookas reload again: since 2026-11-30 their supply rows named no round.
- New supply rows for weapons that had none: 44M Buzoganyveto, captured BM-13, BM-8-48, sWG 41 and 25-pdr, Nebelwerfer 41 of the Axis minors, smoke launchers of the Panther D,
  57 mm M1, bazooka and shotgun of the British, British 2-inch mortar on US cards, bazooka and Panzerschreck of the Soviets, MG 34 and MG 42 drums of several armies.
- Rounds that cost more than their truck or crate holds never came. They now cost what it holds.
- The Bishop, 15 cm sIG 33 and Obice 210 loaded a round of another gun; the Bishop could never reload.
- Names: 151 Veteran and Elite guns of Conquest showed a raw key, now the name of the gun in every language. 17 more names, among them the German gun crew, the British
  Willys, the OT-34-85, the Steyr pistol and the British smoke barrage.
- New check: tests/conquest/check_supply_and_names.py. Values: BALANCE.md 0zzzzzzzzz_P.

## The unit card of AS64's Enhanced, the original descriptions back (2026-12-30, run in the game)

Only for an AS64 that has the new unit card, in Enhanced. The original game and Classic keep the stat texts. An Enhanced without the card shows the descriptions, but no numbers with them.
- The card reads armour, rounds, machine guns and the men of a squad from the mod itself, so the texts need not repeat them. as64/localization/info.lng has the mod's original descriptions again: 1,115 cards and vehicles. No text was newly written. A unit that never had a description opens on its numbers.
- Left out: texts of the first import that read as generated (most of the Axis Minors' and Japanese vehicles'), joke texts, and texts that were only a label.
- 11 squads have another number of men today than their old text says; the table on the card is right.
- The Trench Engineers' cards keep only how to dig.
- as64/resource/set/as64/unit_info.set: all tank and anti-tank guns tell their penetration at 20, 100, 170 and 250 m. First-aid kits, small shovels, barrel cases, fuel and matches are not listed among a soldier's items.
- The .50 cal AN/M2 of the veteran Jumbo has a name.

## Trench Engineers in the Guards' Sapper Squad, trench texts (2026-12-30, run in the game)

Only for an AS64 that has the trenches, in Enhanced. The original game, Classic and older versions of AS64 keep the squad as it is.
- The Soviet Guards have no Mine Disposal Experts, so they got no Trench Engineers card on 2026-12-28 and could not dig. Four of the five riflemen in their Sapper Squad
  (1943-45, still 136 MP and 8 men) are Trench Engineers now, with 1 trench shovel and 8 Shovel and bags each. They keep their rifles, mines, hedgehog, mine detector and rank 3.
- The squad's card explains how to dig, as the Trench Engineers' cards do.
- The trench texts name the positions as the matching AS64 change does: open and roofed firing positions, round pits for mortars and guns, a large gun pit for 2 trench shovels.

## Conquest: Veteran and Elite makes for every crew and rifleman, Frontline maps off (2026-12-30, not run in the game)

Only Conquest changes, except that normal Battle Zones no longer lists the 21 adapted Frontline maps.
- The first man on a gun or vehicle decides its make: Veteran from skill 6, Elite from 7. 187 copies now fill the makes that RobZ lacks, among them the Hummel, Wespe, SU-152, Churchill Mk.IV, OT-34, Turan, M24 and StuG III E, and Elite versions of the T-34 (1943), IS-1, ISU-152, Jagdpanther, Toldi and several mortars. MG carriers and motorcycles have no better make.
- A copy loads in 85 % (Veteran) or 70 % (Elite) of the time, on its second mount too, takes RobZ's accuracy on the move for that make, and its artillery zeroes in as RobZ's Veteran artillery does.
- Rifles follow the skill of the man: a Veteran bolt rifle from 6, a Veteran scoped rifle from 6 and an Elite one from 7, the standard rifle below. New makes for rifles that had none, after mosin_vet, mosin_s_vet and mosin_s_elite. Elite riflemen carry the Veteran rifle: RobZ gives both the same rate of fire (2026-12-05).
- A Veteran rifle is priced as one. Scoped rifles have one price.
- The adapted Frontline maps are out of the Conquest map lists and out of the mod for now, with their fixed capture order. They are kept in tests/conquest/frontline_maps.

## Conquest squads: one skill per squad, names that keep their promise, new prices (2026-12-30, not run in the game)

Only Conquest changes; the buy menus and soldiers of normal multiplayer, 44-45 included, do not.
- Every man of a squad has the same skill and the squad leader one more. The squads of a formation differ from each other instead.
- A squad starts from the skill of its RobZ card. Veteran cards have at least skill 5, Elite 7 and Ace 9; Guards count as Veteran. Names show the skill the squad has: "[Veteran | Skill 5]".
- Squad prices come from the RobZ formula, without its special discounts. 2,779 of 6,718 cards change price: 990 up, 1,789 down.
- Veteran guns and vehicles of RobZ no longer turn into Standard ones.
- tests/conquest/check_balance.py checks skills, names and prices of every squad.

## Conquest soldiers no longer stop the mod from loading (2026-12-30, loads in the game)

- The game refused the mod with "Number expected! (/set/breed/mp/axis_minor/cx_032a745e.set, line 13)": the generator of the Conquest soldiers had put quotes around numbers. All 5,218 generated soldiers are corrected; no value changes.
- The generator writes numbers and skill levels without quotes, and its second pass reads them so. tests/conquest/check_conquest_data.py reports such quotes in every soldier file.

## Conquest: experience, equipment, new detachments and maps (2026-12-29, not run in the game)

Branch codex/conquest-experience. Only Conquest changes; the buy menus and soldiers of normal multiplayer do not.
- Every formation has its own mix of green and experienced soldiers and crews: about 3,130 copies of soldiers with other weapon skills, in their own files (cx_*). Kits, skins, head counts and rank tables stay. Prices follow the skill.
- Crews of skill 6 and up get a Veteran vehicle or gun, 7 and up an Elite one: it reloads in 85% or 70% of the time.
- 59 new detachments and sections that a player can pick, and five ammunition loads (more armor-piercing for PaK 40 and ZiS-3, more high explosive for leIG 18, Type 41 and M4A3).
- The Guards formations of the Soviets belong to the Guards army now, with Guards supplies.
- 21 Frontline maps can be fought over in Conquest (battle_zones.mi).
- Added in the merge: the game finds sounds, smoke launchers, wrecks, damage pictures and names by the name of a vehicle, and the new Veteran and Elite vehicles have names of their own. They now carry the name of the vehicle they copy for the scripts, and have wrecks, names and damage pictures. 84 of them take the AS64 file of the vehicle they copy, which holds the drive values; they were made from the file for the original game.
- Values, sources and open points: tests/conquest/EXPERIENCE.md.

## The British heavy crate reloads the Humber (2026-12-29, not run in the game)

Owner 2026-12-29: "Fix both".
- The British artillery crate (box_ammo_eng_art) has a row for the 15 mm rounds of the Humber armored car: 25 rounds for 2 points, up to 200 rounds, as in the British artillery truck. The truck and the infantry supplies had the row already.
- The explosive sniper rounds reload with an AS64 that has the matching change of 2026-12-29. Nothing changed for them in the mod.

## Infantry supplies reload every round below 50 mm; the Type 97 reloads (2026-12-28, calculated, not run in the game)

Owner 2026-12-28: "Can the Japan 20 mm at rifle? reload from resupply." and "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates where it it applicable to that faction".
- Infantry ammunition trucks, crates and small crates of each army now hold a row for every round below 50 mm that a unit of that army carries, in any year and in Conquest: autocannon and AA rounds of 20 to 40 mm, tank and anti-tank rounds of 20 to 47 mm, the 45 mm Brixia mortar, and the rounds of foreign weapons on cards of the army. About 600 new rows; values in BALANCE.md (0zzzzzzzzz_O).
- Type 97 anti-tank rifle: no list could supply it since 2026-11-30. A supply row works only when all words of the weapon's filling ("ammo ptr20") are in the file name of the round, and ptr.ammo and ptr_fg.ammo have no "ptr20". ptr20.ammo is ptr20.apt.ammo now and ptr_fg.ammo is ptr20.fg.ptr_fg.ammo; the Japanese gunners and assistants carry the ptr20 round. Five Japanese lists have a row for it.
- Old saves, maps and kits that name "ptr_fg" or "ptr20" still find the rounds, because the old words are in the new names.
- Axis minors: the small crate of the Fiat 35 placed a US crate. It has its own crate and list now (ammo_box_small_axm, box_ammo_small_axm).
- Special rounds (APCR, HEAT, hollow charge, incendiary, phosphorus) stay in the special crates (owner, 2026-12-05). Flares for calls and the 215 mm rocket stay out too. Infantry half-tracks and the Kangaroo have no new rows except the Type 97 row of the Japanese half-track.
- Japan still has no small crate: its list is up to date, but no truck carries one.
- Explosive sniper rounds (Mauser, Mosin, 9 breeds) have rows in all lists and still reload in no supply zone of the original game, for the same reason as the Type 97. AS64 needs a change for them; a new file name would give them to every rifleman.

## The smoke buttons take the Italian smoke grenade (2026-12-28, not run in the game)

Owner 2026-12-28: "some smoke grenades like the italians don't show for the smoke throw action" and "The 77 and 15 should be the ap grenades button."
- The infantry smoke buttons look for an item with the tags "smoke" and "grenade". The Italian CCM 34 (ccm34smoke), the only smoke grenade of the Italian soldiers, had no "smoke" tag, so the buttons neither showed nor counted it. It has the tag now.
- The British No. 77 and the American M15 are white phosphorus and keep the tags "wp" and "fg": they belong to the button for anti-personnel grenades, burn where they land and stay off the smoke buttons.

## Anti-tank grenades, charges and fire bottles have a spread (2026-12-28, calculated, not run in the game)

Owner 2026-12-28: "give all of them that spread."
- 18 thrown items land anywhere in a circle of 0.75 m around the aim, the white landing circle that direct control in AS64 draws for them: anti-tank grenades, Hohlladung, Geballte Ladung, RG-42 bundle, satchel, Kasapanos charges, dynamite, demolition charge, Molotov cocktail and OTO 42. Before, 8 of them landed exactly on the aim and 10 had a spread of 0.1 to 0.4 m.
- The 4 kg Kasapanos charge had 2 m in multiplayer and 0.4 m in single player. It has the same spread in both now.
- Hand grenades and smoke grenades did not change. Values in BALANCE.md (0zzzzzzzzz_M).

## Mushroom cloud in the big ground explosion (2026-12-28, not run in the game)

- ex_fg_big (HE of about 114 to 170 mm): a brown mushroom cloud rises from the middle and leans one of six ways, picked at random per explosion.
- All its smoke is the animated smokeend_lightloop smoke, all in one dark brown dust colour; the other dust layers of ex_fg_big are the same dark brown, with new layers of thrown up dirt (fan, chunks, big chunks); about 30 m high and 20 m wide.
- ex_fg_big_mortar (107, 120 and 150 mm mortars) is now a smaller copy of ex_fg_big, about two thirds the size. Its damage zone is unchanged. New files: ex_fg_big_mortar_cloud_body.inc and _1 to _6.
- ex_fg_medium (70% of the size) and ex_fg_small (52%) are now smaller copies of ex_fg_big too, with their damage zones as before; medium now uses the sound wob_he_s2. The small one has a 60% wider base, and its dust shoots out faster and stops sooner, and its mushroom cloud is about 13 m high and 14 m wide. New files: ex_fg_medium_cloud_* and ex_fg_small_cloud_*.
- Snow versions (ex_fg_big_w, ex_fg_big_mortar_w, ex_fg_medium_w, ex_fg_small_w) are now the same as the normal ones, with white dust and a white cloud. New files: ex_fg_*_w_cloud_*.
- ex_fg_medium_mortar (81-90 mm mortars) has the new look too, at 40% of the size of ex_fg_big. ex_fg_medium_mortar_w is the same with white dust. New files: ex_fg_medium_mortar_cloud_* and ex_fg_medium_mortar_w_cloud_*.
- Explosion sounds: every variation (snow, on steel) now has the sound of its normal version. Rockets (ex_fg_small_deep, ex_fg_medium_deep) stay one step louder: wob_he_s2 and s3.
- All these explosions (ex_fg_big, medium, small, maximum, the mortars and rockets, with snow versions): no smoke lasts longer than 15 seconds (was up to 19).
- Light HE shells (20-57 mm) and rifle grenades no longer make a big burst on wood, sandbags, soldiers and snow objects or in the air: shells use ex_fg_minimum, rifle grenades their ground burst (generic.inc, air.inc).
- Rockets: ex_fg_small_deep, ex_fg_medium_deep and ex_fg_maximum (28 cm rockets, also 203 mm+ shells) have the new look, with white snow versions. The first two have no mushroom cloud, but the same thrown dirt as ex_fg_big. In ex_fg_small_deep the center dust starts at full strength and then fades. ex_fg_medium_deep is the same explosion, a third bigger. Rockets now have their own explosions on snow, ice and steel (new ex_fg_*_deep_w, metal_hit_fg_*_rocket; generic.inc, snow.inc, ice.inc). Small, medium and medium_mortar = wob_he_s2, big and big_mortar = wob_he_s4.
- New files: smokeend_lightloop_slow.ebm (the same smoke pictures, slower and played once, so the smoke never freezes on its last frame; listed in texture/alpha.inc), ex_fg_big_cloud_body.inc (the look), ex_fg_big_cloud_1 to _6 (direction and tilt), fx_piece_cloud_1 to _6 (invisible carriers).

## Snow version of the zenite explosion (2026-12-28, not run in the game)

- ex_fg_zenite_w (20 mm HE and similar shells on snow) is now a copy of ex_fg_zenite with white dust in place of brown. Flash, sparks and fire are the same.
- ex_bul_zenit_snow (the small zenite hit on snow and ice) is now a copy of ex_bul_zenit in the same way.

## Tiger Ausf. E: camouflage under the snow paint (2026-12-28, seen only in previews, not run in the game)

- Snow maps (#1): the Tiger E (pz6e, pz6e_ger2) has the camouflage of textmod 2a with the worn whitewash over it. The damaged and burnt tanks match. Textmod 2a itself did not change.

## AS64's own trenches in place of Long Trench and Big Foxhole (2026-12-28, run in the game as a separate mod on 1.31.7; this version: see the pull request)

- Only for an AS64 that has the trenches, in Enhanced. The original game, Classic and older versions of AS64 keep Long Trench, Big Foxhole and every card as they
  are: the new lines stand in (mod "as64_trenches" ...), the old ones in (mod not "as64_trenches" ...).
- New card in every army and year: Trench Engineers, 2 men, 100 MP, beside the Mine Disposal Experts. Each has 1 trench shovel, 8 Shovel and bags and a small shovel;
  no mine detector, no explosives. Only they and the Royal Engineers dig the new trenches.
- Royal Engineers (British special points, 1941, 1942, 1944-45): 2 points instead of 1. The men dig and start at level 3. Their Dodge is as before.
  Fewer mines, to make room for the bags: 12 AT mines (1941) and 9 (1942) instead of 18, and 39 AP mines (1942) instead of 45.
- The buttons Long Trench and Big Foxhole and the Spread order's Big Foxhole are out there, and the cards of the other engineers no longer name them.
  The other foxholes, the scrape, the tunnel and all wire and sandbag buttons stay. Trenches on maps stay.
- Times and costs: as64/resource/set/as64/field_work.set. Models, buttons and damage rules come with AS64.
- New texts are in English only.
- Open: the Engineering sections of Conquest still bring Mine Disposal Experts, whose trench shovels have no use there any more.

## Winter and desert skins for the vehicles, icons for sandbags and shovels (2026-12-28, seen only in previews, not run in the game)

- PACKING, read first: resource/entity now holds more than 65,535 files and comes to more than 4 GB, so it no longer fits in one entity.pak. In our own test copy about 1,500 vehicle pictures (.dds) are in texture.pak instead, with the same path (entity/...). The game finds them there. The same path must not be in both paks. The files here are all under resource/entity as usual; only the packing has to change.
- Snow maps (#1): tanks, assault guns, self-propelled guns, armored cars, half-tracks, cars, trucks and cannons of all nations have worn whitewash in place of the flat white, and most wrecks match. Several had no snow paint before. Whitewash also runs over crosses, stars and badges.
- Snow on the tracks: the track materials name a picture of their own (..._w.dds, with ..._w#1.dds for snow). On other maps the tracks look as before.
- Desert maps (#d): vehicles and cannons that fought in North Africa have camouflage after real schemes (British Caunter stripes and two-tone schemes, German yellow-brown and grey-green, later sand and grey, American mud patches, Italian sand with green or brown). Early Panzer 3 and 4 and early half-tracks too.
- No longer locked to one paint, so they change with the map: King Tiger ace, SS Panther ace, Hungarian Panther, Guards IS-2, IS-2 ace, M72 and R12 motorcycles, Br-5, Ha-Go, Chi-Nu, Chi-To, British Jeep and British M3 half-track. Most have a model of their own for this (names with _own); their normal paint is the same.
- T-34-85 Guards and T-34-85 ace: the "guard" paint is their normal paint now, in models of their own. The textmod #guard is gone. The regular T-34-85 did not change.
- IS-2 ace of the Guards: turret markings of Gates of Hell's 1945 IS-2.
- M3 half-tracks (American, Soviet, British): paint from the HD Vehicles Package.
- Soviet M3 Lee (grant_m3r): model and paint of its own, after a tank of the 241st Tank Brigade, 1942. The American M3 Lee did not change. A change to grant_m3_body.inc must also be made in grant_m3r_body.inc, and one to moto.inc in moto_ger.inc and moto_sov.inc.
- M24: the turret has a detailed picture. It was one flat color.
- Unit cards: a small sandbag icon for soldiers who start with a shovel and bags, a small shovel icon for those with a trench shovel. They are painted into copies of the badge (names with _sandbag, _spade), and the portrait line of the breeds names the copy.
- Partisans wear the old caps again; their new clothes stay. The American armored rifleman grenadier has the skin of the armored rifleman.
- M24 Chaffee: new engine sounds (idle and rev-up).
- Skink AA: the new snow pictures have the smaller size of the change of 2026-12-26.

## Conquest: an engineering section for every army (2026-12-27, not run in the game)

Owner 2026-12-27: "Every army in every scenario should have a basic engineering section with 2 2 man squad of mine disposals that have their trench shovels."
- sections.set: each of the 9 armies has an "Engineering section" in all its years and every sector: 2 squads of 2 men, each man with a mine detector and a trench shovel, at the prices of the buy menu (1 point, Ostfront Veterans 2). New card for it, sold in Conquest only: Guards Mine Disposal Experts, 70 MP. Names in nine languages; no native speaker has read them.

## No support for AS64 before 1.3 any more (2026-12-27, not run in the game)

Owner 2026-12-27: "we can drop the as2 pre 1.3 back support for robz and it's note made earlier". Closes N-930.
- The mod needs AS64 1.3.0 or newer, or the original game. The mod's description and README.md say so.
- Out: the lists (mod "as64_enhanced" ...) around the drive keys in 457 files of the as64 folder and in features.set, the original text beside them, and the two tow scripts for AS64 1.2.31 in robz_late.inc.
- AS64 1.3.0 and newer read the same as before: every file was compared before and after, as Enhanced reads it. The original game and Classic do not read these files.
- No script line moved: running timers and saves of 1.31.7 stay. Players of one match need the same version of the mod, as always.
- AS64 before 1.3.0 ends in Enhanced at the start with "unknown feature 'vehicleDriveModel'".
- Tools: as64twin.js has no option --gate; its --check reports such a list. check_script_numbers.py no longer reads the mod as AS64 1.2.31 does.
- Stays: root files for the original game and Classic, the scripts and the button of RobZ's burst mode, the separate files and lists that AS64 1.3.0 and 1.3.1 (test releases) need (robz_late.inc for the burst mode, supply.set, sections_supply.set, gun_crews.lua).

## Matches of 1944 and 1945 start again (2026-12-26, not run in the game)

Owner 2026-12-26: "Also got this trying to start 1943 usa" and "fix the quotes".
- No match started with the unit lists of 1944, 1944-45 and 1945 ("string or ident expected"). Three cards of elite Germany, 2cm_flakvierling38, 75mm_leig18 and 15_cm_sig33, have names that begin with a number, and their macro passed the name to {info} without quotes.
- All 33 macro lines that did this have quotes now (_macros.inc 9, vehicles.set 23, years_compat.set 1).

## Uniforms of the Afrika Korps and missing textures (2026-12-26, not run in the game)

Owner 2026-12-26: "some guys like the afrika corp infantry have broken skins" and "make sure anything uses those names are repointed".
- The Afrika Korps wore field grey instead of tan. A material must not name a texture with "#": the game removes everything from the "#" on when the soldier appears and loads the plain texture.
- The desert uniform and gear have names without "#" now. The squad leader uses the rifleman's uniform texture; his own had a dark shadow painted on the chest for another model.
- The same change for the Afrika Korps helmet, the winter helmet helmet_ger_w1 and three skins that no soldier uses (ger-rifleman-ss1, rus-mgunner_w, rus_sailor_hp).
- Bulgarian and Italian officers (boots), usa-mgun, usa-sgt and us_bazooker (web gear) named a texture that is not in their folder. They use the shared one now.

## Cards of Conquest in the years that use them (2026-12-26, not run in the game)

Owner 2026-12-26: "Just add them to the proper years in robz". Every card: BALANCE.md, first topic.
- A Conquest battle could end the game at its start when a formation had a unit that no menu of that year sells ("Loading raw entity outside quant").
- 17 cards are sold in more years now, in Conquest and in the normal menus: 12 of the minor Axis in 1942 and 1943, and in 1945 the IS-2, the IS-2 and ISU-122 of the Guards and the .50 cal of the USA with its second-buy card.
- The Romanian tank company of 1942 has the Panzer IV Ausf. G that its name says, not the Ausf. H.

## Burst lengths of cannons and AA guns (2026-12-27, not run in the game)

Owner 2026-12-27: "Do the cannons and as guns leave the mg34/42". Values: BALANCE.md, first topic.
- Guns with two or four barrels fire longer bursts: the engine counts the rounds of all barrels together, so a Flakvierling fired two rounds or fewer from each barrel. Changed: Flakvierling 38, Wirbelwind, Skink, M15 Contraereo, quad Maxim, M16, Maxson, M15A1 (.50 cal), M19, Kugelblitz.
- The AB 41 had no burst lengths. It fires bursts now and has the burst mode of AS64.
- The 20 mm Solothurn of the Toldi I, the Csaba and the L3/35 fires 2 rounds at a time: the real gun was semi-automatic and the magazine holds 4.
- The .50 cal of the M16, Maxson and M15A1 is a gun of the base game. Two new files (browning_x4_aa, browning_x2_aa) take everything from it but the burst. Single .50 cal guns did not change.
- The lengths also hold for units that choose their targets in full auto, in every version of AS64 and in the original game.
- Not changed: MG 34, MG 42, the twin MG 13 and the twin Breda 38 (owner 2026-12-27: "are not aa mounts in these cases").

## Squads of their own for the improvised units of Conquest, and 189 more units (2026-12-27, not run in the game)

Owner 2026-12-27: "Yes, make unique squads", "Ship what you have now for robz conquest and note what needs done yet for the future".
- 224 of the 405 improvised units have squads of their own: tank crews on foot, gunners and airmen as infantry, remnants, trainees, captured weapons. Only Conquest sells them.
- 189 more units: battle groups, task forces and Soviet forward detachments as whole formations, Italy, British units in Europe, the Pacific.
- Lists that were there before December 27 do not change. Left for later: notes/robz-conquest-improvised-units.md.

## 75 more special points cards for 1941 to 1945 (2026-12-27, not run in the game)

Owner 2026-12-27: "Add these to the individual years, not 44-45. Add rest to notes.", "Add them all where they make sense to replace another/ can fill out I meant". Every card: BALANCE.md, first topic.
- 75 cards of units that really fought, 72 in one year and 3 in 1944 and 1945. They fill free places. In the menu of the USA for 1944 five cards made room: Marine Nightfighters, Heavy Rifle Squad, M4A3R2 Croc, M4A3E8(76)W Fury and 2x Hellcats. The first four are still in 1945 and 1944-45. How to bring them back: notes/robz-missing-units.md, last part.
- The preset 1944-45 sells the same cards at the same prices in the same order.
- A card that brings soldiers of another army has them in their own dress: American uniforms for the Stielau commandos, Soviet ones for the Brandenburgers, American paratroopers at Nijmegen.
- Names, help texts and pictures as for the other special points cards; the pictures are present ones. Bots have no rows for special points cards, as before.
- The Conquest lists no longer set up the Grille (1942), the PzKpfw 38(t) and the Marder III Ausf. H (1944) and the Wanze (1945) themselves: the lists of the year do it now, with the same figures.

## AS64's burst mode in place of the scripts (2026-12-27, not run in the game)

Owner 2026-12-24: "this is for a replacement for robz system because the robz system is jank so it needs live inside as64". Read by AS64 versions with the feature burstMode, in Enhanced (AS64 main since 2026-12-26).
- The burst mode button of AS64 takes the place of the RobZ button, in the same cell. It serves machine guns and automatic cannons of vehicles, guns and stands, the coaxial machine guns too.
- Units start in burst mode, as before, and now with their coaxial machine guns. A unit with the tag full_auto_mode starts in full auto.
- The gun keeps its target and its aim during the pause. Before, the script switched the weapon off for the pause and dropped both.
- AS64 1.2.31, 1.3.0 and 1.3.1, Classic and the original game skip the new lines and keep the button and the scripts of RobZ.
- Saves: no script line moved, so running timers stay. A unit of an older save starts in burst mode, or in full auto if it was set to it.
- Files: as64/ robz_late.inc (end) and panel_control/right_attack.set.

## Items on the ground stay longer, the BAR too (2026-12-26, not run in the game)

Owner 2026-12-26: "some items are still getting cut by the entity manager too early, like the bar". Limits: BALANCE.md, first topic.
- Cause: the BAR of the soldiers (rifle/bar_rifle) has the tag rifle, so set/entitymanager.set counted it in group guns: 25 for all rifles, submachine guns and pistols together. The limit of 100 for machine guns holds only for items with the tag mgun.
- The same fault: FG 42, Johnson light machine gun, StG 44, snipers' rifles, submachine guns, flare pistols, 5 cm mortars and knee mortars (all in guns); satchels, dynamite, AT grenades, Molotov cocktails and mortar rounds (one limit of 30 with every shell and grenade); binoculars, packs and body armour (10, with every helmet).
- New groups before the general ones: guns_auto, guns_sniper, guns_assault, guns_flare, guns_smg, charges, shells, binoculars, gear. The four small mortars and grenade launchers are in guns4 now. The new groups fade out; the general ones go at once, as before.
- Binoculars have a group of their own, limit 20 (owner 2026-12-26: "Binoculars need their own limit of 20").
- Every item file of the mod was sorted by script with the engine's rule (first group whose tags the item has): no item lost its group, none that had no group has one now.
- No tag of an item changed, so weapons, sounds and orders are as before. One file for AS64 1.2.31, 1.3.0 and the original game. The limits are not in saves: an older save uses the new ones after loading.
- Not changed: 60 dead soldiers, 20 wrecks. What a dead soldier has in his pockets goes with his body.

## AS64 dig-in list: Deep Foxhole first (2026-12-26, not run in the game)

Owner 2026-12-26: "set the robz auto cover build from drag to be the trench (which I think was named to eg? Check the mode) then sandbag then scrape. Then add the foxhole and big circular trench so they are options if people want to change them". Read by AS64 1.3.0 in Enhanced, for the Spread order with Dig in on.
- New order: Deep Foxhole (hedgehog, entity "eg", 120 s, sandbag kit), sandbag wall (barricade, 30 s, sandbag kit), Shovel Scrape (scrape, small shovel). Before: sandbag wall, scrape, with the Deep Foxhole off.
- New in the list, off until the player switches them on: Shallow Foxhole (trench_low, sandbag kit) and Big Foxhole (trench_bighole, the round one, 180 s, trench spade).
- A soldier without room for a piece, or without its item, takes the next one. The Deep and the Big Foxhole had no size for this test, so they would have been dug through trees, walls and each other. AS64 now reads their ground: the new builder eg_dig_in (1.2 x 1.1 m, so men 1.5 m apart can each dig one) and an 8 x 8 m area in spawner_trench_bighole.
- Foxholes placed by hand, foxholes on maps, the original game and AS64 before 1.3.0 do not change. No script line is new. An order that a player has already saved in the options stays; the new pieces come last in it, switched off.
- Tests to do: N-950.

## Fiat 35 engineering truck for the Axis minors (2026-12-26, not run in the game)

Owner 2026-12-26: "Add a Fiat 35 card". Values: BALANCE.md, first topic.
- New card fiat35_eng in the vehicle menu of the Axis minors, in every year from 1941 to 1945 and in the preset 1944-45: 250 MP, two Italian crewmen, no wait, as the engineering trucks of the other armies.
- The truck has the load of the other engineering trucks now, with the ammunition fire values that go with it. Before: 14 tank traps and 24 rolls of barbed wire, but no shovels and no fuel.
- It has the engine and wheel sounds of the Fiat 35. Before: the general car sound.
- Name, help texts and pictures; the pictures are made from the small Fiat 35 pictures of the mod.
- Bots and Conquest have no engineering trucks for any army, so not this one either.

## Engineering trucks: 10 repair kits (2026-12-26, not run in the game)

Owner 2026-12-26: "allow engineering trucks should have 10 repair kits" (read as "all").
- 10 repair kits in place of 1: bedford_eng, gmc_eng, zis5eng, isuzutx40_eng, blitz3_6eng, blitz3_6eng_ger2, fiat35_eng (no card sells it). The cards of the SS and the Soviet Guards buy the same trucks.
- One stack in the same place of the box, so nothing else has to go. Prices did not change: repair kits have no price in the price model.

## Marder II, Soviet M10, Skink and GAZ-AAA DShK to the standard of the mod (2026-12-26, not run in the game)

Owner 2026-12-26: "Update the marder, m10, and skink to robz standards with tags, props, and conform to script, hole their tracks if they don't have like other robz models"; "Bring dshk up to those standards as well". Values: BALANCE.md, first topic.
- Tracks and wheels: a shell breaks the track (Marder II, M10, Skink) or the wheel (GAZ-AAA DShK) by the chances of its class, as on every other vehicle. Before, each hit broke it.
- Turrets: an ammunition explosion throws the turret by the general rules. Before, scripts of their own always threw it.
- Track volumes of the Marder II and the M10 are made from the mesh, with real gaps between track, wheels and hull. The Skink had such volumes, and its update did not change them.
- Marder II: tags for ammunition fire and propellant for its own load and weight, 11.5 t. Before: the tags and the weight of the Marder III H. The far sound of a 105 mm howitzer no longer plays with its gun. Its second summer paint is used now. Bots buy it, for the Wehrmacht and the Ostfront Veterans.
- Soviet M10: tags for ammunition fire of its own. Paint, net and bushes stay as they were.
- Net, bushes or neither: the choice stays after a save is loaded.
- Files: robz_vehicle_look.inc (new, at the end of robz_load.inc) replaces marder_2.inc and m10wolverine_rus.inc; skink.inc and gaz_aaa_dshk.inc are gone; four new .vol files. The defs of the Marder II and the M10 are pairs in build/as64twin/files.txt.

## New paint for American vehicles and Soviet markings (2026-12-26, seen only in previews, not run in the game)

- 24 American vehicles have new paint, made from the HD Vehicles Package (Workshop 3171424636). Models did not change. Not painted: M3 half-tracks, M12, M19, M7, M4A3M, Fury.
- The paint changes with the map: whitewash on snow (#1), green camouflage (#2), desert (#d). Damaged and burnt vehicles have it too.
- Soviet M4A2 76 (m4a2_76w): white band, stripes and "14 / 3" box on the turret, no American stars.
- Soviet M4A2 75: a vehicle of its own, m4a2_sov, with a red star on each side of the turret. The cards m4a2(rus) and m4a2 of the Guards buy it. Names, price and stats are the same. The American M4A2 did not change. A change to m4a2.def or its sounds must also be made for m4a2_sov.
- Guards IS-1 (is1_guard): red "52" and Guards badge on the turret, in its own model and picture. The random number plate is gone. The regular IS-1 did not change.
- T-60: white triangle with a red star on the turret hatch, for the Red Army and the Guards.
- 89 pictures of the new infantry skins are smaller, 1024 pixels at most, to use less memory.
- New icon for semi-automatic rifles (icon_autorifle).

## Buy menus of 1941 to 1945 (2026-12-26, not run in the game)

Owner 2026-12-26: "Do the buy menus and their parts". Every card with its men and price: BALANCE.md, first topic.
- 1944-45 stays as it is. 1944 and 1945 have menus of their own: the line of a card has y44 or y45 for them, sf for the preset 1944-45. A card with 44 or 45 is in both.
- 307 cards of the years changed or came to other years, 101 new squads and single buys, 272 new special points cards for 1941 to 1945, 34 cards that only Conquest sells.
- A card whose men differ from the preset 1944-45 has a name of its own (…_41 to …_45, _sb for a card that went to the single buys). Every card name of before is still in its list, so saves and lists that ask for it still find it.
- Titles, help texts and pictures for all of them. A card that keeps its name but brings other men in a year has a text key of the year at the end of its list file. Twelve pictures of the Axis minors are made from two pictures of the mod: the flag of one, the weapon of the other.
- Bots: the year versions stand in the same steps as the cards they replace, and the new squads have rows. Special points cards have none, as before.
- Conquest: every formation, company and section asks for the card of its year (tests/conquest/cards_by_year.json), so blocks of several years are split where the names differ. The points of a seat are as before.
- units_41.set reads jap/squads_42-43.set too; the tags name the years.

## Near bursts and direct hits of large rounds (2026-12-26, not run in the game)

Owner 2026-12-26: "Is there no shrapnel classes above 203. If not we should definitely add them". Numbers: BALANCE.md, first topic.
- A near burst from 75 mm up can destroy trucks, towed guns, mortars, machine guns on stands and rocket stands. Before, it never did. If it does not, it wears them, out to the edge of the blast.
- Rounds from 183 mm up have a blast zone in which all of these, half-tracks, armored cars and light open tops are destroyed. From 280 mm up tanks too.
- New classes: 280 mm, 28 and 30 cm rockets, BM-31, 38 cm rocket and aircraft bombs, 600 mm. Before, all of them counted as 203 mm.
- Crews of open vehicles lose many more men within 5 m.
- A near burst from 105 mm up can destroy half-tracks and armored cars, less often than a truck.
- A direct hit from 280 mm up, and one on the hull from 183 mm up, always destroys a tank. On a track, a 203 mm shell destroys a heavy tank in about one case of three; else the track is gone.
- A direct hit of 150 mm HE destroys a heavy tank at once in 40 percent of cases, on any plate. Before, the first hit on 66 mm and more never did.
- The B-4 and Br-5 take the rows of the towed guns, before those of a closed tank. The Nebelwerfer 42 is in the class of the 28 cm rockets.
- Files: robz_nearwear.inc (new, at the end of robz_load.inc), small guards in car, tank, robz_nearmiss, robz_nearmiss_cap and safety_bighe, 152 weapon files (one tag).

## Conquest: the ammunition section is a choice (2026-12-26, not run in the game)

Owner 2026-12-26: "the extra 2 trucks we added were meant to be sections not added to main groups". Needs the AS64 with a stock for each kind of round.
- supply.set: the block {section ...} is gone from all 106 lists. Every battalion keeps its own supply units, at least 2 heavy trucks and 3 crates of each kind.
- sections_supply.set (new): each of the 9 armies has an "Ammunition section" beside its other sections, in every year and every sector: 2 heavy trucks, no points.
- It is a file of its own because an AS64 1.3.0 or 1.3.1 with sections but without supply units would refuse the role supply in sections.set. AS64 1.2.31 and every
  older test build pass over the new file; they have no such section.
- Its text says what it gives: the stocks of ammunition are larger by half.
- Its names stand in nine languages. No native speaker has read them.
- tests/conquest: supply.json has the names, make_conquest_lists.py writes the file, check_conquest_data.py checks it and is the same file as in AS64 again.

## Conquest: every unit under its own battalion, company or higher unit (2026-12-25, not run in the game)

Owner 2026-12-25: some formations have the exact table, but with units of a higher level or of another part of the battalion in the wrong place. All
formations, attached companies and sections were compared with their tables again, line by line. Needs the AS64 that knows a card twice in one company.
- battalions.set, battalions_pacific.set, sections.set: about 205 corrections. The number of units, the cards and the prices stay, but for 13 lists of the Pacific.
- Units of two levels stood in one line. Now there are two: US infantry has 3 anti-tank guns of its own and 3 of the regiment, Soviet rifle battalions
  have 2 and 2.
- Units of the named battalion that stood under "From higher units" are its own: the tanks of the 7th Armoured Division, the 23rd Armoured Brigade and
  the 6th Guards Tank Brigade, the infantry of the 11th Armoured, the 1st Polish Armoured and the 2nd French Armoured Division.
- The tanks and the infantry of the 4th Australian Armoured Brigade and of the Marine tank battalions had changed places.
- Anti-aircraft guns, trucks, half-tracks, machine guns, mortars, carriers and snipers that a table gives to the rifle companies stand there, not in the support company.
- 12 lists of two Japanese battalions have 4 battalion guns, not 2. The 81st West African Division of 1943 has 4 mortars fewer.
- 31 lines are in doubt and stay as they were.

## Conquest: supply units for every battalion (2026-12-25, not run in the game)

Owner 2026-12-25: trucks, carriers and bearers on foot, "+ the ammo crates, robz will need to adjust its lists based on what they would have",
"but at least 2 heavy trucks and 3 of each crate". Needs the AS64 with the ammunition pool. Every other AS64 passes over the new file.
Normal matches do not change.
- as64/resource/set/multiplayer/conquest/supply.set: the supply units of all 188 formations and of the 9 armies' battalions without an id, in each of their
  years. They cost no points of a seat. Every battalion has at least 2 heavy trucks and 3 infantry, 3 artillery and 3 special crates.
- More than that where a real table gives a number: German infantry 2 to 5 infantry trucks, US infantry 3 heavy trucks, US and British tank units 6,
  Commonwealth infantry 6 infantry trucks, Soviet tank brigades 6 heavy trucks from 1943 on, US armored infantry 1 to 3 M3 half-tracks.
- Every battalion also had an extra ammunition section of 2 heavy trucks beside these units. Changed on 2026-12-26, see above: now it is a choice.
- Bearers are infantry crates, because two men move a crate and no soldier of the mod carries ammunition for others: US infantry has 6 of them, US parachute
  infantry 5 from August 1944 on, Japanese infantry 9, the Finnish Jäger 6.
- No number was found for Panzer, SS, German parachute and mountain units, Marines, Rangers, commandos, Soviet engineers and heavy tanks, Japanese naval, parachute
  and tank troops, Italians, Romanians and Hungarians: they have the least. No table gives a number of crates. Wagons and cargo lorries are
  converted into trucks by rules that are assumptions (tests/conquest/supply.json).
- units_42.set and the new units_41.set: the British crate with special shells, ammo_box_eng_special_cq(eng), 100 MP. The normal lists have it from 1943 on.
- as64/localization: its name in English and eight languages. No native speaker has read them. AS64 shows card names in English until it looks for
  "as64/<language>/desc/entity/<card>".
- tests/conquest: supply.json has the numbers with their sources, make_conquest_lists.py writes the file, check_conquest_data.py checks it.
  --fix wrote 0 men for the Goliath, which has no crew; it writes 1 now, as the lists have it.

## Heavy guns turn by themselves for the AS64 barrage (2026-12-25, not run in the game)

Owner 2026-12-25: "they wont pickup and turn automatically until they have been rotated to somewhat the right direction", "they dont work in 180".
Cause: the crew packs a gun up and turns it only when the first bone of the model is a joint and the weapon place has {Rotate}. Arcs, ranges,
turn times and prices are not touched.
- First bone "basis" is now a joint held at 0 degrees: 155 mm Long Tom, M115, BL 7.2 inch, Obice 210, ML-20, 25-pounder (6 models). Was: a plain bone.
- {Rotate} added on the place "gun": ML-20, 25-pounder, 25-pounder veteran, BL 4.5 inch.
- {rotate_ik_Limit 0} in every mode, was multiplayer only: Long Tom, M115, BL 7.2 inch (veterans too), Obice 210, ML-20. The carriage stays fixed in
  single player and coop as it did with the plain bone.
- tests/check_barrage_list.py now fails when a towed gun of the barrage list lacks either one (13 faults before, 0 now).
- The self-propelled guns (M7 Priest) need no change here: the engine turns them from the next AS64 build on.
  The T19 and the other wheeled fixed guns too: they back and fill until the gun bears (N-951). The other tracked and towed guns: next section.

## Fixed guns that could not turn to their target (2026-12-25, not run in the game)

Owner 2026-12-25: "Also are any other fixed gun units in robz missing their ability to turn to pivot", "Fix those guns", "Fix the stands".
Cause: as above, no {Rotate} on the weapon place or no joint as the first bone. No arc, range, turn time or price is touched.
- Tracked guns, second fire mode (place gun1_2), {Rotate} added. Artillery mode: ISU-152 and guard, SU-152, Jagdtiger (ger, ger2), SU-76 and guard,
  SU-122, Sturmtiger. Direct mode: M7 Priest (usa, eng), Wespe (ger, ger2), Hummel, Grille, Sd.Kfz. 138/1, M12 and M12 veteran.
- Flamethrowers that point ahead, {Rotate} added: Flammpanzer 38, L3/35, Wasp, SS-D and SS-Ki (flamer1 only: the others point to the sides and the
  rear, and turning the front to the target never brings them to bear).
- Towed and carried guns, {Rotate} added: 2 cm Type 2, wheeled Flak 38, 44M Buzoganyveto, 60 mm Brandt, 5 cm Gr.W. 36, DShK on its stand, Breda M31 and
  Breda-Safat stands. Sd.Kfz. 301 Wanze too.
- First bone "basis" is now a joint held at 0 degrees (17 models, was a plain bone): BM-8-24, L3/35 flamethrower, Wanze, the mortars Gr.W. 34, Gr.W. 36,
  BM-37, PM-38 with Gr.W. 42, ML 3 inch, 4.2 inch Mk II, 4.2 inch M2, 81 mm and 60 mm Brandt, 15 cm Type 97, and the stands of the DShK, Browning with
  Vickers, Degtyarev, MG 42 with Type 1.
- {rotate_ik_Limit 0} in every mode for the mortars of 81 mm and up and the DShK stand (new), and for the 15 cm Type 97 (was multiplayer only): the base
  stays fixed, the mortars keep their 25 degrees to each side in every mode.
- The as64 copies of the 24 changed vehicle files are synced (build/as64twin).
- tests/check_barrage_list.py reads mortars written {weapon "weapon 8cm_sgrw34"} too and checks the second fire mode (46 faults before both sections, 0 now).
- The 22 machine gun stands in mg_tripods: {Rotate} added for the Bren tripod, both stands of the Browning M1917A1 folder, M1919A4, M2HB tripod, DS-39,
  Maxim, SG-43, Type 92 (3 defs), ZB-53 and Besa; the first bone is a joint now for the Vickers (2 defs), M1919A4, M2HB tripod, DS-39, MG 34 and MG 42
  Lafette (7 defs) and Type 92.
- When a crew turns by itself (AS64 1.3.0 Enhanced, feature crewsTurnGuns): off Hold, nobody to hit inside the arc, the enemy in view for 3 seconds, and
  no enemy soldier in view within 40 m. Being shot at does not stop it. Classic and the original game: only on an attack order or an order to face.
- Classic, AS64 before 1.3.0 and the original game: a stand or mortar at fire at will may now hold an enemy just outside its arc and wait at the edge of
  the arc, as the game's own stands and AT guns do. An order turns it.

## One burst per shell hit; big explosions and mortars on the loudness scale (2026-12-25, not run in the game)

Owner 2026-12-25: "Fix the shell hits and the sounds. Use the scaled difference that exists now for the mortars vs real life".
Damage, armour, ranges and prices are not touched.

Shell hits (generic.inc robz_hit_fx, water.inc)
- Wood, concrete, sand, ice, and white phosphorus on every material: one burst per hit. Below 1 m the ground plays it and the target shows only
  its hit look; above 1 m the target plays it. Rifle grenades, 81/82 mm mortars, bombs and 203 mm and larger burst in the air block too: only the look here.
- Over water the ground only splashes, so the target keeps its burst there (test terrain_fx), also soldiers and vehicles.
- White phosphorus of 76, 107 and 120 mm mortars splashes in water. Was: nothing.
- Simulated over 37,128 cases: 8,484 with two bursts before, 60 now (two script explosions, artillery_explosion.small and outburst_small_nc).

Big explosions (sound.set, wob_he_s5, wob_he_s6)
- 203 mm and larger: new class "blast he huge" 320 m; bombs: "blast bomb" 275 m. Was: "artillery" 50 m, so at 200 m and more a 15 cm shell was louder.
  Far away 203 mm is now 1.4 dB and a bomb 4.2 dB over 15 cm. Within about 275 m the 203 mm stays up to 2.8 dB under 15 cm (its files are quieter).
- Dynamite and satchel charges (2 to 3 kg) played the bomb sound: now that of a 15 cm shell, same look (new ex_satchel, _snow, _wood).

Mortars
- Scale: the guns give 0.45 dB in the game for 1 dB in reality at 60 m (139 sounds). Real values over a rifle: 5-6 cm +11, 8 cm +13, 12 cm +19, 15 cm +21 dB.
- 5 to 6 cm: the recordings of the Type 89 (class 75 m) with a rifle layer; the hand-carried leGrW 36, Mk VII and Type 89 had no far sound.
  The crewed Brixia lost its layer, it was 2 to 6 dB too loud. 8 to 9 cm: class "blast small" 75 m, was 20 m.
- 107 to 150 mm and 30 cm: class "shoot loud" 60 m, files 4.7 dB louder; far layer of a 105 mm gun for 107-120 mm and of a 120 mm gun for 15 cm.
- Result at 60 and 100 m: up to 9 cm within 1.5 dB of the scale; 107 mm and up still 2 to 4 dB under it near the gun (the files are at their limit).
- Generated script layered_sounds.inc follows; no line moved. Highest event count 249, on AS64 Enhanced 250, as before. Test: N-949.

## ISU-122 hero card: command points and kill score back (2026-12-25, not run in the game)

Owner 2026-12-25: "Sp isu122 is missing CP and score". Values: BALANCE.md 0zzzzzzzzz0.
- A hero card takes its CP from the units it buys, and a unit's CP, kill score and capture weight stand in the entry named as the unit. The ISU-122 of 1945
  had only its ordinary card, switched off on 2026-12-11. Now it has an entry without a card (rus/vehicles_44-45.set); the ordinary card stays off.
- All hero cards of all armies and year lists compared: no other hero card that is on sale buys a unit without an entry.

## KV-1 and KV-1S cheaper from 1943 on (2026-12-25, not run in the game)

Owner 2026-12-25: "Do the kv1 prices", on the proposal with the T-34 as the reference. Values and reasons: BALANCE.md 0zzzzzzzzz2.
- KV-1: 1943 625 -> 500 MP, 1944 and 1945 525 -> 425. KV-1S: 1943 625 -> 475, 1944 560 -> 425. Guards KV-1S, 1943 to 1945: 600 -> 525.
- Kill scores follow. Four lines of the Conquest lists of 1943 follow (battalions.set). The other KVs keep their prices.

## Missing sounds and effects (2026-12-25, not run in the game)

Owner 2026-12-25: "Test the pathing and data to all sounds and fx"; "Fix the missing ones as you see fit"; "make sure nothing will play twice".
Every sound and effect name in the scripts was compared with the files of the mod and of the base game (7,217 sound and 4,062 effect places).
Loudness is not changed in this step (see the entry above). Damage, armour, ranges and prices are not touched.

Weapons (set/stuff)
- 22 reload sounds named a file that does not exist (Breda, SG-43, Solothurn 31M, Reibel, Suomi and others); 14 guns and launchers had none
  (8.5 cm ZiS-53, 10 cm D-10, 10.5 cm guns, 12.8 cm L/61, Solothurn 20 mm and others). They have the reload sound of a weapon like them.
- Rifle grenades (Garand, K98, EM-3 Mark 1, Type 99): the shot of their rifle with its layers. Was: a machine pistol burst or an old single sound.
- 18 mortars and heavy launchers have the middle and far layers of a gun of like size; their own near sound stays. Also the 30.5 cm gun and the
  7.5 cm LG 40 of the base game, which mixed an old near sound with new far layers (new files gun/305mm_gun and gun/75mm_lg40).
- Several takes instead of one for silenced weapons, M18 recoilless, Sturmtiger, Brixia, Nebelwerfer, Type 89 mortar and beam rifle.
- Smoke dischargers of vehicles: the launch sound of a discharger. Was: the sound of a mortar.

Units (robz_load.inc, tank.inc, explosive.inc)
- About 40 vehicles without a block of their own had the sound of a generic tank or car, no idle or no turret sound (Opel, Bedford, Botond, Fiat 626,
  GMC and ZiS copies, GAZ 67, Lancia 1ZM, SS-D, TACAM R-2, Goliath, Panzer I, Toldi and others). They have the set of the vehicle they are a copy of.
- Voices: 747 files so that Ostfront Germans, Commonwealth, British gun crews and Japanese vehicle crews speak all their lines.
  They come from the voices of Germany, Great Britain, the USA and Japan of the base game and the mod.

Effects
- Mud had no burst sizes: 20-88 mm and 100-600 mm HE used the sound of the largest bomb. Sizes as on open ground now; the wooden bridge and water too.
- Rounds on water splashed twice; they splash once. Anti-tank mines have the burst of a mine (new ex_mine_at). Was: the pop of a smoke shell.
- 20 mm HE on snow and ice has the sound it has on open ground.
- A shell hit lower than 1 m played two bursts, one of the vehicle or soldier and one of the ground. The first one shows only its look there now
  (new metal_hit_fg_*_quiet). Above 1 m only the hit plays. Rockets and bombs: one burst.
- HEAT on wood, concrete and sand walls: burst of a HEAT round. Was: sparks of steel. 28-57 mm HE on concrete above 1 m had no burst.
- Gun smoke of towed guns and mortars (smoke_zenit, smoke_zenit_2), the jam sound of small arms (was any reload sound, also of a cannon), the helmet hit (one
  sound), the case of the 9 mm pistol, and 34 shell materials with a wrong path.
- 2 maps (birds) and 5 single missions (message sound) named sounds that do not exist.

Checked and left alone
- Playing twice: no gun plays two layered sets, no effect has two sounds. The several explosions of a dying tank are older than the merge and
  intended (owner: "Multiple blasts are fine if it seems intended").
- No layered set exists for rockets, shoulder launchers, silenced weapons, flamethrowers and flares; they keep one sound for all distances.
- Events per unit: highest 249 of 250, on AS64 Enhanced 250 of 250 (M16), as before.
- Saves: layered_sounds.inc and the end of robz_load.inc grew; no script timer runs in the file after them. The merge of 2026-12-24
  already needs a new match. Size: about 42 MB more. Test: N-947. Loudness: N-948.

## Engine, track and explosion sounds from the full godny mod (2026-12-24, not run in the game)

Owner 2026-12-24: "handle this with the smart merge just targeting these things", with the list of the sounds' maker. Source: Workshop 3449886519,
the full mod that the item "robz changes" was cut from. Compared file by file and script line by script line.
- Already the same in RobZ, nothing to do: the layered gun sounds (4,440 files) and the scripts that play them, the hit sounds, every folder.set.
  sound.set of RobZ holds everything of theirs and RobZ's own engine and paradrop lines.
- Engine and track sounds: 117 files (69 replaced, 48 new) in sound/vehicle/engine and tracks, copied as they are. Of the 69, 40 are the old sound 2.5 dB
  quieter, 29 are new recordings (Tiger, Tiger II, Panther, Panzer II and IV, KV, GAZ, Chaffee,
  the idle sounds of the M4A2 and of the half-tracks).
- Explosions of small shells: wob_he_s1 (13 files) and wob_he_s2 (17 files), 3 to 6 s long; were 12 each, 1.6 to 3.0 s. The wob_he_s1 files
  are stereo now, as are 20 of the engine files (Tiger, Panther, Panzer II, Sd.Kfz. 251); the old explosions were mono.
- sound/detonation/at_detonation deleted (30 files): no script, unit or map names it. They are the sounds of wob_he_s4, and two of wob_he_s3, in lower quality.
- Engine rev when a vehicle starts to turn, speeds up and stops: now also BT-5, BT-7, Sd.Kfz. 182 and the half-tracks Sd.Kfz. 250, 251 and 8, with their new
  sounds (car.inc, new/tank_sounds.inc). Tanks had it since the first merge.
- Five half-track copies had no engine sound of their own, in the godny mod either, and played the one of the base game: np_sdkfz8_single, np_sdkfz251_hun,
  np_sdkfz251_1_late_single, sdkfz251_1_single, sdkfz250_1_single (end of robz_load.inc). They sound like the vehicle they were split from now.
- Not taken: 143 files outside the layered folder that differ. The maker of the sounds: they "are unchanged and can be left alone".
- Size: 157 MB copied, 126 MB more on disk than before (32-bit game: test the memory). Saves: car.inc is one more file whose script numbers move, see the
  entry of the "robz changes" merge. No unit gets a new kind of event from these lines. Test: open item N-945. Known gaps: N-946.

## New textures of the M4A3E8 (2026-12-24, not run in the game)

Owner 2026-12-24: "just do the e8 then" (not the M4A3(75), whose new textures need new model parts).
- 9 textures from the full godny mod (Workshop 3449886519, made 2026-12-24): resource/entity/-vehicle/tank_medium/m4a3e8 (2048 x 2048) and
  x/m4a3e8_x, x/m4a3e8_xx (burnt and wreck, 1024 x 1024), each with the normal picture, #1 and #2.
- The three #2 files replace ours (720 x 720). The normal and #1 pictures came from the game itself until now.
- Same picture layout as before, so models, armour and materials are not changed. The M4A2 and the Fury have their own textures and keep them.
- Size: 25.2 MB on disk. Saves and multiplayer rules are not touched. Test: open item N-944.

## Unused old gun sounds removed (2026-12-24, not run in the game)

Owner 2026-12-24: "okay remove the dead files".
- 780 old single-layer gun sounds (88.9 MB; 20 of them were copies in a .svn folder) and 2 folder.set files deleted from resource/sound/weapon/shot (gun, mgun, pistol, rifle, smg). The layered
  sounds of the "robz changes" merge took their place; no script, unit or map of the mod names them, and the full mod the sounds come from has
  dropped them too.
- Not deleted: 72 old files in the same five folders (browning_burst, thompson_burst, beretta_burst, mauzer_s, 152mm_ml20, 88mm_kwk43 and others)
  and the 14 files of the distant_* folders.

## Layered gun sounds and other sound faults of the merge (2026-12-24, not run in the game)

Owner 2026-12-24: "Layered sound got broken in the merge", with a report of another session. Two of its three points hold.
- Covered by the old distant sound: muzzle.inc played one distant sound (weapon/shot/distant_small, distant_cannon_medium, _large, _verylarge) at
  every shot of a gun, at full volume up to 400 m. It covered the new middle and far sounds and took their place when many sounds play. The 27
  lines are switched off; the full mod the sounds come from has the lines too, but not the sound files. Two guns with no layered sound keep their
  old distant sound: Ha-To and Toldi with rockets (now in layered_sounds.inc).
- Machine guns on the roof: 136 guns had only the near sound, because the generator read {weapon} of a place and not a gun that lies in the
  inventory and is put on the place ({item "browning" ... {user "mgun"}}), such as the .50 of the Shermans and the MG 42 of the Panzers.
  They have all layers now. No unit gets a new event: highest count 249 of 250, on AS64 Enhanced 250 of 250 (M16), as before.
- Not changed: the sounds are still linked in {on spawn}. The report took that for a cause; engine and track sounds are linked the same way,
  and a sound linked at the first shot is gone after a save is loaded.
- Seven guns fired without a sound, because their stuff file named one that neither mod has. They have the sound of a gun like them now, with its
  layers: 75mm_m75_18 (Semovente M75/18), mg13, beretta_m1934, brixia45.weapon (one sound, no layers), mannlicher_m1895, zb24_s, fnab_m1943.
- 23 vehicles split off as year or army copies (IS-2 1944, ISU-122 1944, KV-1 1942, Tetrarch and Valentine 1943, Tiger of
  Hungary and more) played the engine sound of the base game and had no track, turret or idle sound. They have those of the vehicle they were split from (end of robz_load.inc). Owner: "is2 uses vanilla engine sound".
- Rockets of the BM-13 and BM-13-16, and of the Panzerwerfer 42 (owner: "explosion fx for bm 13 16 is not right"): on sand, snow, ice, puddles, wooden bridges, in the air and on
  vehicle armour they showed the aircraft bomb of the base game or the burst of a small shell. They show the burst they have on open ground now; on armour the M-13 the
  medium hit (owner choice), the Panzerwerfer 42 the small one, as the same rocket of the Nebelwerfer 41. Looks only, damage is not changed.
  Files: interaction_terrain/effects sand, snow, ice, water, air and bridge.inc, generic.inc.
- A machine gun that a player puts on a mount that comes empty (Churchill VII and IX, the M4A1 engineer tanks with 75 mm and with 76 mm gun) has all its
  layers (owner: "Fix those three"; the 76 mm one is the engineer tank that the buy lists sell).
- Known limit: a machine gun put by hand in the place of the one a vehicle came with keeps the middle and far sound of the first gun.
- The full godny mod has all of these faults too (checked 2026-12-24), so none of the fixes was replaced by its files.
- Saves: script numbers after muzzle.inc move; the same one-time loss of running timers as the "robz changes" merge of this day.
- Test: open item N-938.

## Tracer sound of guns removed (2026-12-24, not run in the game)

Owner 2026-12-24: delete the folder resource/sound/weapon/shot/tracer.
- 24 files deleted: 8 in the folder, and its subfolders old, old2 and testsound, which nothing used.
- muzzle.inc: the 22 lines that played it when a medium, large or maximum gun fires are switched off. The shot, its distant sound and
  its after-sounds stay. The original game has no such folder, so with the lines left on each shot would write a warning into the log.
- Saves: script numbers after muzzle.inc move; the same one-time loss of running timers as the "robz changes" merge of this day.

## Conquest: sections for every army on every road (2026-12-25, not run in the game)

Owner 2026-12-24, after the first game: "Not everyone has sections", "Yes put them in". The first 16 left out the whole desert, the Pacific,
the second Wehrmacht army, the minor Axis and Japan. Now there are 65, and each army has at least two sections that are not unique in every sector where it
has a formation. Needs the AS64 that has sections and the Pacific: sections.set names its sectors, and an AS64 with sections but without the Pacific
refuses the file.
- as64/resource/set/multiplayer/conquest/sections.set: 49 new sections from real units, new years for the flak of the Wehrmacht, the US half-tracks and the Soviet
  AA machine guns. The sources stand in tests/conquest/packs.json. Weak ones: the Italian 90 mm trucks in 1943, the number of Japanese snipers, the size of
  several platoons, US units in Egypt and Libya in 1942. Cards of 1944 stand in for Romanian and Italian vehicles of 1942 and 1943.
- units_42.set, units_43.set, units_45.set: five cards that only Conquest sells: the parachute squad of the USA for 1942 and 1943 and of Japan for 1945, the
  Bofors and the Churchill Mk.IV of the Commonwealth for 1943.
- as64/localization: the names in English and eight languages. No native speaker has read them.

## The Pacific for AS64's Conquest mode (2026-12-24, not run in the game)

Owner 2026-12-24: "Is there no Pacific?", "Build that as a separate task. Match varieties." Needs an AS64 that knows `atlas_pacific.set` (its branch
conquest-pacific); an AS64 without it, 1.2.31 too, has no code for these files. Normal matches, their unit lists and what bots buy stay as they are.
- as64/resource/set/multiplayer/conquest/atlas_pacific.set: the roads Central Pacific, Southwest Pacific and Burma with five sectors each, 32 maps.
  Only the maps for Iwo Jima, Okinawa and the outskirts of Rangoon show the real place; on the other sectors a map of similar land stands for it.
- battalions_pacific.set: 89 formations and 55 attached companies of the USA, the Commonwealth and Japan from their real tables. 48 of the formations
  have two battalions, because one ran out of men before the fifth battle in a simulation.
- units_42_pacific.set, units_43_pacific.set, units_44-45_pacific.set and units_45_pacific.set: 12 cards that only Conquest sells, made of soldiers and vehicles the mod has.
  The price of a squad is the sum of its soldiers' scores. The air controller's 600 MP is an estimate.
- as64/localization: their names in English and eight languages. No native speaker has read them.
- as64/resource/interface/scene: pictures for the new cards. They use pictures that the mod and the game have.

## Sounds, effects and uniforms from the workshop item "robz changes" (2026-12-24, not run in the game)

Owner 2026-12-24: "smart merge this ... into the robz repo. If there are conflicts then ask ... bring the things in that were added
specifically by this set and not from old versions of the mod"; "Sounds uniforms and textures can all be brought over from the workshop
linked". Source: Workshop item 3276952902, the files the godny session of 2026-12-22 to 2026-12-25 changed in its RobZ 1.30.10.
Credits: credit.md sections 5 to 8. Open items N-938 to N-942.
- Merge: three-way against RobZ 1.30.10, so only what that session changed came in. RobZ 1.31 values stay (ranges, damage, prices, armour,
  ammunition, blast waves, dated owner fixes). Of 13,645 item files 11,573 are new, 699 replace files RobZ had not changed, 1,367 were
  merged, 2 went into files RobZ had moved (ger/grenadier_stg_43, ger/jager_rifle). Not taken: 155mm_long and 90mm_m90_53_2 (dropped as
  unused on 2026-11-28) and two missions of 3v3_alexandria (map removed on 2026-12-04).
- Gun sounds: layered near / middle / far sounds with tails for rifles, pistols, submachine guns, machine guns and cannons
  (sound/weapon/shot/layered). Guns that only RobZ has get the set of the gun they are built from. Without a layered set, old sound kept:
  gun 75mm_m75_18, 125mm_ampulomet, mgun mg13, zb24_s, mannlicher_m1895, beretta_m1934. (All but the 125mm_ampulomet named sounds
  that do not exist; mended the same day, see "Layered gun sounds and other sound faults".)
- Vehicles: set/interaction_entity/layered_sounds.inc is generated per unit by build/layered/layered_vehicle_gen.js. The item's own file put
  17 to 20 events on every vehicle and took the M16 over the limit; this one adds 1 event to 2 units. Highest count 249 of 250, on AS64
  Enhanced 250 of 250 (M16, both as before). It also links the sounds again after a load, which the item did not. Run it again after a change of a gun or a vehicle's weapons.
- Hits: own sounds for penetration, ricochet and APCR, one per shell hit (tank.inc, tank/*.inc; was one of four sizes, a ricochet in 35 % of
  cases); APCR hit effects by size (generic.inc). The blast stays in {on pierce} (54.4 b).
- 63 old sounds replaced or moved: 48 explosion sounds (wob_he_s3 to s6) by the new sets, because a folder is one random pool; 15 of
  hit/medium/metal moved to metal_small, metal_apcr_small and metal_apcr. wob_he_s6 has one sound now, was 12. Every other RobZ sound stays.
- 40 engine and track sounds are not in the item but in the full mod it was made from (3449886519). Owner: copy them.
- Engine: the new rev sounds of tanks play at most once every 1.5 s and when the tank stops (vehicle.inc, macro play_exhaust, tag rev_sounds). The
  item left out the script for it; the full mod has it as an own event, a macro here because the M16 has no event left.
- Effects: cook-off, tank explosions, flashes, dust and hits combined with the CBYYY effects mod. Ground hits (23 ex_fg_*) and metal hits
  (10 metal_hit_br*): owner chose the new look without the repeated shock, flash and halo (rule of 2026-12-11). Cook-off sparks: owner chose
  the new fountain at 3 s per event, no other cook-off spark over 30 s, wreck smoke included; the item had 15 s, 150 to 600 s and no end.
- Uniforms: 819 soldier files changed skin or headgear, 39 new headgear items; 50 soldiers that only RobZ has follow the soldier they were
  split from. Winter and desert uniforms are switched on by a trigger in 184 missions (121 snow, 63 desert); the item had 158, the others are
  snow and desert missions of RobZ it did not cover. Script in robz_godny_human.inc, at the end of robz_load.inc.
- 22 headgear pictures cropped by 1 to 3 pixels: the engine does not load a compressed picture whose side is not a multiple of 4.
- Saves: script numbers move (generic.inc, vehicle.inc, tank.inc, tank/*.inc, car.inc, new/tank_sounds*.inc). Running script timers of a save made before this version are lost
  once. tests/check_script_numbers.py reports it; the list is written again when the version is packed.

## Conquest: sections, parachute companies, captured tanks, five formations (2026-12-24, not run in the game)

Owner 2026-12-24: "Do all of them as the separate task and not hold up main", "They can drop wherever", "No they would be made into all mp for
this mode". Needs the AS64 that has sections (its branch conquest-packs): an older one does not know the new cards. Everything stands under as64/.
- as64/resource/set/multiplayer/conquest/units_42, _43, _44-45 and _45.set: 30 cards that only Conquest sells: parachute squads and guns, captured
  tanks with crews of their new army. No other match and no bot of one reads them. The two parachute guns cost MP; their prices are by hand.
- battalions.set: five formations (1st Free French Brigade 1942, 4th Indian Division 1942 and 1943, 761st Tank Battalion 1944-45 and 1945, 1st Polish
  Infantry Division 1944 and 1945, 6th Parachute Regiment 1944 and 1944-45) and 11 companies (five parachute companies, two airborne gun units, four of captured vehicles).
  The first company of the 82nd and 101st Airborne (1944, 1944-45) and of the 1st Parachute Brigade lands by parachute. The points of a seat do not change.
- sections.set: 16 sections, the third choice beside a formation and its company, one to six units of at most 40 points.
- tests/conquest: packs.json has them with their names and sources; the program and the check read it.

## Lists for AS64's Conquest mode (2026-12-24, not run in the game)

Owner 2026-12-22: "Build the whole conquest thing but make it battalion in strength per player", RobZ first; 2026-12-24: "Use real toe
based on ktsn and other sources", "Formations don't have to be balanced", "It can go into robz as64 as long as it won't crash it for 1.2.31
users". Needs an AS64 with Conquest (its branch conquest-mode). Everything stands under as64/: the original game never opens that folder, and
AS64 1.2.31 reads the names without using them and has no code for the lists (read in its sources, not run).
- as64/resource/set/multiplayer/conquest/battalions.set: 94 formations and 77 attached companies from the real tables (KStN, T/O&E, WE, shtat), with
  RobZ's purchase cards; the points of a seat for each year; and as before 31 battalions, one for each army in each of its years, for AI
  players and operations that began without formations. Romanians in 1942 and Italians in 1942 and 1943 use cards of 1944, and the IS-2 of 1945 is
  the card of 1944: only Conquest brings them, a normal match sells what it sold before. The cards that cost special
  points in a normal match (Sturmtiger, Goliath, Wasp, penal platoon, Typhoon controller, Guards scouts) cost MP in Conquest only.
- as64/resource/set/multiplayer/conquest/atlas.set: three roads with five sectors each, their year, and several sets of maps for each sector and
  size of group. The minor Axis fights on the desert road too. Which real place a map stands for is a guess from its name and look.
- as64/localization: the names in English and eight languages. No native speaker has read them. Roads, sectors and places are English only.
- tests/conquest: plan.json (the formations with a source for each line), the program that writes the lists, the check, README.md.
  After a change of a card's price or men run both programs again.

## Bots: guns no longer take the money of the tanks, one officer (2026-12-24, not run in the game)

Owner 2026-12-24: "Fix the bot scripts". Open item N-934.
- After a bought gun a bot buys no other one for 5 minutes, and for 15 minutes while no tank has come since. Before, front guns,
  barrage guns, anti-aircraft guns and the saving for dear guns each had a clock of their own. A gun that never came does not count.
- Purchases per bot and match (43 minutes) in the bot script played outside the game, 105 matches, 35 pairs of army and year, given as without
  guns / before / now: guns 0 / 7.8 / 3.7, tanks 6.5 / 4.6 / 5.7, tank destroyers and assault guns 3.0 / 2.2 / 2.5, infantry squads 10.9 / 8.7 / 8.9,
  single men for the flags 97 / 97 / 97. Soviets 1944, tanks: 7.7 / 2.7 / 6.3.
- Those numbers are from a pause of 10 minutes that a tank destroyer ended too. Japan 1942 lost half its tanks with it: its tank destroyers come
  all the time by a rule of their own. With 15 minutes, ended by tanks only, 9 matches each, tanks without guns / 10 / 15 minutes:
  Japan 1942 5.9 / 3.0 / 4.2, SS 1941 1.7 / 1.1 / 1.6, SS 1942 3.3 / 2.1 / 2.6, Soviets 1942 8.6 / 6.3 / 6.4.
- Officers: a wave could buy one in the first minutes when its unit type had no card, and send him to the front. Waves leave them out now.
- A dead officer was replaced at once where his card charges in 150 s (12 pairs of army and year in 1941 to 1943). Now after 30 minutes, as in
  the other presets. The two checks of build/offgame that failed (Germany 1941, Japan 1942) pass.

## Smoke as the last round, WP lower except against open tops (2026-12-24, not run in the game)

Owner 2026-12-24: "Crews should fire smoke at vehicles if they run out"; "For robz wp should be lower in targeting unless the vehicle is open
topped". BALANCE.md 0zzzzzzzzz8, open item N-937.
- Smoke: a crew with no other round left fires its smoke at vehicles, for all 17 smoke shells, bombs and rockets that units carry. It is the last
  row of the car, armoured car, light tank and tank lists. This takes back the entry below, "Now no crew chooses them".
- Not at soldiers or towed guns, and not from the smoke dischargers of tanks. Outside AS64 1.3.0 Enhanced the 50 and 81 mm mortars fire
  smoke at trucks alone.
- AS64 1.3.0 Enhanced asks for more: nothing else loaded or carried, an armed vehicle in plain sight, no smoke before it yet.
- White phosphorus: against a closed armoured car a loaded WP shell no longer goes before the carried HE, HEAT and AP; the crew loads those
  first. Closed light tanks and tanks: WP was below them already, now also while it is being loaded.
- Open-topped armour: a loaded WP shell is fired before HE, as it was at armoured cars; now at light tanks and tanks as well (M10, Marder,
  Wespe, Priest and others). 127 unit files have a part with the new volume tag open_top.
- Unchanged: soldiers, towed guns, buildings, trucks and jeeps, which have no armour over the crew. The Vielfachwerfer and the RSO tractor
  have closed cabs and keep the row of their class.
- AS64 1.3.0 Enhanced also makes rocket launchers wait for groups worth their volley (in the game, not in the mod's files).

## Bots buy every gun: AA, heavy howitzers, 8.8 cm and more, guns with a tractor (2026-12-24, AS64 1.3.0 Enhanced only, not run in the game)

Owner 2026-12-24: "Nothing should be left out for the bot". Open item N-934.
- All gun cards of the buy lists are now in the bots' lists, 121 more, for every army and year (without the hero cards).
- Anti-aircraft guns, 20 to 40 mm: at a held flag near the front, one at a time, for the bots of a team that buy no howitzers.
- 15 cm howitzers and more, heavy mortars, Nebelwerfer 42, Land Mattress, 20 cm rockets: barrage guns, under the same cap as before.
- 8.8 cm, 3.7 inch, 85 to 128 mm guns, the heavy MG stands and the sIG 33: front guns.
- Guns with a tractor: the tractor takes the gun to its flag, lets it go when it has stood for 4 s, and drives back. New script at the end of
  robz_load.inc, only for tractors that no player leads and only in matches.
- Guns that a crew can hardly push (Pak 43, Moerser 18, Long Tom and others) follow no front: without a tractor an anti-tank gun takes the
  rearmost held flag, a howitzer barrages from the spawn.
- Guns of 450 MP and more: now and then, while it is not behind, a bot saves up to 200 s for one and buys only cappers meanwhile; then
  12 minutes without that. Before, it had never enough for them.

## Guns and artillery start on fire at will (2026-12-24, not run in the game)

Owner 2026-12-24: "Have guns and artillery start off hold fire then", for every version of the game ("No it's fine" to a limit on AS64
1.3.0). BALANCE.md 0zzzzzzzzz6, open item N-935.
- 61 units that started on hold fire start on fire at will: 35 towed guns and launchers, 26 vehicles, their as64 copies as well. In AS64 1.3.0
  Enhanced they barrage by themselves what their side sees; elsewhere they fire at the enemies their own crew sees.
- 57 of them held fire only in multiplayer, four (Type 4 half-track, Stuka zu Fuss, Panzerwerfer 42, 8 cm Vielfachwerfer) everywhere.
- Not changed: a gun set to hold fire stays there, also in an older save; a mission's own setting; the bots, which were at will before.
- Howitzers start in the indirect mode with HE loaded, as before, and the crew never switches the mode.
- Smoke shells of 105 mm (German, US) and 75 mm (IG 18) took the tag of an armour-piercing shell from their pattern, so a gun without HE fired
  them at vehicles by itself. Now no crew chooses them, as with the 88, 150 and 155 mm smoke. Fire them at a point on the ground.
  Changed the same day: fired as the last round, see "Smoke as the last round".
- The Nebelwerfer 41 of the hero group (nebelwerfer41_2) starts with smoke loaded, as before: it barrages only once HE is loaded.

## 8 cm Raketen-Vielfachwerfer: 813 MP, 21 CP (2026-12-24, not run in the game)

Owner 2026-12-24: "do it". Values: BALANCE.md 0zzzzzzzzz5.
- Waffen-SS card: 938 -> 813 MP, kill score the same, CP 24 -> 21 (card with crew 25 -> 22). It is now priced like the BM-8-48, which has the
  same effect.

## Bots buy towed cannons (2026-12-24, AS64 1.3.0 Enhanced only, not run in the game)

Owner 2026-12-24: "If the AI can move it's cannons and they understand the ene system add cannons to robz bots as you think is logical",
"And the barrage stuff". Open item N-934.
- Front guns: anti-tank and infantry guns of all nine armies in all years, from the 37 mm to the Pak 40, ZiS-3, 17-pounder and Resita. The
  crew pushes the gun to the held flag nearest to the enemy and moves on when the front does. One at a time per bot, two against tanks for
  every second bot of a team; asked for every 120 s, every 60 s against tanks, the better gun for armour first.
- Barrage guns: 10.5 cm to 12.2 cm howitzers, the 25-pounder, the Nebelwerfer 41 and 8 cm mortars, on the rearmost held flag from which
  they reach the front. One at a time per bot, from the middle of the match on, none while the bot is far behind or saves for a tank.
  Howitzers go to every second bot of a team, mortars to all.
- Prices, cooldowns and limits are those of the players. Guns with two in one card come as two squads.
- The Scotti 20 mm and the 12 cm mortar of the axis minor bots, in the list before, now keep to one flag too.
- Classic, the original game and AS64 before 1.3.0: no change, because crews do not push there. The new file
  as64/resource/script/multiplayer/gun_crews.lua tells the bot.
- Files: bot.lua (TOWED GUNS), bot.data.lua (rows of class Cannon, GunPairs), gun_ratings.lua. Offline check: build/offgame, group bots.

## .50 cal, DShK and 13.2 mm: no longer chosen as a hand weapon (2026-12-24, not run in the game)

Owner 2026-12-24: "Also the way you blocked the 50 cal is and. They shouldn't be able to hold it in hand as a weapon". BALANCE.md
0zzzzzzzzz4, open item N-933.
- Was (2026-12-22): only the shot was blocked. In a fight the game still ranked a carried .50 above the rifle, so the soldier put his
  rifle away for a gun he could not fire.
- Now a player's soldier with such a gun in his inventory never chooses it, in any range and against any target. If he has it in his hands
  he changes to his own weapon as soon as he sees an enemy. Works in Classic, Enhanced and the game exe (set/target/ammo.set).
- Unchanged: he can pick one up, carry it, drop it and put it on a mount. Tripods, stands and vehicles choose these rounds as before.
- Limits of the mod alone: a double click on the gun, or picking it up from the ground, still puts it in his hands, where it does not
  fire; a bot's soldier may still choose it. The game has no mod setting for either. AS64 needs a change that keeps weapons with the
  tag mount_only out of the hands; the tag is already on these guns, so the mod then needs no further edit. The text "needs a mount to
  fire" and the script block stay for players without it.

## Saves keep their running script timers after an update (2026-12-24, checked off the game)

Owner 2026-12-24: "They should be remembered by a save". Open item N-932.
- Cause: a save names a running timer by the number of its script line, counted over all files of set/interaction_entity. The smoke lines of
  the same day stood in the middle and moved the numbers of nearly all timers, on units too.
- Smoke lines: moved to the end of robz_load.inc. They do the same in the same moment.
- Two old tow scripts that only AS64 before 1.3.0 reads (dummy.inc, cannon.inc in the as64 folder): moved to the new last file robz_late.inc.
  They would have moved the numbers when a save of AS64 1.2.31 is loaded in 1.3.0.
- Now every number of 1.31.6 is the same again, in the original game, in Classic and in both AS64 versions. Saves of 1.31.5 and older lose
  their running timers once: nearly all numbers moved between 1.31.5 and 1.31.6, and the mod cannot repair that.
- New: tests/check_script_numbers.py, also run by the deploy scripts (a warning). Rule for scripts: new lines go to the end of robz_load.inc.

## Smoke blocks sight from the first moment (2026-12-24, not run in the game)

Owner 2026-12-24: "Also make sure the new smoke blocks line of sight for spotting as well if it doesn't already". BALANCE.md 0zzzzzzzzz3,
open item N-931.
- Was: nothing solid for the first 5 s of a cloud. Grenades had a small ball that a soldier looks through from 70 m and an officer or a
  sniper from 100 m; medium and big shells and the launcher grenade hid nothing.
- Now the solid zone starts with the cloud and grows with it: 2 m, 4 m after 2 s, the full 6, 8 or 10 m after 5 s as before (robz_load.inc,
  smoke_zone_start.def, smoke_zone_grow.def). Works in Classic, Enhanced and the game exe.
- The new zones keep their time over a saved game like the others (robz_zone_life).
- The new lines stand at the end of robz_load.inc, so running timers in older saves stay (N-932).
- AS64 1.3.0 Enhanced goes further by itself: nobody looks through a cloud from close by, and an enemy behind smoke leaves the screen at
  once and does not come back because he fires.

## Rounds that no crew ever chose (2026-12-24, not run in the game)

Owner 2026-12-24: "Fix all of these", on the list of rounds that set/target/ammo.set left out. BALANCE.md 0zzzzzzzzz7, open item N-936.
- HEAT Hl/A, B and C and the Italian EP have a rule now, the one of plain HEAT. Before, no crew loaded them by itself.
- White phosphorus of the 107 and 120 mm mortars (and the 76 mm) and the 120 mm incendiary have rules, beside the WP of the guns.
- The Humber's 15 mm BESA fires at armoured cars and light tanks. Before, only at men and trucks.
- Smoke of the short 75 mm and both 105 mm howitzers was made from "pattern ap" and counted as an armour-piercing shell: the 234/3 took HE
  out for smoke against armour. It is smoke now, like the 95 mm one, and has no rule: it is loaded only by hand.
- Rifle-calibre armour-piercing rounds (7.62, 7.92, .30-06, 8x59) have rules against armoured cars and light tanks in AS64+ only
  (rifle_ap.inc, the rows in its as64 copy). They hold only while the round can hurt the part in front of it, which needs the feature
  carriedRounds of AS64 1.3.0. Classic, older AS64 and the original game cannot ask that, and would fire at any range: no rows there.
- Ammunition boxes and trucks give those rounds back: a row after each row of ball. The most they give is 100 for belts, 60 dt29_mag, 48
  bredam38_belt, 40 bar_mag, 20 springfield_clip, 16 garand_clip.
- Known: a box gives by the gun, not by the kit, so a soldier or a coaxial gun without such rounds gets them there too, as with the .50 AP.
- Left as they are: .303 and both Japanese 7.7 mm armour-piercing rounds are in no loadout and have no resupply row; no price moved.

## AS64 1.2.31 can play the mod again; the new driving stays on in 1.3.0 (2026-12-24, not run in the game)

Owner 2026-12-24: "how do I not break stable as64 while keeping that functionality key". Open item N-880.
- Was: AS64 1.2.31 in Enhanced ended at mod start on the feature vehicleDriveModel. Behind it were two more stops, both on keys it does not
  know: DriveTerrain in pather.set at the start of a match, and Power, DriveMass and the others in every vehicle file.
- Now all of them stand in the list (mod "as64_enhanced" ...). AS64 1.3.0 in Enhanced reads it, 1.2.31 skips it and gets the text of the
  root file: the game's own driving and the old tow scripts. 449 as64 copies and features.set; the root files have no such list.
- as64twin.js: new option --gate writes the lists, --sync keeps them, --check fails when an older AS64 would read something else than
  the root file.
- Checked with the file readers of both AS64 versions, taken from their sources: 1.2.31 reads no unknown feature and no drive key in all
  458 files, 1.3.0 reads the same as before.
- A new feature in features.set needs the same list.
- A stopgap: the lists go when AS64 1.3.0 or later is the stable release (N-930). The AS64 release script shows a note about it.
- Owner 2026-12-24: "No we don't need any tests". Merged without a run in the game.

## Land Mattress: reload 480 s (2026-12-24, not run in the game)

Owner 2026-12-24: "Increase the land mattress reload time". Values: BALANCE.md 0zzzzzzzzzZ.
- Reload 330 -> 480 s (lm.weapon). The real launcher took 10 to 15 minutes.
- The reload clock tag of the gun follows (robz_rlt_480), so the scripts count the launcher as empty for the whole reload.

## Stuka zu Fuss of Kampfgruppe Ost: same values as the Wehrmacht one (2026-12-24, not run in the game)

Owner 2026-12-24: "3 can be done too", "Update the locals as well". Values: BALANCE.md 0zzzzzzzzzY.
- Range 250 -> 230 m and reload 210 -> 250 s (wurfrahmen40.weapon), the values of nebel.weapon.
- The reload clock tag of the vehicle follows, root file and as64 copy (robz_rlt_250).
- Unit texts: 230 m for this one and for the Wehrmacht and SS one (three texts still said 250 m).

## A list of the weapons that barrage by themselves (2026-12-24, AS64 1.3.0 Enhanced only, not run in the game)

Owner 2026-12-24: "Anything over 250 range in robz should be considered artillery. Should probably be a list of weapons in a mod that
tells what is barrage." and "Add handling from robz switch mode, they shouldn't do it unless switched."
- New file as64/resource/set/as64/barrage.set: 101 weapons that AS64's crews may barrage with by themselves (howitzers, the barrage
  mode of field, tank and anti-aircraft guns, mortars, those that soldiers carry too, rocket launchers) and 5 that only look like artillery and do not (the direct
  mode of the 17 cm Kanone 18, the 260 m gun of the veteran Jagdtiger, the 44M Buzoganyveto, the rockets of the IL-2 and the P-51).
- Mortars and rocket launchers under 250 m are on it as well. A gun that switches barrages only after the switch.
- No weapon changes: the original game, Classic and AS64 before 1.3.0 do not read the file.
- tests/check_barrage_list.py fails when an artillery weapon is not on the list or a listed one has no file.

## Guns no longer fire past the end of their accuracy curve; mounted machine guns (2026-12-24, calculated from the files, not run in the game)

Request 2026-12-24 after a player report on the AS 42. Every value: BALANCE.md 0zzzzzzzzz1. Open item N-928.
- 26 guns had a round with more range than its accuracy curve. In the last metres the spread radius rose from about 3 m to 40 m, on the
  Semovente 75/18 to 60 m. 22 guns now stop where the curve ends, 4 got the curve that fits their range.
- AS 42: AP and EP 200 -> 190 m, HE 200 -> 170 m. It fired HE from 190 m on an attack order, where HE already had the 40 m spread.
- Also on units in multiplayer: Ho-Ri HE 230 m, Semovente 75/18 AP and EP 180 m, Turan I HE 170 m, Firefly and Achilles elite HE 240 m, 37 mm
  Bofors HE 170 m, ZiS-3 and SU-76 WP 180 m, Guard 190 m.
- 7 mounted machine guns (Breda 38 and 37 with their twins, Type 97, ZB-53, the quad Maxim) use the curve of the other mounted guns: 5 m
  instead of 6 m spread radius at 150 m.
- The card texts of the AS 42 and the Semovente 75/18 show the new range.

## Broken weapons stay broken after loading a saved game (2026-12-24, hidden game test: old files against new)

Owner 2026-12-24: "Check and fix". Cause: a save keeps the broken part, but not that the script switched its weapon off. Open item N-925.
- After a load these weapons fired again although they were broken or blocked, now they stay off until the repair (new file
  robz_load.inc): the second gun of the M3 Grant, rocket launchers, machine guns on a broken stand, the second firing mode of a broken
  gun, the k18, the roof machine gun while the commander stays down, all weapons during a crew stun, the elevation of a jammed gun.
- A tank saved with its engine switched off could not drive after the load. Now it can (vehicle.inc).
- M4A3 Calliope: the rocket rack had no part of its own, so it could never break. It has one now: hits on the rack break it, the crew
  repairs it in 20 s, and a broken rack does not fire, whatever broke it (m4a3c.def, robz_rocket_launchers.inc).
- Tested in a hidden game: shots of 10 vehicles before a save, after one load, after a second load and after the repair. Read only: the
  elevation lock, the k18, a rack broken by a crash.

## Target rules of AS64 know the RobZ artillery and machine guns (2026-12-24, not run in the game)

Owner 2026-12-24: "Also make sure robz has all 1.3.0 features turned on if it doesnt". Open item N-929.
- Was: the target rules "Artillery and mortars" and "MGs and snipers" of AS64 1.3.0 (order panel) know the guns of the base game by name.
  They missed 62 RobZ units (nearly every mortar, half of the howitzers and rocket launchers) and 28 machine gun mounts.
- Now these units carry the word "artillery" or "heavy_mg" in their props: howitzers, infantry and mountain guns, mortars, rocket launchers;
  every machine gun on a tripod (cannon_mgun.ext, cannon_mgun_1.ext) and both DShK anti-aircraft mounts. Both words stand at the end of robz_load.inc
  with no script, so nothing else changes and the script numbers in saves stay.
- Left out: the 44M Buzoganyveto, anti-tank and anti-aircraft guns with a barrage mode, assault guns and tanks with a howitzer (SU-122, StuH 42, M8 Scott).
- The original game and Classic have no target rules; there the words do nothing. A new artillery unit needs {props "artillery"}.

## Nothing is built or rolled twice after loading a saved game (2026-12-24, hidden game test)

Owner 2026-12-24: "Check and fix". Cause: loading a save runs the first script of every unit again. Open item N-924.
- Trench, foxhole, long trench and tree line: each load built them once more on top of the old ones. Seen in a hidden game with the old
  files: 1, 2, 3 trenches and 5, 10, 14 trees after 0, 1 and 2 loads. The invisible builder now goes away when it has built (dummy.inc).
- Smoke: a load gave each smoke shell and smoke zone its full time again, and a second zone. Now the time runs on (grenade.inc, dummy.inc).
- Soldiers: face and uniform are rolled once. Before, a man could look different after a load (human.inc).
- RP-3 rocket strike: a load during the approach could add a second strike from another side. Now one strike (explosive.inc).
- Diesel tanks keep their diesel exhaust after a load; before, they got the exhaust of a petrol tank (general_scripts_defines.inc).
- Mine roller Shermans: the roller of a tank saved while driving was gone until the tank stopped (tank.inc).
- Tested in a hidden game with the new files, two loads in a row: nothing is added, the smoke times run on, faces, diesel tag and
  roller tag stay, one strike comes. A save made before this change builds one last copy at its first load and none after that.
  Read only: the roller while driving, the look of the exhaust.

## Each gun is served by the man beside it; mission crews; false alarms after loading (2026-12-24, hidden game test)

Owner 2026-12-23: "whatever is realistic for those handlings". Old and new seats: BALANCE.md 0zzzzzzzzzW. Open item N-924.
- 22 vehicle files: a turret machine gun or flamethrower is aimed by the man at the main gun, a hull gun by the man in the hull.
  Before, some were aimed by a man who sits elsewhere, or by a seat that is empty on the bought vehicle (Tetrarch: the engine then
  had to move a man over). Guns, loads, prices and crew numbers are unchanged.
- L35 Lf flamethrower and the Panzer III turret emplacement: their loader was a seat they do not have, so by the engine code they could
  not reload. The gunner loads now.
- Missions: 10 M4A1 with 4 men got the fifth man, in 8 missions.
- Script alarms: loading a saved game repeated robz_gun_two_classes, robz_gw_two_sizes and robz_karl_op_top_preset for units that
  have no fault (24 lines after one save). They stay quiet now and still report a real fault.
- Tested in a hidden game: the 12 missions loaded, saved and loaded again, crews and seats the same each time (the M4A1 in El Alamein
  has no crew by design); 19 guns of the 22 files fire and hit, nobody changes seat. Read only: both reload repairs, KV-85, IS-1 and
  IS-122 Guard, the Karl alarm. A battle with bought tanks was not played.

## M4A1 roof gun, M3 Grant gunner and commander (2026-12-23, hidden game test: old files against new)

Owner 2026-12-23: "whatever is realistic for those handlings" and "some of those roof guns are used for opened up visibility only too".
Loads, crews, sources and estimates: BALANCE.md 0zzzzzzzzzV.
- US M4A1 and M4A1 76W: the roof .50 cal works. The models had no roof gunner seat, so nobody could fire it. Ammunition: 100 rounds in the gun
  and 300 beside it. The gun post of the M4A1 is the one of the M4 Sherman. Five men on every card.
- British M4A1 and M4A1 76W: no roof gun, as on the British M4A4 and Firefly. The fifth man stands in the open hatch as a look-out.
- M3 Grant (US, British and Soviet Lee): the commander looks along the cupola machine gun he fires. The 37 mm gun and its coaxial machine gun
  have their own gunner inside, who looks through the 37 mm telescope; the 75 mm loader looks out of the front. Five men on every card.
- Scripts (general_scripts_defines.inc): new tag robz_gunner2_inside. The seat "gunner2" of the Grant is an inside seat, so the scripts do
  not take this man for one who stands in the roof hatch. The hatches still open for an empty tank and close with a crew in it.
- Missions: tanks saved while the seat was missing kept it blocked. Freed on 12 M4A1, 6 Churchill VII and one Panzer IV J in
  12 missions. The player's M4A1 76W in the Overlord mission has the roof gun in its saved load. 10 mission M4A1 with 4 men got
  their fifth man on 2026-12-24, see the section above.
- Unit texts: crew 5, and the roof gun in the list of the US tanks.

## Roof gunners look along the roof gun, drivers look ahead (2026-12-23, hidden game test: old files against new)

Owner 2026-12-23: "Fix those too" (the view points left over in N-922). 23 vehicle files and the model of the Ha-To.
- Roof machine gunner: IS-2 (6 files), M4 Sherman, M4A2, Panzer IV H and J (5) looked from the coaxial or hull machine gun; Churchill VII
  and IX through the telescope of the main gun; on the Jumbo 76 veteran the second roof gunner looked from the first roof gun. Each one
  looks along his own gun now and turns with it. The DShK of the IS-2 rests to the rear, so its gunner looks back until he aims.
- Driver: the five Willys jeeps looked to the rear, the Ha-To from the mortar, the Sd.Kfz. 223 from the turret machine gun. They look
  ahead from the hull now.
- The four M4A1 files had no roof gunner seat; built the same day, see the section above.

## Gun telescopes on every gunned vehicle; blind view points (2026-12-23, hidden game test: 55 vehicles seen before and after, 209 more loaded)

Owner 2026-12-23: "Fix them" and "Make sure all the vehicles have the correct robz sight macros as well".
Values: BALANCE.md 0zzzzzzzzzU. Open items N-920 (closed), N-921 (test), N-922 (what is left).
- 151 vehicle and gun files got a working telescope: all Panzer I to IV, the early Tiger, Jagdpanther, KV-1, KV-85, IS-1, IS-2 of 1943, BT-7,
  SU-100, Grant, Crusader, Churchill Mk IV and IX, Centurion, armoured cars, half-tracks with guns, 8.8 cm guns and nearly all Japanese,
  Italian, Hungarian and Romanian tanks. On 31 of them the sight was called, but a later line in the file replaced it.
- 16 files got another telescope after sources: Pak 40, Marders, Sd.Kfz. 234/4 and Sturmtiger 3 x (was 5 x); Jumbo and Chaffee 5 x (was 3 x);
  M10 and M18 3 x (was 5 x); SU-85 4 x (was 2.5 x). The flame Hetzer lost the telescope of the gun it does not carry.
- Open vehicles: the gunner looks through the sight, the commander or loader keeps the wide view.
- View points the model does not have saw nothing: repaired on about 100 vehicle and gun files (assault guns, Hetzer, Elefant, Centurion, KV-1,
  Crusader, 250 and 251 half-tracks, Pak 44, trucks). These crew members see now; before, those seats were blind.
- Driver and gunner points were swapped on 10 files (Archer, Marder III M, Grille, Chi-Nu, Ho-I, Chi-He, TACAM T-60, Grant), put right.
- Weapons in a second slot (owner: "some units only have a gun as a secondary slot weapon"; every slot of every vehicle was read):
  the hull 37 mm of Chi-Ri and Ho-Ri has a sight; the side and rear gunners of the 251/16 and the side gunners of the M2 half-track look
  along their guns; KV-1 (1940, 1941), KV-1S and KV-8 look back along the rear machine gun; SS-D and SS-Ki look to the side of the side gun.
- Hull machine guns that never fired: early M3 Stuart (its gunner seat did not exist) and M4A2 76W (the
  model lacked the bone to aim with). Gunner in the wrong place: Ostwind (commander in the turret), Staghound (swapped), Type 93
  armoured car (each side gun has its own man now). Ostwind and Wirbelwind: another man replaces a dead driver.
- T-34M (owner: "also add a gunner seat to the t34m"): second seat for the hull machine gun, which the driver fired until now. One man
  alone can still drive. The Guards card brings 2 men now, was 1; same price.
- On 19 casemate vehicles and guns the narrow sight sat on the hull; it turns with the gun now.

## Engine power, real weight, seats, views and sounds for the vehicles that missed them (2026-12-23, driven over open ground in a hidden test game)

Owner 2026-12-23: "Are the skink and gaz up to date with all the tags based scripts?" and "Fix the other vehicles then too."
Values: BALANCE.md 0zzzzzzzzzT. Open items N-919 (test), N-920 (view points of other vehicles), N-819 closed.
- Engine power for the AS64+ drive model on 21 vehicle files that had none and drove by the old pull formula, so they crawled or stuck
  off the road: Skink, AB 41, Sd.Kfz. 231 (6-Rad), Universal Carrier (Bren and PTRS), Wasp, 3-inch mortar carrier, Fiat 626 (3), Horch,
  Isuzu (6), Maultier rocket launcher (sdkfz4), Sd.Kfz. 232, Guzzi, Universal tractor. 17 of them got their as64 copy.
- Real weight in every game version: the four carriers 24,000 kg to 3,860 (Wasp 4,500), Isuzu 4,600 to 3,000, Horch 1,500 to 2,650,
  Sd.Kfz. 232 11,740 to 8,300. The Horch keeps the crash table of an open car (tag robz_crash_as_open).
- Two vehicles had the figures of another one since 2026-12-04. car/universal is the Soviet Universal farm tractor, not the Universal
  Carrier: top speed 32 to 5.33 km/h, 22 hp. horch is a big open car of the 850 class, not the Horch 901: 60 to 83.33 km/h, 100 hp.
- GAZ-AAA DShK, GAZ AA-4M and Isuzu mortar truck: driver, commander, gunner and loader sit in the seat group "crew", as on the other
  gun trucks, so the crew can replace each other. A broken cab shuts these seats for new men until the repair.
- GAZ-AAA DShK, GAZ AA-4M, GAZ-67B and the K50 tractor: the driver sees again. The file named a view point the model does not have.
- Own engine and track sounds for the Skink, the Kugelblitz and both T-34M; they had the general tank sound.
- M4A1 and M4A1 engineer tank: side tag for HE wear 30 mm (was 40), the 32.3 mm side after the cast factor.
- build/as64twin: the date in the marks can be given (TWIN_DAY).

## GAZ-AAA DShK added; new Skink model and textures (2026-12-23, seen in a test mission, cards not bought)

Owner 2026-12-23: "update the skink model and textures and put the gaz dshk in and make sure it has everything linked
indirectly or directly".
- New unit GAZ-AAA DShK, a six-wheel truck with a 12.7 mm DShK on its AA tripod (entity gaz_aaa_dshk with wreck _x and _xx).
  Red Army 190 MP in every year (owner: "All years, 1941-45"), Soviet Guards 220 MP from 1943. BALANCE.md 0zzzzzzzzzL, N-908.
  Linked: both cards, year set-up, names, card text, card pictures, damage picture, capture weight, cook-off rows, bots.
  The model, textures and pictures are the pack's; the def is written new in the 1.31 form.
- Skink AA: the v23 pack's rebuilt hull, turret, hatches and track links, three texture sheets (hull, turret, running gear)
  in base, winter and desert paint, new wreck textures, new card picture, unit icon and damage picture. The def, model
  file, price and texts are unchanged; the turret hit volume is 8 % wider, like the new turret. N-909.

## Local work of 2026-12-10 to 2026-12-22 joined with GitHub; load gates renewed (2026-12-23)

Owner 2026-12-23: "Everything" (asked what goes into the commit) and "Yes, show in 1945" (asked about three Axis Minor cards).
- All work that was only on the owner's computer is in: armour and tracks, damaged and wreck models, near misses, spalling, HE
  wear, crew and gun faults, repair spots, engine and turret effects, the as64 copies of the vehicle files, the off-game tests.
  Each has its own entry below.
- Finnish T-34-85, Finnish StuG III G and Finnish PaK 40 are also on sale in 1945 (were 1944 only).
- Load gates: the satchel each tank carries counts 19 since "One satchel" of 2026-12-22, was 21. The load at which a vehicle may
  explode is worked out again: 43 defs move by one step or more, most of them down, for example Tiger I 120 -> 100 and StuG IV 56 -> 47.
- Numbers changed in the notes, because GitHub had used them too: N-840 to N-848 are N-910 to N-918; BALANCE.md sections
  0zzzzzzzzzA to D, E, 0zzzzzzzzY and Z of 2026-12-22 are 0zzzzzzzzzM to P, S, Q and R.
- build/scorecheck compares names in lower case, as the game does (it reported Lancia 1ZM and Breda M31 wrongly), and fails on a
  capital in robz_capture_weight.inc.
- Checked: all off-game tests pass. The joined mod was loaded once in AS64 1.3.0 with the vehicle drive model on: a test mission
  with the GAZ-AAA DShK and the Skink (both shoot and drive) ran without a new complaint in the log. No match was played, so
  most of the older work has not been seen in the game yet [T].

## AT rifle and launcher infantry: skill at their own level, assistants too (2026-12-23, not run in the game)

Owner 2026-12-23: "Fix all of them" (asked: the 6 gunners with a low launcher skill, and the assistants); "Adjust prices
and scores and such as usual". BALANCE.md 0zzzzzzzzzE (every soldier), N-848.
- Gunners: the Soviet tank riders with the Panzerfaust 60 and five single-player soldiers get launcher skill at their level,
  was 1. The two SAS AT riflemen get AT rifle skill 7, was 6.
- Assistants: 21 launcher assistants and 18 AT rifle assistants now have the skill of the weapon they assist at their own
  level, for when they pick it up. The AT rifle skill stands above the rifle skill.
- The SAS Section and its paradrop have 10 men again from 1943 on, were 9: the AT rifle assistant was on the cards but
  never appeared, because their card macro read seven members and he is the eighth. Owner, later: "Do all fixes".
- Price formula: SAS Section 259 -> 261 (1941) and 245 -> 261 (1943 on), paradropped 310 -> 313 and 294 -> 313; CP + 0.51
  and + 3.06. No other card changes: the formula does not count a skill for a weapon a man does not carry.
- Card texts: the two SAS texts say 10 men; "3 men 6" or "2 men 6" is gone from seven paradrop
  texts (all their men are at skill 7).
- Kill score: SAS AT riflemen 28.15 -> 30.65, Soviet tank rider 13.21 -> 14.46.
- breed_soldier.inc: the header says so for assistants; no macro changed.

## Squads that were off the price formula are on it; Tunnel Digger 150 MP (2026-12-23, not run in the game)

Owner 2026-12-23: "Lower tunnel digger to 150mp", "Adjust mechanized ranger", "Adjust the axis minors", "Adjust the ones
with no rules". BALANCE.md 0zzzzzzzzzD, N-847.
- Tunnel Digger 300 -> 150. Mechanized Rangers 472 -> 322.
- Axis Minors: Motorcycle Bersaglieri 215 -> 162, Motorized Bersaglieri 174 -> 198, Motorized Hungarian Rifles 109 -> 111.
- Japan: Paradropped Teishin 324 -> 355, Teishin Paratroopers 269 -> 295, SNLF Type 99 MG Team 82 -> 85, SNLF Paratroopers
  268 -> 269, Imperial Guard 244 -> 246, Type 97 Auto-Cannon Team 47 -> 48.

## Heavy mortars, big rocket launchers and .50 cal half-tracks cost more (2026-12-23, not run in the game)

Owner 2026-12-23: "In robz. Increase the cost of 107/4.2 through 150mm mortars as well as all mlrs with more than 10
rockets by 25 percent in mp, sp, and CP. Increase the cost of their ammo by 50 percent rounded up. Leave nothing to
interpretation. Double the mp price formula addition for halfatracks that have 50 cals like the US mechanized infantry"
BALANCE.md 0zzzzzzzzzC (every card), N-846, job mortarmlrs.
- Mortars of 107, 120 and 150 mm and rocket launchers with 12 to 60 rockets: MP, SP, CP and kill score x 1.25, nearest
  whole number. The Panzerwerfer 42 has 10 rockets and is not in it.
- Their ammo costs 50 % more at trucks and boxes, rounded up, smoke and phosphorus too.
- Price formula: the addition for an American half-track (.50 cal) is 116 MP, was 58. Mechanized Armored Rifles
  203 -> 261, Mechanized Rifle Section 249 -> 307, Mechanized Shock SMG 202 -> 260.
- Owner, later the same day: "Raise both". Mechanized Rangers 414 -> 472 (price set by hand, 58 more as the others) and
  Static Defence 10 -> 11 SP (one 120 mm mortar among five guns, only its share).

## One satchel breaks the track of a heavy tank (2026-12-22, not run in the game)

Owner: "One satchel". Closes N-902. Figures: BALANCE.md 0zzzzzzzzzK.

- One satchel about 1 m beside a tracked vehicle now breaks the track on that side at once, also on heavy tanks: Panther, Tiger,
  Tiger II, KV-1, KV-2, IS-1, IS-2, Churchill, Jagdtiger, Sturmtiger, Pershing, Jumbo Sherman, Karl and others. Was: the first
  satchel did nothing to be seen, the second broke the track.
- The same on tanks whose side skirts hide the whole track: Turan I (1944), II and III, Zrinyi I (second satchel before) and
  Matilda II (never before).
- Cause: the track armour of heavy tanks lasts to 40, that of the others to 25. The satchel gives 27.5.
- It works to about 1.7 m between charge and track, the limit T-34 and Sherman already have. Farther out nothing changes.
- The tank is not knocked out. The broken track can be repaired, as on a T-34.
- Dynamite, Ladung, Greek charges, grenades, mines, Goliath and shells: no change.
- Files: robz_nearmiss.inc (robz_sc_track), robz_nearmiss_cap.inc (one line). Undo copies: `n902-satchel`.
- Off-game: charges 114 of 114 (32 fail on the old scripts), static 177, mines 189, wheels 85, nearmiss 112, burst 82, all pass.

## Near bursts from 75 mm, satchel, Goliath, small HE on thin inner plates (2026-12-22, not run in the game)

Owner rules: the first near miss never kills; a satchel beside a medium tank breaks the track; the Goliath kills all tanks at
the hull; HE of 20 to 57 mm only damages. Closes N-898. Figures: BALANCE.md 0zzzzzzzzzJ.

- Near bursts of gun, mortar and rocket shells from 75 mm up now follow the near-miss rule on all vehicles. The first one never
  knocks a vehicle out, unless it is already burning. Was: only 150 and 203 mm. The first 105 mm shell 1 to 2 m beside a T-70,
  Ha-Go, TACAM T-60, LVT-4 or Nimrod blew it up in 50 to 96 of 100 cases, because the new track meshes have gaps and the blast
  reached the ammunition. Towed guns keep their own rule.
- Trucks: the same. Was: a first 105 mm shell at 1 m always destroyed an Opel Blitz, 37 and 75 mm shells did it with the second.
  Now 37 to 75 mm bursts only damage it by chance.
- A 105 to 128 mm shell does what a 150 mm shell does, one step weaker. Was: worse than 150 and 203 mm for engine and crew of
  light tanks and armoured cars.
- 75 to 100 mm shells have a small chance to break tyres and the tracks of light vehicles. Medium and heavy tanks: only an 88 mm
  class burst within about 1.7 m. Was: nothing.
- Tracks and tyres break farther out: 105 mm to about 9 m, 150 mm to about 13 m, 203 mm to about 22 m. Was: nothing beyond about
  6 m (150 mm) and 11.5 m (203 mm). Fragments can now break tyres too, not only tracks and guns.
- Satchel, dynamite, 3 kg charge and the Greek 2 and 4 kg charges beside a medium or heavy tank break the track and do not knock
  it out through the thin floor over the tracks. They kill on the engine deck, turret or belly. Was: a satchel 1 m beside a
  T-34/41 knocked it out. The KV-1 1941 still lives with the charge on it. Light vehicles are wrecked as before.
- The Greek anti-tank hand grenade (kasapanos) follows the rule of the other anti-tank grenades (RPG-40).
- The Goliath knocks out every tank, armoured car and half-track to about 2.8 m. Was: a KV-1 lived, a Tiger lived through the
  first one. Trucks and guns die by the normal blast rows, as before.
- HE of 20 to 57 mm on a plate that counts as 16 mm or more only wears and damages parts: no knock-out, no ammunition fire, no
  crew roll. Was: one shell on the engine deck knocked out a Sherman; about 30 tanks have such a 0.1 mm inner face. On thinner
  plates it can still kill.
- That small hit does not protect against what follows: a mine, charge or Goliath ends the mark. A hit by a shell of 75 mm or
  more ends the near-miss window and counts in full. A 20 to 57 mm HE hit or a plain bullet does not end the window.
- When the floor rule holds the hull, the hull is mended at every layer of the burst. Was: only at the first, so the next layer
  broke it again and set off the ammunition.
- The size of the gun is asked before the word bullet, so near bursts of the StuH 43, sIG 33 and ML-20 count with their real
  size.
- New alert: robz_floor_hull_left. robz_nm_wreck_blocked now also prints for 75 mm and up, on trucks from 37 mm (normal line).
- Files: robz_nearmiss.inc, robz_nearmiss_cap.inc, robz_frag.inc, tank/general_scripts_defines.inc,
  tank/safeties/safety_pool.inc. Undo copies: `sumfix-20261222`.
- Off-game (last figures of the repair job): burst 82 of 82, charges 72 of 72, static 177 of 177.

## Mines: rocket and flame vehicles, high floors; engine steam (2026-12-22, not run in the game)

Owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic". Closes N-894. Figures: BALANCE.md 0zzzzzzzzzI.

- Rocket and flame vehicles no longer die from every mine. The class roll decides, plus a roll for the load. Rockets 0.10:
  Sd.Kfz. 251 Stuka, Sd.Kfz. 4, and the trucks BM-13, BM-8-48, BM-31 and zgkw303f. Flame fuel 0.20 under the belly, 0.10 under
  a track or wheel: Wasp, Sd.Kfz. 251/16, flame tank ss-d (SS-Ki). Was: a sure loss on the Stuka, Sd.Kfz. 4 (belly), BM-13
  (belly), Wasp, 251/16 and ss-d; no rocket roll at all on the BM-8-48, BM-31 and zgkw303f. A towed rocket launcher still goes
  up as before.
- A mine under a vehicle with a high floor now works: M8, M20, Sd.Kfz. 232, 7, 7/2, 8, Lancia 1ZM, M15A1, the M2 half-track
  family, K50 tractor and others. Also the Jagdtiger and the M4A3 mine roller version: heavy or medium belly rule, engine
  destroyed under the rear half. Was: nothing happened, because the core of the mine (0.51 m) did not reach the floor (0.51 to
  0.78 m). antitank.mine has a third layer (energy 0.01, 0.8 m) that does no damage and only marks the hull. robz_mine.inc
  robz_mine_under then gives the belly rule, only for the 43 defs in the list robz_mine_high_floor.
- Review of the same day: the first version of this layer had energy 1.1 and ran for every armoured vehicle. It destroyed a
  Nebelwerfer 42 at 0.7 m, tore wheels off a Nebelwerfer 41 and knocked out a Humber (0.7 m beside) or Staghound (0.3 m
  beside) in one case of three. All of that is gone.
- Sd.Kfz. 301 Wanze: only the light tank rule. A track strike tears the track off and never knocks it out; front belly 0.30;
  middle and rear belly destroy the engine. Was: car rule and tank rule both.
- zgkw303f and np_sdkfz8: a track strike tears the track off (black), no knock-out. Was: zgkw303f 0.30 knock-out, np_sdkfz8 a
  red track only.
- A second death of the same vehicle after a mine (alert robz_pool_ko_twice) is gone.
- The white steam of a broken engine on tanks and armoured cars ends when the engine is repaired. Was: always 30 s.
- New alerts: robz_mine_load, robz_mine_beside, robz_mine_no_hull_death (notes/robz-script-alerts.md).
- Files: antitank.mine, robz_mine.inc, tank_armoredcar.inc, tank_light.inc, tank_medium.inc, tank_heavy.inc, tank.inc, car.inc,
  cannon.inc (and its as64 copy), new/tank_sounds.inc, general_scripts_defines.inc. Undo copies: `leftover-20261222`.
- Off-game: group mines 189 of 189; static, charges, wheels, stall, transmission, fire, nearmiss, crew, modules and pierce all
  pass. The ammunition of a unit is now looked up by the name tag of its def (build/offgame/lib.js); before, the BM-8-48 and the
  251/1w were tested without rockets.

## Front of all other 251s counts as 16 mm for HE wear (2026-12-22, not run in the game)

Owner: "Do the other 251s the same".

- Car folder (car/np_sdkfz251_1): 251/1, /10, /16, /1w, single late 251/1, Hungarian 251. Tag sgf_16 sgr_8 sgs_8 (was sgf_8);
  the turret of the /10 stays at 5.
- 251/17 (btr/np_sdkfz251_17): tag sgf_16 sgr_8 sgs_8 sgtf_10 sgts_10 sgtr_10 (was sgf_10). Its front is the nose box (14.5),
  the lower front (14.5) and the upper front plate (10).
- Plate thickness in mm is unchanged on every face. The as64 copies are synced.
- Car folder: the 16 hull volume files are now equal to the corrected ones in btr/np_sdkfz251_1. The per-side thickness lines
  in the defs and in np_sdkfz251_1_body.inc moved with the names. mgun_shield.vol: faces front to top, so the 8 mm MG shield
  and the flame gun shields of the /16 still wear as 8 mm.
- 251/17: side names corrected in bodyl.vol, bodyr.vol, mgun_turret.vol, gun_rot.vol and gun_rot1.vol. The side plates (outer
  face and underside) and the right faces of the small MG shield and of the gun cradle were named front.
- The side plates and the right face of the small MG shield of the 251/17 wore as 10 mm (front tag) and now wear as 8 mm like
  the rest of the sides. Hits to knock out are unchanged for the tested shells.
- The hit message now names the side that was really hit. Car folder: as on the btr copies; the shields read "Hull top" (was
  "Hull front"). 251/17: a hit on a side plate reads "Hull left side" or "Hull right side" (was "Hull front").
- tools/safetygen/rules/robz.seed.inc: the 251 overrides are written without a folder and cover btr and car alike; added
  np_sdkfz251_1_late_single, np_sdkfz251_hun and np_sdkfz251_17 (front 14.5).
- Undo copies: `plates16c-20261222`.
- MG shield of the btr 251/16 (with its two flame gun shields), of sdkfz251_1 (5 defs) and of the Stuka zu Fuss
  (sdkfz251_1_stuka): 8 mm, all faces named front, so it wore as 16 mm from every side. The faces are now named top, as on the
  car folder copies: 20 to 57 mm HE takes 4 to 5 hits again. sdkfz251_1 and the Stuka got their own copy of mgun_shield.vol
  for that (was: the base game file). To undo, also delete these two new files.

## Front of the 6-Rad, 251/1 and 251/9 counts as 16 mm for HE wear (2026-12-22, not run in the game)

Owner: "Yes, all three" (the front counts as 16 mm, sides and rear stay 8).

- Vehicles: 6-Rad (np_sdkfz231: nose, driver plate, turret front), 251/1 (np_sdkfz251_1: nose), 251/9 (np_sdkfz251_9: nose).
  Sides and rear stay 8 mm. Plate thickness in mm is unchanged on every face.
- Cause: the armour volume files carried wrong side names. The nose was named right; on the 6-Rad the roofs were named front;
  on the 251 the right flank and the rear doors were named front. The names are corrected in 36 .vol files (folders
  btr/np_sdkfz231, btr/np_sdkfz251_1, btr/np_sdkfz251_9), and the per-side thickness lines in 8 defs moved with them.
- Tags: 6-Rad sgf_16 sgr_8 sgs_8 sgtf_16 sgts_8 sgtr_8 (was sgtf_5); 251/1 sgf_16 sgr_8 sgs_8 (was sgf_8); 251/9 sgf_16 sgr_8
  sgs_8 sgtf_16 (was sgf_8). The overrides are in tools/safetygen/rules/robz.seed.inc; an override can now also name
  folder/def, and the safetygen test covers that.
- The 251/10, 251/16, 251/1w, 251/1 late and 251/4 use the same volume files. Their mm are unchanged; their front
  followed later the same day, see below. Hits on the nose, right side and rear now damage the parts that belong there
  (figures in BALANCE.md).
- The hit message now names the side that was really hit, also on those five. Examples: 6-Rad driver plate and 251 body nose
  plates "Hull front" (was "Hull right side"); 6-Rad turret front "Turret front" (was "Turret right side"); 6-Rad roof "Hull
  top" (was "Hull front"); left flank of the 251 "Hull left side" (was mostly "Hull top").
- The other five of the btr folder too (owner, same day: "Yes, all five"): 251/10, 251/16, 251/1w, late 251/1 and 251/4 now carry
  sgf_16 (was sgf_8), sides and rear 8, turret of the /10 stays 5, plate mm unchanged. Undo copies: plates16b-20261222.
  The copies in the car folder and
  the 251/17 followed the same day (section above).
- Undo copies: robz realism mod 1.31.0.arsenal-undo/plates16-20261222.
- Not tested in game.

## Script faults, part 2: tanks, cars, motorcycles, mines, event limit (2026-12-22, not run in the game)

Owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic". Undo copies: `faults29b-20261222`.

Tanks
- Mines: a mine under an armoured car, a half-track or a light tank with ammunition aboard is no longer a sure loss. The mine
  rule alone decides, as for other vehicles (MINE; some units are still open, see below).
- Ammunition fire: a tank with 90 to 100 percent of its load burns as often as its neighbours in the table suggest. Before,
  half of these fires did nothing (B-3).
- 150 mm and bigger shells on the nose of M26, T-70, SU-76 and L3/35 damage the gearbox, not the right track. A hit on the
  right track itself counts as a track hit, the same as on the left (B-4).
- M26E4: the plates welded on the nose count as the hull front, and the plate before the mantlet counts as the mantlet.
  Before, they counted as side, rear or top, so the M26E4 was weaker from the front than the bare M26. No armour value changed
  (B-4, review).
- A knocked-out tank does not become selectable again by a hull repair. A tank saved by the floor rule keeps its engine sound
  and exhaust (B-6).
- Casemate tanks (StuG, SU-85, Jagdtiger, ISU and others) no longer collect turret wear from mantlet hits. The wear goes to
  the hull. A big shell that knocks one out through the mantlet can kill gunner, loader and commander (B-7).
- A gun jam or a stuck turret lasts its full time, also after an earlier one was repaired (B-8).
- Four more skirt plates are torn off by big shells: shieldr10, shieldl7, shieldl9, shieldl10 (B-9).
- A call to a name that does not exist was removed. The crew stayed in a tank with a broken hull, as before (B-10).
  Replaced 2026-12-23 by the bail-out that came with the merge (tag robz_hull_bail): the crew leaves a broken hull.
- Armoured cars and half-tracks: a jammed turret sticks for 30 s, a bent turret ring for 90 s, then the crew has it free.
  Before, they showed the fault of a part these vehicles do not have (B-13).
- Checked, no change needed: a small bullet does not end a long crew stun (B-2).

Cars, guns and motorcycles
- Stunned crews stay put. A track, wheel or gearbox that breaks or is repaired during a crew stun or after a near burst no
  longer lets the vehicle drive early (B-5).
- Rocket launchers, Ha-To and Sturmtiger leave a big crater when they blow up with their rockets aboard. Its size follows the
  blast: about 4 m across for step 5 and 6, about 12 m for step 7. Rockets fired, small load, crushed or quietly wrecked:
  normal hole (B-11).
- Engine switched off again within a few seconds of the start: no idle sound and no exhaust any more (B-16).
- Smoke of a broken cabin (cars) and a broken body (motorcycles) shows again for 10 s. A repaired cabin or engine ends its own
  smoke (B-17).
- A damaged motorcycle can be wrecked by a further blast above energy 3, as on the first hit. This includes mines. Bullets do
  not wreck it this way (B-18).
- A motorcycle catches fire once, is a wreck about 5 s later and does not flare up again (B-19).

Event budget
- Every unit is at 246 script events or fewer (limit of the game 255). Panzer II F and L had 260, the M16 had 256. No change
  in play is intended.
  - car.inc: the 18 tyre events belong only to wheeled vehicles (define robz_tyre_events).
  - penetration_safety.inc and damage_counter.inc: the ten events 1_dam_add to 10_dam_add are one event, robz_dam_add, with a
    step tag (defines robz_dam_step and robz_dam_row_1 to robz_dam_row_10). The tables are unchanged.
  - tank.inc: the event delay_tag is gone. Its alert stands in the define delay_tag.
- build/evcount/evcount.js: a prop with a minus, such as "-turret", now takes the prop off, as the engine does.

Tests (build/offgame/groups)
- New or changed checks in static, modules, fire, bighe, stall, crew, wheels and mines.

## Script faults, part 1: bots, trenches, smoke, burning men (2026-12-22, not run in the game)

Owner: "Do all 29 but review that it doesn't break anything or becomes unrealistic". Undo copies: `faults29-20261222`.

Bots (B-28 to B-34)
- Bots buy their main tanks and rotating squads through the whole match. Before, each was bought once, because the bot kept
  asking for a card the menu had already hidden. Table CardPlaces in bot.data.lua lists the cards of each unit.
- When the unit picked for the next purchase turns out to have no card, the bot picks another one. Before, it took this for a
  lack of money and saved for 90 s.
- In the presets 41, 42, 43 and 45 bots use the squad or vehicle of that year and drop units that are not sold. Soviet bots in
  43 stay with the T-34 model 1943 late in the match. English bots in 41 buy the Crusader to the end.
- A sniper, gun or machine gun that is still charging no longer stops the refill between waves.
- Assault guns go to every second bot of each team. Before, one side could get all of them.
- Lanes follow the place of the bot in its team, so allied bots spread over the front.
- Flag data for 241 maps (was 54), including nearly all 4v4 to 8v8 maps, made by build/flagsectors/flagsectors.js. Only
  6v6_desert_plains has none, because all its 13 flags carry the name f1; bots use a simple fallback there.
- Map name: read again from the log text that holds the bot's own mark. Was: the name of another match or of a second running
  game could stay for the whole match, with the flag places of the wrong map.
- After an airborne drop the next wave no longer asks for the same airborne squad again. Was: possible past the cap of 2.
- Axis Minor bots send single Romanian riflemen to empty flags.
- Axis Minor units with capital letters in their names (Bulgarian infantry, Alpini, Bersaglieri, Boys AT rifle and others) can
  be bought by bots.

Files: resource/script/multiplayer/bot.lua, bot.data.lua, flag_sectors.lua. New tools: build/flagsectors/flagsectors.js,
build/offgame/groups/bots.js, bots-core.js, luabox.js.

Trenches, smoke and burning men (B-21 to B-25)
- Trenches (fortify.inc, B-21): a weak blast no longer shields a trench from the heavy shell that follows. The lock against
  double counting is set only by a hit that counts. Was: set by every blast.
- Trenches (fortify.inc, B-22): 149 to 170 mm shells count 8 points, was 6 as 122 mm. A piece breaks above 10 points. The near
  burst of the M31 rocket stays at 6.
- Smoke and white phosphorus on rock (rock.inc, B-23): WP from the rifle grenade and from 50, 60, 81 and 82 mm mortars makes
  the WP effect, the British 2 inch smoke round and the D-832 smoke round make smoke. Was: WP and 2 inch smoke made an HE
  burst, D-832 made nothing. The other 76 and 81 mm smoke rounds already worked.
- Wooden bridge (bridge.inc, B-23): 76 and 81 mm smoke, the 8 cm smoke rocket, the smoke gun and the 2 inch smoke round make
  smoke. Was: nothing, the 2 inch round an HE burst.
- Puddles (water.inc, B-23): smoke and WP rounds make their smoke and WP effects. Was: 2 inch smoke and the small WP rounds made
  an HE burst with a crater, WP shells and 75 and 105 mm smoke an AP hit, most other smoke rounds nothing.
- 2 inch smoke on ground, grass, sand, mud, roads, ice, snow and the stone bridge: no change, it made smoke there before too.
- Smoke rounds (grenade.inc, smoke_shell, B-24): the sight block ends at 92 s, was 122 s. The smoke stops at 90 s.
- Burning men (human.inc, B-25): a man saved by water can be selected again, if he could be before the fire. New tag
  robz_burn_select.
- Left as they are: B-26 and B-27, see the bug note.
- Checks: build/offgame/groups/ground.js (80 checks) and bots.js (67 checks), 0 faults. Not run in the game.

## Armoured cars, stuns, mines, wheels, machine gun stands, charges (2026-12-22, not run in the game)

Armoured cars and small HE
- Direct HE hits of 20 to 57 mm damage a working gearbox or engine (red), and it can be repaired. One such hit never takes a
  working one to destroyed.
- Owner 2026-12-22: "Destroying already damaged should be the case no?" An engine or gearbox that is already red can now be
  destroyed by further small HE hits, by the damage roll, by a break of the plate over it, or by wear. Was, for a few hours
  the same day: small HE left it red for good.
- Repaired: one shell could make the engine red and destroy it in the same hit through its own plate break. Seen before the
  repair in 40 first hits each: Sd.Kfz. 251/1 4 to 6, M2 half-track 3, AB 41 1. Now 0 of 200.
- The protection against that lasts 0.2 s and ends with the next direct hit of any kind. An AP shell right after a small HE
  hit can destroy the red part.
- Chances, by shell size, for every vehicle: gearbox through the hull front 0.15 / 0.05 (was 0.60 / 0.30, destroyed at once),
  engine from rear and side 0.35 / 0.15 (was sure / 0.50, destroyed at once), further plate break on a red part 0.5. On a red
  part the same rolls now destroy it.
- A repair does not clear the wear steps of the engine or gearbox. A repaired engine usually lasts about 3 to 6 more small HE
  hits.
- Owner "yes": AP that goes through can hit the gearbox of cars, with the light tank values. Was 0.
- Owner "yes": bullets below 12.7 mm start no ammunition fire in cars. Was 0.05.
- Owner "yes": engine repair of armoured cars and half-tracks takes 60 s. Was 15 s, or 10 or 20 s in 16 files of the Sd.Kfz.
  251 family, Sd.Kfz. 8 and Type 93. Trucks keep their times.

Stuns
- Owner "yes": a short stun no longer ends a longer one (N-875). This also cures B-2 (a rifle bullet through thin plate ended
  a stun).
- The Sd.Kfz. 8 tractor (np_sdkfz8) now has an end of the stun; it had none.

Mines
- An anti-tank mine under a wheel now knocks out every car and truck. The rule of 2026-12-11 asked for a tag that no vehicle
  has.
- Every vehicle with tracks and wheels takes the half-track chance 0.40 on a wheel or track, also the SS rocket launcher S
  303(f) (zgkw303f). Mine under the belly of such a vehicle: 0.30, was 0.50 (truck chance) for the zgkw303f.
- The Sd.Kfz. 251 family now gets its 0.30 roll for a mine under the belly.
- The Sd.Kfz. 8 tractor can now be knocked out by a wheel strike (0.40).

Wheels
- BM-13, BM-31, Botond, Fiat 35, Fiat AA 35, GMC and Isuzu TX40 use the 6 wheel rule: 2 flat = slow, 3 = stop. Was: stop at 2.
- Sd.Kfz. 232 uses the 8 wheel rule (3 slow, 5 stop). Csaba 39M uses the 4 wheel rule (1 slow, 2 stop).

Machine gun stands
- Browning, Vickers, Degtyarev, Maxim, MG 34, MG 42, Breda, Bredasafat and Type 1 stop firing when the gun is broken and fire
  again after repair. Was: only the DShK.

Charges
- Soldiers die much closer to a satchel, dynamite and Ladung, a little closer to the Greek charges. Figures in BALANCE.md.

Tests
- Off-game: new group mines; new checks in spall, crew and modules. 2248 of 2249 PASS. The one FAIL is the M8 (open items).

SS Fallschirmjaeger 1944
- Owner "34": nothing to change. The two gunners already carry the MG 34; ammunition, barrel case and card texts agree.
  Skills: see the entry "skills back to 1.30.10".

Undo copies: `answers-20261222`.

## SS Fallschirmjaeger 1944: skills back to 1.30.10, health by the level table (2026-12-22, not run in the game)

Owner: "How did they end up at 10 and 9 skill they weren't that way in 1.30.10 that's a bug". Right.

- Cause: on 2026-11-18 (breed remap, pass eight) skill levels were read off the owner's price sheet. Those figures already
  held the +3 of start rank 5. They were written as the base skill, so the rank was counted twice.
- Skill with the start rank (base + rank):

| soldier          | 1.30.10     | wrong, until today | now         |
|------------------|-------------|--------------------|-------------|
| leader           | 4 + 3 = 7   | 7 + 3 = 10         | 4 + 3 = 7   |
| assistant leader | 3 + 3 = 6   | 6 + 3 = 9          | 4 + 3 = 7   |
| MG gunners       | 3 + 3 = 6   | 7 + 3 = 10         | 3 + 3 = 6   |
| SMG men          | 3           | 6                  | 3           |
| riflemen, MG asst| 3           | 3                  | 3           |

- The assistant is one above 1.30.10 by the owner's rule of 2026-11-18 (leaders and assistant leaders one level above the squad).
- Rocket skill follows the lower level; SMG men are on the standard rank table again.
- Health and stamina are not back to 1.30.10. They follow the level table for SS soldiers:

| soldier          | 1.30.10 health / stamina | now         |
|------------------|--------------------------|-------------|
| leader           | 250% / 150%              | 200% / 100% |
| assistant leader | 400% / 200%              | 200% / 100% |
| MG gunners       | 250% / 150%              | 200% / 100% |
| SMG men          | 150% / 100%              | 200% / 100% |
- Prices by the price rule: squad 262 -> 224, airdrop 315 -> 269. Card texts: "Skill 3 (leader 7, asst. 7, 2 MG men 6)".
- The soldiers that also exist in 1.30.10 were compared again, each by the main weapon he carries. No other soldier has his start
  rank counted twice. More than 1 level above 1.30.10 are:
  - 19 tank crew breeds, by the crew table of 2026-11-18 (question to the owner, N-882);
  - 2 assistants and 1 squad leader, by the owner's rules for assistants and leaders (N-882);
  - the kamikaze and lunge mine men, raised on purpose.
  The first version of this entry said that no other soldier went up by more than 1. That was wrong.
- The price levels level_455 and level_522, used by nobody since this change, are removed from soldiers.set. No effect in the game.
- Undo copies: `ssfsj-20261222`, and `par-20261222` for soldiers.set before the two unused levels were removed.

## Spalls: a fraction of what the same shell does when it goes through (2026-12-22, not run in the game)

Owner: "The effects were to account for the target hit, location, and the shell size as everything else does", then "yes and do the
spall plan, just don't break the other systems."
- The chance of a spall is unchanged. What a spall does now follows the shell, the place hit, the seats of that tank and its plate.
- Tanks only. Armoured cars are unchanged.
- Removed: the second crew roll and the knock-out roll of HE spalls, and the old ammunition fire ladder.
- One crew roll per hit for HE of 149 mm and more (it was two when the hit also spalled). The 100 mm Soviet HE spalls once, not twice.
- New: HE of 89 mm and more that bursts inside a thin plate (T-34, T-70) hurts the crew.
- A hit on the turret stops the turret and the guns, not the driving. Crew stuns of a spall no longer end each other early.
- Checked off game: 498 spall checks, 494 right. The 4 others are an older fault of two other stuns (N-875).
- Files: new tank/safeties/safety_spall.inc (made by build/offgame/spallgen/gen.js), one short block in tank.inc, small edits in
  general_scripts_defines.inc, safety_bighe.inc, safety_fire.inc, safety_pool.inc. Figures: BALANCE.md 0zzzzzzzzzP.

## Five repairs of parts and scripts (2026-12-22, not run in the game)

Owner: "Batch other sub agents to fix the roof machine gun bug / Make sure all armored cars have a transmission / Make sure all repair
spots are easily reachable and the vehicle does not obstrcut / The engine off bug / Broken aa guns keep firing".
- Roof machine gun: it works again after the stun of a big burst (it stayed dead).
- Engine off: a vehicle that was switched off, or has a dead engine, no longer drives again after a flat tyre, a repair or a lost wheel.
  A car that is switched off and left stays off for the next crew until the engine button is pressed.
- Broken AA guns stop firing and fire again after the repair, the DShK stand included.
- All armoured cars and half-tracks have a gearbox that can break and be repaired. Left out: zgkw303f (a truck) and the LCVP.
- Repair spots: every part of a vehicle or gun that can break has a place a soldier can reach. 389 units got one or more helper spots
  (they cannot be hit, weigh nothing and block nobody). 702 units checked in multiplayer and co-op: no blocked spot. Without a spot
  are only aircraft, ammunition boxes, airdrop spawners and the off-map smoke unit.
- 15 guns: the left leg zone now blocks when the gun is deployed, not when it is closed.
- Co-op and missions: the inside boxes of turretless vehicles are there in every mode, and no longer twice.
- New file properties/robz_repair_spots.inc. Details: notes/robz-repair-spots.md.

## Axis minor: Lancia 1ZM and Breda M31 are back in the buy menu (2026-12-22, seen in the game)

Owner: "The lancia car is definitely missing in game."
- Cause: robz_capture_weight.inc named both cards with capital letters (Lancia1ZM, bredaM31). The game keeps card names in
  lower case and compares a repeated name letter for letter, so it made a second, empty card that hid the real one.
- Fix: both names are lower case in that file. No other card in any year list had the same fault.
- Seen in the game (axis minor, 44-45): both cards were missing before and are there now, 96 of 96 cards shown.
- It was missing since that file came in (2026-12-05), so also in the packed 1.31.5 and 1.31.6 copies.

## Near misses of 150 and 203 mm break inside parts much less often (2026-12-22, not run in the game)

Owner: "Engine, turret, and transmission are probably a too common. Especially without direct line of sight from the blast to those
parts", "Question it realistically", then "Build the changes you're asking about".
- Tanks, light tanks, armoured cars and half-tracks. Cars, trucks and towed guns are unchanged. Direct hits are unchanged.
- Engine, transmission, turret, drives, gun and crew now depend on whether the blast got to them. If armour is in the way, they rarely break.
- Side armour of 60 mm and more keeps the blast away from engine, transmission, drives and crew.
- Tracks break more often on the side of the burst and less often on the far side. The chance to lose a track went up on light and
  medium tanks. On heavy tanks it is somewhat lower than it was in play (about 48 % instead of 57 % at 7 m), see the next point.
- Fault fixed with it: light and heavy tanks always used the figures of medium tanks. The script asked for tags that no vehicle has.
  They now use their own figures. Only armoured cars and half-tracks were right before.
- The same fault sat in the Goliath rule above: trucks, light tanks and guns did not get their wider kill distance. Now they do.
- Casemate tanks (StuG, Hetzer, SU-85): a blast into the fighting room now counts as inside.
- Two shells on both sides within 1.2 seconds: the side counts as unknown, both tracks get the middle chance.
- Medium tank, 203 mm shell 0.9 m away, chance per near miss:

  | part         | before | now, blast reaches it | now, armour in the way |
  |--------------|--------|-----------------------|------------------------|
  | engine       | 75 %   | 30 %                  | 6 %                    |
  | transmission | 64 %   | 12 %                  | 4 %                    |
  | turret       | 64 %   | 10 %                  | 2 %                    |
  | gun          | 58 %   | 30 %                  | 10 %                   |
  | each track   | 40 %   | 75 % burst side       | 20 % far side          |

- A first near miss still never knocks a vehicle out; later ones do it less often than before.
- The chances are estimates; no source gives figures. Values: BALANCE.md 0zzzzzzzzzO. Test: N-865.

## Engines stall longer, turrets can stick for 30 seconds (2026-12-22, not run in the game)

Owner: "I guess we can have an increased engine stall time and turret sticks."
- Tank rams tank (closing above 40 km/h): both engines stall 6 s, was 3 s.
- New: a direct HE hit on an engine or gearbox part that is already half worn (step 5 or more) stalls the engine for 10 s,
  chance 0.3. The tank then drives on by itself. Text "Engine stalled".
- New: a direct HE hit on the turret can make it stick for 30 s: no turning, the gun still fires. Text "Turret stuck".
  Chance 0.25. The jam that needs a repair is now 0.15, was 0.4; both together are still 0.4.
- A crew stun that ends first no longer ends a stall or a stuck turret early, and the other way round.
- The chances and times are estimates; no source gives figures. Values: BALANCE.md 0zzzzzzzzzN. Test: N-869.

## HE shells of 75 to 128 mm wear every plate by its real thickness (2026-12-22, not run in the game)

Owner: "Mid caliber he should factor in thickness better to account for the wear. That's why per unit tags were made.", "Armor
should degrade more no? And not be invincible from mid sized hits no?", "Do the he system fixes."
- Every direct HE hit of a 75 to 128 mm gun on the hull, turret or mantlet now wears the armour, and enough hits always finish the
  vehicle. Only the shell and the plate that was hit count, no longer the vehicle class. Before, 75 to 94 mm never finished a
  medium or heavy tank whose plate was read as 50 mm or more.
- Hits to knock out by wear alone, before -> now (holes, fire, tracks and crew losses come on top):

  | plate hit | 75 to 94 mm    | 95 to 105 mm   | 114 to 128 mm |
  |-----------|----------------|----------------|---------------|
  | 30 mm     | 9-10 -> 2-3    | 4-5 -> 1-2     | 4-5 -> 1      |
  | 40 mm     | 14-15 -> 5-6   | 5-6 -> 2-3     | 4-5 -> 1-2    |
  | 60 mm     | never -> 9-10  | never -> 4-5   | 5-6 -> 2-3    |
  | 80 mm     | never -> 13-14 | never -> 6-7   | never -> 3-4  |
  | 100 mm    | never -> 17-19 | never -> 7-8   | never -> 4-5  |
  | 150 mm    | never -> 29-32 | never -> 12-13 | never -> 7-8  |

- 393 vehicles now carry six plates: front, side and rear of the hull and of the turret. Before, a side hit was read as the rear plate
  and a turret hit as the hull. So some places last longer now: 75 mm on the turret side of a Jumbo 29-32 hits, was 14-15.
- A hit on the engine or transmission plate also wears the hull. A mantlet hit wears the turret once the gun no longer works. Before,
  such hits never finished a vehicle.
- 150 mm guns and bigger are never weaker than a 122 mm on the same plate. A plate up to 37 mm: knocked out on the first hit.
- Unchanged: 20 to 57 mm HE still cannot finish a vehicle through 15 mm of plate or more; mortar bombs, rockets, mines, charges and
  near bursts keep their rules. Near bursts now read the right plate too.
- The 114 mm Finnish HE shell wears armour again; a typo had switched it off.
- The hit counts are estimates: no trial gives such a count. Values: BALANCE.md 0zzzzzzzzzM. Tests: notes/robz-open-items.md N-864.

## Tracks: rollers and other parts set from real drawings (2026-12-22, not run in the game)

Owner: "Look at real technical diagrams to place the track components right you keep missing the upper rollers and other pieces on some
units", "Then that should be in the hitbox".
- Parts of the running gear that a model does not draw, or draws wrong, are now solid in the track hit shape. What is open on the
  real vehicle stays open. 524 track sides now have a computed shape; 244 of them (122 models) carry parts from real drawings.
- Churchill: the two steel rails that carry the top run of the track. Real Churchills have no return rollers.
- Matilda II: skid rail, brackets, springs and jockey wheel. Centurion: the fifth return roller. Valentine: coil springs and the arms
  of the big wheels.
- Ho-Ni III, Chi-Ri, Ho-Ri: whole return rollers and the bogie cranks (the Chi-Ri and Ho-Ri crank outline is an estimate).
- Shermans, M10, M36, M12, Stuart, M8: the track skids on the bogies. US half-tracks: the bogie bracket. LVT-4: the return rollers.
- StuG III E and G, StuH: bump stops. Panther, Jagdpanther: a small roller behind the sprocket (an estimate).
- Whole return rollers: Panzer I, II, 38(t), Marder, Hetzer, T-60, T-70, SU-76M, T-20, several Japanese vehicles. KV and IS-1: the bump
  stops above the wheels. Turan, Zrinyi: the girder between the bogies. L3: the rail under the top run.
- Without return rollers in reality, so nothing was added: Crusader, Cromwell, Challenger, Tetrarch and the T-34 family.
- Computed check: no wrong first hit. List with sources: notes/robz-track-parts-real-drawings.md. Tests: N-867.

## .50 cal against men, no .50 from the hands, dropped weapons stay (2026-12-22, not run in the game)

- .50 cal and the other 12.7 to 13.2 mm machine guns against men (owner: "50 cal needs to do more damage troops surviving up
  the 3 hits from it"): a torso hit does 500 damage, so one hit kills every normal and veteran soldier. Was 110 to 200 in 9 of
  10 hits, else 75 to 125. Only the few heroes with 400 to 600 % health can live through one. 15 mm: 500, was 250.
- Legs: every upper leg hit counts, about 150 to 250 (was a 70 % chance of 94 to 156), major bleeding 50 % (was 15 %). 15 mm:
  about 190 to 310 (was 90 %, 150 to 250), bleeding 50 % (was 20 %). Lower legs now add about 94 to 156 (15 mm: 113 to 188);
  before, only the plain bullet damage counted there.
- The .50 Browning, the DShK and the 13.2 mm Hotchkiss can no longer be fired from a soldier's hands (owner: "50 cal should be
  blocked from firing in a single soldiers hands"). He can carry one; drawing it shows "needs a mount to fire". Tripods,
  stands and vehicles work as before. Limit: with such a gun as his last drawn weapon he cannot throw grenades until he draws
  another gun.
- Weapons on the ground (owner: "The dropped weapons listed should have their limits go up to 100 each."): up to 100 AT rifles
  (was 40 earlier today, 15 before), 100 machine guns (was 20) and 100 rocket launchers (was 15). The game's entity count
  setting multiplies these figures.

## Goliath and satchel charges kill vehicles (2026-12-22, not run in the game)

Owner: "goliath not killing tank from behind/under t70 engine", "81 survived satchel charge?". Cause: the script took these
charges for a near miss of a heavy shell, and the first near miss may never kill. The distances are computed.
- Goliath: light tanks, armoured cars, half-tracks and guns die within about 8 m, trucks within about 13 m, medium and heavy
  tanks only up close (about 2.5 m; Tiger and KV-1 1941 about 1.5 m). To about 14 m a tank can lose a track, the engine or
  other parts. The vehicle now sets off its real 100 kg charge.
- Satchel and dynamite: trucks and light tanks beside the charge are wrecked (to about 2 m), a charge at the track breaks it, a
  charge on the engine deck kills most tanks, an 81 mm mortar dies within 3 m. Geballte Ladung and the Greek 2 and 4 kg charges
  got the same change. Thrown charges are no longer held back as a near miss; this also frees the No. 73 grenade.
- Soldiers: the reach of all these charges is unchanged.
- House walls: they break from less far away, satchel about 2.4 m (was 5.7), Goliath about 13 m (was 19). Question N-854.
- The outermost layer (0.1 energy to 45 m) is out of goliath.ammo: the Goliath vehicle never used it in the game.

## Towed guns, rocket launchers, towing, paradrop (2026-12-22, not run in the game)

- Small guns (20 to 50 mm guns, light howitzers, medium mortars): AP bullets and AT rifle rounds through the carriage can damage
  the gun. Chance per round: AT rifle 30 %, heavy machine gun 15 %, rifle or MG AP 4 %, plain ball nothing. Was 0 % for all. The
  gun goes red and can be repaired; these hits never destroy it. The DShK stands and the quad .50 mounts maxson and
  maxson_fix take this rule too (question N-856). Other machine gun stands, light mortars and rocket launchers do not.
- Tyres of towed guns: a near burst of 75 mm HE or larger can cut a tyre, 20 % per hit wheel. Was nothing. Not by hand
  grenades or thrown charges.
- Rocket launchers: a launcher broken by any cause stops firing until it is repaired. Before, some causes left a red launcher
  that still fired. Two new alerts report a salvo that stops early (notes/robz-script-alerts.md). The salvo that freezes in
  the engine is not cured by this: engine pull request, N-862.
- BM-13, BM-31, BM-8-48: a turned launcher no longer widens the footprint of the truck, so soldiers can reach the repair
  points. BM-13 with a turned launcher: 5.94 x 2.13 m, was 6.62 x 3.38 m. Bullets and blasts still hit the launcher.
- Towing: the Type 89 150 mm gun and the DShK on its wheeled mount can be hooked to a vehicle. The B-4 and Br-5 are unchanged.
- Paradrop: the two men of the M8 howitzer and the 57 mm M1 land about 8 and 18 m from the gun, was about 122 and 112 m.

## Muzzle blast of the heaviest guns: weak, for soldiers only (2026-12-22, not run in the game)

Owner: "Okay then we can adapt the muzzle blast energy to still hurt infantry without damaging the gun no?"
- The largest guns (Type 89, Pak 44, ISU-122, Brummbar and others) no longer damage their own wheels or thin plates. Men right
  at the muzzle are still hurt: about 10 health per shot for an AI soldier, about 17.5 for a player's soldier (computed; the
  game multiplies blast damage on a player's men by 7).
- Reach: 1.5 m around a point 1 m ahead of the muzzle. muzzle.inc, four places: five layers of c4 0.01 r0 1.49 r1 1.5, offset
  20 0 -05. Was one layer of c4 0.5 r0 2 r1 4 at the muzzle.
- Guns, wheels, glass and crew take no damage from it (by reading). Three scripts that reacted to every blast over 0.0002 now ignore
  it, floor 0.02: the small HE mark on guns (cannon.inc), the launcher tally (robz_rocket_launchers.inc) and the electrical
  fire check of a badly worn tank (safety_fire.inc; shell pierces check as before).

## Wheels, mantlets, broken parts, wrecks, crashes (2026-12-22, not run in the game)

- Wheels: rifles, rifle-calibre machine guns, pistols and SMGs can flatten a vehicle wheel (red) but no longer destroy it. Was a
  50 % chance per hit on a flat wheel. .50 cal and up, AT rifles, shells and blasts keep the 50 %.
- Mantlets: a pierced mantlet can jam the gun elevation on every tank that has one, now also on about 26 vehicles whose mantlet
  counts as the gun (Shermans, Grant, Hetzer, SU-122, Comet), the L3/35 types and the Ho-Ri. Chances unchanged, 10 to 60 % by
  shell size. A mantlet that goes red jams the elevation for 90 s or until repaired. This starts 0.1 s after the break and is
  skipped on a destroyed tank, so a dying tank shows no jam text.
- Broken guns stop firing on 22 more vehicles (M16, Sd.Kfz. 7/2, 234/1, 234/3, 234/4, 251/9, 251/10, 251/17, Panzer I, Csaba,
  AB 41, M4 mortar half-track, Isuzu and GAZ AA trucks and others). Before, the text said broken and the gun kept firing.
- Tanks: a broken turret drive stops the turret, a broken vertical drive stops the elevation, a broken second gun stops firing.
  Before, only the text came. After a stun the second gun and the Calliope rack come back only if they still work.
- Stopped vehicles stay stopped: engine on, a transmission repair or the end of a stun no longer makes a vehicle drive with
  broken drive parts or too many broken wheels.
- Direct HE hits below 95 mm, strongest damage step: the gun is only damaged, 5 % for 20 to 57 mm and 15 % for 75 to 94 mm. Was a
  30 % chance to destroy it. Bigger shells keep 30 %.
- Wrecks of cars and trucks that lost their wheels while alive should lie on the ground, and torn-off gun parts should not come
  back on the wreck. 26 broken trench pieces should follow the slope.
- Crashes depend on what is hit (real speeds, straight on):

| obstacle                                    | car                                            | truck                       | armoured cars, half-tracks, tanks |
|---------------------------------------------|------------------------------------------------|-----------------------------|-----------------------------------|
| rock, boulder, pillbox, house, heavy steel  | damage from 20 km/h, out 30, wrecked 40        | the same                    | rock, pillbox: wheel or track     |
|                                             |                                                |                             | can break from 40 km/h            |
| garden wall, timber house, sheet steel wall | wheel 25, out 50, crew lost 60, wrecked 70     | wheel 45, out 60            | nothing                           |
| low masonry, iron fence, wire gate, barrel  | wheel 35, out 60                               | nothing                     | nothing                           |
| wire, lamp post, plank fence, crate         | nothing                                        | nothing                     | nothing                           |

  Before: rocks and pillboxes did nothing, garden walls hurt like a house, wire wrecked cars above 40 km/h. Motorcycles are
  stopped by any solid obstacle: out from 20 km/h, rider thrown from 40. Trees are unchanged.

## Buy lists, card texts and bots (2026-12-22, not run in the game)

- Axis minor, 1945 preset: trucks, most guns and all armour can be bought, 102 cards, was 56. The 44-45 preset had all 102.
- German 81 mm GrW 34 (1941 to 1943, 1945) and 120 mm sGrW 42 (1942, 1943, 1945) have a German crew again. An axis minor card of
  the same name had overwritten them. Prices unchanged, 320 and 670 MP. The two axis minor mortars left the 1941-43 presets.
- Karl "Thor": the German card is back in 1941, 1942, 1943 and 1945, German crew, 1600 MP. The axis minor hero Karl is a card of
  its own in 1944, 1945 and 44-45, still 12 points.
- M4A3M mine roller: American crew again on the American card (1943, 1944, 44-45). Britain keeps its own card. 350 MP as before.
- Card texts now match the guns (no gun changed): KwK 40 and StuK 40 L/43 133 - 85 mm; FlaK 41 250 m, 212 - 146 mm, 980 m/s;
  veteran FlaK 36 240 m; ZiS-3 91 - 48 mm. SS Fallschirmjaeger squad and airdrop: the ranks in the text are right.
- The Botond truck card has its picture.
- Bots, 44-45: British, Soviet and Guards bots can buy six tanks again (mk7_43, mk3_43, is2_44, isu122_44, is2_guard_44,
  isu122_guard_44). The IS-2 and ISU-122 year versions that were switched off stay off.

## The AS64+ 1.3.0 keys moved into full copies under as64/ (2026-12-22, not run in the game)

Nothing changes for the player. Owner: the new keys of the 1.3.0 update belong in duplicate files under the mod's as64 folder,
same path, not in a "mod" modifier.
- 439 root files (vehicle .def and .inc, properties, set/pather.set, set/interaction_entity) no longer hold a (mod
  "as64_enhanced" ...) list or include values that only feed AS64+ keys. Each has a full copy at as64/resource/<same path> with
  the keys written plainly. AS64+ takes the copy; the original game 3.262 never reads the as64 folder.
- set/features.set (turns the vehicle drive model on) moved to as64/resource/set/features.set.
- How to edit from now on: a drive value in the as64 copy, at a place marked "as64-keys N". Everything else in the root file,
  then run from E:/RobZ Realism: node build/as64twin/as64twin.js --sync --write
- The deploy scripts stop with the alert AS64TWIN when a root file and its copy do not agree.
- Checked by computing, with the tool and a second script: 439 pairs, 0 faults, no value changed.

## Damaged and wreck models line up again, open tracks, ten card pictures (2026-12-22, not run in the game)

- Damaged and wreck models (owner: "Manually check and fix so that none of the x or xx models break things then. I know the IS1
  engine still has issues when the engine goes damaged."). Cause: the refit of 2026-12-10 fitted the meshes to the rest pose of
  the damaged file, but the game hangs them on the bones of the living vehicle. 401 models are back to the state before the
  refit (commit 3e0356337), 8 use the base game files, 90 keep the refit.
- IS-1: its damaged and wreck models were built from IS-2 1943 parts. It now has its own, from the base game IS-1.
- By hand after looking at pictures: Sd.Kfz. 251/10 gun no longer jumps when damaged; shield of the 251/16, 1w and Hungarian
  251 wrecks upright, with its hit volume; damaged np_pak40 uses the fitting PaK 40 parts.
- Tracks (owner: "Can you properly hole the tracks on the models based on the mesh?", then "Should be using the mesh as a
  reference to where the actual track wheels and stuff are"): a shot through a real gap in the running gear now hits the hull
  side behind it, or passes under the belly between the wheels. A shot at the track or a wheel hits the track, as before.
  - Solid: the drawn track, road wheels, rollers, sprocket, idler, bogies and arms, also what is drawn behind side shields. Open:
    the real gaps between them, about 23 % of the side outline (66 models measured). Small gaps and spokes stay solid.
  - Done on 263 of 264 tracked models. su76.mdl stays solid; no unit uses it. A first version of the same day, a plain ring, is replaced.
  - Churchill (owner: "I'm pretty sure there are rollers above behind the shield"): the model was looked at with the side panels
    taken off. It draws the big front and rear wheels, 11 small road wheels per side and their arms; all are solid. It draws no
    rollers along the top run, so there are none to make solid. In the middle the hull side stands just outside the track, so
    level shots there hit the side armour as before. Later the same day the skid rails of the top run were added, see the entry
    "Tracks: rollers and other parts set from real drawings".
  - One hit volume per side, because the game has one breakable track part per side: a hit on a roller counts as a track hit.
  - Ha-To: its right lower hull wall was read as 0.1 mm. It has its own body1 shape now and reads 12 mm. No armour value in a def
    was changed by the track work.
  - AI gunners aim at a point inside the track volume. In about 32 % of cases that point lies in a gap (computed on 66 models), so
    some AI shots meant for the track will hit the hull.
  - Small leftovers (10 models with one gap still closed, thin plates on US half-tracks): notes/robz-open-items.md N-853.
- Card pictures: pak43_ss, flak18a_ss and the eight Japanese rifle squads _42_2 to _42_5 showed the stub picture (1941-43 and
  1945 lists). They now use the picture of their sister card. Text line of support_weapon_platoon_hero(usa): missing space added.

## Rifle grenadiers hold and prefer their launcher (2026-12-22, not run in the game)

Owner's issue list: "rifle grenadiers spawning with sandbags in their hands", "rifle grenadier not prioritizing rifle grenade?".
- Wrong item in hand: 11 American grenadiers and usa_ranger_sniper. The AP clip added to rifle_garand on 2026-12-04 moved
  their item list by one, so in_hands pointed at the sandbags or the bandage. All 12 point at the launcher (the sniper at
  the M1903A4) again.
- Launcher in hand at the start, was the plain rifle: ger_volksgren_grenadier, ss_grenadier_rifle_grenadier3,
  jap/rifle_grenadier_he. All 15 checked by script against the kit macros in breed_kit.inc.
- set/target/ammo.set: the Japanese Type 99 and the British EM-3 HE rifle grenades had no line of their own and ranked as a
  hand grenade, below bullets, so these men went back to the rifle against men in the open. Both now stand right after the
  K98 rifle grenade in all 5 target groups that list it (16 lines).
- Not in the mod: under an attack order the engine keeps the gun in hand whenever it can hit. That part is an engine change
  for AS64 Enhanced, proposed to the as2 repo.

## AT rifle limit, L/48 gun names, bigger inventories, small HE against guns (2026-12-22, not run in the game)

- AT rifles on the ground have their own limit again (owner: "Split the at rifles out"). set/entitymanager.set: group
  guns4 (at_rifle) now stands before group guns, limit 15 -> 40 (later the same day 100). AT rifles also carry the tag rifle, so guns (25, removed
  at once) took all of them. The 5 rifle grenade rifles with the tag at_rifle move with them.
- Gun names (owner: "Fix the names then"): 75 mm StuK 40 and PaK 39 now say L/48, in 5 gun texts and 17 card texts. No number changed.
- Inventories (owner: "Increase the inventory sizes uniformally by class then to fix these issues"): soldiers 6 x 13; trucks,
  armoured cars, half-tracks and tanks at least 6 wide and 12 rows (50 size lines in 46 files). Checked by script: 20 vehicles and
  56 soldier types lost an item, now none. Not changed, nothing is lost there: jeeps and staff cars, guns, mortars, boats.
- Near bursts of small HE against guns (owner on the US 81 mm heavy bomb: "Adapt it if that puts it in line"): the gun breaks
  (red, never black) at 0.25 for the 105 mm class and 0.08 below it, was 0.5 for all. interaction_entity/cannon.inc robz_cf_held.

## Sparks and dust for bullets out of penetration (2026-12-22, not run in the game)

Owner 2026-12-22: "Build both" (asked: sparks and dust for bullets with no penetration left, and no more fires from
incendiary ones; the fires are done in AS64). N-845. Needs the next AS64; the original game plays as before.
- Past their penetration range (game 165 for rifles) bullets and AP shells still show their spark, dust or splinters on
  tanks, houses, wood, sand and ice. They wound nobody there on the next AS64.
- generic.inc: the hit effects are one define, robz_hit_fx; {on bullet_hit} calls it and is unchanged.
- New robz_bullet_spent.inc: the handlers {on "bullet_spent"} (generic, hay, tents, sandbags, cabbages) are in its as64
  copy only. The copy in the root holds none, so no unit gets an event more in the original game (255 a unit, N-793).

## Type 97 anti-tank rifle, explosive round: 0.05 mm of penetration (2026-12-22, not run in the game)

Owner 2026-12-22: "Fix the round" (asked: 0.05 mm too, as the bayonet). N-844.
- A direct hit keeps its own wound on the next AS64, beside the burst. It was at 0 mm, which pierces as little as 0.05 mm.
- The round bursts on the first thing it hits. It flew on through walls before.

## Type 99 bayonet: 0.05 mm of penetration (2026-12-22, not run in the game)

Owner 2026-12-22: "Yes" (asked: 0.05 mm for the bayonet). N-844.
- The next AS64 lets a round at 0 mm hurt nobody, and the stab was at 0 mm. It now has 0.05 mm, which pierces nothing.
- The stab stops at the first man it hits. It went on through him into the men behind.

## Timer groups: only like with like (2026-12-22, not run in the game)

Owner 2026-12-22: "All sp buys should be unlinked in groups from anything"; "Flame tanks should be grouped with only
themselves and all grouped"; "Only very similar vehicles or they have similar weapons should remain grouped together";
on the list of 25 groups with 12 close calls: "11 and 12 split do all of it"
BALANCE.md 0zzzzzzzzzB (table), N-843, job timergroups.
- Every hero card (SP) has a timer of its own; only Banzai waves and smoke barrages still take turns.
- Flame tanks of an army share one timer and nothing else is on it (Red Army: OT-34 and KV-8).
- 11 more units left a group of unlike units, such as the M7 Priest from the 60mm mortar and the BT-42 from the
  T-34/85.
- Unlock times and cooldowns are the same, but late units no longer open early after a cheaper buy of their group.

## Infantry on foot has no cooldown (2026-12-22, not run in the game)

Owner 2026-12-22: "All mp infantry on foot should have no cooldown. Halftracks should be tied to their halftrack
time."; "Do not change sp cooldowns"; "Para dropped squad cooldowns also are not to change"; "Officer cooldown also
does not change"; "Motorized squad should have the 2 minute cooldown and a 10-second wait between"; "Red army and
guards bazooka and piat should not go down"
BALANCE.md 0zzzzzzzzzA (table), N-842, job infcooldown.
- MP infantry on foot can be bought again at once in every year preset; first-buy times stay. Where a card has a
  first-buy time the cooldown is 1 s, because 0 would drop that time too.
- Squads with a half-track take its times: first buy 4:00 (USA, Red Army) or 3:00 (German armies), then 0:10.
- Motorized squads and the Motorcycle Bersaglieri: first buy 2:00, then 0:10.
- Unchanged: hero cards (SP), paradrops, officers, and the Red Army and Guards bazooka and PIAT teams (5:00).
- Paradrops have their own timer: buying airborne squads on foot no longer puts them back to 15:00. Owner, later the
  same day: "Own timer for paradrops".
- 179 of the 348 infantry cards in 1944-45 change.

## Bots buy the new units, and know every unit's card name (2026-12-22, not run in the game)

Owner 2026-12-22: "Add them for bots, make sure bots have all the updated names for eveything"
BALANCE.md 0zzzzzzzzZ (bots), N-841. Files: resource/script/multiplayer bot.data.lua, bot.lua, gun_ratings.lua; tests/bot_flags.lua.
- 28 of the 35 new 1944-45 cards are in the bots' buy lists. Not in: the six guns and the Buzoganyveto hero card.
- 7 names that no longer matched a 1944-45 card corrected: Tetrarch and Valentine (Commonwealth), IS-2 and ISU-122 (both Soviet
  armies), the axis minors' flag runner.
- 1941, 1942, 1943 and 1945: 64 units now also know their card name of the other years, so bots there buy that year's
  riflemen, assault troops and tanks. A unit that is not sold in the preset drops out of the list for the match.

## 33 more units in the 1944-45 preset (2026-12-22, not run in the game)

Owner 2026-12-22: "Add the 33 except those that are hero card only currently like the lvt. Also add the m17 to red army. Make sure the weapons and models were updated to the new stnadards"
BALANCE.md 0zzzzzzzzZ (all prices), N-841, job units4445.
- USA: M4A1, M4A2 and M4A1(76)W Sherman. Commonwealth: 40mm Bofors (also towed), 75mm pack howitzer, Sherman II,
  Sherman V, M3 Lee.
- Red Army: 61-K AA gun (also towed), BT-7, SU-57, M17, M4A2, M4A2(76)W, Valentine, T-34-85 1943, KV-1s, M10. Soviet
  Guards: SU-57, Churchill IV, T-34-85 1943.
- Germany: Panzer IV J, Panther A, StuG IV, Flammpanzer 38. Elite Germany: StuG IV, Panther A.
- Axis minors: Hungarian Panzer IV H and Hetzer, and the Buzoganyveto as a hero card for 2 SP; Finnish PaK 40, T-34/85 and StuG III G.
- Left out: the LVT(A)-4, which is on a hero card only.
- The 1944 preset gets the same cards (those tagged 44) and the 1945 preset 20 of them, because the lists are shared.
- Brought up to the current standards: M4A1(76)W (M62 APC rounds), T-34-85 1943 (loaded round), Finnish T-34/85 (fuel,
  sight, diesel smoke), Churchill IV (breech box at the breech, was at the middle of the tank; it also counts for the
  Commonwealth), Buzoganyveto rocket (real speed, a high arc, wide spread
  past 80 m, a smaller blast on a miss). Owner, later the same day: "Buzogany should needs more spread at long range and should be 2 sp":
  spread radius 9 m at 80 m and 16 m at 110 m (was 6.5 and 10), still 2 m at 40 m; 2 SP (was 1).
- Panther A costs 30 CP like the Panther G (was 20), also on the SS card and in 1943.
- New macro unit_vehicle_members_info_sided (units/_macros.inc).

## A tank with a broken (red) hull: the crew gets out and the guns stop (2026-12-22, not run in the game)

Owner 2026-12-22: "Do both, but we need better handling for no valid door". BALANCE.md 0zzzzzzzzY, N-840, job hullbail.
- Was: {on break} of the hull called "emit_crew", a handler that does not exist (since the import), so after a crash,
  a ram, or a small blast on an open top the hull turned red, the vehicle stopped, and the crew stayed inside and
  could still fire. After a shell pierce the crew was sent out, but only three times (2, 4 and 6 s): with every door
  blocked for those moments it stayed for good.
- Now every broken hull works the same: guns off at once, everybody out from 2 s on, tried again every half second
  for as long as somebody is aboard. A man whose doors are all blocked waits inside, cannot fire, and gets out as
  soon as a door clears. AS64 with the matching fix puts him on free ground beside the hull.
- Whoever gets into a red vehicle is sent out again. Mending the hull ends it: guns back, selectable again.
- crew_bail_timer no longer makes a vehicle with a broken hull selectable 20 s after a bail, and the popup "Abandoned:
  Can Be Recrewed" no longer shows on one.
- This holds for every vehicle with the tank scripts: half-tracks and armoured cars too, passengers included, and
  the tracked B-4 and Br-5 howitzers. The Goliath has no crew and is left out.
- A gun or launcher that is broken itself stays off after the hull is mended.
- The unused handler {on "rand_burn"} is commented out, so no unit gets more script events (limit 255, N-793).

## AS64 Dig in list (2026-12-18, not run in the game)

Owner 2026-12-18: "Robz sand bag wall should be highest by default in its mod files". New
as64/resource/set/as64/dig_in.set, read by AS64's Spread order when the player has Dig in on: sandbag wall first
(barricade, 30 s), then the scrape (its time is not in the data, so it is never passed over as too long), then the
one-man foxhole (hedgehog, 120 s), off until the player switches it on. Nothing else changes.

## AS64+ drive model switched on by RobZ itself (2026-12-18, not run in the game)

Owner 2026-12-18: realistic driving is off by default in AS64+ unless a mod setting file turns it on. AS64+ now ships
{vehicleDriveModel 0}; RobZ turns it on in its own resource/set/features.set ({vehicleDriveModel 1}). Nothing else
changes for RobZ: its vehicles drive as before, and the lobby switch Realistic vehicle driving still applies.

## Rocket launchers: hits add up to a break, "Launcher damaged", crate launchers out (2026-12-17, not run in the game)

Owner 2026-12-17: "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of total damage
needed to shift. It should also say launcher damaged. It also needs to give the right damaged components. Things that
do not have rials or tubes like the stuka should never suffer this since each ammo is cased." ("shift" read as
"break".) BALANCE.md 0zzzzzzzzX, N-838, notes/robz-rocket-launchers.md section 7.
- Was: any bullet or fragment hit, and any blast over 0.0002, on a launcher tube broke the launcher at once. Now each
  hit adds points to a tally per launcher (24 points break it): rifle or MG ball 2, AP 3, heavy MG 6, AT rifle 8,
  20-47 mm shell 12, blast layers 1 to 12 by energy. A shell of 50 mm class and up, a HEAT or rocket round of the
  same class, or a blast over 2 still breaks it at once. No chance: the tally is fixed. It clears on repair. The
  launcher's own rockets leaving the rails never count.
- The engine also broke a thin tube by itself when a round pierced it (armour break); that break is now mended at
  once so the tally decides (robz_rocket_launchers.inc {on break}).
- The break message is the new key component/launcher_broken, "Launcher damaged" (was "Main gun damaged").
- Only the launcher part and its own weapon place are switched off (was gun, gun2 and gun3 on every launcher).
- Out of the rule (def tag robz_rl_cased, was robz_rl_on): Sd.Kfz. 251/1 Stuka zu Fuss, the 251/1 Wurfrahmen
  (btr and car), the 28/32 cm Nebelwerfer 41 and the sWG 41: their Wurfkoerper fire from their own packing crates.
  These no longer break or cook off from this file.
- New alerts robz_rl_round_unknown and robz_rl_mend_failed; robz_rl_no_component can now show.
- Review fixes (same day): the mend now undoes only the engine's own armour break of the launcher part (marked in
  {on break_armor}, tag rl_eng, with the engine's "pierce" or "blast" sender); breaks by other rules (AT rifle, near
  burst, near miss, red-to-black, crash rows) stand again and their messages are true. {on break} and {on repair} of
  both blocks are overload: a mend runs no lower handler (robz_elev_jam, gun_brake untouched), every other break and
  repair runs them as before. A near-miss mend (nm_mend) no longer clears the tally. The crate launchers
  (robz_rl_cased) get the same mend, so a tube hit never breaks them. AT rifle HE rounds (ptr20) count 8 points
  (were 2 with an alert). Header: the btr 251/1 Wurfrahmen has place gun only. A muzzle_maximum gun firing within
  4 m adds blast points: documented, no clean test.

## Obstacle and wreck contact changes withdrawn (2026-12-17)

Owner 2026-12-17: "you werent supposed to remove the damage groups in robz, just make it less likely to
accidentily path into something and cause damage". Commits 00a638418 and 61ef2e665 (speed gates on wreck strikers,
boarded-crew contacts, debris and landslip rocks) are reverted; every crash, contact and damage rule is as before.
Avoidance is done in the engine instead (drive routes keep clear of wrecks and solid obstacles, slow approach).

## Cook-off rows regenerated, Flakvierling weight, gun crash classes, BS-3 unlinker note (2026-12-17, not run in the game)

Owner 2026-12-17: "Fix all of these" (data findings review, second pass). BALANCE.md 0zzzzzzzzW, N-834 to N-837.
- Cook-off: six propellant band rows still held old def masses (3RO 2750 -> 5610 kg, BM-8-24 9800 -> 5800, BM-31
  truck 8000 -> 4480, Sd.Kfz. 250/7, /9, /10 8200 -> 5700). build/loadgate/loadgate_gen.js runs on the owner's
  machine after all: --apply rewrote robz_cookoff_gen.inc (those six rows, plus a 0.01 kg rounding on robz_pm_ke_nu)
  and --check passes.
- 2 cm Flakvierling 38 (cannon/flak38/flak38.def, no wheel parts): {mass} 2207 -> 1351, the in-action weight from the
  same source (lonesentry.com: 2979 lb, mobile version; the figure 2cm_flakvierling38_fix has). The wheeled
  2cm_flakvierling38 keeps its travelling weight 2207.
- Gun crash and wear classes (props robz_gun_gN by the def mass; g1 150-600 kg, g2 0.6-2 t, g3 2-8 t): 2cm_flak38
  and flak38_wheeled g1 -> g2 (748 kg), pak47 g1 -> g2 (800), mk10 g2 -> g1 (499), 2cm_flakvierling38 g2 -> g3
  (2207). Kept: flak38 g2 (1351), t90_75m g2 (2000 kg is the top edge of g2, as m43 at 600 kg is g1).
- BS-3 tow unlinker, no data change: it sits in (mod not "as64_enhanced" ...), and a data list cannot see the lobby
  switch "Realistic vehicle driving". With AS64+ loaded and the switch off, the unlinker stays off: a light tractor
  keeps the BS-3 hooked and only the engine's tow slowdown (AS64+ TowSpeedShare) holds it back, not the drive model.
  Classic and vanilla keep the unlinker. notes/robz-drive-model-2026-12-16.md.
- Not done here: the sub-mod "robz shrapnel canister" holds 49 stale whole copies (t90_75m among them); its
  build/gen_copies.js is not rerun: the owner said to leave the sub-mod alone (N-837).

## Drive model: shallow water route share (2026-12-17, not run in the game)

Owner 2026-12-17: "Fix all of these" (data findings review). With the drive model on, the AI's route search still
priced shallow water by the game's Terrain row (0.5 for tanks, 0.33 for trucks) while the model drives there at 0.25
to 0.4 of the top. Each of the 7 vehicle profiles in set/pather.set now has {DriveTerrain "shallow_water" x}, the
share of its main drive class as for "ground": tracked 0.4, half-track 0.35, wheeled 0.3, moto 0.25. Classic and the
switch off keep the Terrain rows. BALANCE.md 0zzzzzzzzW, N-831.

## Crash table by body for three vehicles the new weights moved (2026-12-17, not run in the game)

Owner 2026-12-17: "Fix all of these" (data findings review). The crash rule picks a struck car's table by its
weight (truck from 2.5 t, closed car from 1.5 t). With the real weights, the GAZ-AAA AA truck (2.48 t) took the
closed car table and the Kfz 15 (2.7 t) and Dodge WC-55 (3.2 t) the truck table. A def tag now names the table first
(robz_crash_as_truck, _closed, _open): the three keep the table they had. Opel Blitz and Bedford trucks now reach the
truck table by their real weight. BALANCE.md 0zzzzzzzzW, N-830.

## Cook-off propellant bands follow the new masses (2026-12-17, not run in the game)

Owner 2026-12-17: "Fix all of these" (data findings review). 48 rows of robz_prop_band_gen (robz_cookoff_gen.inc)
still held the def masses of before 2026-12-16: 33 lighter defs always read pb_under and raised the console alert
robz_prop_mass_under_empty, 14 heavier defs always read the top band, and the M4 mortar carrier would have joined
them. Every edge of those rows moved by the mass change, as build/loadgate/loadgate_gen.js computes it (that tool
needs the AS64 tools and the game install, so it did not run here; its --check must pass on the owner's machine).
[2026-12-17 second pass: the generator does run on the owner's machine; its --apply found six more rows, and
--check passes. Entry above.]
BALANCE.md 0zzzzzzzzW, N-829.

## Masses: Kuebelwagen, M4 mortar carrier, Maultier, 3-inch M5 (2026-12-17, not run in the game)

Owner 2026-12-17: "Fix all of these" (data findings review). Both modes: Kuebelwagen 630 -> 730 kg (as the two
Kuebelwagen MG defs), M4 81 mm mortar carrier 7000 -> 7870 kg (its own combat weight; the Enhanced DriveMass 8070 was
the M2's), Opel Maultier 3200 -> 3930 kg (the half-track's empty weight, not the Blitz's), 3-inch Gun M5 (m5) 2210 ->
2654 kg (travelling weight, as np_m5cannon). Sd.Kfz. 8 (the 8.8 cm Flak 18 Sfl., 20 t) and QF 17-pounder (2.1 t)
checked and kept, sources added. BALANCE.md 0zzzzzzzzW, N-828.

## Less stutter in matches with bots (2026-12-16)

Each bot reads flag ownership once per simulation step and reuses the results when choosing targets and
reinforcements. Spawn orders and delayed orders still check current ownership. This reduced the time spent
on simulation in five-bot Battle Zones matches on Cirenaica, especially under Windows 8 compatibility mode.

## Off-road rolling resistance raised for loaded vehicles (2026-12-16, not run in the game)

Owner 2026-12-16: "Offroad and slope resistance don't feel like they matter enough for overloaded towing, especially
once moving. Is it realistic?" The Enhanced Drive rows in set/pather.set (all 7 profiles) gave wheeled vehicles and
half-tracks about half the rolling resistance that tyres measure on fields and in swamp. Raised as far as each class
still holds its off-road speed share when alone, so unloaded tops stay as brief 6 set them: ground tracked 1.6 -> 1.9,
half-track 1.8 -> 2.2, wheeled and moto 2.5 -> 3.2; swamp half-track 5 -> 6, wheeled and moto 7 -> 10 (tracked swamp
stays 4). Grip and speed shares unchanged. Effect (unit test vehicles): Kuebelwagen + 3.65 t gun on a field 28 -> 23
km/h; Opel Blitz + 3.65 t gun in swamp 11 km/h -> stuck. AS64 branch vehicle-drive-model: the tow no longer adds
drivetrain inertia, and a loaded driver changes up at any gain.

## Borrowed gearboxes geared to the vehicle's top speed (2026-12-16, not run in the game)

Owner 2026-12-16: "Fix all of these" (edge case review finding 6; checked against real ratios). Nine Enhanced
{DriveGears} lists used a truck's or a generic gearbox with the truck's own top speed, so the top gear sat 1.8 to
3.7 times above the vehicle's top speed and the vehicle pulled like a truck geared for that speed (weak starts and
climbs). These vehicles drive the box through their own final drive or track drive, so the same box now has its top
gear at the vehicle's top speed (the gear steps are unchanged; they match the Classic {Gears}): Matilda I (Fordson
box), Opel Maultier and the Panzerwerfer 42 on it (Opel Blitz box on Panzer I track assemblies), SU-76M, its guards
version and the ZSU-37 (ZIS-5 type box through side drives), SOMUA MCG half-track, K50 tractor and LVT-4. Vehicles
whose own gearbox has a governed top gear above the top speed (StuIG 33B, Pz III E and F, KV-2 and others) keep it.

## SOMUA half-track drives as a half-track (2026-12-16, not run in the game)

Owner 2026-12-16: "Fix all of these" (edge case review finding 5). The ZgKw S 303(f) (SOMUA MCG) took the
"wheeled" drive class from properties/car.ext, so in Enhanced it braked, gripped and slowed off-road like a truck.
It now has {DriveClass "halftrack"} and the half-track brake fallback, {DriveBrakeTime 1.39} (0.42 g; was 1.17 at
0.5 g). Its gearbox stays (the real vehicle had a truck gearbox). Classic is unchanged.

## Drive model off-road route preference the right way round (2026-12-16, not run in the game)

Found in the edge case review: the {DriveTerrain "ground" x} rows held the route costs 0.54 / 0.67 / 0.82, but
AS64+ reads the value as a speed share and works out the cost 1/share - 1 itself, as for a Terrain row. In Enhanced
with the drive model on, tanks treated open ground as the slowest and trucks as the fastest, so wheeled vehicles
left roads more than tanks. The rows now hold the shares 0.65 (tracked profiles) / 0.6 (half-track) / 0.55
(wheeled), the costs the owner approved in brief 6. N-824.

## Drive model keys behind the lobby switch (2026-12-16, not run in the game)

Owner 2026-12-16: "make the adaptations of the existing keys and the use of the new keys into a toggle in lobby like
reverse has". AS64+ now has a "Realistic vehicle driving" advanced lobby setting (on by default, always on in
ranked). So that a match with it off drives with the game's own keys, the Enhanced lists no longer change them:
{Gears} is now {DriveGears} (222 defs) and {BrakeTime} is {DriveBrakeTime} (425 lists), and the 7 vehicle pather
profiles keep "ground" 0.75 in every mode, with the Enhanced off-road value in a {DriveTerrain} row. AS64+ reads the
new keys only while the drive model drives the match.
[Corrected 2026-12-17, data findings review: a match with the switch off is not exactly as before. The vehicle and gun
masses changed in every mode ({mass}, entries below), and in Enhanced a vehicle that gives the drive keys still slows
by what it tows (AS64+ TowSpeedShare). The {DriveTerrain} value is a speed share, not a cost: 0.65 / 0.6 / 0.55 for
the tracked / half-track / wheeled profiles (the costs 0.54 / 0.67 / 0.82 first written here were fixed the same day),
and AS64+ takes the route cost 1 / share - 1 itself.]

## Towed guns at their real weight; AS 42 empty (2026-12-16, not run in the game)

Owner 2026-12-16: "Do towed guns, approximate unknown weights after looking harder". 101 towed gun defs now weigh what the real gun weighed on the move, in every mode (they had
template figures such as 1500 kg for a Pak 43 or 1428 kg for an M114). In AS64+ Enhanced the tractor now pulls the
real load. The AS 42 Sahariana weighs empty, 4 t (was 6 t). BALANCE.md 0zzzzzzzzV, N-827 (closes N-825).

## Drive model: full horsepower, empty truck weights, BS-3 tow limit (2026-12-16, not run in the game)

Owner 2026-12-16: "Horsepower should be full, but top speed stays the same restricted", "Fix the not done" and "You
can remove the heavy tow script unlinker since this effectively supplements it". In AS64+ Enhanced every vehicle's
Power is now its real horsepower (was 2/3 of it); top speeds stay 2/3 of real, so vehicles pick up speed and climb
better than before. The Rikuo Type 97 gets 24 hp. The Opel Blitz (9 defs) and Bedford QL (4 defs) weigh empty,
3200 and 3277 kg, in every mode (they had near laden weights). The BS-3's unlinker for light tractors is skipped in
Enhanced, where the drive model limits towing by weight; Classic and vanilla keep it. BALANCE.md 0zzzzzzzzU, N-826.

## Vehicle drive model, AS64 Enhanced only (2026-12-16, not run in the game)

Owner brief 3: "build the realistic vehicle drive model (AS64 engine, Enhanced only) and wire RobZ to it". AS64
branch vehicle-drive-model (not merged) gives the engine; RobZ gives the data, all inside (mod "as64_enhanced" ...),
which the game exe, AS64 Classic and a Classic copy of RobZ skip. Note: notes/robz-drive-model-2026-12-16.md.
BALANCE.md 0zzzzzzzzT, open items N-817 to N-821.

- 471 vehicle defs (433 Locomotion lines or include lines): Power (real hp x 2/3; Goliath x 1), DriveMass (real t),
  RollingResistance (tracked and half-tracks: the 2026-12-04 StopTime as rolling drag), the whole historical gearbox
  (up to 10 gears), DriveClass for half-tracks, bikes and a wheeled carrier. RearGears unchanged.
- properties/tank_unarmed.ext, car.ext, armoredcar.ext: DriveClass in the "locomotion" macro.
- set/pather.set: rolling, grip and speed share per drive class on ground, shallow water and swamp; off-road route
  cost per profile (Enhanced only).
- In Enhanced: firm brake on key release, 0.5 s roll then brake when the driver or drive is lost, one gear at a time
  on hills with a hold speed set by power and grip, a pull dip per gear change, AI and orders slow for curves.
- Brief 4 (owner answers): BrakeTime in the Enhanced list of 455 defs by the rule 0.35 g tracked, 0.42 g half-track,
  0.5 g wheeled and moto (no sourced brake figures exist; Classic keeps its BrakeTime). Entity {mass} = the real
  weight on 90 defs, in BOTH modes on purpose (Opel Blitz 2000 -> 5800 kg, Ho-Ri 71700 -> 40000 ...): collisions,
  pushing and crushing change in Classic too. DriveMass dropped where it now equals {mass}. A raw scripted move that
  needs a pivot now replans after braking (engine). Passengers' mass: not now (N-822).
- Brief 6 (owner answer 1 to plan 5, off-road "YES to the proposal"): set/pather.set Drive ground rows in all 7
  profiles: tracked 1.6 / 1.0 / 0.65 (was 2.0 / 1.0 / 0.55), half-track 1.8 / 0.9 / 0.6 (was 2.4 / 0.9 / 0.5), wheeled
  and moto 2.5 / 0.8 / 0.55 (was 3.3 / 0.8 / 0.45 and 3.0 / 0.8 / 0.45); swamp and shallow water unchanged. The
  Enhanced off-road route cost is now 1/share - 1 of the profile's main class (0.54 / 0.67 / 0.82; it was the share
  itself, 0.55 / 0.5 / 0.45, which the game reads as a cost). Gun {mass}: not now (owner answer 2). Engine side (AS64
  branch vehicle-drive-model, brief 6): no stop for an order along the heading, arcs instead of pivots up to 120 deg,
  towed guns unbraked, air drag, jerk limits. Undo copy: backups/drive-model-brief6-2026-12-16. N-824, N-825.

## Vanilla start crash "invalid ability" fixed (2026-12-13, not run in the game)

Steam report on 1.31.4, vanilla 3.262.1 without AS64: the game ends about 10 s into every start with the mod
active ("APP_ERROR: invalid ability", vehicle.inc {able "exploded" 1} in robz_nx_burnout); turning the mod on from
the Mods menu after a start without mods works. Vanilla's {able} action only looks an ability name up, while
{if able} registers it, and interactions are read before the entity definitions. The burn-out code (2026-12-04)
made that {able "exploded" 1} the first "exploded" the game reads (the earlier ones are inside defines). It is now
{if not able "exploded" {able "exploded" 1}}: the same effect, and the test registers the name first. Every other
ability name is first read in an {if able}. AS64 registers names in both, so it never crashed there.
Game copy: vehicle.inc to merge into gamelogic.pak.

## Flame tanks fixed: OT-34, OT-34-85, M4A3 Zippo; version 1.31.4 (2026-12-13, not run in the game)

Owner 2026-12-13: "fix ot t34s not able to use their flamethrowers. Update version is bottem left to 1.31.4".
OT-34 and Zippo: inventory box 6 x 12, so the flamer fuel (tank_balloon) fits again. OT-34-85: its fire script
listens to place mgun1. Menu version line 1.31.4. BALANCE.md 0zzzzzzzzS, open item N-816.

## Reverse at the full real speed (2026-12-12, not run in the game)

Owner 2026-12-12: "amend all entity reverse speeds to their full realistic value and to handle the issues found
here just now". Open items N-808 to N-812. BALANCE.md 0zzzzzzzzR; rule, capped list and acceleration:
notes/robz-gearboxes-and-slopes.md section 9. Records: E:\arsenal-tmp\reverse-full\ (REPORT.md).

- RearGears on 471 vehicle defs: every share x 1.5, so reverse = the real reverse speed (forward MaxSpeed stays
  2/3 of real). 445 lines in 445 files: 440 written by tools/speedset loco-write, 5 moto.inc include lines
  (hd, type97, m72, r12_34, r12_body.inc) by hand. Each line keeps its tag, the real km/h and the old value.
- 18 defs with "reverse = forward" boxes (rear driver: AB 41, Csaba, Panhard, AS 42, Daimler Mk II, Sd.Kfz. 234
  family, Sd.Kfz. 232, TACAM R-2) keep RearGears as the mirror of their forward Gears: reverse top = forward top
  at the game scale. The x 1.5 list with a cap written first was taken back at review the same day.
- GearSwitchDelay off (owner 2026-12-12: "gear switch delay can go"): the line is a comment now in
  properties/tank_unarmed.ext:576 (macro "locomotion", was 2.0 s; read by every def that includes the base game
  tank.ext, so tanks and other tracked vehicles) and properties/spawner.ext:116 (macro "locomotion_v2", was 1.5 s).
  Engine default 0: no wait at standstill after a reversal. Cars and armoured cars never had it. Open item N-813.
- skink (no comment before) set from its M4A1 chassis family. Left: towed guns and trailers (class file),
  karlthor (no figure, N-810), Goliath (already 1:1), spawners.
- loco-check: 465 ok in the default and the mp view. No StartTime, StopTime, Gears, MaxSpeed or MaxSlope change.
  Not packed; the game copy still has the old reverse.
- Sourced reverse figures applied (owner 2026-12-12: "Manuals and IL-2"; notes/robz-reverse-sources.md section 4,
  sources of rank 1 to 4, applied rows marked there): 15 families, 151 defs, 138 RearGears lines by
  speedset loco-write (no hand edit).
  Game reverse km/h of the sample def, before -> after:
  - Panzer IV family (ssg76, 29 defs) and Panzer III / StuG III (ssg77, 18): 4.4 -> 5.5, IL-2 sheets.
  - IS, ISU, KV-1S, KV-85, SU-152 (kv_4x2, 22): 5.4 8.0 -> 4.1 14.4, IS manual 1944 (high gear doubted as usable).
  - T-34 5-speed (t34_5sp, 12): 6.5 -> 7.5; T-34 4-speed (t34_4sp, 12): 7.7 -> 7.8; T-34-85 manual 1949.
  - Panther family (ak7200, 10): 3.4 -> 3.4 (share 0.112 -> 0.111), IL-2 sheet.
  - Opel Blitz family (opel_blitz, 10): 5.3 -> 5.4 on sdkfz4, 11.3 -> 11.5 on blitz3_6, Opel table (OCR).
  - Churchill (mb_h4_churchill, 9): 2.1 -> 1.0 on black_prince, IL-2 sheet.
  - Tiger II family (olvar_tiger2, 8): top 6.4 -> 9.1 on jagdtiger, IL-2 Tiger I sheet shares.
  - M3 / M5 half-tracks (m5ht_ihc, 7): 12.1 -> 15.5, TM 9-707.
  - Sd.Kfz. 250 (variorex_250, 7): top 14.0 -> 15.2, IL-2 Sd.Kfz. 10/5 sheet.
  - Kuebelwagen (vw_typ82, 3): 15.1 -> 9.0, TM E9-803; Schwimmwagen (vw_typ166, 1): 12.0 -> 9.7.
  - M8 / M20 (m8_m20, 2): 15.2 -> 12.8, TM 9-1743; M18 (torqmatic_900t, 1): 21.7 -> 32, TM 9-755.
  - loco-check 151 ok in the default and the mp view. Still waiting: ab41, panhard_rom, np_sdkfz231, ba11 (owner),
    AS 42, Turan, Goliath and the War Thunder only families (open item N-815). Records: E:\arsenal-tmp\reverse-apply\.

## Small unit icons for every card (2026-12-12, not seen in the game)

Owner 2026-12-12: "build and launch a script to copy the unit icons make them the proper size of unit icon small
and move them into the correct location... many units are missing this". Open item N-807.

- New script `build/smallicons/smallicons.js` (run from the repo root; preview by default, `--write` to write,
  `--list <file>` for the pak merge list). It only adds files, it never overwrites.
- interface/scene/unit_icon_small: 2800 new files for 1450 card names (1803 scaled TGA frames, 997 .ebm frame
  lists). Before, 391 of 1841 card names had a small picture; the after-battle list of units bought showed the
  stub for the rest.
- Game copy: merged into interface.pak by pakpatch.

## Calliope: rockets ranked above the 75 mm rounds again; Toldi I target selectors (2026-12-11, loaded, not watched)

Owner 2026-12-11: "pu the calliope rockets back on top of targeting of its main gun". Open items N-805, N-806.

- set/target/ammo.set: the three {"calliope" {disable}} rows and the three second class blocks added on
  2026-11-29 are removed. Nothing else changed.
- Toldi I (owner: "toldi should be moved then"): toldi1.def selector "tank_bullet", toldi1_rocket.def
  "cannon_rocket"; both named "tank_aa", which no file defines (N-806).
- Merged into gamelogic.pak and entity.pak. Bot match loaded with no crash; behaviour not watched.

## Skink AA added (2026-12-11, loaded in a bot match, not seen by eye)

Owner 2026-12-11: "Integrate the skink from the two downloaded files. It should have all the information except
CP and score. [...] Note that it's based on 1.30 so you are using it only for references". Open items N-800 to N-803.

- New entity `skink` with wreck `skink_x` and `skink_xx` (entity/-vehicle/tank_medium), gun `20mm_polsten_x4`
  (set/stuff/gun), muzzle props `muzzle_skink` (set/interaction_entity/skink_muzzle.inc, included from
  entity.set), two fx defs, structure picture, card icons.
- Card `skink_hero` on the British list, years 44 and 45 (set/multiplayer/units/eng/vehicles_43-44.set and
  vehicles_45.set). Texts: six localization part files (name, card text, gun text, entity text, special line).
- The pack was made for 1.30.10. Only its binary files were copied. The def, gun, card and texts are written in
  the 1.31 form by `build/skink/skink_add.js` (run: node build/skink/skink_add.js <pack 1> <pack 2> <mod>).
- Generated with it: load gate tags (robz_cookoff_gen.inc, notes/robz-vehicle-load-gates.md; the Wanze and
  Brixia defs got a comment-only resync), wear pool tags (safetygen).
- Game copy: merged into entity.pak, interface.pak, gamelogic.pak by pakpatch; localization files copied stripped.
- Test: 8-bot match on 4v4_castle with a British bot, 90 s: no crash, no Skink error in game.log.
- Later the same day (owner answers, N-803, N-804): 20 mm load 960 AP + 960 HE (estimate, was 1200 + 1200);
  card and entity text get the pack's history after the generated lines; the 43-44 British hero cards
  skink_hero and cromwell_mk_vi_hero bring a regular commander (tankman2, was vet_tankman2). Merged into
  entity.pak and gamelogic.pak, localization copied; bot match run again, no crash.

## Minimaps: 50 pale sand pictures back to the imported ones (2026-12-11, not seen in game)

Owner 2026-12-11: "Did the sand undo take place? Some maps in the spawn. Selector still all look like sand now".

- The map.net undo was in place. The sand look was in the minimap pictures redrawn on 2026-12-04: 50 maps came
  out in one pale sand colour (winter maps too).
- Restored: minimap.dds of those 50 maps to the imported pictures (commit before 8c8750af5). Game copy: merged
  into map.pak by pakpatch.
- The four a_frontlines maps with no imported minimap.dds (the_hill_138, dead_hils, durst, 5v5_factory) got a
  minimap.dds made from their old pictures. Lobby previews checked: no fault (N-799).

## Goliath crash: second shape lines on four component boxes taken out (2026-12-11, run in game)

- Run in the game 2026-12-11: two bot matches, all 9 armies, 4 minutes each, no crash (open items N-796).

Owner 2026-12-11: "no still getting crash petrol, you were wrong". Open items N-794, N-795.
- Third crash on joining a lobby: access violation as the Goliath (sdkfz303) finished loading. The four
  {Box 6 6 6} lines of 2026-12-11 (smaller component boxes) are taken out; the boxes are 0.5 m cubes again.
  Cause not proven (no symbols for the engine build in the game). The fuel tag was checked and is not it.
- Game copy: sdkfz303.def merged into entity.pak by pakpatch.

## M15 Contraereo crash fix: too many script events (2026-12-11, not run)

Owner 2026-12-11: "new crash". Open items N-792, N-793.
- Crash on joining a lobby: the M15 Contraereo reacted to 257 script events, the engine allows 255 per unit.
  Its smoke box launcher (a low-confidence fit for this variant) is taken off: 247. BALANCE: the unit has no smoke now.
- New check build/evcount/evcount.js counts the events per unit like the engine does; no unit is over the limit,
  Panzer II F and L are at 253.
- Game copy: robz_smoke_launchers.inc merged into gamelogic.pak by pakpatch.

## Comet crash fix, version 1.31.3, changed files merged into the game paks (2026-12-11, not run)

Owner 2026-12-11: "fix the latest crash for the 1.31 then update the files in game instead of complete redeploy"
and "Itterate version to 1.31.3". Open items N-789 to N-791.
- Crash on joining a lobby ("End of SDL file expected", cometa34.mdl): three leftover lines after the new
  plate_mantlet volume closed the file one brace early. Removed; no other entity file has the fault.
- Version 1.31.3 in mod.info and the menu version line.
- Game copy: cometa34.mdl into entity.pak and 23 soldier, squad and gun files that the last deploy missed into
  gamelogic.pak, by build/deploy/pakpatch.js; mod.info and the menu line copied loose. No full deploy.
- FileId "610304528" (the Workshop item of base RobZ) removed from mod.info, loose tree and game copy (N-791).

## Barrel fix: x/xx break animations and wreck bounds after xrefit (2026-12-11, not run)

Owner 2026-12-11: "barrel on this one" (pak40 review cell, barrel upright beside the shield; Tiger wreck invisible).
Open items N-783 to N-787. Backups: backups/barrel-upright-2026-12-11/ (same relative paths).
- 93 .anm files in 66 x/xx models: the mesh frames of the break animations still held the vertices from before
  xrefit (2026-12-10), so parts jumped back to the old frame when broken (pak40_x gun barrel upright). Re-based
  like the mesh. pak40_x gun_b frame 0 now equals gun.ply.
- 31 .ply files: BNDS bounds of about 1e34 from a stray vertex (xrefit rebake) made the game drop the model
  ("invalid bounding box"; pz6e_xx Tiger wreck invisible). Now the box of the real vertices; vertices unchanged.
- 89 x/xx .mdl files got a dated comment "2026-12-11 barrel fix" naming what was fixed in them.
- Left as they are (cause unclear): chi-he_xx gun_r, bedford_eng_xx and is3_x engine, kv1_40 xx engine fit,
  kv2_x and kv-85_x left track. entity.pak not repacked yet.

## Resita 75 mm AP: just above the PaK 40, 829 m/s (2026-12-11, not run)

Owner 2026-12-11: "Its not as long at the /70 so shouldnt have its performance no?"
and "yes" to lowering the Resita AP to the 1943 trial floor. BALANCE 0zzzzzzzzN.
Open item N-747 (closes N-746). Backups: backups/resita-2026-12-11/ (same relative paths).
- 75mm_dt and 75mm_dt_elite AP: 175/160/142/126/112 -> 153/139/123/110/97 (PaK 40 curve x 1.04511), apcbc speed
  1030 -> 829 m/s (De Marre from the PaK 40), gravity 2.53697 -> 1.64342 (45 degree range kept). APCR, HE speed,
  ranges, reload and blast unchanged.
- Desc text of both: "Penetration AP - 153 - 97 mm" (was "116 mm").
- Checks: twins.js table-short pass 0; rangescale check ok for both; pricecalc 0 cards moved (Resita cards are
  priced by hand); check.js --fast 33 findings, as before.

## Version 1.31.2 in mod.info and the menu version line (2026-12-11, not run)

Owner 2026-12-11: "Update mod.info and text in bottom left to 1.31.2".

- mod.info Name: "Robz Realism mod 1.31.1" -> "Robz Realism mod 1.31.2".
- localization/dlg_frontend/mod/_root.inc version_string: "1.30.10" -> "1.31.2" (menu line, bottom left).
- Folder name and pak names unchanged. Backups: backups/version-1.31.2-2026-12-11/. No balance change.

## Similar-named guns: veteran tables and ranges, towed reload rule, weapon names (2026-12-11, not run)

Owner 2026-12-11: "double check that guns with very similar localized named guns have different values ...
Fix them both to the latest values then report the rest", then "yes fix the guns", "Towed vs in cannons get
different reloads, add that to rules", "Fix the names with the guns issues as well". BALANCE 0zzzzzzzzJ.
Open items N-740 to N-746. Backups: backups/similar-guns-2026-12-11/ (same relative paths).
- Type 5 75 mm and Type 5 w/helper tray: same gun values; the in-game difference is the first round loaded
  (round-by-year rule). Not changed.
- 6 veteran gun files: 75mm_kwk40_vet and 75mm_pak40_vet AP table to 210 m, 50mm_pak38_vet to 200 m (the base
  table cut 5 m inside the veteran range); 90mm_m90_53_vet HE range 250 -> 230; 88mm_kwk43_vet and
  88mm_pak43_vet HEAT {range 240 230} -> {range 240 240}. 90/53 base gravity left (owner call).
- Rule added: towed and vehicle-mounted copies of a gun keep their own reload times (ML-20 20 s vs 23 s,
  76 mm Mk.IV copies, the faster _at towed copies). No reload value changed.
- Weapon names (English desc): 152mm_m10t "152-mm M-10T", 20mm_s18_100 "20mm Solothurn S-18/100" with range
  130 m and 24.9 mm, Type 5 desc 865 m/s, names for 13 used weapon files that showed none.
- Resita 75 mm checked (owner: "Does the resita have the correct pen"): inside the sourced band, not changed;
  E:/arsenal-tmp/wave30/TWINS/resita-check.md.
- Checks: twins.js re-run, no AP table ends before its range (0); check.js --fast 33 findings, as before;
  pricecalc calc 0 cards moved, no price written.

## Assistants: weapon skill up to the assist level, Jaeger MG helmet, new prices (2026-12-11, not run)

Owner 2026-12-11: "the K98k soldier doesnt have a helmet and is only skill 3" (Jaeger 1944 squad), then "All
assistants can have their main weapon skill up including their assist, adjust macros and all breeds ad needed" and
"Adjust the prices needed between teh above and the at rifles". BALANCE 0zzzzzzzzK. Open items N-750 to N-757.
Backups: backups/jager-helmet-2026-12-11/ and backups/assistant-skills-2026-12-11/ (same relative paths; the
carddesc undo copy in carddesc-undo-20261211-211105/).
- Helmet: ger/ger_jager_mg_asst (and ger2/ost_jager_mg_asst) carried no helmet. The engine fills the 6x10 box in
  item order, first fit, then puts the vest and then the helmet in (eHumanBreedUsage.cpp:65-86, 152-158); a piece
  that finds no 2x2 hole is dropped with only a log warning. Since the AP belt (2026-12-04) and the shovel, the
  six free cells left held no 2x2 block. Fix: bandage moved below sandbag_kit; all items and counts unchanged.
- Skill: breed_soldier.inc got 28 macros assistant_<assist>_<own>_<N> (N 1 to 7): the soldier_<assist>_<N> row
  with the skill of the carried weapon also at N. 117 breed files switched to them (118 soldiers with skg_ma,
  which includes one): axis_minor 12, eng 9, ger 28, ger2 8, ger_ss 30, jap 8, rus 8, rus_guard 8, usa 6.
  The assist skill is unchanged. No other breed uses the new macros.
- Prices: the formula prices are written (pricecalc rules, own script, no card_price lines). 127 breed rows
  (113 assistants, 14 AT riflemen of 0zzzzzzzzG) and 180 MP cards (171 with assistants, 19 AT rifle cards, 10 of
  them both); every one went up. {manual} cards, hero / SP cards and cards with a special breed untouched.
- Card texts: carddesc write (real mod, infantry): 174 info texts regenerated (e.g. "1 man 3" gone from the
  Jaeger 1944 card). Undo tag 20261211-211105.
- Checks: pricecalc calc: every MP card outside Japan at the formula; the Japanese ones off are {manual} or
  moved by the Japanese work running today (N-756). check.js --fast: 33 findings, same as before.
- Follow-up (backups/assistant-skills-2026-12-11b/): box order fixed for 29 breed files (30 soldiers with skg_ma)
  that lost a helmet, vest or item when the box filled: items and counts unchanged, lines reordered, {in_hands N}
  kept on the same weapon, old order in a comment. 56 breeds have no order that fits: owner call (N-754).
  13 MG / BAR assistants on soldier_rifle_N moved to assistant_mgun_rifle_N (MG skill = N, N-752); no price moved.
  Japanese formula prices written (72 breed rows, 4 cards, N-756). carddesc: 20 more texts regenerated (undo tag
  20261211-214644). Checks: breedfit 56 faults = the no-order list; pricecalc calc: only {manual} Japanese cards
  off; pricecalc check 44 CHECK_NOT_IDEMPOTENT, the same 44 files on the copy before this work (old);
  carddesc check 0 stale; check.js --fast 33 findings. BALANCE 0zzzzzzzzK follow-up.
- Needs the packed game copy rebuilt to reach the game (not done here).

## "Degraded" pop-up text switched off, damage count unchanged (2026-12-11, not run)

Owner 2026-12-11: "remove only the text pop up for degraded". BALANCE 0zzzzzzzzM. Open items N-770 to N-772.
Backups: backups/degraded-text-2026-12-11/ (same relative paths).
- 153 print lines commented out (each now reads `; 2026-12-11 owner: ... Was: {damage_report ...}`):
  tank/safeties/combat_capable_check.inc 9 (10 % to 90 %, the live tank and halftrack lines),
  fortify/combat_capable_check_fortify.inc 9 (the same lines on fortifications), and
  tank/safeties/combat_capable_check_blast.inc 135 (body / turret / engine, each side; that file is retired
  since W1 and included nowhere, so no change in the game from it).
- Kept as before: the damage count and its tags (1_dam to 30_dam), the thresholds, the knock-out at 11, the
  intact bail at 10, every other line (Penetration, crew, end lines, Early Bailing, Drive Train Damaged, alert
  lines such as "Damage Check: No Total Damage Tag"). Every else branch stays; it is now empty, as other live
  branches are.
- Owner answer to N-772, "Remove both": 4 more prints commented out (`; 2026-12-11 owner: "Remove both" ...`),
  "No Sustained Damage" (0_dam) in combat_capable_check.inc 1 and combat_capable_check_fortify.inc 1, the
  fortification "Near Ineffective From Total Damage" (10_dam) 1, and "Body Front No Sustained Damage" (0_dam_b)
  in the retired blast file 1. Backups of the state before: backups/degraded-text-2026-12-11b/. Branches,
  tags and the fortification break unchanged; the 10_dam branch of the fortification is now empty.
- Side effect: "Degraded" used the same screen slot ("penetration") as "Penetration"; a line in the same slot
  within 1 s replaces the earlier one (INT-16). Where "Degraded" came after "Penetration" on a counted [I]
  shell hit, "Penetration" now stays its full 5 s. HMG pierces now show no line at all.
- No generator writes these lines (safetygen writes only sgf/sgr tags and the rung table).
- Needs the packed game copy rebuilt to reach the game (not done here).

## Assault rifles count as carbines for prices: already so, no buy card changed (2026-12-11, nothing to run)

Owner 2026-12-11: "assault rifles are carbines / adjust the buy cards". BALANCE 0zzzzzzzzH. Open items N-730 to
N-733. No game file was written; no backups were needed.
- Assault rifles in the mod: StG 44 (sg44), MP 43 (mp43), MKb 42 (mkb42), all in stuff/smg/. The scoped copies
  sg44_scope and sg44b are carried by no breed. No Fedorov Avtomat, StG 45 or other assault rifle exists. FG42,
  BAR, Johnson and Scotti fire full-power rifle rounds and stay auto rifles / rifles.
- price_model.inc has held all three in carbines tier "high" since the owner ruling of 2026-11-28 (lines
  373-375). The skill the price reads is smg ({skill_from_item 1} follows the stuff folder smg), the same skill
  that aims the gun in the game. The soldier audit line "priced as rifle" (B15) read the {skill "rifle"} label
  of the carbines group and missed {skill_from_item}.
- pricecalc calc with the game folder: the 48 breed rows that carry one of them equal the formula; the 32 MP buy
  cards with such men equal the formula; 5 more are hero cards (SP, not MP-priced). plan --set-prices: no cost
  change anywhere except 3 cards in jap/squads_44-45.set (no assault rifle in them; another job owns that file).

## Soldier skills: AT rifle skill for all 25 AT riflemen, scope view for 3 men (2026-12-11, not run)

Owner 2026-12-11: "okay fix the skills and do the at rifle", after the soldier audit (wave30 SOLDIER).
BALANCE 0zzzzzzzzG. Open items N-720 to N-724. Backups: backups/soldier-skills-2026-12-11/ (29 breed files).
Breed files only; card files, prices and texts not touched. Each changed line carries the owner quote.
- AT rifle skill: the engine aims a weapon with the FIRST weapon skill in the perk list that fits it
  (game/entity/eHumanAbilities.cpp:72-79). AT rifles also count as rifles, so the rifle skill always won and
  the at_rifle skill never applied. Now {"at_rifle" lvl_N} stands first in {perks}:
  moved up on 7 (ger/at_rifle, ger/ger_at_rifle, ger2/ost_at_rifle, ger2/ost_at_rifle_ptrd, ger_ss/at_rifle,
  ger_ss/ss_at_rifle, axis_minor/axm_bul_at_rifle); added at the man's rifle level on 18 (list in BALANCE).
  Effect: worse standing and crouched, much better prone and in cover (tables in BALANCE 0zzzzzzzzG).
- {"telescope"} (scope view only, no stealth or aimedshot) added: eng/eng_paratroopr_em2 (em2_vet),
  usa/usa_nightfighter_leader (m3_carbine), ger/elite2 (g43_scope, single player).
- axis_minor/axm_fin_sissi_squadleader: item lines knife_fin, small_inf_shovel, ammo_box_inf_fin commented
  out (no stuff item of these names exists).
- The price formula now gives other figures for 23 cards (BALANCE 0zzzzzzzzG); card costs not changed (N-722).

## Japanese knee mortar group back in the rifle sequences, fixed 100 MP (2026-12-11, not run)

Owner 2026-12-11: "take the stand alone knee mortar card and put it back into the sequence buy rotation for the
fixed 100 cost". BALANCE 0zzzzzzzzF. Open items N-710 to N-713; N-659 and N-702 updated.
Backups: backups/jap-type89-seq-2026-12-11/. Archive: backups/archived-cards/2026-12-11-jap-type89-section.md.

Corrected same day (2026-12-11): owner "the japanese sequence buy should have the knee mortar in the same position
as 1.30, then it resets immediatly after". Now each 44-45 sequence is as in 1.30.10: three rifle buys
(179, 158, 158; formula, unchanged), then the knee mortar group as buy 4 at a fixed 100, then buy 1 again.
- jap/squads_44-45.set: the group is riflemans_t96_4 (line 31) and riflemans_4 (line 48), the 1.30.10 names;
  price line {step 4} {of 4} {manual}, formula 147. Rifle steps 1 to 3: price lines now {of 4} with the formula
  figures (costs unchanged). Commented out with "Was:" lines: rifle steps riflemans_t96_4/_5, riflemans_4/_5
  (147 each) and the step 6 cards below. The 2026-11-28 owner ruling that added rifle steps 4 and 5 is
  superseded. Archive: backups/archived-cards/2026-12-11-jap-rifle-steps-4-5.md.
- Texts: the _4 desc and info keys now describe the group; the _5 and _6 keys stay, context line marked "card
  commented out". Pictures: the _4 pictures are type89_section copies (the same rifle squad frames as before,
  no mortar picture exists); riflemans_t96_5, riflemans_t96_6 and riflemans_6 pictures are now unused (N-714).
- Backups: backups/jap-type89-step4-2026-12-11/. BALANCE 0zzzzzzzzF corrected. Open items N-710, N-712, N-714.
Before the correction (step 6 version, commit 3ac9b9a65):
- resource/set/multiplayer/units/jap/squads_44-45.set (years 44-45 and 45): new last step riflemans_t96_6 (line
  35, icon 30) and riflemans_6 (line 50, icon 33): 1 jap_squadleader, 3 jap_light_mortar, 6 light_mortar_asst;
  button squad1, group squad_3, charge 0, fore 1.0, tags all inf_only 44 45, as the other steps. Cost 100, a
  fixed price: price comment {manual}, formula 125. As in 1.30.10, where the group was buy 4 at 100.
- The stand-alone card type89_section (203 MP) is commented out (line 53, with the old line); header line 51
  says so. Its texts and picture stay. No bot list or script named it.
- Rifle buys 4 and 5 (added 2026-11-28) stay [I]: each sequence is now 179, 158, 158, 147, 147, then 100.
- 1.30.10 named jap_light_mortar_asst on the riflemans step; that breed exists nowhere (mod or 1.30.10), so both
  new steps use light_mortar_asst, as type89_section did (N-711).
- Texts: keys riflemans_t96_6(jap) and riflemans_6(jap) in localization/desc/mod/squad/jap/squad1.inc and
  localization/info/mod/squad/jap/squad1.inc, after step 5 (name and info as type89_section, carddesc marker
  f40764e3). Pictures: resource/interface/scene/unit_icon/riflemans_t96_6(jap).ebm and riflemans_6(jap).ebm,
  copies of type89_section(jap).ebm.
- Not changed: the 1942-43 sequences in jap/squads_42-43.set (1.30.10 had no 42-43 list; N-713).

## Buy Officers text: hidden every 3 s, shown 30 s at minute 10 and 40 (2026-12-11, not run)

Owner 2026-12-11: "the buy officer multi mission script text at the top sometimes reapears or doesnt go away",
then "continue hiding the officer text repeatedly then except for 30 seconds at the 10 min mark and 30 seconds
at the 40 minute mark". BALANCE 0zzzzzzzzD. Open items N-707, N-708. Backups: backups/officer-text-2026-12-11/.
- Cause (engine read): the text box shows itself again with its old text when a player turns direct control on
  or off, loses a directly controlled unit or zooms out of gun sights; a second hide does nothing while the box
  has no title.
- resource/map/_robz_all_missions.inc: new looping trigger robz_all_officer_hide, every 3 s: blank title
  (mp/scene/robz_all_blank), then hide. It runs while the new variable robz_officer_show (declared in {vars})
  is 0. The two show triggers set it to 1 four seconds before the text, show the text for 30 s (was 20), then
  blank, hide and set it back to 0. New header comment with the cause.
- localization/dlg_mp/mod/mp/scene.inc: new key robz_all_blank (one space).
- Not in 1.30.10. Screen only: nothing in the game world changes, no desync [I]. Not run in the game [T].

## Smoke barrage: time on target 60 s, was 90 s (2026-12-11, not run)

Owner 2026-12-11, first: "The smoke barrage speed buy seems to have its action very delayed now compared to 1.30";
then: "Make the smoke to 60 s". BALANCE 0zzzzzzzzE. Open item N-709. Backups: backups/smoke-barrage-2026-12-11/.
- Finding first: the whole chain (cards smoke_seq1 to smoke_seq6, entity 84_smoke_off_map, button call_84_smoke,
  event artillery_smoke_84, 84_smoke_shell_fx, 84_smoke_shell_dropping, smoke_shell_medium) has the same timing
  in 1.30.10 and 1.31: first volley 89 s after the click in both. No 1.31 change made it later.
- resource/set/interaction_entity/explosive.inc, block 84_smoke_off_map, event artillery_smoke_84 (lines 145-233):
  every delay 30 s earlier, spacing kept (28 delay lines): gun sounds 51-64.5 s (were 81-94.5), volleys 59, 64,
  69 s (were 89, 94, 99), entity deleted at 75 s (was 105). Message "Time on Target 90 Seconds" now reads
  "Time on Target 60 Seconds" (the text is its own key: there is no localization key for it). Each changed line
  has the dated comment with the old value.
- Unchanged: card price, charge 300 s, the shells, smoke, blast and everything outside this event. No script
  branch added, no alert (a pure delay shift).

## Type 97 anti-tank rifle: crash on the first shot fixed, ammunition file ptr20 added (2026-12-11)

Owner 2026-12-11, with the crash window "Invalid bullet ammo [class eStuff, ID={ammo ptr20}] for weapon
type_97_antitank ... owned by mp/jap/jap_at_rifle, eWeaponShooterBullet.cpp 139": "Make sure this mod crash is
resolved".

- Cause [V]: since 2026-11-30 the Type 97 filling is "ammo ptr20", and ptr20 was added as a {tag} on ptr.ammo
  and ptr_fg.ammo. The engine finds an ammunition DEFINITION by the words of its file name only (eStuffs.cpp
  FindStuff, eStuff.h:176 m_tags), while INVENTORY lookups use all tags (eInventoryLocation.cpp:165, 185,
  m_allTags). So the magazine a new rifle starts with was a stand-in that is not a bullet (eStuffs.cpp GetStuff:
  "No Stuff found ... (may lead to crash)"), and the first shot ended the game.
- Fix: new file resource/set/stuff/ammo/ptr20.ammo (copy of ptr.ammo, same tags, dated comment on line 1);
  text key {"ptr20" "AT-Rifle rounds"} in localization/desc/mod/ammo/common/ammo.inc; dated comment on line 3
  (the filling, itself unchanged) of resource/set/stuff/rifle/ptr/type_97_antitank.
- Unchanged: breeds, resupply lines, prices. ptr and ptr_fg rounds still load from the inventory.
- Scan of every weapon filling against mod and base game file names (E:/arsenal-tmp/wave30/CRASH/scan.js):
  after the fix only two unused weapons name ammunition with no definition, pistol/kampfpistole.weapon
  "sprenggranate" and pistol/kampfpistole_z "ammo 42lp"; no breed carries them; the same in 1.30.10.
- Backups: backups/type97-ammo-2026-12-11/. BALANCE 0zzzzzzzzC. Open: N-703 to N-706. Not run in the game [T].

## Japanese Sniper Team and Tunnel Digger cards; Staghound one single buy (2026-12-11)

Owner 2026-12-11: "Add a tree buildable to all Japanese snipers if they do not have one / Add a new Japanese hero
buy of 4 snipers for 3 sp, generate relevant files based on already established systems. Place it in order based
on cost, give it same unlock time as other sniper hero buys / Add a single buy Japanese guy with a tunnel for
300mp, the old sp buy that had a tunnel guy can be archived"; "Remove the staghound sequence buy, convert it to
one single buy at full price, remove it's local text color".

- Tree: all four Japanese sniper breeds (sniper, sniper2, jap_sniper_type97, jap_sniper_type99) already carry
  {item "tree"} (since 2026-12-06) [V]. Nothing added.
- New hero card sniper_team_hero(jap), resource/set/multiplayer/units/jap/vehicles_all.set: 4 x
  jap_sniper_type99, 3 SP, charge 240, fore -0.5 (unlock 360 s, as the rus and rus_guard sniper hero cards),
  tags all hero 44 45 sniper_h_g, group h_sniper. Placed after ki_gata_koho_hero (2 SP), before
  rikugun_shosho_hero (3 SP). Formula: members 160 MP; the model has no SP rate, the 3 SP is the owner price.
- New single buy tunnel_digger(jap), jap/squads_44-45.set: 1 x otsu_mg_ammo (Type 38 rifle, 2 AP mines, trench
  shovel, tunnel shovel), 300 MP owner price ({manual}; formula 16 MP), charge 0, fore 0, group soldier_13, tags
  all inf_only engineers 44 45.
- Archived: the 3 SP hero card otsu_gata_koho_hero(jap) (vehicles_all.set, commented out; text and how to put it
  back: backups/archived-cards/2026-12-11-jap-tunnel-sp.md). Its breeds, texts and pictures are kept.
- Texts: localization/desc and info mod/hero/jap.inc ("Sniper Team") and mod/squad/jap/squad2.inc ("Tunnel
  Digger"). Pictures: resource/interface/scene/unit_icon/sniper_team_hero(jap)_00..03.tga and
  tunnel_digger(jap)_00..03.tga, copied inside the mod from snipers2(jap) and otsu_gata_koho_hero(jap).
- Staghound, eng/vehicles_43-44.set: sequence cards staghound_seq (250) and staghound_seqx2 (365 for two)
  commented out; one card staghound, 300 MP, as in the 1942 and 1945 lists (vehicle cards have no formula).
  Colour tags removed in localization/desc/mod/vehicle_group/eng.inc. Bots: resource/script/multiplayer/
  bot.data.lua and gun_ratings.lua now name staghound. Archive: backups/archived-cards/
  2026-12-11-staghound-sequence.md.
- Pre-edit copies: backups/jap-sniper-tunnel-2026-12-11/.
- Answer only, no change (owner question on the Japanese rifle sequences): in 1.30.10 they ended in a fixed
  100 MP group (1 squad leader, 3 Type 89 dischargers, 6 assistants; riflemans_t96_4 and riflemans_4). Commit
  b649f72c8 (2026-11-28) made it the stand-alone card type89_section, now 203 MP (44-45 list) after the
  2026-12-05 price model. No change ordered (see N-659).
- BALANCE 0zzzzzzzzB. Open: N-696 to N-702. Not run in the game [T].

## Cook-off: slow cook-off sparks end about 94 s after the start, not about 6 minutes (2026-12-11)

Owner 2026-12-11: "The throw sparks up fx during a cook off still continues to happen long after  (many minutes)
the model died".

- resource/set/interaction_entity/robz_cookoff.inc: cap 90 s (was 360 s, now one define robz_ck_cut_arm), no new
  event after it; end 10 s after the cap (was 60 s); every first, next and mass delay x 0.25 (counts and load
  bands unchanged). Each event and the mass event test tag ck_cap first; a late one prints alert
  robz_ck_overrun (row in notes/robz-script-alerts.md) and ends the cook-off. Mass end timer renamed robz_ck_endm
  (it had the same name as the cut end timer).
- resource/entity/fx/smoke/fire_cooking_sparkles.def: timetolive 3 (was 16.2) per fountain.
- resource/set/interaction_entity/vehicle.inc: comment only ("up to 7 minutes" is now 90 s plus 10 s).
- Longest run now: last event 90 s, last visible spark about 94 s, end 100 s (before 360 s, 377 s, 420 s).
- The 90 s figure is my reading [I]; the owner has not confirmed it.
- Record: E:/arsenal-tmp/wave29/COOK/cookoff-sparks-report.md, section "Applied 2026-12-11". Backups:
  backups/cookoff-cap-2026-12-11/. BALANCE 0zzzzzzzzA. Open: N-692 to N-695. Not run in the game [T].

## Ground hit effects: double layers off, 75-105 mm debris slower, mortar effects back to 1.30.10 (2026-12-11)

Owner 2026-12-11: "Some ground hit fx seem to happen multiple times and or are assigned to be disproportionately
large. Check this, do not change anything until approved", then "Do the proposed fixes to the fx.", then "Leave
the bounce alone for now, no need to research".

- 18 files, looks only: no blast, damage, radius or bounce value changed. 16 under resource/entity/fx/
  detonation, plus resource/set/interaction_terrain/effects/ground.inc and water.inc. Every changed line has a
  dated comment with the old text.
- 75-105 mm HE (ex_fg_small, ex_fg_medium and _w): second shock layer off; thrown debris speed 80 / 47.5 down to
  6-7 (+2), from the 1.30.10 files. Debris ladder now small 8, medium 9, big 11.
- Mortars: ex_fg_medium_mortar(_w) and ex_fg_big_mortar(_w) bodies back to the RobZ 1.30.10 files (sound line
  kept). 81 mm now smaller than 105 mm HE, 120 mm smaller than 150 mm HE.
- Byte-identical repeated layers off: ex_fg_minimum(_w), ex_mort_big_body.inc, ex_mort_big_snow,
  ex_mort_sm_body.inc, ex_mort_sm_snow (sparkles), ex_incendiary and ex_incendiary_med (incendiary parts).
- ground.inc: "ap shell" branch (bazooka, panzerfaust, panzerschreck, PIAT and other warheads; no real AP shell)
  ex_fg_minimum -> ex_grenade_sm, as on grass, road and sand; AT mine ex_bomb_big -> ex_arm_big (base game);
  dead second "mortar" branch commented out. water.inc: "mortar" / "big mortar" conditions swapped to the base
  game pairs (50-60 mm mortars and 5 cm grenades now get the normal splash, not the extra-big one).
- Left: bounce repeats (owner order) and the engine spawning the ground effect twice for some rounds (engine not
  changed by owner rule); white phosphorus flare copies; 120-155 mm AP effect; size of ex_mort_big / ex_mort_sm.
- Record: E:/arsenal-tmp/wave29/FX/ground-fx-applied.md, report ground-fx-report.md. Backups:
  backups/groundfx-2026-12-11/. BALANCE 0zzzzzzzz9. Open: N-687 to N-691. Not run in the game [T].

## Vehicles: stopping time back to 1.30.10 (2026-12-11)

Owner 2026-12-11: "Batch backup all the entities then restore their 1.30.10 stopping time with the new commented next to it";
"All higher stop times need to be reduced even if they were not in 1.30 approximate based on other changes".

- StopTime only; StartTime, gears, slope limits and speeds of the 2026-12-04 job are unchanged.
- 402 lines restored to the 1.30.10 value (320 same line, 18 through a shared body include, 7 include
  arguments, 57 where 1.30.10 inherited the value from a properties template), 24 approximated [I] for units
  new since 1.30.10 (variant value, else class median; written only where lower), 29 left (equal, parameter
  lines, sdkfz232). Median 18.5 s back to 2.5 s. The value of 2026-12-04 stays as a comment on each line.
- Backup before the edit: backups/entity-before-stoptime-2026-12-11/ (resource/entity and
  resource/properties, 61,203 files, 3.3 GB).
- Open: pull in low gears, climbing and coasting change with the short StopTime (hill figures in
  notes/robz-gearboxes-and-slopes.md are out of date); 35 canister sub-mod copies now differ. N-684 to N-686.
- Details and tables: notes/robz-stoptime-restore-2026-12-11.md. BALANCE 0zzzzzzzz8. Not run in the game [T].

## Maps: ground repaint taken back, all 206 map.net files restored (2026-12-11)

Owner 2026-12-11: "You changed several map.nets in this version because of sand. Back this version up and restore
the old ones".

- Restored: every map.net under resource/map that differed from the state before the ground repaint of
  2026-12-05 (commits 7a74c2462, 9ccc25abc, 28c65a47a): 206 files, now byte-equal to the imported mod.
- Backup of the repainted files: backups/mapnet-repaint-2026-12-11/ (same paths; also in git history up to
  commit 43fbae478).
- Not touched: the other map files those commits changed (minimap and preview pictures, one battle_zones.mi),
  and the removal of 3v3_alexandria.
- Effect: ground material per map cell (grass, sand, snow, road stamps, bridge decks, swamp) is the original
  again. Sand and material rules in the set files are unchanged. Not run in the game [T].

## Cannon fix: towed guns, MG stands and mortars destroyed by parts, small HE needs a direct hit (2026-12-11)

Owner 2026-12-11: "Batch test that all cannons can be consistently and uniformally destroyed entirely and by
component based on how the systems suggest"; "small caliber he do need a direct hit to be destroyed. They can be
damaged otherwise"; "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer".
Backups: backups/cannonfix. Simulator only (armorsim cannontest and sims under E:/arsenal-tmp/wave28/CFIX); six
reviews, review 6 PASS on all items. Not run in the game [T]. Details: notes/robz-cannon-fix.md sections 1-12.
- Parts: every gun volume has a part. gun = barrel and cradle; body = carriage; shield; trail = legs, trails,
  stands and outriggers (new part on pdr25, land_mattress, m8_howitzer, nebelwerfer42, MG tripods, flak lafets,
  mortars). Scripts test component "gun", not volume "gun". 143 defs got part lines in the first pass, more
  in reviews 2-3; MG barrels got cylinders, MG shields only where the real mount had one.
- AP through the gun: one roll per shell. Half the gun calibre or more, or 75 mm and up: black 0.9; 37 mm and up:
  black 0.5; 20-36 mm: red, a red gun pierced again black 0.5. Through the carriage: gun red 0.5 (0.3 under 37
  mm), 75 mm and up then black 0.3. Shield, wheels, legs, trails: nothing to the gun (a shell that goes on into
  the gun counts as a gun hit). Never an explosion from the shell itself.
- A black gun ends the unit as a quiet wreck (crew thrown off, no blast; HE-loaded weapons keep their explosion).
  Every path that sets the gun black (AT rifle rows, red-to-black, big hit, near miss, crush, launcher cook-off)
  now calls robz_cf_black, so no unit stays alive with a black gun.
- Small HE: near bursts of HE below the 105 class never blacken a gun (red at most); only a direct hit on gun or
  carriage can. A hit on a shield, wheel, leg or trail is not a direct hit. 105 class: the first near burst is
  held, later ones pass. 150 and 203 classes: near-miss ladder (first near miss red at most, a later one can set
  the gun black and end the unit).
- Bullets: rifle and MG rounds never take a gun to black. AT rifle rounds stop at red on real guns (classes g1 to
  g4 and fixed); MG stands, mortars and light launchers (g0) stay killable by AT rifles.
- Alerts (notes/robz-script-alerts.md, section cannonfix): robz_cf_held_no_gun, robz_cf_held_dh_late,
  robz_cf_blast_unknown, robz_cf_no_class, robz_cf_gun_kill_failed, robz_cf_out_failed, robz_cf_black_live.
- Files: cannon.inc, robz_redblack.inc, robz_rocket_launchers.inc, robz_nearmiss_cap.inc (gun rows of the
  cannon block), robz_crash.inc, robz_gun_bighit_hits.inc, robz_gun_wear.inc (one line), tank.inc (203b4 /
  280br5 inert burn_by_engine line), properties/cannon_mgun.ext and cannon_mgun_1.ext, about 150 gun defs, 6 MG
  mdl, 3 tripod body inc; partly in commit 809495198, the rest not committed. Not touched: canister sub-mod (its
  13 stale cannon def copies lose this fix while it is on), wrecks.
- Owner questions open: N-681 (bullet cook-off of rocket launchers), N-682 (AT rifle on towed guns).

## Mantlet is the turret front: 0.1 mm dummy plate behind mantlets, first lot and groups A to I (2026-12-11)

Owner 2026-12-11: "mantlets should just have a 0.1mm plate behind it to simulate the turret armor since the
mantlet was the actual turret armor"; "Just make sure none of the 0.1 backing turret dummy plates are exposed to
blasts or hits by themselves"; "any changed numbers still need to keep the earlier applied cast numbers"; "Use
sourced values"; "You can use multiple polygons"; "Ignore black prince, copy crusader aa."; "brumbar at 250".
Backups: backups/mantlet/<group> (first lot: backups/mantlet). Not run in the game [T]. Base game files were not
copied (except the crusaderaa2 turret, owner order). Wrecks (_x, _xx) not edited.
- The plate: volume plate_mantlet, 0.1 mm, component turret (body on casemates), tags "turret" "mantlet_plate",
  {able {blast 0}} so the blast wave skips it; shells still hit it. It sits behind the mantlet where the mantlet
  was the real turret front, so a pierce of the mantlet meets 0.1 and reaches the turret inside. Where the plate
  would show at some gun pose, the turret or casemate .vol got a port (box or window cut, plate on the pit floor),
  a plate_ring reading the real front figure, filler volumes fill_mantletN, or Box pieces on gun_rot inside the
  mantlet (several volumes where one box does not fit). Review: 0 rays reach a 0.1 face first at every pose.
- First lot (2026-12-11 morning, committed in 809495198): staghound_mk3, mk6, mk6_42, churchill_mk_ix,
  churchill_mk_v_cs, mk4, mk4_42, crusaderi, crusaderics, crusaderii, crusaderaa2 (base turret copied, owner
  order), pz3e (seal_mantlet 30, front 0.1, on gun_rot). Re-review: 12 of 12 pass.
- Group A: chi-ha57, ke-nu, ha-go (full plate); lvt4, m8 (port); m24, m8grayhound, m5a1, m5a1_eng (Box pieces).
- Group B: chi-ri, chi-ri_2 (full); is1, is1_guard, is122, is122_guard (port, new is1__port_turret.vol and
  is122__port_turret.vol, plate_ring 94.7); brummbar (ball cut, plate 0.4 deep, mantlet 250 kept).
- Group C: is2 x6, kv1 x3, kv1_40, kv1_41, kv8_41, kv1s x3, kv2, kv85 x2, m26_pershing x2, m26e4 x2,
  sdkfz182b; su152 (plate on the body bone; the fins merged into su152__body3_port.vol as one closed shell,
  fill_mantlet1..5 removed; review-mant-C.md "Final check 2": pass).
- Group D: chi-ha47, chi-ha120, pz6h, pz6e, pz6e_ger2, pz6e_hungarian, pz6e_ace, veteran_tiger, p40 (fillers
  60, fill_mantlet5 15), pzkpfw38t_b (fillers 25), pz6bh x5 (fillers 185), pzkpfw38t_aufk (Box plate).
- Group E: chi-he, chi-nu, chi-to, chi-to_2, toldi1, toldi1_rocket, toldi2 (full); achilles x2, brummbar_early
  (250 kept), cometa34 x2 (filler ring 102 in turret.vol) (port).
- Group F: hetzer, hetzer_ss, flammpz38, jagdpanther x3, m36b1, m4a2_76w, m4a3e8.
- Group G: mk2a, mk3, mk3_43; pz3f, pz3f_ger2, pz3_l, pz3j, pz3_m, pz3_m_ss, pz3_m_flamer, pz4f, pz4d, pz3,
  pz3_ger2 (ring 30 or 50); pz3n, pz3n_42, pz3n_ss (port).
- Group H: pz4e, pz4g x3, pz4h x3, pz4j x2, pz5d, pz5g_veteran, pz5g_ace, panther5g_hungarian, stug3g x3, stuh42
  x2, su100 x2, stug3f_8 (with sills body2_sill_l / _r 10, was 30, no source [I]).
- Group I: t34_3, t34_3_guard, ot_t34_3, t34_3_ger2, t34_2, t34_2_guard, t34_2_ger, t34_1, turan1, turan1_44,
  turan2, turan2_vet, turan3, turan3_vet. welberwind: blast off added to its plate line.
- Old 2026-12-06 plates (changes-mant-A.md "Blast off on old plates", "Old plates fix"): blast off added on
  staghound, staghound_e1, m3grant; staghound and staghound_e1 plate rebuilt as 18 0.1 Box pieces on gun_rot,
  wholly inside the mantlet 25 (the old box was hit first on 54050..276836 rays per pose); ostwind, ostwind_ger2
  0.1 plate removed (hit first on about 100k..260k rays per pose; it had no earlier figure, so the 2026-11-16
  state is back; the gun cradle "mantlet" 7 with tag mantlet_gun stays). Review "Old plates check": all 5 pass.
- Restored (no plate; two or three tries failed, geometry back to the pre-build files; values kept): elefant x2,
  t34_0, pz2l, m4sherman, m4a2, m4a1, m4a1_eng (rotor 44.3 tried), m4a3e8_fury, m4a3_105, m36, m36_vet,
  jagdpanzer_iv_l48 x2, isu152 x2, isu122 x4, hetzer_ger2, stug3f, su122, sig33b, stug4g x2.
- Not built, base game files would need copies (owner OK needed): ho-ni_3, centurion, pz6e_hun x2, sturmtiger,
  jagdpanzer_iv x3, is3, pz5a, pz5g, pz5g_ger2, ot34_2.
- Not built, no fit: jagdtiger x2 (no window fits), m10wolverine x3 and m4a3e2_jumbo x3 (in hole spans), ho-i
  (reversed frame). Not touched: black prince. No plate needed (mantlet not the turret front, plan NONE): many
  open-top, casemate and small turret units, full list in BALANCE 0zzzzzzzz6.
- Values changed (nominal and cast per rule A1; "cast: nominal N x F" in the def comment):
  staghound_mk3 mantlet 25 -> 50.8 rolled [I]; mk6, mk6_42 turret front 0.1 -> 50.8 rolled (mantlet 50.8 kept);
  churchill_mk_ix mantlet 110 -> 152.4 (cast 152.4 x 1, capped); churchill_mk_v_cs mantlet 110 -> 82.7 (cast 89
  x 0.9290); mk4, mk4_42 armor_mantlet 89 -> 82.7 (cast 89 x 0.9290); crusaderii mantlet 33.1 -> 42.4 (cast 49 x
  0.8650); crusaderaa2 mantlet 44.1 -> 30 welded [I] (owner call open); pz3e mantlet 20 -> 30 rolled;
  chi-ha57 mantlet 35 -> 25.0 rolled [I]; ke-nu mantlet 30 -> 25.0 rolled [I]; m18 gun shield 25.4 -> 15.6 (cast
  19.05 x 0.8171); ba11 turret right slot 0.1 -> 13; chi-ri x2 mantlet and armor_mantlet 100 -> 75.0 rolled [I];
  ho-ri, ho-ri_1 armor_mantlet 250 -> 125.0 rolled [I] (paper design); elefant x2 mantlet and gun_rot1 123.3 ->
  105.9 (cast 110 x 0.9626); chi-ha47, chi-ha120 turret front 57 -> 33.0 rolled [I]; pz6h turret1 130 -> 100.0
  rolled; jagdpanther x3 mantlet 120 -> 94.7 (cast 100 x 0.9466); pz4e armor_mantlet macro 50 -> 35.0 rolled;
  su85, su85_guard armor_mantlet 45.2 -> 53.0 (cast 60 x 0.8826); turan1 x2 50 -> 10.0, turan2 x2 50 -> 25.0,
  turan3 x2 50 -> 33.0 rolled; t34_0 12.2 -> 38.6 (cast 45 x 0.8586). Sources: BALANCE 0zzzzzzzz6.
- Rule text: RULES.md section 3a (scratch E:\arsenal-tmp\wave28\P\RULES.md). Review and change files:
  armour-sheets/review-2026-12-11/ (changes-mant.md, changes-mant-A.md to -I.md, review-mant*.md). Armour
  sheets not drawn (owner paused drawing); list in notes/robz-mantlet-sheets-owed.md. Open items N-662 to N-680.

## Japanese prices: Type 3 AT grenade now counted (2026-12-11)

Fix of the 2026-12-11 re-price, which ran pricecalc without the game folder: the base-game Type 3 AT grenade
counted 0, so Japanese breeds carrying it were 0.05 MP low each. Backups: backups/pricefix. Not run in the game [T].
- soldiers.set, years_soldiers.set: 72 Japanese breed rows point at new or reused defines with the model MP / CP
  (+0.05 MP per grenade, +0.01 to +0.02 CP); new level_629 to level_651 and <name>_m<k> defines.
- jap/squads_42-43.set, jap/squads_44-45.set: 14 card costs +1 or +2 (at_rifles 47 -> 48, teishin_at_rifles
  99 -> 100, elite and storm squads). Table: notes/robz-at-price-check-2026-12-11.md.

## Breech box is part of the gun (2026-12-11)

Owner 2026-12-11: "breach box should be a gun component". Backups: backups/breech-gun. Not run in the game [T].
- properties/tank_unarmed.ext: the gun_breech volume of new_components gets {component "gun"}; the component
  gun_breech line of components_tank is commented out (one wear pool, one picture part, one repair: the gun).
- properties/new_components_vol.ext (13 single player mdls): same {component "gun"} on its gun_breech volume.
- interaction_entity/tank.inc: the three breech rolls of damage_process_pierce now break part gun (text "Gun
  breech damaged"); a red gun goes black at 0.2 (was 0.3 for the breech). Old blocks kept as comments.
- tank/general_scripts_defines.inc: cook-off barrel smoke and the breech roll on firing test part gun; the second
  gun has no breech roll; the 0.3 breech destroy in gun_breech_fire is commented out (no double gun roll).
- robz_redblack.inc, safeties/safety_pool.inc: the component gun_breech rows are commented out (gun rows apply;
  the volume row of the pool stays).
- Alerts robz_breech_part_left, robz_breech_no_gun_part, robz_breech_fire_broken_gun
  (notes/robz-script-alerts.md). Open items N-654 to N-658.

## Price model changes and full re-price of breeds and buy cards (2026-12-11)

Owner 2026-12-11: "For the pricing model / jap knee mortar sequence for regular infantry / move japan regular
sequence to russian sequence otherwise / move at rifle prices to at prices. compensate both single buy modifiers so
they stay close to squad price while being 80% of single 1.30 price / Suggest how to fix the issues mentioned /
Suggest any changes to the charts from a balance perspective. / Update all breeds and buys to the chart."
- price_model.inc: Japanese regular sequences take the Russian list 100 88 88 82 82 (a sequence holding the knee
  mortar would keep the knee list; none does) [I]; at_rifles MP rows = at rows; single buy mult AT launcher 2 ->
  1.45, AT rifle 1.5 -> 1.75 (fitted to 80 % of the 1.30.10 team prices); AT and AT rifle team cards of the single
  buy panel take the single mult. Same rules in tools/pricecalc/rules/robz.rules.inc.
- soldiers.set, years_soldiers.set: 1104 breed rows set to the model MP, CP and capture weight (new level_N and
  <name>_m<k> defines); tank crew, vehicle crew and miner capture weight kept (95 rows).
- 73 buy cards re-priced (AT and AT rifle teams, Japanese regular sequences, cards holding AT rifle men); 1011 cards
  change CP through their members. Vehicles, guns, heroes and specialist cards unchanged.
- Suggestions for the open price issues and the charts: notes/robz-price-models-mp-cp.md 4.5 and 4.6.
- Tables: notes/robz-price-models-mp-cp.md Part 4, notes/robz-price-changes-2026-12-11.html; every old and new
  value: notes/robz-reprice-2026-12-11.tsv; backups/reprice-2026-12-11. Not run in the game.

## Buy card fixes: Teishin AT rifle teams, OT-34 hero riders, PTR hero vet 3 (2026-12-11)

Owner 2026-12-11: "Make sure the teishin at rifle single buy has one guy with at rifle the other is to be an
assists", then "The teishin at should be 1 gunner 3 assts" and "The teishin at squad should also have a similar
layout they should also get explosive atr rounds scaled appropriatly if they do not have"; "The guys on the ot t34
hero buy are supposed to be a special breed each with a panzerfaust 60"; "The AT rifle men in the ptr attachment
hero buy are supposed to be vet 3".
- Teishin AT rifles (teishin_at_rifles(jap)): already 1 gunner + 3 assistants (as in 1.30.10); assistants carry
  no AT rifle, a Type 99 rifle and 10 AP + 10 HE rounds. Nothing changed.
- Teishin squads elites(jap) and elites_drop(jap): AT rifle team now 1 gunner + 3 assistants (was 1 + 1); size 15
  kept by 2 fewer Type 2 riflemen [I]. Card texts updated.
- HE round for the Type 97: it exists (ammo ptr_fg, the same blast as every 20 mm HE in the mod) and all Teishin
  AT men carry it already (gunner 15 AP + 20 HE, assistant 10 + 10). Nothing changed. Base Gates of Hell has no
  Type 97 and gives its AT rifle teams AP only.
- OT-34 hero (dual_ot_34s_w_tank_riders_hero(rus)): riders are the new breed rus_tank_rider_pzf60
  (rus_shock_smg plus one Panzerfaust 60), still 4 per card. Name "Tankodesantnik (Panzerfaust 60)".
- PTR hero (ptr_anti_tank_detachment_hero(rus)): PTRD men are the new breed rus_at_rifle_vet3 (vet start 3);
  rus_at_rifle_ptrs set to vet start 3 (only on this card). Assistants unchanged.
- Roster keys for the new breeds in soldiers.set at the level of the breed they copy. Prices not changed (the
  price worker re-prices next). Not run in the game [T].

## Red parts can go black; torn-off parts are always black (2026-12-10)

Owner 2026-12-10: "batch make sure all components can transition from red damaged to black destroyed by all
means" and "torn off components should always be black".
- A red part hit again can now be destroyed (black). Before, many hit rows only broke a working part, so a
  red part hit again stayed red for good. Every new roll needs the part red first: a working part is never
  destroyed more easily than before.
- Chances, red part hit again (hit row / armour worn again): engine 0.3 / 0.5, tracks 0.5 / 0.5, transmission
  0.5 (sure when the transmission_destroyed flag is set), turret 0.3, gun breech 0.3, gun 0.2 (through the
  mantlet 0.1, towed gun barrel 0.5), car cabin and body back 0.5, flat wheel torn off 0.5. Body not in the
  rule: a black hull stays the knock-out.
- Torn-off parts: tank skirts and plates, gun shields on MG mounts and ammo boxes, and the barrel thrown with
  a gun carriage are now destroyed when torn off. No new chance: tears keep their old chances.
- New file set/interaction_entity/robz_redblack.inc (defines), included in entity.set; 36 edits in tank.inc,
  car.inc, cannon.inc, robz_tear.inc, robz_gun_bighit.inc and tank/general_scripts_defines.inc.
- New alerts: robz_rb_destroy_failed, robz_rb_cur_failed, robz_rb_flag_on_broken, robz_torn_not_black
  (notes/robz-script-alerts.md).
- Note: notes/robz-red-to-black-audit.md. Simulator (iasim) only, not seen in the game [T] (N-644, N-651).
  Not audited: motorcycles, airborne, boats, gun1 / gun2 barrels on multi-gun mounts.

## Blast fix, steps 1 to 6: engine box, tracks, third wear pool, floor rule, fixed share per hit (2026-12-10)

Owner 2026-12-10: "Do all steps and test at end" (plan notes/robz-blast-fix-plan.md, steps 1 option b, 2, 5
option a, 6 option a; steps 3 and 4 as recommended).
- Step 1: the engine highlight box highlights_mto (145 models, 0 mm, part engine) takes touch only, no more
  bullets or blasts (properties tank_unarmed.ext, armoredcar.ext, car.ext). Bursts up to 8 m away no longer
  break the engine.
- Step 5: track blast threshold 15 / 18 / 20 -> 18.5 on every tracked class (light / medium / heavy); track
  durability 37.5 / 75 / 150 -> 18 / 25 / 40 (own value, no longer grows with the plate). Rings of shells up
  to 122 mm beside the track no longer break it; a direct hit or a burst inside the core radius does.
- Step 2: a third wear pool for side hits (ps_1 to ps_10, same 10 steps, bands and caps, measured on the rear
  rung). Left, right, top and bottom direct hits and blasts that first meet a side fitting (skirts, zip,
  struts, filters, wings) wear it; any other plate counts as hull by the hit face.
- Step 6: wear adds a fixed share per hit (1 / 3 / 6 / 10 twentieths of a step for f1 / f2 / f3 / l1) in
  place of a chance of a whole step; only the last step rolls 0.5 once per hit.
- Step 4: floor rule. A ground burst that defeats a body plate wears the nearer pool (band h) and rolls 0.25
  per crew seat, and the hull part is held (no wreck). Direct hits, mines, lunge mines, grenades, dynamite and
  cook-off keep the old rule.
- Step 3: rear weakness traced, nothing changed (T-70 rear plate 15 mm is real; Pz IV H rear pool by rung).
- Files: properties tank_unarmed.ext, armoredcar.ext, car.ext; tank/safeties/safety_pool.inc,
  safety_modules.inc, safety_fire.inc, tank/general_scripts_defines.inc.
- New alerts: robz_pool_volume_unknown, robz_floor_no_side, robz_floor_break_missing; robz_module_volume_unknown
  now also on the side pool (notes/robz-script-alerts.md).
- Notes: notes/robz-blast-fix-build-a.md, notes/robz-blast-fix-build-b.md. Backups:
  backups/blastfix-2026-12-10. Simulator only, not seen in the game [T] (N-641 to N-643, N-651).

## Old ram volumes sized, crash rule reads the ram box (2026-12-10)

Owner 2026-12-10: "make sure all the eisiting ram volumes are the correct size. Make sure the collision
script is equipped to handle this."
- All 169 older ram volumes were measured against their model: 93 are fine and were left alone, 76 were
  wrong and now carry the same rule box as the 167 new ones (0.4 m longer at each end, 0.05 m wider each
  side, ground to just above the hull roof, 1 to 2 m high, density 0).
- What was wrong (a model can have more than one): too tall 35 (the stock shape covered the turret), too
  wide 29 (up to 0.44 m each side), shorter than the model 27, narrower 17, far too long 7, sunk into the
  ground 4, on the wrong bone 2 (M24 on the turret, StuG III on body1).
- Largest groups: T-34 family (15 models, was 7.32 x 3.83 x 2.56 m, now about 6.8 x 3.05 x 1.7 m), Pz IV
  family, IS-2 and ISU, KV-1, Sd.Kfz. 251 family (12, was too short), Sd.Kfz. 250, 234, 7 and 8.
- The T-26 ram carried another vehicle's placement: tilted 21.6 degrees and 1.2 m under the ground.
- The old ram.vol files stay in place, unused. Six of the 76 models are loaded by no unit (harmless).
- Crash rule (set/interaction_entity/robz_crash.inc): a contact on the pushing vehicle's own ram box now
  counts as a hull contact. Touched-part steps break the body, the wheel-or-track step breaks one track
  (left or right at random), the crush step wrecks; once per 3 s. Before, nothing broke on the pusher.
  The pushed side, plate contacts and vehicles without a ram are unchanged.
- New alerts: robz_crash_ram_crush, robz_crash_gun_ram (notes/robz-script-alerts.md).
- Review note: notes/robz-crash-ram-review.md. Plan for the blast issues: notes/robz-blast-fix-plan.md
  (plan only, nothing changed for it).
- Tool: tools/ramvol audit and --existing. Check: 237 current, 0 drift. Backup of the script:
  backups/crashram-2026-12-10. Not seen in the game [T] (N-636 to N-640).

## Ram volumes on 167 vehicles that had none (2026-12-10)

Owner 2026-12-10: "batch add basic ram volumes to all models. They should be a bit bigger than the model. use
base goh as a reference".
- 167 living vehicle models got a ram volume: 54 medium tanks, 25 heavy tanks, 13 light tanks, 29 half-tracks
  and armoured cars, 46 cars, trucks and motorcycles. 160 in the model file, 7 in the unit file where the model
  is the game's own (blitz3_6m, gaz67, gmc_fuel, horch, kubel, willysat, black_prince).
- Shape, after base Gates of Hell: a plain box on the body bone, from the ground to just above the hull roof
  (kept between 1 and 2 m high), 0.4 m longer than the model at front and rear, 0.05 m wider on each side.
  Never the turret or the barrel. Length and width take the meshes and the hit volumes together.
- The box has density 0, so weight, balance and tipping stay as they were. The engine switches every kind of
  hit off on a ram volume: shells, blasts, sight, selection and pathfinding do not see it.
- What it changes: a moving vehicle now touches an enemy, crewless or broken vehicle or gun 0.4 m earlier at
  front and rear, and the touch is on the box, not on a hull plate.
- Not touched: the 169 models that had a ram volume, wrecks (664), towed guns (328), tripods, mortars,
  planes, boats, trains. Gates of Hell gives those none; on planes and boats it would be live against
  everything.
- Tool: tools/ramvol (plan, check, write, undo). Undo copies beside the mod. Check: 167 current, 0 drift.
- Game copy: entity.pak, 167 entries. Not seen in the game [T] (N-629 to N-631).

## HE on tanks compared with 1.30.10 by simulator (2026-12-10, findings only, nothing changed)

Owner 2026-12-10: "Explosives feel very inconsistent with wear. Tracks not breaking after repeated hits.
Engines being broke from extreme ranges."
- Seven scenarios run on both versions in the shot simulator; results in
  notes/robz-he-compare-test-results.md. No mod value was changed.
- Tracks: one or two hits broke a track in 1.30.10, now 2 to 8 (track plate 6 mm to 15 / 20 / 30 mm).
- Engines: a burst up to 8 m behind the tank breaks the engine now, with a 75 mm shell too. Cause: the volume
  highlights_mto (145 models) has no plate value, takes blasts and is tied to the engine part.
- Hit count: side and turret hits never add to the wear pool; the rear is far weaker than before.

## Card descriptions: own text per year, sequence cards written, howitzer lines (2026-12-10)

Owner 2026-12-10: "Break the year copies up".
- Every buy card whose content differs by year now shows the text of its own year: 150 year text keys on 148
  cards (132 infantry, 18 vehicle or group). No card was renamed: the year file gets one more line for the card
  with an info key of its own (241 lines in 25 unit files), which only the info window reads. Button names,
  pictures, bot lists, presets and the order of the lists are as before.
- The plain card key now holds the 1944-45 copy; 11 cards changed text by that (PaK 44 hero card and others).
- The 15 cards the tool could not read (the sequence x2 cards and some hero groups) are written: the tool now
  reads card content the way the engine does (game/multiplayer/mp_player.cpp:177-215).
- Howitzer cards (leFH 18, Wespe, Grille, sIG 33, M12, M-30, Type 91, 25-pounder veteran): the gun line shows
  the longest range and the direct-fire range with its penetration.
- The PaK 44, Jagdtiger, Turan III veteran, Csaba and Toldi cards show their penetration now; the 1944
  Sturmkampfgruppe text says the launchers are towed.
- Left: 11 cards that are a single vehicle keep one text for all years (N-626).
- Game copy: gamelogic.pak 29 entries (these unit files and the three gun files and the macro file of the entry
  below), 18 text files. Not seen in the game [T].

## Penetration at the gun range on three guns; Sturmkampfgruppe launchers towed (2026-12-10)

Owner 2026-12-10: "The drop to 0 at the guns max is likely a bug", "Fix all of those guns listed", "Rearrange the
sturmkampfgruppe then".
- 128 mm PaK 44 (Jagdtiger, PaK 44), 75 mm 43.M veteran (Turan III veteran) and 20 mm Solothurn (Csaba, Toldi):
  the penetration table now reaches the gun range and is 0 only past it. Values: BALANCE topic 0zzzzzzzW.
- Sturmkampfgruppe hero card of 1944: halftracks first, each launcher after its halftrack, so the launchers
  arrive hooked on. Same men and vehicles.
- Five more guns on the list were not the same fault and are not changed (N-622). One more gun with the fault,
  the 105 mm StuH 42 veteran (HEAT), was found by the scan and fixed after the owner said "Yes, fix it": 115 mm
  up to 200 m. A scan of all 549 gun and round pairs now finds none with 0 at its own range.
- 4 files under resource/set. In the game copy since the entry above. Not seen in the game [T].

## Buy card descriptions: generated for infantry, vehicles and group cards (2026-12-10)

Owner 2026-12-10: "do that for all infantry and single buys including hero cards overwriting old ones from
before"; "a good simple description for vehicles and sequence buys that a user would find useful"; "Should have
max range, max pen, and what the mgs are in each slot"; "Max pen at max of its gun range. Then do it".
- The info text of 1312 buy cards is now built from the mod data by the card description tool and replaces the
  old text (no history sentences kept; old texts are in git history). 73 localization files; new keys in
  localization/info/mod/carddesc/squad.inc and entity.inc; each generated key has a marker line above it.
- Infantry, single buys and hero cards of men only (462 cards): men and skill, weapons by type, anti-tank
  weapons, grenades, smoke, tools, what they can build.
- Single vehicles and guns (462 cards): class with an armour word, crew, riders; gun with its longest range and
  the highest penetration of any carried round at that range; rounds by type; the MG in every slot; what it
  does (tow, supply); notes.
- Group cards (388 cards): a "Brings:" line, equal vehicles once under "Each:", one line per different
  vehicle, the men in one or two lines.
- Not written, old text kept: 15 cards whose content the tool could not read (the sequence x2 cards among
  them) and the two morser18 cards that share one text key (N-617, N-618).
- 36 cards show a range but no penetration: on 34 the penetration table ends before the longest range of the
  gun (N-619).
- Game copy: the 73 text files copied in (stripped as in the deploy). Not seen in the game yet [T].
- Format and rules: notes/robz-card-description-plan.md section 12.

## Map previews: 20 more maps reframed (2026-12-10)

Owner 2026-12-10: "Do the other maps that have ths ame fault as well".
- preview.dds and preview_small.dds redrawn with the view frame (see the first map preview entry below) on
  every other map where the scan found ground past the view: clearly better on 3v3_bir_hacheim, 4v4_bulge,
  6v6_bulge, 6v6_bulge_remix, _remix2, _remix3 and 3x3_gsm_homefront; nearly the same picture (2 to 20 m
  less ground) on 3v3_burnt, 3v3_tramway, 4v4_burnt, 4v4_gold_rush, 4v4_melting_pot, 4v4_westland,
  5v5_farmland, 5v5_grand_suburb, 5v5_Suburb_remixed, 6v6_dubovka, 6v6_dubovka_remix, 6v6_hills, 6v6_westland.
- Old files: backups/mapprev-2026-12-10. Game copy: map.pak, 40 entries. Not seen in the game lobby yet [T].
- 3v3_alexandria has no map.net and was left (N-607).

## Map pictures: old previews and minimaps deleted, minimaps up to date (2026-12-10)

Owner 2026-12-10: "yes delete them. Also make sure all the minimap previews are up to date then as well".
- Deleted 82 old pictures in 42 map folders that hid a new dds: 39 preview and 5 preview_small (the five
  stopgap jpg pairs of the entry below included), 38 minimap (52 jpg, 28 png, 2 tga). Copies:
  backups/mapprev-2026-12-10; all are in git history too.
- The minimap is picked by the same rule as the preview (game/control/eGC_MiniMap.cpp:676-687 asks for
  "minimap" with no type), so 38 maps were showing their old minimap.
- Minimaps redrawn with the settings of the first batch (N-168): 14 whose map file changed after that
  batch, 17 frontline maps and the test map that only had a 2025 minimap, 5 new (2v2_the_hill_138,
  3v3_dead_hils, 5v5_factory, 3v3_durst, 4v4_flankenmaneuver). 36 files.
- File check, loose tree and game copy: on 207 maps all 577 new pictures are now the one the game picks.
- build/deploy/pakpatch.js can now take entries out of a pak (--remove <list>).
- Game copy: map.pak 31 replaced, 5 added, 82 removed. Not seen in the game lobby yet [T].
- Left: frontline maps have no new preview pictures (N-610); a misnamed file on 3v3_durst (N-611).

## Map previews: five not showing, five framed badly (2026-12-10)

Owner 2026-12-10: "missing new preview: sidi, tramway, medenine, suburb remixed, kaliniana"; "map preview cut
poorly by polygons outside bounds; cull those polygons and regenerate: bastgone2, shattered town, utah, utah r,
shattered"; "make sure the cut polys have a good offeset and arent cut as long as they are within view; not
fogged out".
- Not showing: the game takes the last existing type of .dds .tga .bmp .jpg .png for a preview
  (gem/bitmap/eBitmapLoading.cpp:97-131), so an old jpg beside the new dds wins. On 2v2_sidi_el-barrani,
  3v3_tramway, 5v5_medenine, 5v5_Suburb_remixed and 6v6_Kalinina preview.jpg and preview_small.jpg now hold the
  new recon picture (taken from the new dds, JPEG quality 92). Nothing deleted. 34 more maps have an old large
  preview of another type that still wins (list: N-606); not changed.
- Framed badly: the picture frame was the whole ground mesh, far strips included. The picture tool now frames
  the area a player can see: pather box plus the fog distance (500 units), the camera box, plus a margin of 500
  units; whole polygons only, none sliced (tools repo, mapviz previews version 2, option --area world for the
  old frame). preview.dds and preview_small.dds redrawn for 4v4_bastogne2, 4v4_shattered, 5v5_shattered,
  4v4_utah and 4v4_utah_remix. Seven more maps have the same fault clearly (N-607); not changed.
- Old files: backups/mapprev-2026-12-10. Merged into the game copy (map.pak, 20 entries). Not seen in the
  game lobby yet [T].

## Wreck and damaged-part meshes: fitted to the live models (2026-12-10)

Owner 2026-12-09: "Many of the tank files brought over from godny mod changed the model in ways, without
updating the x files, to where it breaks the mesh. Only update the x and xx files of these models to fix them";
"Anything that godny mod touched"; "This also happens when components get damaged"; "This likely applies to all
the other modes that had issues and possibly more"; 2026-12-10 on the animation files: "Yes, rewrite them".
- Cause: on a wreck swap and on component damage the engine draws the x mesh of a bone on the live bone of the
  same name (eBone::CopyPose; eVehiclePart::Update + eBoneView::Attach). Where the live model had its bones
  moved and the x model had not, the damaged turret, tracks, gun or hull part showed up off its place.
- Count before, vehicle wreck states more than 4 units (20 cm) off: 415 on godny-touched vehicles, 244 on
  vehicles changed by later 1.31 work, 39 already in RobZ 1.30.10, 42 already in the base game (740).
- Fix, x and xx files only (no live model, live mesh or live animation touched): every mesh of a matched wreck
  bone was moved into the live bone frame, with its volumes; break and death animations of those models were
  re-keyed to the new frames. A mesh or animation shared with a model that still fits got its own copy
  (*_fit_*); base-game wreck files that needed the change became overrides in the mod.
- Size: 6131 files under resource/entity (mdl 365 changed + 131 new, ply 1991 + 3396, anm 60 + 186, def 2);
  3713 are new to the mod. Old bytes of every file that existed: backups/xrefit-2026-12-09 (beside the mod).
- Count after: 737 states fixed, 0 newly broken; every mesh within 0.03 units of where the wreck was built.
  Left: Browning M1919A4 wreck (model comes through a shared include), Opel Blitz Kfz and Pz 38(t)
  Aufklaerer wrecks (not sure they are faults), Churchill Mk IX gun animation 1.2 units (6 cm) off (the
  animation format cannot hold the exact key). 73 readings on buildings and landscape objects are not faults
  (their scripts swap models without copying frames).
- Merged into the game copy (entity.pak, 6131 entries, 3713 added). Nothing seen in the game yet [T]
  (N-599 to N-603).
- Later the same day (owner: "Yes, fit them"): the three wrecks left above are fitted too, 36 files (3 mdl,
  33 ply), merged into entity.pak. Kugelblitz wreck (kblitz_xx; hull from the Pz IV J wreck, tracks were
  turned 180 degrees against the living model), Pz 38(t) Aufklaerer wreck (hull tilted 4 degrees, road wheels
  turned), Browning M1919A4 tripod wreck (no include or def change needed: the second def in that folder,
  browningm2hb_m2_xx, is never used). No vehicle wreck state is off any more by the file check.
  Churchill Mk IX gun stays 1.2 units off on the break key: the living gun bone is scaled 0.76, which the
  animation format cannot store; baking it into the mesh would move the gun at rest by 0.45 units instead.

## Armour sheets: tool checked against the engine, all 682 vehicles redrawn (2026-12-09, reference only)

Owner 2026-12-09: "Double check the tool. Then have the tool regenerate for all vehicles". No game file changed.
- Three reviews of the armour view tool against the engine source (values, geometry and sides, coverage).
  Plate values matched the engine on 11 hand-checked units. Two faults in the old sheets: the five interior
  boxes of the multiplayer damage system were missing on every tank, and some mesh faces were painted with the
  wrong side (IS-2 hull shoulders showed top 0.1 mm, the engine reads right 94.7 mm; M3 Grant floor).
- Tool fixed (tools repo, job armfix); also: parse and model problems now show on the sheet, one shared file
  source per run (12 s -> about 1 s per sheet).
- New folder armour-sheets/current: 682 sheets (every vehicle def of the mod that is not a wreck, crate or
  spawner), INDEX.md with the list and the defs left out. Values are for multiplayer; each sheet gives the
  single-player difficulty factors. Older folders stay, marked historical and partly wrong in the README.
- Data find: np_sdkfz251_10 and np_sdkfz251_1w models name two extension files that exist nowhere (N-597).
- Still a reading of the files and the engine source: no sheet was compared with shots in the game [T] (N-598).

## Ammunition crates: no crash when a blast destroys one (2026-12-07)

Owner 2026-12-07: "when the infantry, heavy, and special ammo crates models break the game crashes".
- Cause (game.log of 2026-12-06 23:12: eBone::LaidOutPose from eDamageSpot::Place from the blast wave): a blast
  kills the crate, cannon.inc ammo_box "end" swapped in the wreck model inside the blast_hit event, and the
  engine then placed the hit mark of that blast on a volume of the living crate that the swap had removed.
- Fix: set/interaction_entity/cannon.inc, ammo_box "end": the swap runs in {delay_ex 0 ...}, right after the
  event, as vehicle.inc _explosion already does. No value changed. Merged into gamelogic.pak. [T] (N-596).
- Engine idea, described only: eDamageSpot::Place should refuse a hit whose volume has no bone.

## End-state popups: one clear line when a vehicle dies or its crew leaves (2026-12-06)

Owner 2026-12-06: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its
about to die." and "knocked out can pop up after hull destroyed". Jobs popup1 (diagnosis) and popfix1 (build).
Text and guards only: no chance, damage or timing value changed.
- New file resource/set/interaction_entity/robz_endstate.inc (defines only, included by entity.set after
  robz_crash.inc). Every death path now shows one line on its own part tag "end", once per vehicle:
  red "Knocked Out: Crew Bailing", orange "Knocked Out: On Fire, Crew Bailing", yellow "Crew Bailing: Vehicle
  Intact", grey "Abandoned: Can Be Recrewed", red "Destroyed: Wreck"; a wreck can still get orange "Wreck On Fire".
- Replaced: the seven "Knocked out" lines and "Destroyed beyond repair" (tank.inc), "Knocked Out From Total
  Damage" and "Early Bailing", "Knocked Out From Armor Wear", "Ammunition fire: knocked out" (now the detail
  "Ammunition on fire" plus the fire line), "Fire in the fighting compartment: knocked out", red and white
  "crew bailing", "Burnt out" of the burn-out, the empty burn line, gun and Karl "Knocked out", mp_destroy
  "Hull destroyed" (now "Destroyed: Wreck"); the explosion now shows "Destroyed: Wreck" instead of nothing.
- Guards: no knock-out, degraded or intact-bail line on a vehicle that already has its end line or is destroyed
  (the damage check handler is skipped on such a vehicle); the wreck line sets its tag at once, so a spall
  knock-out one tick after a wreck no longer shows. Alerts robz_end_ko_on_dead and robz_end_bail_on_dead.
- The engine line component/body_broken (shown by itself when the hull armour part breaks, also on a live tank)
  now says yellow "Hull Armor Broken" (was red "Hull destroyed"); mp_destroy hides it on a wreck.
- Not changed (owner not asked): hull-broken tanks stay unselectable, mp_destroy timing, the bullet_hit order,
  wrecks can still catch an ammunition fire. Records: E:/arsenal-tmp/wave23/popfix1.records.md. All [T]
  (N-583); open questions N-587, N-588, N-591.

## Cook-off: no second cook-off on the same tank, no fuel fire on wrecks (2026-12-06)

Owner 2026-12-06: "The amunition cook off keeps happening." and "same tank cook off fx multiple times". Jobs cook1
(diagnosis) and scrfix1 (build), commit 25f0d2ec3. BALANCE 0zzzzzzzV.
- Cause [V by reading]: a tank that cooked off at the hatches and burnt out (tag af_burn) started the slow cook-off
  tail 250 s later with the same flash and sound, counted from the full ammunition snapshot of 11 s: the same
  rounds burnt twice, tens of events on the wreck up to about 610 s.
- tank/safeties/safety_fire.inc: the 250 s step no longer calls robz_ck_tail (its smoke swap stays).
  robz_cookoff.inc robz_ck_tail refuses a tank tagged af_burn (alert robz_ck_tail_after_vent).
- vehicle.inc burn_volume: an outside fire that reaches the engine of a wreck (tag destroyed) no longer starts a
  fuel fire and its fuel fireballs (alert robz_fuel_fire_on_wreck). Only the two fuel fire branches are guarded;
  other volumes of a wreck still smoke and burn as before.
- Unchanged: a vehicle whose explosion gate is shut still gets its one slow cook-off (ends by 420 s); one
  ammunition fire per vehicle as before. Not run in the game [T] (N-580).

## Wear results: drive train hit cuts top speed; sight and fittings lines removed (2026-12-06)

Owner 2026-12-06: "The wear effects like periscope and torsion bar dont actually do anything beyond text." and
"Set it to speed low and make it 'Drive Train Damaged: Top Speed Cut'". Jobs wear1 (diagnosis) and scrfix1 (build),
commit 25f0d2ec3, file tank/safeties/safety_modules.inc. BALANCE 0zzzzzzzV.
- Suspension result (was: tag mod_susp_gone and red "Suspension damaged: torsion bars broken", no effect): on
  tracked vehicles it now sets movement_limit slow, which caps every gear at 0.45 x the governed top speed for the
  rest of the match (repairs and save / load keep it), and shows red "Drive Train Damaged: Top Speed Cut".
  Vehicles with wheel parts get the tag only (car.inc would reset the limit). New define robz_mod_susp_apply;
  alert robz_susp_no_running_gear.
- Gun sight and fittings (vision blocks, periscopes, hatches): the lines "Gun sight destroyed" and "Fittings
  damaged: ..." are removed. No script action can change vision or accuracy, so the text promised an effect that
  cannot exist. Tag mod_sight_gone and the fittings roll stay as hooks. Engine idea (not built, no engine changes
  for now): an action that sets a weapon spread factor or swaps the vision of a visor.
- Transmission destroyed (found in the same check): on a transmission that was already broken the rule set the
  flag and did nothing, and the crew then repaired it. Now it is destroyed in any case and shows "Transmission
  destroyed"; a repair truck cannot bring it back.
- Not changed: an engine that is already broken stays repairable after an engine wear hit (N-593). Not run in the
  game [T] (N-581).

## Rifle and pistol rounds no longer count toward "Degraded" (2026-12-06)

Owner 2026-12-06: "Halftracks still show the % degraded from rifle fire". Jobs degr1 (diagnosis) and scrfix1
(build), commit 25f0d2ec3. BALANCE 0zzzzzzzV.
- Cause [V]: tank/safeties/penetration_safety.inc (block "tank": tanks, half-tracks, carriers, armoured cars and
  prime movers with prop tank) added 1 point for every bullet that pierced a body, turret or engine volume, with no
  calibre test. With the real plates (open tops and inner faces 0.1 mm) rifle rounds pierce: 10 % "Degraded" per
  pierce, crew bail at 10, knock-out at 11.
- Now only HMG rounds (stuff hmgun or bullet15) add to the count; pistol and rifle calibre (ball, AP, incendiary,
  Kurz, carbine) add nothing and print no "Degraded". AT rifles and shells unchanged. Tag pc_hm, alert
  robz_pierce_count_tag_stale.
- Not changed (owner question N-586): the class bullet rows still roll body break 0.05 and body destroy 0.0225 per
  rifle body pierce, and crew kill 0.10 per seat. Not run in the game [T] (N-582).

## US 203 mm HE shell shows its name (2026-12-06)

Owner 2026-12-06: "the US 203 HE shell is missing localization". Main session, commit f407b2df6.
- The item is "bullet203 us" (set/stuff/shell/bullet203.us.ammo); the text key was "bullet203 us fg", which no
  item forms, so the shell showed no name. localization/desc/mod/ammo/usa/shell.inc now has the key
  "bullet203 us" with the text "203mm HE M106 Shell"; the old key stays, with the same text.
- No game value changed. Not seen in the game yet [T] (N-585).

## Command panel: holster and take on the attack tab; two smoke buttons on the main tab (2026-12-06)

Owner 2026-12-06: "holster and take actions can be moved to the target action group". Jobs actgrp1 (diagnosis)
and actgrp2 (build), commit 7d58bdbda. Files resource/set/panel_control/right_useitem.set, right_attack.set and
right_main.set. Layout only: no action added, removed or renamed, so multiplayer is not affected [I].
- Holster (gc_cp_state_weapon) and take (collect) left the fortification tab for the attack tab, in fixed cells:
  holster column 4 row 1, take column 4 row 2 (cells 3 0 and 3 1), greyed for soldiers when not available.
- That took the last free soldier cells of the attack tab, so "smoke on self" (throw_smoke_mass_on_self) and
  "auto smoke" (auto_throw_smoke_mass) moved to the main tab with no fixed cell: they fill the first free cells
  after the 84 smoke call. A fixed cell there could clash with a vehicle button on a mixed selection (the engine
  does not keep file order for two buttons on one cell). The other two smoke buttons stay on the attack tab, row 3.
- Vehicles: the attack tab is unchanged (smoke launcher, burst mode, auto smoke); the greyed holster no longer
  shows in their fortification tab. uilint: no panel finding. Not run in the game [T] (N-584).

## Editor spawn-all sweep: 5 crashing entities fixed, 0 crashes in 6249 entity names (2026-12-06)

Owner 2026-12-06: "run another copy in the editor and have it spawn every single entity and delete them extremely
rapidly so we know none crash" and "You are to fix each crash as they happen". Jobs spawnall (sweep) and main
session (fixes). BALANCE 0zzzzzzzU.
- Sweep: every entity name in the game copy entity.pak (6249 names) spawned 40 at a time on a flat test map in the
  AS64 editor (instance 3, packed game copy); the next load closes the scene (the delete). Result: 5 stopped the
  editor, 1125 loaded with error lines, 2178 with warnings only, 2941 clean.
- bul-elite-smg skin (commit e6a04c0d1): the def named ita-para-smg.mdl, which is not in its folder; now
  ita-inf-smg.mdl, the model that is there.
- Polish grenade mines grenade_mine_o33 and grenade_mine_z33 (commit 14e8cb6aa): they placed grenade_poland_o33
  and grenade_poland_z33, which exist nowhere ("Cannot link not game_entity object"); they now place wz33.
- jap_army_ig_rifle2 skin (commit 0cffa0c44): no skin.ply in its folder; now a copy of jap_army_ig_rifle1 skin.ply
  (identical .mdl, same material names).
- jap_bunker_can (commit 0a03e000f): its gun_nest "pak40_bun" exists nowhere; the line is commented out and the
  bunker loads with an empty gun nest.
- Deploy: the fixes are merged into the game copy entity.pak by pakpatch.js, which got --add for new files (commit
  51bb07f4c). Retest of the five, one fresh editor each: all PASS; whole sweep after the fix: 0 crashes.
- Wider checks (main session): all 657 humanskin defs have their model and mesh; every placer entity name and
  structure part name not in the mod exists in the base game, apart from the fixed ones.
- Deploy leaves five author note files in the mod root out (owner: "leave out the root text files except .patch
  and 1.pat"; build/deploy/lib.js OWNER_LEAVE_OUT, commit e6a04c0d1): tings to do.txt, godny port notes.txt,
  random spall chances.txt, OMMITED FOR GIT.txt, MACROS.md. Removed from the game copy (each matched the loose
  tree, which keeps them). .patch, 1.pat, CREDITS.txt and mod.info still go out.
- Effect: the five can be spawned, bought and placed again without closing the game; not yet seen in a played
  match [T] (N-577).
- Open: N-556, N-562, N-563 parked by the owner ("Note everything else and leave it for now"); N-564 done;
  N-565 to N-579 (bunker gun, mine tags, mesh repair, non-fatal sweep finds, sweep gaps, sweep junction, game
  check, "copy" files, pak backups).

## Load crashes "Block terminator expected" fixed in 50 defs; LAN test with 9 bots clean (2026-12-06)

Owner 2026-12-06: "Repeat and launch a lan game with a bot of each faction in skirmish until it doesnt crash".
Jobs loadscan (read-only scan), lanloop (LAN loop and fixes), loadfix (found every fix already made).
BALANCE 0zzzzzzzT.
- Cause: when the entity type word (actor, game_entity) arrives after another line, or a block sits where the
  reader cannot take it, the read stops with "Block terminator expected!" (eSDLReader.cpp:510,
  eEntityRaw.cpp:166-170) and the map or match load dies. The lines came from the 2026-12-03/04 crash class,
  selection box and variant wreck jobs.
- 30 machine gun defs (commit 9c3b7b40a): type include first, selection box include after it.
- 19 defs (commit d3192e792): body or class include first again in MG34/MG42 Lafette (6: ger, ger2, ss),
  Type 92 (2), Flak 36 (2), 76 mm M1909 (2), 44M Buzoganyveto (its 2 mm rocket tube armor line now follows the
  class line and still wins) and 5 Japanese trench wrecks (trench_new.inc above the Extension line). Chi-Ri II
  wreck chi-ri_2_xx: a gun volume nested inside the mantlet volume is commented out; the top-level gun volume
  keeps 33 mm.
- np_sdkfz251_10, btr copy (commit 36b14e8fd): the turret_speed_medium35 macro call is commented out. The model
  has no turret bone, so the speed never applied, but its {speed} block broke the read.
- Deploy: every fix above is merged into the game copy entity.pak by the new build/deploy/pakpatch.js (commit
  5ea687aaa), each entry read back equal, no full repack. The stripper now keeps a first-line ;SDL marker
  (commit 6b77e688a); the deployed copy gets it with the next full deploy.
- LAN test (AS64, instance 2, RobZ only): 6v6_lublin Assault Zones, 9 bots one per faction (ger, ger2, ger_ss,
  jap, axis_minor, usa, eng, rus, rus_guard), armies pinned and checked in the lobby.
  Units 1944-1945: loaded in 52 s, ran 5.7 game minutes clean, all 9 bots bought units.
  Units 41: about 2 minutes clean, then stopped on the owner order. Units 42, 43, 44, 45: not run.
- Effect: these units can be bought and spawned again; 15 single-player missions with Flak 36, 3 German missions
  with MG42 Lafette and 3 Japanese missions with Type 92 should load again [T].
- Open: N-555 to N-564 (in-game check, car copy of np_sdkfz251_10, scan gaps, map leftovers, LAN log messages,
  lint rules, deploy marker, tools repo, editor sweep).

## Backups moved out of the mod folder; rule: no backups inside it (2026-12-06)

Owner 2026-12-06: "move the backups out of E:\RobZ Realism\robz realism mod 1.31.0. Make it a rule to not do this
again". Commit 2bb6e2e00. No game file changed.
- Moved to E:\RobZ Realism\backups\from-mod-tree-20261206 (git ignored): .arsenal-undo (18131 files),
  .mapviz-backup (314 files) and nine veterancy_generic.inc.bak; about 18140 files left git tracking.
- Rule from now on: no backup, undo copy or .bak inside the mod folder (tools change in progress in the tools repo).
- Left in place for the owner: files named "copy" that look like original content (N-554).

## Match-load crash fixed: short alias breeds for the Sturmkampfgruppe hero card (2026-12-06, not run)

Owner 2026-12-06: "Do 1" (cardcrash option 1). Job cardfix1. Commit 40f72a602. BALANCE 0zzzzzzzS.
- The German hero card sturmkampfgruppe_hero(ger) (1944) had 543 bytes of content; the game crashes at match load
  on any card content of 512 bytes or more. Its eight pioneer soldiers now use short alias breeds
  mp/ger/skg_sl, skg_p1, skg_p2, skg_p3, skg_fl, skg_mg, skg_ma, skg_at: content 361 bytes.
- Each alias file only includes its original pioneer breed (ger_pzgren_pio_*), so kit, skills, looks and veterancy
  stay one source. Name texts and soldier price rows are added under the alias names, same values.
- The card brings the same: 2 Nebelwerfer with 2 crew each, 2 half-tracks with 9 pioneers each (AT soldier
  included). Price, cost and everything else unchanged.
- Rule from now on: every card's content stays at 511 bytes or less (cardlen.js after every card change).
- Check in game [T]: N-552. Cosmetic leftovers: N-553.

## Wrecks are plain entities again: obstacle block dropped from 8 wreck models (2026-12-06, not run)

Owner 2026-12-06: "wrecks should just be entities, drop the obstacles". Job wreckfix (third pass). Commit 396b9aae7.
BALANCE 0zzzzzzzR.
- Test run 5 (mission b4_06) did not load: the 8 wreck models bl45_x, bs3_x, 105mm_m2a1_x, m30_1938_x, pak43_x,
  pak44_x, tacam_t60_x, tacam_t60_xx had a top-level {Obstacle "wreck"} block (added 2026-12-04) that a plain
  {entity {Extension}} def cannot read ("unexpected token").
- The block, its two 2026-12-04 comment lines and the earlier 2026-12-06 lines are removed; one dated owner line
  stands in their place. Every def that uses these models stays a plain entity (as in commit 58aa83682).
- These 8 wrecks no longer block pathing, as before 2026-12-04; the other wrecks keep their 2026-12-04 obstacle.
- Check in game [T]: b4_06 loads, the 8 wrecks spawn, units path through them (N-546).

## Mantlet pierce hits the gun only; thin turret plate behind 16 mantlets (2026-12-06, not run)

Owner 2026-12-06: "Add a thin plate behind the mantlet if there is not anything there. That is the turret hit box.
Just piercing the mantlet should only damage the gun. It has to go inside what would be the actual turret to damage
the turret. Some models already have a turret piece behind it"; plate armour: "No the plate should be 0.1mm as you
should have already added correct thickneses in that location before". Job mantletplate. BALANCE 0zzzzzzzP.
- Decision 3.1 superseded: the mantlet macros in properties/tank_unarmed.ext tag the mantlet gun group
  ({tags "mantlet" "mantlet_gun"}); 35 tanks whose mantlet counted as turret now take the gun rows only.
- 16 defs whose model had nothing behind the mantlet got a box plate_mantlet in the model (turret bone) and a def
  block {volume "plate_mantlet" {tags "turret" "mantlet_plate"} ... {thickness 0.1}}: a round that goes on into it
  runs the turret rows. tank.inc: no shatter roll on it; new alert robz_mantlet_plate_no_turret.
- Gaps closed (owner 2026-12-06: "do the mantlet fix and wreck fix as you suggest"): su122 mantlet2 gets the mantlet
  tag (N-531); a mantlet also tagged gun rolls one gun break per pierce, not two (tank.inc, N-532); the ju-52 engine
  volume really loses the body tag (N-533).
- Tool: build/mantletplate/mantletplate.js (README.md). Left for later: 24 mantlets on casemates, open mounts,
  hull guns and odd outlines (N-535); stale copies in robz shrapnel canister need gen_copies.js (N-537).

## Explosion death wheel check reads the rear wheels too (2026-12-06, not run)

Owner 2026-12-06: "Add rear wheels to the wheel check". Commit c780f3d8c. BALANCE 0zzzzzzzQ.
- robz_tear.inc define robz_tear_death_wheels: alert robz_tear_death_no_wheel fires only when none of the ten wheel
  bones (wheell wheelr wheell1-4 wheelr1-4) is on the wreck; was the four front ones (BM-13 gave 11 false alerts).


## Mantlets in the gun group lose the turret tag at last (2026-12-06, not run)

Owner 2026-11-29: "move the mantlet to gun group , remove it from the spalling". Job mantletfix (S33 FAIL,
N-520, N-530). BALANCE 0zzzzzzzO.
- 251 tag blocks in 245 vehicle files (169 vehicles) were one string, {tags "-turret mantlet_gun"}; the engine
  reads one string into a new set, so "-turret" removed nothing and the mantlet stayed a turret volume. Now one
  string per tag: {tags "-turret" "mantlet_gun"} (also "-turret" "mantlet" "mantlet_gun").
- A mantlet pierce on these vehicles now runs the mantlet rows (gun break, gun destroy after a big hit) instead
  of the turret rows (turret damage count, turret explosive / destroy / break, turret ammunition fire).
- The dated comment is one line per file above the first changed block; tank_unarmed.ext comments corrected.
  Script for a rerun: build/mantlettags/mantlettags.js (README.md there). Alert robz_mantlet_gun_turret_tag stays.

## Destroyed tanks no longer hop (2026-12-06, not run)

Owner 2026-12-06: "Your pick" to: remove the up part for tanks, keep a small sideways rock. Job launcherfix
round 4. BALANCE 0zzzzzzzN.
- tank.inc light, medium and heavy tank blocks: the whole-vehicle impulse on big blasts and ammo explosions has
  no up part any more; the sideways push is at most 1 m/s (was up to 6). The three _explosion pushes are off.
- Torn parts and turrets still fly; armoured cars, cars, guns and soldiers unchanged.

## Vehicle auto smoke OFF by default for the player (2026-12-06, not run)

Owner 2026-12-06: "Auto deploy smoke should be off by default". Job launcherfix round 3. BALANCE 0zzzzzzzM.
- vehicle.inc define robz_asv: a player vehicle with smoke launchers starts with auto smoke OFF; its button turns
  it ON (tag robz_asv_on) and OFF again. AI and bot vehicles keep it ON. Button hint says so (actionbar.inc).
- Squad auto smoke was already OFF until ordered: no change.
- New alert robz_asv_on_off_both (notes/robz-script-alerts.md).

## Launchers: any piercing round cooks a loaded one off, no blast cook-off (2026-12-06, not run)

Owner 2026-12-06 (N-513): "yes". Job launcherfix round 2. BALANCE 0zzzzzzzL.
- robz_rocket_launchers.inc: any round that pierces the tube of a loaded launcher cooks it off, rifle and MG
  rounds and fragments too (the class 2 test is commented out); a blast on a tube no longer cooks it off (line
  commented out), it still breaks it. One rifle or MG ball round on the rails can now set off a loaded Katyusha.

## Launcher cook-off needs a pierce; light tank big HE row once (2026-12-06, not run)

Owner 2026-12-06 (N-511): "yes but it should require penetration of the ammo if it's loaded as the cutoff
for the no explosion cook off". Owner 2026-12-06: "yes" (Set 226, N-501). Job launcherfix. Records:
E:/arsenal-tmp/wave23/launcherfix.records.md. BALANCE 0zzzzzzzJ, 0zzzzzzzK.
- robz_rocket_launchers.inc: a loaded launcher cooks off on a direct hit only when the round (class 2 and up, as
  before) pierces the tube volume (new {on pierce}; was {on bullet_hit}, before the pen test). HE direct hits now
  only break it; the blast line (E over 4) is unchanged. Any hit still breaks the launcher.
- tank/tank_light.inc: the second, weaker staff(shell_big fg) row is commented out; a big HE hit rolls once.
- New alert robz_rl_pierce_fg (notes/robz-script-alerts.md).

## Hit popups once per hit; first effect test run diagnosed (2026-12-06, not run)

Owner 2026-12-06: "Plan out a testing editor scenario so you can confirm all the blast and penetration systems
are working as intended" and "you are mostly looking for the new script effects added in 1.31".
Job effdiag. Records: E:/arsenal-tmp/wave23/effdiag.records.md. BALANCE 0zzzzzzzI.
- tank.inc define damage_process_bullet_hit: the Hit: popups, hit sounds and dust of a shell hit ran once per class
  row (7 times per hit); now once per hit (tag rhl_once, cleared in tank/tank_light, medium, heavy, armoredcar.inc).
  No chance changed: only sound rolls were repeated.
- New alert robz_hl_once_stale (notes/robz-script-alerts.md).

## Auto smoke: 5 s countdown after stun or knockdown; stopped by bail-out, hull damage, death (2026-12-06, not run)

Owner 2026-12-06:
"the auto smoke needs to delay in its response of at least 5 seconds. It needs to be delayed by the stun effect
and needs to be stopped if the tank bails or the hull becomes destroyed or damaged. For infantry they must not be
dead or knocked out." Correction the same day: "The smoke countdown does not start until the stun or
knockdown ends".
Job autosmoke. Records: E:/arsenal-tmp/wave23/autosmoke.records.md. BALANCE 0zzzzzzzH.
- Vehicle auto smoke (vehicle.inc define robz_asv): launch 5.0-5.4 s after the hit, was 0.5 s; the countdown starts
  when a stun (define crew_shock, new tag robz_stun) has ended and restarts after a new stun; dropped if the crew
  bails, the vehicle is knocked out or a hull part (tag body) is broken or destroyed. 20 s cooldown from the launch.
- Infantry auto smoke (human.inc): throw 5.0-5.6 s after the hit, was 0.5 s; a knocked-down man throws 5 s after he
  comes to; dead, in a vehicle or down 40 s: no throw, the readied grenade is kept. 20 s cooldown from the throw.
- New alerts robz_asv_wait_cap, robz_auto_smoke_none_at_throw (notes/robz-script-alerts.md).

## Price rows for two base game breeds; Johnson MG item; elite squad rules declined (2026-12-06, not run)

Owner 2026-12-06: "make sure the bazooka man and squad leaders have the relavant prices. Johnson is an auto rifle
as already said. We are not doing the elite squad rules".
Script build/pricefill/pricefill.js (job pricefill). Records: E:/arsenal-tmp/wave23/pricefill.records.md.
- soldiers.set: price rows for mp/jap/bazooker3 (type99rifle_at, level_200: MP 20.1, CP / CW 0.6) and
  mp/eng/squadleader2 (em3_mark1, level_201: MP 20.4, CP / CW 0.66), rifle_grenades medium L3. Was no row.
- price_model.inc: johnson_m1941 (Johnson LMG, stuff mgun) in auto_rifle medium; helmet1_jap, cap_eng in helmet.
- No card price changed. Elite squad rules not done (owner declined). BALANCE 0zzzzzzzG.

## Stand MGs on their mount weapons; second PG-1 boat MG abm (2026-12-06, not run)

Owner 2026-12-06, on the question "DS, M1919 and ZB 53 stands onto their own mount versions
(mount accuracy, 9 s reload)? and fix the second PG-1 boat in the same batch": "Yes, mount versions".
Script build/standmount/standmount.js (job standmount). Records: E:/arsenal-tmp/wave23/standmount.records.md.
- degtyarev_stan (+_fix) on ds_mount, browning_stan (+_fix) on browning_m19_mount, zb53_stan on the new
  zb53_mount: mount accuracy, 9 s reload, tripod burst table; DS and M1919 stands range 130 -> 150.
  Vehicles keep ds, browning_m19, zb53. Placed stands in 3v3_malmedy and 8v8_mogilev renamed too.
- zb53_mount in the jam model script, the weapon text and the range scale rules.
- pg1_single gets the pg1 MG abm fix (armor.inc include, local abm_mgun). BALANCE 0zzzzzzzF.

## Weapon macro outliers fixed; rifle grenades 20 % tighter (2026-12-06, not run)

Owner 2026-12-06 on the macrodev audit: "Fix all of them as you suggest for the above."
Owner 2026-12-06: "Increase rifle grenade weapon accuracy by 20%".
Script build/macrofix/macrofix.js (job macrofix), 66 files. Records: E:/arsenal-tmp/wave23/macrofix.records.md.
- abm: k61_fix zenite, k18 and 120mm_l50 howitzer, pg1 MG abm_mgun (+ armor.inc include), Black Prince abm_high,
  five car guns abm_low_v4 (define added to car.ext).
- Weapon outliers: orita burst_short, suomi_m31r 700 rpm, 4 SMGs accuracy_smg_low (form only), johnson and sks
  automatic rifle accuracy, em3 and de_lisle zeroing off, 75mm_41m_vet, 37mm_bofors, 25mm_1934, 37mm_l40, 47mm_m47_32.
- maxim, maxim_inv, breda_safat88 on accuracy_mgun_mount (Breda also the tripod burst table).
- 22 direct-fire howitzers RelaxationTime 0.0001; 6 AA guns RelaxationTime 0; breda_m35, fka_wz, bofors_36m
  AimingTolerance 0.1; 128 mm pair and 76mm_m43 zeroing by the range_ macro; doublebazooka spreading 4.
- Rifle grenades (5 launchers): every spreading / 1.2. BALANCE 0zzzzzzzE.

## Rifle family classes, lunge mine, sniper CW, Japanese snipers, rifle grenade CP (2026-12-05 / 06, not run)

Owner 2026-12-05: "okay implement the rifle pricings. grenadier is a grenader launcher"; "johnson light machine gun
is an auto rifle"; "lunge mine gets kamikaze values. Snipers to their own cp". Owner 2026-12-06: "Add that japan gets
a 20% flat mp discount on snipers. Give their snipers 1 of the tree buildables."; "for cp suggestions. Do 1, 2, 3.
Adjust at prices charts by the change to rifleman pricing." then "no ignore the at pricing changes".
Records: E:/arsenal-tmp/wave23/rifleclass.records.md. Scripts build/rifleclass/ (job rifleclass). Every figure [T].
- Rifle grenade launchers em3_mark1, type99rifle_at, type99rifle_he -> rifle_grenades medium; Johnson LMG -> auto_rifle
  medium; sks -> new rifles tier high_fast (rule B 1.7331); g41b -> rifles high; m91_carcano -> rifles low.
- 31 card prices: eng rifle grenadier squads + 14, jap riflemans (rifle grenadier) + 8 to + 11, usa paramarines + 32
  to + 38, devils_brigade + 16, paramarine3 + 16; jap snipers 75 -> 60.
- Lunge mine at kamikaze values (mp 6, cp 0.25, cw 0.25, row level_11_v2). Sniper CW = own CP (8 defines).
- Japanese snipers: model rule class_mp_factor 0.8 (new calculator form), 1 tree each (4 breeds).
- rifle_grenades CP L6-L10 medium / high 1.93 2.44 2.97 3.52 4.09, low_jap L3 0.58 (game rows already held them).
  Panzerfaust add-on CP: no change (the calculator never adds it). AT MP tables unchanged (owner withdrew it).
  BALANCE 0zzzzzzzD.

## Breda-SAFAT and Type 92 magazine 250, Breda-SAFAT card price, T-70 prices (2026-12-05, not run)

Owner 2026-12-05: "Adjust breda safat and type 92 heavy mg to max ammo of 250. Increase breda safat price to
mg34 stan/laffette price. Check breda saffat abm. Increase t70 prices by 20mp."
Records: E:/arsenal-tmp/wave23/mgcap.records.md. Script build/mgcap/mgcap.js (job mgcap, 10 lines in 10 files).
Every figure [T].
- Correction (mgcap2, build/mgcap/mgcap2.js), owner 2026-12-05: "no the safat and type 92 keep the same total ammo as
  the laffetes have but their magazine size was to go to 250". The 250 is the magazine. Breda-SAFAT on stand: belt in
  the gun 1000 -> 250, box 1000 -> 500, belt change 9 s (was the pattern 5 s). Type 92 HMG (type92_stan,
  type92_stan_mohpa): magazine 30 -> 250, reload 1.5 -> 9 s, box 480 -> 500. Total 750 each = the MG 34 Lafette (gun
  250 + box 400 + 100 AP). Type 1 HMG stands unchanged (30 + 480, 30 + 1000; their weapon keeps 30 and 1.5 s by its
  own lines). Italian supply cap for the Breda belt 200 -> 250 (German MG belt cap); a refill brings gun + box back to
  250, as on the Lafettes.
- Breda-SAFAT card (axis_minor, 1944 list) cost and score 75 -> 130 = the ger 1944 MG 34 Lafette card (buy 1).
- T-70 cards + 20 MP, score = cost: rus 1942 280 -> 300, 1943 280 -> 300, 1944-45 230 -> 250, rus_guard
  t70_guard 330 -> 350. Hero cards (stalins_gamble_hero) unchanged.
- "abm" (accuracy_by_motion macros): no tripod or stand machine gun of the mod has one, the Breda-SAFAT neither;
  nothing changed. BALANCE 0zzzzzzzC.

## Interim rifle shot times and rifle price tables (2026-12-05, not run)

Owner 2026-12-05: "store this as a note. For now just move all bolts actions to 1.4 seconds except the lee enfield.
Adjust for veteran appropriately. Adjust snipers to the similar rifles. SKS and johnson to 0.4 fire rate. Then
recalculate the rifle firepower and apply the pricing table. Show me firepower and price of an array of german squads"
Records: E:/arsenal-tmp/wave23/boltprice.records.md. Scripts build/boltprice/boltprice.js (23 rifle files) and
boltprice_model.js (price_model.inc). Notes: notes/robz-rifle-fire-rates.md (new), robz-price-model-current.md
section 11.000. Every figure [T].
- Bolt rifles at 2.2 s go to 1.4 s like the Mauser and Mosin: ZB vz.24, FEG 35M / 43M, Steyr M95, the Carcanos,
  Finnish M39, M1903, Type 38 (and bayonet), Type 2, Type 44 carbine. Their vets 1.65 -> 1.05 s. Lee-Enfield (No.4
  1.0 s, vet 0.75) unchanged. Reloads and magazines unchanged.
- De Lisle: single shots (automatic fire removed), 0.6 -> 1.4 s. Mosin elite sniper 0.84 -> 1.05 s (x0.75 of the
  plain sniper rifle); every other sniper rifle was already at its plain rifle time. SKS and Johnson rifle 0.6 ->
  0.4 s (the Johnson LMG is unchanged).
- Rifle prices by rule B after the new firepower: rifles medium MP 10 .. 24 -> 8.5 .. 18.5, high 9 .. 24 -> 10 ..
  22, vet (L5-L10) 14 .. 24 -> 11 .. 16. 170 cards in 24 unit files (167 cheaper, 3 dearer), all armies -6.3 %.
  Calculator rules file: comment only.

## German MG ammunition, the two load defects, loads with no source (2026-12-05, not run)

Owner 2026-12-05: "For weapon loads adjust german mg ammo, fix the defects. Look at GoH and mace for the other
ammo loads you did not find a source on. Otherwise make an educated guess."
Records: E:/arsenal-tmp/wave23/vehloads2.records.md. Script build/vehloads/vehloads.js (rows own: 2), 94 vehicle
defs and includes, loadgate regenerated. Notes: notes/robz-vehicle-loads.md. Every figure [T].
- German MG on board (box + loaded) set to the sources for 80 units, AP belt 40 % of the total: Tiger E 3250 ->
  4800, Tiger II 6150 -> 5850, Panther 1650 -> 5100 (D, A) / 4800 (G), Pz IV 1550 / 1850 -> 2700 to 3150,
  Pz III 2550 -> 3750 (N 3450), StuG III G 1350 -> 600, Elefant 2650 -> 1200, Pz I B 2500 -> 1525, 251/1 drums
  2500 -> 2010. No box enlarged, no MG item added.
- Brummbaer (both): the gun loaded the sFH 18 round "bullet150 ger fg"; it now loads the gers round of the box.
  np_sdkfz234_3: the gun line was there ({Weapon ...}, read case blind); box fg 40 -> 39, on board 50.
- Loads with no source before: GoH [G] and MACE [M] figures (GoH loads are real figures, 12 of 14 checked exact)
  or the nearest relative [E]: StuG III F 54 -> 44, StuH 42 37 -> 36, 234/1 490 -> 250, 250/7 63 -> 42,
  250/10 101 -> 216, 251/10 161 -> 168 [W], 251/17 510 -> 600, Sd.Kfz. 8 flak 41 -> 40, Sd.Kfz. 7/2 1008 -> 300,
  Flakpanzer I 350 / 410 -> 320, Pz 756(r) 93 -> 80, Pz 38(t) Aufkl. 485 -> 330, Grille 19 -> 15, AS42 47/32
  41 -> 70 [E], M15/42 contraereo 1720 -> 640 [W]. fiataa35 and 3ro kept.

## Light mortar prices: knee mortar and British 2 inch by formula (2026-12-05, not run)

Owner 2026-12-05: "no the knee mortar is light_mortar medium. as is the british 2 in if it has he. The Germand and
American light mortars are fixed price" Records: E:/arsenal-tmp/wave23/pricetune2.records.md. 16 card prices in 9
unit files, price_model.inc, 18 ;{price} lines by pricecheck --sync.
- Japanese knee mortar priced as a light mortar (was a rifle grenade launcher): 44-45 buys 23 20 17 14 12 ->
  46 40 35 29 23; 42-43 single card 23 -> 46; type89_section (3 knee mortars) 143 -> 203.
- British 2 inch: light mortar when the man carries HE, smoke only otherwise. light_mortar_eng (2-man team) left
  the hand priced class: 170 -> 49 (43-44: 140 -> 49). eng paratroopers 263 -> 240, drop 315 -> 288 (their
  mortar man carries smoke only).
- German 5 cm and US 60 mm light mortars unchanged (hand priced). Calculator rules file: same rows.

## Price model tune: snipers, flame, M3 carbine, knee mortar and AT rifle sequences (2026-12-05, not run)

Owner 2026-12-05: "Adjust the price-model-current. Sniper should go 30, 30, the follow mg medium. Carbines epcial
can just be carbines high. flame gains 1 mp per skill level. Also japan mortar buy and soviet at rifle buy use the
single buy modifier and then sequence down to half the starting cost after 5 buys." Records:
E:/arsenal-tmp/wave23/pricetune.records.md. 112 card prices in 21 unit files, price_model.inc, 128 ;{price} lines by
pricecheck --sync.
- Snipers medium MP 30 30 35 45 50 52.5 55 57.5 60 62.5 (was up to 80): single sniper 105 -> 79, jap and Finnish
  90 -> 75, usa 83 -> 68, ger2 109 -> 83, rus 2-man 120 -> 100, rus_guard 140 -> 105; 31 squads with a sniper
  10 to 21 cheaper. 74 cards.
- Flame medium MP 40 41 ... 49 (+1 per level, was 40 at every level): flamers +1 to +4, squads +1 to +5. 26 cards.
- M3 grease gun priced as carbines high (special tier commented out): no MP card moved.
- Japanese knee mortar: single buy x 1.15, then 100 87.5 75 62.5 50 %: 44-45 sequence 40 20 20 10 10 ->
  23 20 17 14 12; 42-43 single card 90 -> 23. No longer a hand priced card.
- Soviet AT rifles: single buy x 1.5, same percent list: rus 43-45 sequence 44 40 40 35 31 -> 66 58 50 41 33;
  rus 41-42 47 -> 71; rus_guard 67 -> 101.
- Calculator (ARSENAL tools/pricecalc): new {single_buy} rule, test section 11.

## Owner list of the findings sort done: SS tripod card cp, wreck mantlet, dead lines (2026-12-05, not run)

Script build/leftfix/leftfix.js (job leftfix, rerun safe, --check writes nothing). Owner 2026-12-05: "Do all
suggested. Fix the ones you left unchanged as you think best." Records: E:/arsenal-tmp/wave23/leftfix.records.md.
- ger_ss vehicles_44.set: SS MG 42 tripod and ZB 53 seq cards cp 10 -> 5, as every other MG tripod card.
- sdkfz182b_xx wreck: mantlet 0 mm -> 117.4 all sides (the live King Tiger Porsche mantlet).
- soldiers.set: card mp/eng/eng_elite_tankcommander (no breed, named by nothing) turned into a comment.
- t20_fin.def: (mod "mp" {item "tow_rope" 1}) turned into comments; no tow_rope item exists anywhere.
- 5 skirmish missions 02b_*: the dead task action all_flags (no such task, base the same) turned into comments;
  the mission plays as before.
- 10 Sd.Kfz. 251 models (btr/ and car/): bone pivot_back added, 2.92 m behind pivot_front as in the base 251;
  the wheelbase was the 5 m default (wider turns). Drive test needed.
- Terrain effects (11 files): the never-run branches stuff mortar_ab_light / mortar_smoke turned into comments.
- 3ro doorback, m4a1_76w / m4a1_76w_eng open_driver: base token taken off (the models have no such door).
- Left: 5v5_road_to_bagstogne_day combat.mi 17 flags (combat has no bots and scores by kills; nothing breaks).
## Historical on-board loads of vehicles: German sweep, Axis minor follow-up (2026-12-05, not run)

Script build/vehloads/vehloads.js (job vehloads, rerun safe, read only without --apply). Owner 2026-12-05: "Use
historical loads for the vehicles." Tables and sources: notes/robz-vehicle-loads.md, notes/robz-axis-minor-ammo.md.
- Counting rule: on board = box + rounds loaded in the weapons. pz6e and pz6e_ace were 92 already.
- German: Pz II F 390 -> 180, Luchs 390 -> 330, Sd.Kfz. 222 210 -> 180, Sd.Kfz. 231 500 -> 200, 250/9 490 ->
  230, Hetzer 59 -> 41, Jagdpanther 66 -> 57, Nashorn 66 -> 40, Brummbaer 34 -> 38, Kugelblitz 1150 -> 1200,
  StuG III E 45 -> 50, Puma 60 -> 55, 234/3 60 -> 50, 234/4 49 -> 36, Wespe 44 -> 40, Pz III L/60 92 -> 84,
  Pz III E 132 -> 125, Pz 38(t) 101 -> 90, veteran Tiger 98 -> 92, King Tiger ace / vet 90 / 88 -> 86, King
  Tiger Porsche 78 -> 80, and one-round fixes (Panther, Pz III L/42, StuG IV, Marder III H).
- Axis minor: Turan III and Zrinyi I 83 -> 52 [E]; the earlier fixes one round (clip) lower; MG totals to the
  sources (Csaba 3000, Panhard 3750 with 1500 AP, AB 41 1992, Toldi IIa 3200, Turan I 3000, Turan II 1800).
- Special rounds kept, none added. Loadgate tags regenerated. dupcheck, pricecheck, scorecheck OK.

## Mod findings sorted: dead map entities, boarder and anim names, SS tripod card, wreck turret (2026-12-05, not run)

Script build/sortfix/sortfix.js (job sortfix, rerun safe, --check writes nothing). Owner 2026-12-05: "fix issues
and build tools as needed". Records: E:/arsenal-tmp/wave23/sortfix.records.md. No pack, nothing run.
- 5v5_december, 5v5_disaster, 8v8_forest2 battle_zones.mi: 59 flag star entities "side_star" (no def exists in
  the mod, the base game or the published RobZ) and their Link lines turned into comments; the game skipped them.
- 2v2_gsm_westland battle_zones.mi: 7 Link lines to flag stars that are gone turned into comments.
- 3v3_russy_2 battle_zones.mi: two chickens had MIDs already used (30, 130); now 176, 177.
- m3grant.def: right boarder base close_gunner (no such sequence) -> close. m19.def: seat_sd222_gunner2 ->
  seat_sd222_gunner_2 (the real animation name).
- human.inc:2210: call to the missing handler hand_right removed (comment, brace kept).
- ger_ss vehicles_44.set: the 4 seq calls pass cw(2) cp(10); the macro read "10w" / "10p" before. SS MG 42 tripod
  capture weight 10 -> 2 (BALANCE 0zzzzzzz4).
- sdkfz182b_xx (King Tiger Porsche wreck): turret and turret2 plates 0 -> 80 round, front 100, top / bottom 40.
- Checked, not changed: the type94 mortar defs of the base game are removed by the 1.pat deletes (refcheck row
  is a tool fault); side_star, boarder doors and terrain branches left as listed in notes/robz-open-items.md N-330.

## Axis minor shell loads by historical stowage, towed guns on the German class loads (2026-12-05, not run)

Script build/axisminorammo/axisminorammo.js (job axisminorammo, rerun safe, read only without --apply). Full
table and sources: notes/robz-axis-minor-ammo.md. No pack, nothing run.
- Owner 2026-12-05: "Check that axis minor have accurate amount of shells in total and of each type in their
  inventory by historical cases. Cannon classes have fixed amount use Germany as a reference".
- 43 units of the axis_minor list audited: 8 OK, 24 fixed, 11 unsure (left for the owner).
- Vehicles to their historical stowage: Csaba 1350 -> 200, Panhard 500 -> 150, Nimrod 160 -> 640, Semovente
  75/18 36 -> 44, BT-42 24 -> 50, Toldi I 320 -> 208, Toldi IIa 57 -> 55, Zrinyi II 36 -> 52, Turan I 57 -> 101,
  Turan II 60 -> 52, TACAM T-60 63 -> 44, TACAM R-2 63 -> 30 (21 HE / 9 AP), Semovente 90/53 and vet 26 -> 8.
  Hungarian Tiger and Panther take the German Tiger E and Panther G loads.
- Towed guns on the German load of their class: Scotti 20 mm 108 -> 240, 37 mm Bofors 105 -> 21, Resita and
  elite Resita 60 / 35 -> 19, 90/53 30 -> 20, 155 mm C 17 S 5 -> 12, 149/40 20 -> 3, 210/22 18 -> 2.
- Defect: the 149/40 towed gun had the 210 mm gun file, which could not load its 149 mm rounds; now 149mm_obice.
- No special round added; special rounds already carried kept at most at the German count of the class.

## Burnt soft units on multiplayer maps are wrecks; K18 barrel (2026-12-05, not run)

Script build/softwrecks/softwrecks.js (job softwrecks, rerun safe, dry run without --write); mpwrecks.js has a new
mode --soft-burnt. No pack, nothing run.
- Owner 2026-12-05, asked "shall I convert the 38 burnt soft units to wrecks and correct the K18 live barrel?":
  "fix them".
- 38 trucks, armoured cars and a gun that the map editor had saved burnt out are now wreck entities: 3v3_burnt
  and 4v4_burnt 15 each, 3v3_tobruk_outskirts 3, 4v4_satsinsgerad 4, 2v2_the_hill_138 1. They no longer burn,
  explode or carry crew; live trucks and guns on the maps are untouched.
- Leftover inventory and AI blocks of units that are now wrecks (116 + 2, also from the tank and plane job) are
  commented out.
- 17 cm K 18: barrel 3 to 59 mm and cradle 0 to 7 (as the 17 cm Kanone), wreck the same. Pz III turret
  emplacement barrel 3 to 26 mm (as the Pz III 5 cm gun).
- 4v4_gold_rush: the King Tiger wreck that named a missing entity now shows (sdkfz182b_xx).

## Wreck and soft-object plates: no more bounces off wrecks, boats, carts, tents (2026-12-05, not run)

Script build/wreckplates/wreckplates.js (job wreckplates, rerun safe, dry run without --write). No pack, nothing run.
- Owner 2026-12-05: "Some wreck or look like wreck entities like the truck on medvedovka would bounce shots. Is that
  fixed now?" then "check other issues like this".
- dtruck1 (the Medvedovka truck): the 12-03 fix works by the code. Its ray cast is off for area "body" and both
  volumes read 3 mm; before, the ray cast read a 2.4 m solid box as about 720 mm of steel, so everything bounced.
- 49 soft vehicle wrecks (_xx of trucks, cars, half-tracks, armoured cars, guns) had plates thicker than the live
  unit: each such volume now has the live figure (Blitz and ZiS-5 bodies 5-7 to 2, Willys 5 to 1.5, Flak 41 40 to
  10 and 7, K18 turret 50 to 7, sFH 18 15 to 10, 7, 4, half-track and armoured car wheels 5-8 to 2 or 0.5 ...).
- 16 soft scenery objects read as solid blocks by the construction ray cast: ray cast off for area body and a real
  board or sheet figure: boats new_boat 1-3 and boat1, carts telega and telega_gals01, box_sentry, benches
  new_bench and wood_bench (2), tent-01 and camp_afric cloth (0.01), spade (1), fence3m2_gate (3), box_metall1 (2),
  broken water_tankage_x (6, was read 239-543 mm) and coil_box1_x (50 to 6, like the intact one).
- 20 of those defs had no mod copy: copied as text from the base game to the same path (no models or textures).
- Not changed, listed for the owner: crates, barricades, barrels, beams, stair and shelf tubes, sandbag debris and
  other broken states; plane wrecks (0 mm, shots pass); 38 editor-saved destroyed cars, trucks and guns on 5 MP maps.
- dupcheck OK; brace balance and line endings kept (checked by the script on every file).

## Multiplayer maps: every placed tank and plane is a wreck (2026-12-05, not run)

Script build/mpwrecks/mpwrecks.js (job mpwrecks, rerun safe, report only without --write). No pack, nothing run.
- Owner 2026-12-05: "Make all planes and tanks on multiplayer maps destroyed".
- 108 placed units in the map files of 17 multiplayer maps (no mode .mi file the game loads places one): 85 tanks
  (tank_light / tank_medium / tank_heavy folders, tank destroyers and assault guns included) and 23 planes.
  51 were live units (abandoned, Player 0), 57 were the editor-saved destroyed form (live def with a _xx skin).
- Each is now the wreck entity <name>_xx, as base maps place burnt-out tanks (3v3_river_bank, 2v2_ramelle): same
  uid, Position, rotation and tilt (xform), Constrain, TexMod, UseDecal; one dated comment line per block. Player,
  MID, Able, crew seats, components, fuel, ammunition, armour wounds dropped: a wreck is a plain game_entity with no
  crew, repair, capture, score or RobZ script (no cook-off, fire or explosion at start). Collision from the model.
- Not changed: cars, trucks, armoured cars, half-tracks, guns; existing _x / _xx wrecks; units in .mi files the game
  skips (0.mi 01.mi mission.mi test.mi: no game card). No unit was named by a mode script (MID or Link); the .mi
  {Tags ... <uid>} lines still find the wreck by its uid.
- milint before / after the same (23 findings, none new); dupcheck OK; brace balance and CRLF kept.
- All [T]. Open items N-300 (settles N-249 point 2). BALANCE 0zzzzzzy. Records
  E:/arsenal-tmp/wave23/mpwrecks.records.md.

## Earth-bank hedgerows get their own names: bush_nor_06_bank, bush_nor_07_bank (2026-12-05, not run)

Script build/bushbank/bushbank.js (job bushbank, rerun safe, --check). No pack, nothing run in game.
- Owner 2026-12-05, asked "Shall I rename the hedgerow pair to bush_nor_06_bank and bush_nor_07_bank so both
  exist?", answered: "1 yes".
- The names bush_nor_06 and bush_nor_07 each had two defs of different objects: the soft bush in
  entity/flora/new (loads, unchanged) and the earth-bank hedgerow in entity/new_entity/flora/bush (construction,
  the 12-03 ground armour; never loaded). The hedgerow defs are renamed (git mv) to bush_nor_06_bank.def and
  bush_nor_07_bank.def in the same folders, so both objects now exist. Model files and the relative Extension
  line stay; one dated comment line added to each def. Content otherwise unchanged.
- bush_nor_06_a / 07_a (new_entity copies) are soft bush variants (bush.inc), not bank variants: left as they are.
- No map, mission, set, script or other def names either object (text and binary map files searched): nothing
  else had to follow. New maps place the bank as bush_nor_06_bank / bush_nor_07_bank.
- build/dupcheck/allow.txt: the two bush_nor_06 / 07 rows removed. dupcheck: 77 names, 25 allowed, 0 FAIL -> OK.
- All [T]. Open items N-295 (N-256, N-290 updated). BALANCE 0zzzzzzx. Records
  E:/arsenal-tmp/wave23/bushbank.records.md.

## RobZ copies of duplicate entity defs win: Type 94 90 mm mortar loads; duplicate guard (2026-12-05, not run)

Script build/robzwin/robzwin.js (job robzwin, rerun safe, --check); guard build/dupcheck/dupcheck.js + allow.txt.
No pack, nothing run in game.
- Owner 2026-12-05: "make robz files win, adjust as needed". The base e2 pak defs -vehicle/cannon/mortars/type94.def
  and x/mortars_x/type94_x.def, type94_xx.def (vanilla 81 mm sGrW 42 stand-in) sorted before the RobZ copies in
  -vehicle/mortars/type97mortar/ and won. 1.pat (and the loose .patch copy) now delete the three base files, the
  way the mod already deletes captureflag.set. The RobZ Type 94 90 mm (brandt.mdl, 90mm_type97) now loads in the
  five single-player maps that place it (04_usa-philippines, khalkhingol, singapore, iwojima, okinawa).
- type94.def box ammo "ammo mortar fg" 120 -> "ammo mortar90 fg" 120: the old item is the base round the 90 mm
  gun (filling mortar90) cannot load. Count kept.
- Other duplicate names: the copy that loads is already the meant RobZ one (Sd.Kfz. 251 btr copies, T-34 wrecks,
  bur, haversacks, flak 36 shells, browning wreck, beret_eng) or the clash is listed for the owner (bush_nor_06/07
  earth bank, tree and vickers_mgun item defs, three Japanese headgear copies). Nothing deleted or renamed.
- New guard build/dupcheck/dupcheck.js: every entity name with more than one def, which wins, whether they differ;
  exit 1 when a mod def loses to a base def or two RobZ defs differ in text and the name is not in allow.txt.
  Now: 79 names, 27 allowed, 0 FAIL -> OK.
- All [T]. Open items N-290 (N-252, N-256 updated). BALANCE 0zzzzzzw. Records
  E:/arsenal-tmp/wave23/robzwin.records.md.

## Airborne spawner sound corrected; kit items with no entity; Sd.Kfz. 251/10 macros (2026-12-05, not run)

Script build/kitsound/kitsound.js (job kitsound, rerun safe, --check). No pack, nothing run in game.
- Owner 2026-12-05: "We moved the airborne sound remember?". tank.inc, blocks airborne_spawner,
  airborne_spawner_m1_57mm, airborne_spawner_m8_howitzer: the paradrop loop (flying_sound environment/paradrop,
  untouched) is again the only sound of a drop. Links move, engine, engine_end, exhaust, idle -> new silent
  folder sound/vehicle/silent (folder.set + silent.wav, 0.5 s of zero samples, volume 0, no movement signal).
  Corrects the snowpath entry below, which pointed them at the plain tank engine and track sounds. Not
  commented out: the tank block links move and idle again at spawn, and play_sound takes the first link of a
  name, so removing the lines would bring back the tank idle loop and track clank.
- Owner 2026-12-05: "Replace the kit items with no entity". 12 stuff files named an entity with no def
  (refcheck REF_STUFF_ENTITY_MISSING, now 0): body/bandoliers armor_folgore_mg -> bandoliers (the def that
  shows that model); head/jap_army_helmetN_hatimaki (N = 1, 3 to 11) -> jap_army_helmetN (no helmet with
  headband model exists; the plain helmet of the same number); mortar81.d832.ammo ammo_mortar81_d832 ->
  ammo_mortar81_sm (the 81/82 mm smoke round entity). Worn by: mp jap charger_rifle (helmet1),
  charger_smg (helmet6); the rest and the D-832 round have no user.
- Owner 2026-12-05: "fix issues and build tools as needed". np_sdkfz251_10 has two defs; the btr copy loads.
  Added there the two lines only the car copy had: ("turret_speed_medium35") (turret speed 0.0035) and
  ("ger_1x11_sight_visor1") (main visor vision tank_main_ger_1x11). Car copy kept.
- All [T]. Open items N-285 (N-255, N-256 updated). BALANCE 0zzzzzzk. Records
  E:/arsenal-tmp/wave23/kitsound.records.md.

## Snow path removed from pather.set; airborne spawner sound paths (2026-12-05, not run)

Owner 2026-12-05: "Remove the snow path"; earlier the same day: "Clear up log errors". Script
build/snowpath/snowpath.js (job snowpath, rerun safe, --check).
- resource/set/pather.set: the 13 active "snow" Terrain lines commented out, as the base game file has them
  (human, animal 0.8; tank, tank.light, amphibia, armored, vehicle.large, vehicle.small, moto, cannon.large,
  cannon.small, cannon.carried, cannon.micro 0.6). The engine has no ground type snow, so each line fell back to
  type 0 undef and set its cost (559 log lines "unknown terrain_pp type - snow"). Undef cells now block these 13
  profiles again (engine default cost -1), as in base. Snow surfaces carry a built-in movement type [I], so their
  cost was never set by these lines and does not change.
- resource/set/interaction_entity/tank.inc, blocks airborne_spawner, airborne_spawner_m1_57mm,
  airborne_spawner_m8_howitzer: sounds vehicle/tracks/1 and vehicle/engine/1 (no such files, 24 log lines) ->
  the plain tank defaults of tank/general_scripts_defines.inc (tracks/trackclank, engine/tank, tank_end,
  tank_up). flying_sound environment/paradrop unchanged. No script branch added.
- All [T]. Open items N-255. BALANCE 0zzzzzz. Records E:/arsenal-tmp/wave23/snowpath.records.md.
- Corrected 2026-12-05 (job kitsound, owner: "We moved the airborne sound remember?"): the five airborne
  spawner links now go to the silent folder vehicle/silent, not the tank sounds; see the entry above.

## Game log clean-up: missing crater, smoke material, wrong spawn and ammo names (2026-12-05, not run)

Owner 2026-12-05: "fix issues and build tools as needed", "Clear up log errors"; on smoke: "add some transparent
material". Script build/logclean/logclean.js (job logclean, rerun safe, --check). No gameplay value changes.
- crater_small_land: its only def sat under resource/texture, where entity names are not read, so 23 terrain effect
  lines spawned nothing. Copy of its 6 files at entity/landscape/cut_entity/crater_small_land (original kept).
- Smoke zones (smoke_zone_body.inc, smoke_zone_body_2.inc, smoke_zone_big, smoke_zone_wp, smoke_zone_wp_small):
  {material "dummy"} uncommented. dummy is empty (engine default values); collider smokezone and able unchanged.
- Spawn names with no entity: ice.inc ex_fg_medium_mortar_w; explosive.inc x2 ex_stone_hit_br_small; human.inc
  bloodsparks_small2; rock.inc grenade_at_shellhole, grenade_shellhole (spawn does not split #ground).
- Flak 36 37 mm shells (-ammo/-ger defs): stuff tags bullet37 ger zenite (fg), the underscore matched no ammo.
- np_sdkfz234_4.def: enumerator extender commented out (the model has no number bones). Test map multi/test: breed
  mp/ger/fallschirm_pzfst (gone) -> mp/ger/ger_fallschirm_pzfst_stg.
- Left for the owner: pather.set snow lines, tank.inc airborne spawner sound paths, 32 duplicate entity defs.
- All [T]. Open items N-254 to N-256. Records E:/arsenal-tmp/wave23/logclean.records.md.

## Ostfront (ger2) engineering truck: shovels added; truck and mine disposal at 1.5 x other sides (2026-12-05, not run)

Owner 2026-12-05: "Add missing shovels to ostfront engineering truck, its engineering truck and mine disposal experts
should be 150% of other factions prices", then "ostfront is ger2. Add a rule to this".
- blitz3_6eng_ger2.def (the ger2 engineering truck, card blitz3_6eng_ger2): {item "trench_spade" 10 {cell 2 4}} added,
  as every other engineering truck carries (blitz3_6eng, bedford_eng, gmc_eng, zis5eng, isuzutx40_eng). That was the
  only item missing; its two extra barbed wire kits stay. Crew (vehicle_supporter) and ost_saper kits already match.
- Prices from a new price model rule (price_model.inc and tools/pricecalc): side_factor "ger2_ostfront_engineers" =
  1.5 x the price the other sides pay for the same card kind in the same years; new hand priced class engineer_truck.
  ger2 sappers (mine disposal, 2 men) cost 100 -> 105 (all seven other sides pay 70 in 1944-45); ger2 engineering
  truck cost 250 -> 375 and kill score 250 -> 375 (every other side pays 250). CP and cooldown unchanged.
- Standing rule: Ostfront = side ger2. pricecheck --sync / --check OK (769 cards), scorecheck --check OK.
- Notes N-270; BALANCE 0zzzzzy; notes/robz-price-rule.md; records E:/arsenal-tmp/wave23/ostengineer.records.md.

## Check and Fix findings: eight small data fixes, Wanze launcher built (2026-12-05, not run)

Owner 2026-12-05: "Apply fixes and update tools". Fixes from the verified issue review
(E:/arsenal-tmp/wave23/issuecheck.records.md). Script build/issuefix/issuefix.js (job issuefix, rerun safe, --check).
- sound/sound.set: loudness "engine" added (20 0, as "default"); engine sounds name it, it was missing (N-138).
- New set/stuff/bazooka/panzershreck6.weapon: six-tube vehicle Panzerschreck for the sdkfz301wanze. The def named
  it but it did not exist (crash when a Wanze spawned). Panzerschreck values, six rounds loaded.
- fiat35.def: ammo_box_inf_axm (no such item) -> ammo_box_small_axm.
- set/ability/health.set: level 275% = 1.625 (rus elite4, elite5, elite6 use it; the perk was ignored).
- jagdtiger.def, jagdtiger_ger2.def: driver hatch base sequence open_driver back (base game lines).
- m15_contraereo.def: gunner and charger boarding doors door1(emit1) door2(emit2) (the links were dead).
- town_wall_cr2.def, town_wall_cr3.def: climb volume renamed to the model name ..._1vol.
- set/multiplayer/units/_macros.inc:535: {info "%vehicle1"} quoted (guard BM-8-48 card info).
- Quick check after: no crash class, the 2 town wall rows gone. All [T]. BALANCE 0zzzzzw, open items N-252, N-253.

## Single-player skirmish missions: remaining issues fixed, bombs on real figures, Il-2 VYa-23 (2026-12-05, not run)

- Owner: "Fix the remaining mission issues". New build/singleonly/remain.js (rerun safe, --check, alerts
  robz_rem_*); verify.js part 9; ammofit.js reads guns carried as items and placed by id; texfit.js reads worn
  equipment pictures and CRLF comments.
- Missions: 1555 TexMod lines the engine clears commented out (0 left); zone mission_inf -> mission_inf_act in
  normandy, crete, narvik, balaton, caroline (20 lines); texts officer_capture1 (kharkov) and
  officer_enemy_coastbattery (crete) added [E]. Wrong-kind ammunition: 0 (the 179 were a reader gap).
- Bombs on real figures and the cubic blast rule: air_bombju87 and air_new_bomb = SC 250, air_bomb_500lb = AN-M64.
- Il-2: new gun 23mm_vya (VYa-23) replaces the MG 151/20 stand-in. bf109g: bomb line with no dropper out.
- properties/tank_unarmed.ext: "emit_on_sink blast_check" -> "emit_on_sink" (log Unknown props).
- milint 153 -> 133. Flak 41 unchanged. All [T]. Notes: robz-singleplayer-missions.md part 16, BALANCE 0zzzzzv.

## Single-player skirmish missions: the mod by bro918 merged in, plane weapons, Flak 41 weight (2026-12-05, not run)

Owner 2026-12-05: "Integrate this mod that fixes them. F:\SteamLibrary\steamapps\common\Men of War Assault Squad
2\mods\vanilla skirmish missions for robz  Then update any weapons and vehicles to robz standards.  Fix any other
edge errors  Fix flak 41 weight".
- Mod "Vanilla Skirmish Missions for RobZ" (bro918, Workshop 2299577549, made with RobZ 1.28.1): 42 of its 50
  missions merged 3-way into the RobZ missions (8 came out equal); 238 conflict hunks taken from the mod; the RobZ
  ammunition, breed, in-place and include work kept elsewhere. 18 breeds RobZ lacked copied (16 unused by any
  mission). Credited in CREDITS.txt; a public release with it needs bro918's permission (open item N-250).
- Edge fixes by rule: 24 item names to the current RobZ names, 7 wrong-kind lines out, 2 flak41 round lines, 3
  p-51 lines to its new load, 2 entity blocks the mod removed while still linked put back.
- Plane weapons to RobZ: 20mm_mg151 rebuilt; p-51mustang on six .50 browning_an_m2 with 1880 rounds and HVAR
  rockets (new arl_hvar.ammo); il-2 on RS-82 (new arl_rs82.ammo); bf109g rocket load out; 3 missing bomb ammo files.
- Flak 41: mass 7800 -> 11200 (travelling weight, as the other RobZ 88 mm flak), crash class g3 -> g4.
- Script build/singleonly/integrate.js (rerun safe), verify.js part 8: VERIFY OK. Values BALANCE.md 0zzzzzu,
  details notes/robz-singleplayer-missions.md part 15.

## Deploy scripts: pack the mod into the game, plain or comment lines stripped (2026-12-05, not run on the game)

Owner 2026-12-05: "Write a script that for the deployment to mods folder of the game from it current location.
Write another script that strips all the comment lines fron all files and then does the same as above".
- build/deploy/deploy.js: packer --package from the loose tree into E:/arsenal-tmp staging, verify (7 role paks,
  mod.info, every pak opens, file lists and sizes match), preview by default; --write swaps the copy in under temp
  names, old files to build/deploy/backup/<date> (last 2 kept). README.md has commands, flags, going back.
- build/deploy/deploy-stripped.js (+ strip.js): a stripped copy in staging (whole comment lines only; licence
  files and credit lines kept; each file re-checked), then the same path. 10624 files, 75615 lines, 6.4 MB.
- Tested to test folders only (both OK). Not run on the game folder: owner holds "do not pack yet" (N-248).
- A stripped and an unstripped copy differ: players in one multiplayer game need the same one.

## Single-player missions: original breeds and units back, updated in place (2026-12-05, not run in game)

Owner 2026-12-05:
"Put all the breeds you swapped back in and update told breeds weapons and inventory in place. Same with tanks but
update their relevant info", then "Single only weapon performance you can look up".
Details notes/robz-singleplayer-missions.md part 14, BALANCE.md 0zzzzzt. Replaces the swaps of the two entries below.
- Missions back to the original names: 7646 soldier lines, 153 unit names, 6 crew links (51 mission files). Kept:
  the 243 soldiers whose breed did not exist, cruisermk1 / mk3 as crusaderi (no model), the ammunition fixes.
- 87 base breeds updated in place (mod file at the base path): base skin, name, perks, armour and veterancy; only
  the inventory is RobZ (weapons as RobZ kit lines, grenades, bandages, tools of the nearest RobZ breed).
- 20 base guns, mortars, planes and boats updated in place: RobZ gun, load, crash class, armour areas, load tags.
- 8.8 cm Flak 41 and the twin 12 cm L/50 get their own RobZ weapon from real figures (new 120 mm HE shell); the
  flak41 mission rounds move to the L/71 rounds (7 lines).
- single_only breed and vehicle folders (53 files) kept on disk, unreferenced. Not in any deploy: needs a new pack.

## Single-player missions: guns, planes and boats to RobZ standards; old breed weapons (2026-12-05, not run in game)

Owner 2026-12-05:
"For fixing the single player missions I mean updating the vehicles to robz standards from what they were
if a direct swap was not possible. Same with the old breeds and just updating their weapons", then "And inventory".
Details notes/robz-singleplayer-missions.md part 13, BALANCE.md 0zzzzzs.
- 11 base guns and mortars swapped to their RobZ twin in the missions (90 lines; crew links and one load fixed).
- 9 single-only units in entity/-vehicle/single_only/ (flak41, mk10, 120mm_l50 with donor weapon, load, armour and
  crash class; p-51, bf109g, il-2, a6m, ju-52, pg1 with their load fixed), 63 mission lines renamed.
- 15 single-only breeds carry the weapons of the base kit as RobZ kit lines (sks, mp28, mp3008, g41, m3a, ptrd,
  bazooka, sten silenced, rifle grenades, ppsh and nagan).
- Not in the 2026-12-05 06:32 deploy: needs a new pack.

## Deploy 2026-12-05 06:32 (packed at commit 03d3f0268, not run in game)

Owner 2026-12-05: "when was the mod last deployed. if not in the last 2 hours deploy it". Loose tree packed (7 paks,
554 files, 8.4 GB) and swapped in as robz realism mod 1.31.0; last deploy before was 2026-11-30 12:52. Job
spvehicles (written after 06:04) is not in it. Details notes/robz-open-items.md section 7.

## Hero vehicles: kill score by weapon preset, ace 1.5 x and veteran 1.25 x the base price (2026-12-05, not run in game)

Owner 2026-12-05: "The ace tanks should be 150 percent of base mp" / "Base score*";
"Veterans that do not have an mp buy equivalent to service score should be 125% of base";
"Also this is only for u it's with the ace or vet weapon presets".
Details notes/robz-score-and-capture.md section 2b, BALANCE.md 0zzzzzr.
- 24 hero vehicle lines in vehicles_x.set: ace or elite weapon preset 1.5 x base MP price (10, for example
  King Tiger ace 3525, IS-2 elite 2700, Fury 750), veteran preset 1.25 x (11, for example veteran Panther
  1656, M26 veteran 1688), ordinary weapons the base price (3: T-34-85 captured 625, Chi-Ri 750,
  Nebelwerfer 450).
- build/scorecheck/scorecheck.js --check reads the preset from the entity def (rules A0, A1, A2).
- Owner "Yes same rule": four more hero vehicles follow it: veteran StuG IV 700 -> 688, veteran Firefly 1000 -> 1125,
  elite Type 4 75 mm 1000 -> 900, elite Resita 500 -> 450.

## Vehicle kill score follows price; cannons, cars and armoured cars can take flags (2026-12-05, not run in game)

Owner 2026-12-05: "Make sure all the score are setup based on price for vehicles" and "Make sure cannons, cars,
and armored cars have capture weight". Details notes/robz-score-and-capture.md, BALANCE.md 0zzzzzq.
- 94 kill scores set to the price: card score = cost, hero and vehicles_x.set lines = MP price of the vehicle.
  New check build/scorecheck/scorecheck.js --check.
- New robz_capture_weight.inc: 198 units with capture weight 0 now have cannon 2, armoured car 2, car 1,
  motorcycle 0.5; np_bm31 card weight 1. Tanks stay 0.

## Single-player missions: base-game soldiers moved to RobZ breeds; single-only breeds (2026-12-05, not run in game)

Owner 2026-12-05: "bring the missing breeds and vehicles into their own folders for 'single only' and update them
all to the robz standards. If there is a direct swap do it". Scripts build/singleonly/, rules
notes/robz-single-only-guidelines.md, details notes/robz-singleplayer-missions.md part 12.
- 7646 mission soldiers on 87 base-game breeds now stand on RobZ breeds: 64 direct swaps by army, role and year,
  23 new single-only breeds (set/breed/mp/<army>/single_only/, clones of RobZ breeds with the base role icon; no
  buy card, no multiplayer set, no bot list). Mission texture variants that do not fit: 6026 -> 141.
- 35 ammunition lines fixed against the unit guns (A6M, Bf 109 G, P-51, Flak 38, Sd.Kfz. 232, Humber, M4A3 MG,
  PG-1, tutorial vehicles); sdkfz232.def got a load its guns take (single-player unit only).
- The mod ships a fixed copy of the tutorial units file; reinf_arty_hint text added to 5 missions.
- Left: base-game planes, guns, mortars, boats and trains of the missions (list in part 12).

## Nebelwerfer 28/32 cm: crash and wear class by its real weight

2026-12-05. `nebelwerfer42.def`: class g1 -> g2. The class had been set from the 21 cm weight (550 kg); the unit
is the 28/32 cm weapon at 1130 kg (owner 2026-11-29 and 2026-12-05), the same class as swg41. Wear pool 5 -> 6
steps, crash rules of the 0.6 to 2 t class. Not run in game [T].

## Fixed guns wear by size; rocket and mortar cards CP x 1.25; Nebelwerfer wall (2026-12-05, not run in game)

Owner 2026-12-05: "186 add wear classes", "189 only increase the cp by 25 percent", "188 sure", "191 quiet",
and on the Nebelwerfer: "I thought we already established that it is supposed to the the nebel 28/32?".
- Fixed guns: a wear-only prop robz_gun_wear_g0 .. g4 on the 11 fixed defs picks the wear table by real weight
  (MG stands and tower g0, 4 steps; 2 cm Flak 38 and Type 2 g1, 5; Flakvierling, 3.7 cm Flak 36, M45 g2, 6).
  robz_gun_fixed stays for the crash rules. robz_gun_wear.inc dispatcher, 5 blocks in cannon.inc, 2 alerts.
- CP x 1.25 (MP unchanged) on 35 card lines and 2 vehicles_x extras: Katyusha family, BM-31, 3 inch carrier,
  Sd.Kfz 250/7, Karl, Panzerwerfer, Isuzu mortar truck, Ha-To, M4 halftrack, Calliope, zgkw303f (SS).
- Nebelwerfer 42 unit (the 28/32 cm Nebelwerfer 41) launcher wall 3 -> 5, as the same weapon on swg41 and the
  Wurfrahmen 40; the "fires the 28 cm round" finding is not a fault.
- Closed: US 81 mm heavy HE supply value stays 3; a big hit on the Karl stays the quiet death.
- Notes: BALANCE.md 0zzzzzo, N-243, robz-price-rule.md, robz-resupply.md, robz-karl.md,
  robz-rocket-launchers.md, robz-script-alerts.md.

## Rockets counted in their filler groups (2026-12-05, not run in game)

Owner 2026-12-05: "rockets should be counted in their correct filler groups".
- Group tags only, by real filler mass on the shell lines (size_small below 1.25 kg, shell_big to 2.67,
  shell_verybig to 4.75, shell_maximum over): M-13 Katusha shell_verybig -> shell_maximum (4.9 kg), M8 Calliope
  shell_verybig -> shell_big (2.31), Land Mattress none -> shell_verybig (3.18), RP-3 Tulip shell_verybig ->
  shell_maximum (5.45-6.35), 15 cm Wgr 41 (nebel41.fg, panzerwerfer42) shell_maximum -> shell_big (2.5). No blast
  value changed. The group drives the direct-hit wear figure, hit rows, spall, sounds and the Karl big hit.
- Karl big hit now keys on shell_maximum, not on the word bomb (robz_karl.inc); the Wgr 41 no longer counts.
- Notes: notes/robz-rocket-launchers.md section 4, BALANCE.md 0zzzzzm, N-242.

## Rocket launchers: thin tubes, easy to break, loaded rockets cook off (2026-12-05, not run in game)

Owner 2026-12-05: "Rocket tube thicknesses should be adjusted and be easy to break. If hit by high energy very
close its ammo should cook off if loaded".
- New set/interaction_entity/robz_rocket_launchers.inc (entity.set include): any hit on a tube breaks the
  launcher (repairable); a loaded launcher hit directly by a 50 mm class round or larger, or by blast E 4 on the
  tubes, cooks off: one event per rocket (at most 24) with the own blast row of the rocket, then the launcher is
  destroyed. Loaded = not fired since the last reload (tags, the reload clock of each weapon).
- Tube walls lowered [E]: Calliope 26 -> 2, Nebelwerfer 41 / 42 6 -> 3, Maultier 8 -> 3, Wurfrahmen frames
  15 -> 5, Schweres Wurfgeraet own 5 (was 7), Land Mattress 6 -> 2, 44M Buzoganyveto own 2 (was 7).
- Katusha and BM-31 rails can be hit now; they and the 44M got a launcher component. Calliope rack: an armour
  break breaks it (was torn off for good). 19 launcher defs tagged.
- Notes: notes/robz-rocket-launchers.md, BALANCE.md 0zzzzzl, robz-script-alerts.md (4 alerts), N-241.

## Guns: permanent loss only after a much larger hit (2026-12-05, not run in game)

Owner 2026-12-05: "Guns hit directly by comparably very large blasts or AP shells should create a tag that can
cause a chance for the gun to be destroyed permanetly".
- A round 2 or more size classes above the struck gun sets the unit tag robz_gun_bighit; only a tagged gun can be
  destroyed for good by a gun hit (tank barrel, mantlet, towed barrel), same chances as before (0.2 / 0.1 / 0.15
  on a burst). Untagged, a gun hit only breaks the gun.
- New robz_gun_bighit.inc (defines) and robz_gun_bighit_hits.inc (blocks); gun_hit, tank.inc mantlet rows and
  cannon.inc gun row now read the tag. Wear pools, broken-breech firing, crash and Karl paths unchanged.
- Notes: notes/robz-gun-permanent-loss.md, BALANCE.md 0zzzzzn, robz-script-alerts.md (2 alerts), N-240.

## Single-player missions: unit models, ammunition loads, texture variants (2026-12-05, not run in game)

Owner 2026-12-05: "Update the unit models and ammo loads in singleplayer missions so they arent broken. You can
drop the unsupported from the mission locals", then "for the single player things the tex mods may have broken too".
Full notes and tables: notes/robz-singleplayer-missions.md. 47 mission files (0.mi) and 2 mission .lng files.
- 51 missions and the 2 base tutorial includes checked, 279359 references: 0 unresolved after (243 soldiers on
  missing breeds, 6 removed cruisers, 5 unknown item names before).
- Breeds: 30 renamed (side prefix, e.g. volksgren_rifle -> ger_volksgren_rifle), 18 to the closest role [I].
- cruisermk1 / cruisermk3 -> crusaderi [I] in battleaxe, tobruk, burma; gunner4 crew links -> seat1; reinforcement
  pictures and names "Crusader Mk.I".
- Vehicle ammunition: 370 lines no gun of the unit takes: 273 now the unit def item of the same round class at the
  def count, 69 out (class not in the def, or the def load already held), 28 left (unit def itself broken).
- Texture variants: 12237 TexMod lines checked; 16 fixed (crusaderi d / d1 out, face "N" -> "faceN").
- Found, not changed: 7665 soldiers stand on 93 base-game breeds (mp/ger/rifle ...) and show vanilla models; their
  RobZ texture variants (5970 lines) do not apply. Question in notes/robz-open-items.md N-239.
- Mission lint 183 / 183 findings; brace balance kept in every file.

## Karl-Geraet: hard to kill, easy to disable (2026-12-05, not run in game)

Owner 2026-12-05: "Karl is a massive vehicle that should be hard to kill, but easy to disable. Suggest how to
change that." then "Batch".
- New block {"karlthor tank"} in set/interaction_entity/robz_karl.inc (entity.set: one include after cannon.inc);
  no other unit changes.
- Hard to kill: no gun wear pool (def props robz_gun_fixed out; crashes as a medium tank only). Every knock-out
  without a wreck cause ends in the quiet death (stock death script, crew out, not exploded, see below). A wreck
  only from its own ammunition fire or detonation, a 150 mm and up direct hit, or a bomb. No fuel or engine fire;
  explosions without a cause are held; a blast through the body plate no longer wrecks it. No armour changed.
- Easy to disable: any pierce breaks a track; HE 75 mm and up next to a track breaks it [E]; wear step 2 a track,
  4 the loading gear (gun cannot fire), 6 the engine; open crew (op_top); track repair 190 s, gun 265 s.
- Wear by its real plates (owner: "wear by its real plates"): def tag sgf_16 sgr_16, was the medium fallback
  50 / 30. A 105 mm burst within 1 m now adds 3 steps on either half (front was 2); 4 such bursts knock it out.
- Quiet death (owner: "it should still run the death script like everything so kills are attributed"):
  the dead hulk is gone; every knock-out runs the stock death script once (kill to the shooter, counted lost,
  wreck model, repair off), crew out, no explosion or thrown turret. Alert robz_karl_hulk_crew_left removed.
- Notes: notes/robz-karl.md, BALANCE.md 0zzzzzj, robz-script-alerts.md (4 alerts), N-238.

## Editor blast and fragmentation test spawners (editor only, 2026-12-05, not run in game)

Owner 2026-12-05: "Add a bunch of blasts and fragmentation test spawners to the mod so I can test in the editor.
Describe what each representent. Make sure it covers all cases."
- 168 test spawners in the editor entity list, folder robz_test / blast, 16 groups: gun HE by calibre step, AP,
  HEAT, smoke / WP / incendiary, mortars, rockets, hand, AT and rifle grenades, mines, charges, bombs and
  call-ins, canister and shrapnel, vehicle death (load steps, trucks, crates, fuel, flame, old class lines),
  cook-off events and the mass event, repeat fire for the gun wear pool. Each is a base game wooden post
  (model by path) that fires 5 s after Start and names itself in the console.
- Real paths: the real stuff item goes off (stuff_detonate), real falling shells, bombs and call-ins, the real
  thrown items, the real canister and shrapnel scripts (launched by a test fx), the same vehicle and cook-off
  script lines. Test objects only: no buy card, not for multiplayer rosters.
- New: resource/entity/robz_test/ (279 files), set/interaction_entity/robz_test_blast.inc; entity.set one
  include line. A packed build changes the file check: all players need the same build.
- Notes: notes/robz-blast-test-spawners.md, robz-script-alerts.md, N-236.

## Self-propelled artillery price rise corrected: SU and ISU out, US veteran cards in (2026-12-05, not run in game)

Owner 2026-12-05: "SU and ISU series were not to be included in those changes. This is specifically about units
that were in the artillery tab and had range past 250" and "it also includes US veterans"
- SU-122 (1942, 1943, 1944-45), SU-152, ISU-152 and the Guards SU-122 / ISU-152 cards back to their old cost and
  CP: they are not in the Artillery tab. The ISU-122 hero card CP is back to 20 with the ISU-152.
- The 30 other raised cards are in the Artillery tab with range past 250 and stay raised (Bishop 410, M7 380,
  M12 650, T19 380, Wespe 350, Grille 280, Hummel 440, Ho-Ni II 360, Ho-Ro 290).
- US hero cards x 1.25 in hero points: two M7 hero 13 -> 16 (1942) and 14 -> 18 (1943-45), veteran M12 hero
  12 -> 15. Their CP already rose with the M7 and M12.
- Notes: BALANCE.md 0zzzzzi, notes/robz-price-rule.md, notes/robz-price-model-current.md, N-237; records
  E:/arsenal-tmp/wave23/spartcost.records.md.

## Self-propelled artillery and US 81 mm heavy HE dearer, WP back to the special crate (2026-12-05, not run in game)

Owner 2026-12-05: "Increase self propelled artillery guns mp and CP cost by 25 percent.", "Increase us 81mm heavy
ammo resupply cost by 25 percent." and "White and yellow phosphorus go back to special ammo"
- 39 self-propelled artillery cards (Bishop, M7, Wespe, Grille, Hummel, Ho-Ni II, Ho-Ro, SU-122, SU-152, ISU-152,
  T19, M12; every year file, SS and Guards copies): cost and CP x 1.25, nearest whole (600 -> 750, 15 -> 19 CP).
  The veteran M12 hero card CP 20 -> 25 (vehicles_x.set). Card lines changed directly: vehicle cards are hand
  priced, the price model does not cover them. Rockets, mortar carriers and direct-fire guns left out.
- resupply_generic.inc: mortar81 us fg heavy value 2 -> 3 per round (2.5 is not allowed) in truck_ammo_us_art and
  box_ammo_us_art.
- resupply_generic.inc: WP is special ammo again: 18 WP rows live again in the US, British, Japanese and Soviet
  special boxes at full value; the 58 half-price WP copies in the ordinary lists commented out. Smoke (sm) stays
  in the ordinary lists at half value. US WP launcher rounds untouched.
- Notes: BALANCE.md 0zzzzzi (0zzzzzg corrected), notes/robz-price-rule.md, notes/robz-price-model-current.md,
  notes/robz-resupply.md, N-237 (and N-234); records E:/arsenal-tmp/wave23/spartcost.records.md.

## Towed guns, mortars and MG stands: blast wear pool (2026-12-05, not run in the game)

Owner 2026-12-05: "Add the wear pool"
- New resource/set/interaction_entity/robz_gun_wear.inc, included in entity.set after robz_tear.inc. Each gun
  class block of cannon.inc (robz_gun_g0 to g4, robz_gun_fixed) now feeds it on blast_hit.
- Every shell, grenade or rocket blast layer below the one-blast kill adds hidden wear by its energy; 4 steps
  (g0) to 8 steps (g4); when full the gun dies as before: quiet wreck for small guns and mortars, explosion
  with an HE load. Muzzle blasts and canister rings add nothing. Never repaired.
- Example: a Pak 36 survives two 105 mm HE at 6 m and dies on the third; a Pak 40 takes about 12 81 mm bombs at 3 m.
- New alerts robz_gw_ko_dead, robz_gw_ko_failed, robz_gw_unspawned. Notes: BALANCE.md 0zzzzzh,
  notes/robz-safety-redesign-plan.md Part 5, N-235; records E:/arsenal-tmp/wave23/gunwear.records.md.

## Solothurn anti-tank gun can be wrecked by blast

2026-12-05. Owner: "Yes fix solothurn". `solothurn_hun.def`: the gun volume is now also tagged body, because
the model body volume lies inside the gun box and a blast never reached it. Armour figures unchanged.
Not run in game [T]. Notes: `notes/robz-gun-damage-volumes.md` 4.1.

## Resupply: special rounds only at the special box, smoke at normal supply for half (2026-12-05, not run in the game)

Owner 2026-12-05: "Yes move them except smoke. All smoke goes to normal ammo but is half price"
- resource/properties/resupply_generic.inc: APCR and incendiary rows that sat in ordinary trucks, halftracks and
  boxes are commented out there and now only in the army special box (box_ammo_<army>_special): German 2.8 cm
  bullet28 apcr and nebel incendiary, British bullet40lj apcr, US hmgun inc, Axis minor bullet75 ger apcr and
  bullet85 rus apcr. 18 rows out, 6 added to the special boxes. Gun HEAT was already special-only.
- Smoke: the WP rows of the US, British, Japanese and Soviet special boxes moved to the ordinary lists of that
  army (gun WP to the art truck and box, mortar WP wherever the mortar HE is). 18 rows out, 58 added.
- Every smoke row (sm and wp) now costs half its supply value, rounded up (the game reads it as a whole
  number): 63 old rows repriced, the 58 moved rows set at half.
- Not moved: infantry launcher and rifle grenade rounds (panzershreck, bazooka, M18, PIAT, type 4, rifle
  grenades, the US WP launcher rounds in the special box).
- Notes notes/robz-resupply.md, BALANCE.md 0zzzzzg, N-234; records E:/arsenal-tmp/wave23/specialcrate.records.md.

## Towed guns and mortars: hit volumes checked so they die the same way (2026-12-05, not run in the game)

Owner 2026-12-05: "Also check that all cannons have proper volume placement so that they die consistently"
- All 138 towed gun and mortar defs checked (volumes, tags, components, placement on the model, hits from five
  sides). Rule and full table: notes/robz-gun-damage-volumes.md.
- Defs: carriage volumes that held the visible gun but had no kill tag now carry tag body or turret with the
  part: 20mm_breda_1935 (stanina, turret1_1 to _3; before, no blast could wreck it), 2cm_flak38 and _fix
  (turret2), 2cm_flakvierling38 and _fix (turret1, turret2; body1 to body4 linked to part body), np_ml20 (body1,
  turret2), raketenwerfer (body2), skoda_75mm_gebirgskanone (body1), swg41 (body1). No thickness changed.
- Script set/interaction_entity/cannon.inc: an AP shot through a wheel tagged wheel (89 guns name their wheels
  wheelleft / wheelright), through the trail legs of oerlikon and vickers, the breda outriggers, the
  nebelwerfer41 support legs, the sgrw_34 and ml_3_inch legs and the pm_38 / sgrw_42 cart wheels now does
  nothing, like the wheell / wheelr guns. Before, it gave smoke, crew kill rolls and a gun break.
- Listed, not changed (model files): np_52k family (zero-width body), 37mm_flak_36 (empty turret1, turret2),
  solothurn_hun (body inside the gun box), barrel volumes that cover little of the barrel (27 defs).
- Notes N-232; records E:/arsenal-tmp/wave23/cannonvol.records.md.

## Fortification tab: blank button removed; smoke launcher messages moved to text keys (2026-12-05, not run in the game)

Owner 2026-12-05: "why is this dead, I thought we made this button from the gear key?" and "Yes".
- The fortification tab showed one empty "Button slot" cell for soldiers. It was the entry trench_deep in
  set/panel_control/right_useitem.set, there since the imported mod, with no action file behind it (none
  ever existed). It was not made from the gear button: the gear button is the tab button itself
  (gc_cp_browse_useitem, now the fortification picture), which works. The Deep Foxhole button is the
  hedgehog entry (hedgehog.set, key trench_deep) and stays. The dead entry is removed; the page has one cell
  more for the other buttons.
- Smoke launcher messages: the 153 message lines of set/interaction_entity/robz_smoke_launchers.inc now use
  text keys component/robz_sl_* (94 new keys in localization/dlg_ingame/mod/component.inc) plus the existing
  component/robz_asv_no_launcher. Texts unchanged on screen; now in the localization files like the other
  messages, so a translation can change them.
- Notes N-233; records E:/arsenal-tmp/wave23/fortbtn.records.md.

## Machine gun ammunition resupply: at most 250 rounds (2026-12-05, not run in the game)

Owner 2026-12-05: "Adjust mg ammo resupplies to 250 max"
- resource/properties/resupply_generic.inc (every ammo truck, ammo halftrack, Kangaroo, ammo box and crate):
  124 machine gun rows had a {max} of 288 to 2900; now 250. The per-resupply amount was never above 250
  (largest 120), so it is unchanged. 107 machine gun rows were already at or under 250 and stay.
- Heavy machine guns (12.7 to 15 mm) included. Rifle, SMG, pistol, 20 mm and larger ammunition untouched.
  Starting loads of units and vehicles untouched.
- Effect: vehicle hull and coaxial machine guns are now topped up to 250 rounds per ammunition type, not to
  1000 - 2900.
- Notes N-231; BALANCE 0zzzzze; notes/robz-resupply.md; records E:/arsenal-tmp/wave23/mgsupply.records.md.

## Multiplayer maps: ground painting checked, road and bridge paint, swamp removed (2026-12-05, not run in the game)

Owner 2026-12-05: "Read through the multiplayer maps to make sure they are painted right including under road
stamps and bridge entities. Remove any swamp. Gazala was done previously manually and had no pass added to help
with pathing. You don't add no pass but it's fx may need adjust and don't remove any of it"
- 205 of 207 multiplayer map.net files: 76.4M cell materials set to fit the ground texture (editor Texture Fill
  rule) and painted road / country_road under road stamps, bridge / bridge_wood under bridge decks (a unit on a
  bridge reads the cell under it). Only the dust, track and hit fx change, not speed.
- All swamp removed: 15,349 swamp cells on a_frontlines/4v4_hochgebirge, swamp type on 12 maps (15,512 cells)
  now normal ground (one Medvedovka cell shallow water). Those places can now be crossed; soldiers no longer die there.
- No-pass cells unchanged on every map (2,254,266); Gazala's hand work kept.
- Notes N-230; BALANCE 0zzzzzd; notes/robz-map-painting.md; records E:/arsenal-tmp/wave23/paintaudit.records.md.

## Direct-fire guns: gravity from the real max range, capped at the Brummbar range (2026-12-05, not run in the game)

UNDONE the same day. Owner 2026-12-05: "No undo that. Keep the direct fire guns on the scale they were on. Just note this for
future theory."
The 194 gun files and range_scale.rules.inc are back to their state before commit a7b0341c8. The rule stays
written down in notes/robz-direct-gravity.md as theory only. The entry below is kept as the record of the try.

Owner 2026-12-05: "Direct fire guns should use the scaled max range where 250 equals 2km vs their actual full range
scaled to determine the amount of gravity needed. Only exception is there should be a cap like things like the brumbar
had so things can't hill camp".
- 194 direct-fire gun files (rangescale groups direct_hv and direct_lowvel): gravity per round = speed^2 /
  (9.82 x R45), R45 = real max range x 0.125; capped at 1466 m (the Brummbar 45 deg range before; 84 files);
  raised where the elevation limit would block the aimed range (17 files). 1191 lines appended, each with a
  dated comment and the old value. Aimed ranges, AA guns, autocannons and indirect modes unchanged.
- Shells now arc: a Pak 40 on a 20 m hill aimed at 200 m lands about 320 m out (was about 1400 m).
- range_scale.rules.inc group notes; tools/rangescale reads the new per-ammo lines (check counts unchanged).
- Notes N-229; BALANCE 0zzzzzc; notes/robz-direct-gravity.md; records E:/arsenal-tmp/wave23/directgrav.records.md.


## Kamikaze card: hand price 18 (2026-12-05, not run in the game)

Owner 2026-12-05: "Kamikazes are a special case as well and should be 18mp".
- jap kamikaze card, 42-43 and 44-45: cost 18 (was 24 and 12 from the calculator, 50 before 2026-12-04).
- price_model.inc: seventh {hand_priced} class "kamikaze". pricecheck --check OK. Not run in game [T].


## Veteran and elite guns: zeroing bonus on every veteran artillery piece (2026-12-05, not run in the game)

Owner 2026-12-05: "veteran and elite artillery get zeroing bonuses and veteran and elite cannons get stealth
bonuses. Make sure those are all applied".
- Zeroing: the veteran zeroing list the US veteran howitzers and the elite Type 4 rocket launcher already had
  (spread down to x0.6 by the tenth shot at one target) is now on 11 more units: 25-pdr veteran, Semovente 149
  veteran, the four veteran and guard mortars (PM-38, sGrW 42, sGrW 34, BM-37), and the artillery modes of the
  Flak 36 veteran, ZiS-3 guard, SU-76 guard, elite Resita and ISU-152 guard. Range is unchanged.
- Stealth: all 10 veteran, guard and elite towed cannons already had it (x0.90 veteran, x0.80 elite); no change.
- Notes N-228; BALANCE 0zzzzzb; notes/robz-vetaudit.md; records E:/arsenal-tmp/wave23/vetbonus.records.md.

## Own fire follow-up: the Dodge 37 mm hit its own Vickers K (2026-12-05, not run in the game)

Owner 2026-12-05: "I think the dodge was hitting the attached machine gun", then
"It's probably the dispersion of the shell at max range. For the dodge".

- Cause: a weapon place with {LinkBone} (the Dodge Vickers K on mgun2) spawns the gun as its own entity on that bone;
  only the vehicle is the bullet owner, so the 37 mm shot can hit that machine gun. With the 37 mm turned 5 to 35 deg
  toward the Vickers K side and lowered 2 deg or more, the 37 mm muzzle sits inside the Vickers K: the shot hits it
  at 0 m (an HE round can burst there).
- dodgewc55: 37 mm elevation -10..15 -> -1..15. M6 GMC: full depression could not be had toward the front, it
  normally fired to the rear [H]; -1 is the least that clears the Vickers K at every Vickers K angle [E].
- Shell spread: the 37 mm worst-roll cone is 0.89 deg (2.79 m at 180 m): 5 mm off the line at 0.3 m, 31 mm at 2 m;
  it does not reach the crew. Not the cause.
- The Vickers K aims (withdrawn: the earlier note that foresight5 was missing): it aims from its own gun model.

## Price model: anchors dropped, every card price from the formula (2026-12-05, not run in the game)

Owner 2026-12-05: "No drop the an hors. It all comes from the formula and a few set specialist price".

- The 20 army / year anchors of the price model are gone (they held one rifle squad per army and year at its old
  hand price and scaled every calculator priced card of that army and year by 0.86 to 1.36). Card price is now
  members + add-on, x single buy multiplier, x modifier, x sequence percent, nothing else. The six hand priced
  specialist classes (153 cards) keep their set prices; radios stay priced by calibre (Devils Brigade radioman at
  the 60 mm price).
- 451 of 532 calculator priced cards changed (each line ends "2026-12-05 was cost(N) (noanchor ...)"); totals by
  army and year from -26.6 % (Soviet 1941-42, anchor was 1.36) to +16.4 % (British 1942-45, anchor was 0.86).
  Japan 1942-43 rifle sequences are now 163/147/147/131/114, 1944-45 168/151/151/135/118.
- Against the hand prices from before 2026-12-04: 221 of 494 cards differ by more than 15 % (63 up, 158 down;
  biggest down are mostly single AT launcher and AT rifle cards). List: notes/robz-price-model-moves.md.
- price_model.inc and the ARSENAL calculator (tools/pricecalc) no longer know anchors; pricecheck OK (769 cards).
  Notes N-227; BALANCE 0zzzzza; records E:/arsenal-tmp/wave23/noanchor.records.md.

## Action buttons: names and descriptions checked, auto smoke messages localized (2026-12-05, not seen in the game)

Owner 2026-12-05: "Are all the actions have proper descriptions now?" then "And are localized".

- Every button on the three right-hand pages has a name and a description from the localization (the bar reads the
  key of the action's {button}, not its file name; barbwire.set is the Long Trench, hedgehog.set the Deep Foxhole,
  barbwire_actual and hedgehog_actual the real barbed wire and small hedgehog). Nothing was hardcoded.
- localization/dlg_ingame/mod/actionbar.inc: scrape has its own name and text (Shovel Scrape: the same shallow cover
  as the Shallow Foxhole, dug with the small shovel instead of Shovel and bags); new descriptions for the smoke
  launcher (types and throw by vehicle), the tree line (ground trees, sniper seat and ladder), both hedgehogs; the
  soldier auto smoke text follows the 20 mm blast floor; the vehicle auto smoke text says it works on the press.
  All mod button names have a capital on every word. browse_useitem was defined twice (base copy taken out).
- The auto smoke messages (soldier ON 1/2/3, full; vehicle ON, OFF, fired, no launchers) are now keys in
  localization/dlg_ingame/mod/component.inc (human.inc, vehicle.inc, robz_asv.inc); texts unchanged.
- The mod is English only: a non-English game shows these texts in English. Open: the dead trench_deep cell on the
  fortification page, the launcher messages (plain text). Notes N-226; records
  E:/arsenal-tmp/wave23/actiontexts.records.md.

## Ammunition fire: a direct rack hit doubles the detonation chance (2026-12-05, not run in the game)

Owner 2026-12-05, asked whether a direct hit on the ammunition rack by a burster shell or HEAT should double the
detonation chance, capped at 0.8: "Yes double it"

- tank/safeties/safety_fire.inc: a pierce into an ammunition zone by a shell with a burster (APHE, filled AP, HE) or
  a HEAT jet tags af_rack (robz_af_rack_mark); the one roll then uses 2 x the chance, cap 0.8 (0.20 at step 1 to
  0.80 at step 7). Solid shot, APCR, spall, the old small-round line and engine fires keep the plain chance; trucks
  and crates still always explode. Was: the plain chance for every cause.
- notes/robz-vehicle-load-gates.md: new column "rack p". BALANCE.md 0zzzzw, open item N-219.

## Axis minor guns: 41.M veteran range by the standard veteran bonus (2026-12-05, not run in the game)

Owner 2026-12-05: "Set the veteran range to the standard veteran bonus". Standard veteran bonus of the direct guns
(from the *_vet files): aimed range +10 m over the base file, same speed and gravity, so the same 45 deg range.

- 75mm_41m_vet AP: range 200 (base 190 +10, unchanged), gravity 2.72 -> 1.44 (base; 45 deg range 7581 -> 14320 m).
- 75mm_41m_vet HE: range 200 -> 190 (base 180 +10), gravity 10 -> 6.23268 (base; 45 deg range 2062 -> 3309 m).
- The 2.72 sky ceiling fit is undone: the worst spread roll top is 322.5 m again, above the 204.8 m ceiling.

## Maps repainted: five more maps (2026-12-05, not run in the game)

Owner 2026-12-05: "Yes do the five other maps" (to the repaint question on the mostly-ground maps; first ask
"Repaint the maps").

- Same rule as the 26 maps below (map.net material byte only, was "ground" in every changed cell): sand and grass on
  1v1_gazala, grass on 2v2_advance2, 2v2_arad, 2v2_arad-somme and 2v2_spaetburgunder. Heights, movement types, roads
  and water unchanged. The tree line gives palms on the Gazala sand. Every player needs the same build.

## Maps repainted: ground material from the terrain textures (2026-12-05, not run in the game)

Owner 2026-12-05: "Repaint the maps" (after "How would you make the trees generated by the tree action match
existing trees on the map? If there are no trees then to match the terrain type" and "does using the fx help if
its just ground?").

- 26 multiplayer maps that were painted wholly with the plain material "ground" now carry grass, sand or snow
  where their terrain texture says so (map.net material byte only; was "ground" in every changed cell). Rule: the
  game editor's own Texture Fill (texture -> textures.set). Heights, movement types, roads and water unchanged.
- Sand: 2v2_sidi_el-barrani, 3v3_tobruk_outskirts, 6v6_desert_plains. Snow: 2v2_karelia, 3v3_general_winter (+
  remix), 5v5_frozenriver_winterwar, 5v5_narva, 8v8_sarbogard2 (also grass). Grass: 3v3_litynka, 4v4_country_roads,
  4v4_falaise (+ remix), 4v4_kansas, 4v4_roadway, 4v4_satsinsgerad, 5v5_astrakhan (+ remixed), 5v5_bakmut,
  5v5_country_fields, 8v8_country_fields, 5v5_june (+ remix), 8v8_lombardy2, 8v8_moldova (+ 144mid).
  Unchanged (dirt textures): 3v3_burnt, 4v4_burnt, 5v5_stalingrad_tractor_factory.
- Effect: the tree line gives palms on sand and snow firs on snow; step sounds, shell and bullet dust follow the
  ground; lying soldiers on sand and snow can jam as on other sand and snow maps. No speed or pathing change.
- Multiplayer: every player needs the same build. Notes N-221; records E:/arsenal-tmp/wave23/repaint.records.md.

## Price model changes: specialist classes, anchors, Japan sequences, cards refreshed (2026-12-05, not run in the game)

Owner 2026-12-05: "Do the price model changes. Also give me a table of the current updated model." Owner answer on
out-of-date prices: "yes adjust to the calculator if not specialists".

- price_model.inc and the price calculator (ARSENAL tools/pricecalc): six hand priced specialist classes named by
  card (miners, tank crew, light mortar, mine disposal, vehicle crew, radioman; 153 cards keep their price).
- Radio priced by the calibre it calls: devils_brigade radioman at the 60 mm price (owner 2026-12-04).
- One anchor per army and year (standard rifle squad at its hand price); other cards scale with it. 15 % step cap
  [E] lists bigger moves for review (113).
- Panzerfaust priced per piece; spade 8 -> 2.5 MP [E]; transport add-on includes its driver; para drop 50 flat ->
  20 % of the members [E]; ger2 stormtroopers get the 0.8 elite discount [I].
- Japan 1942-43 regular rifle sections are a buy sequence like 1944-45: 160/144/144/128/112 (8 new cards, names).
- 443 cards set to the new calculator price (rus 1941-42 up about a third, ger2 down 17 %, eng down 11 %).
  Tables: notes/robz-price-model-current.md, notes/robz-price-model-moves.md. BALANCE.md 0zzzzx.

## Axis minor guns: the held items fixed (2026-12-05, not run in the game)

Owner 2026-12-05: "Fix the Axis minor guns" (after "check the ap/heat shell performance values vs real
adjusted to scale for all axis minors weapons. See if they have any bugs." and "Adjust all the axis minors
problems you found").

- Resita 75 mm M1943 (+ elite): AP 1030 m/s [H], AP table 175/160/142/126/112 [E], APCR the PaK 40 PzGr 40 table
  195/170/144/121/102 [G] at 1030 m/s [E]. HE stays 792.
- 40 mm 41.M (Turan I): 812 m/s [H][W], table 63/52/43/35/29 [W][G]. 40 mm 42.M (Toldi IIa): 800 m/s, 62/51/42/34/28
  [W]. Hungarian 40 mm APCR removed: gun blocks, Turan I and Turan I 44 loads (5 each), special crate row.
- 75 mm 41.M vet: APCR block removed (no such round, [G]); AP gravity 1.68166 -> 2.72 so the worst spread roll stays
  under the 204.8 m sky ceiling (top 312 -> 199.4 m, range 200 kept). 75 mm 43.M and vet: AP 750 -> 770 m/s [H][W].
- 20 mm Breda / Scotti (20mm_m35, 20mm_breda_m35, 20mm_Scotti, 20mm_scotti_x4): 36/23/13/8/5 [H][G][E].
- Unused 75/27, 75/32, 75/34 files corrected (kept): 75/27 AP 71/64/58/52/47 + own EP block 70, dead aphebc and APCR
  blocks out; 75/32 86/77/69/62/56; 75/34 90/81/73/66/59 and AP 700 m/s [H].
- resupply_generic.inc: 6 "bullet75_ger" rows (3 truck rows out as doubles, 3 crate rows renamed to bullet75 ger),
  4 "bullet75_350r_ger" and 2 "bullet76_ger" rows out (no such rounds), the bullet40_hun apcr row out.
- Every speed change keeps the 45 degree range: gravity x (new / old speed)^2. ZiS-3 file not split.
  Table: BALANCE.md 0zzzzy.

## Bleeding for anti-tank rifles, the shotgun, the bayonet and the beam rifle (2026-12-05, not run in the game)

Owner 2026-12-05, asked whether the shotgun and the anti-tank rifles should get damage rows:
"these are generally already lethal but they can get bleeding"

- set/interaction_entity/human.inc process_bullet_hit: a man who lives through a hit by one of these rounds can
  now start bleeding like the other bullets: major bleeding by chance (AT rifles 0.3, shotgun 0.15, bayonet
  0.15, beam rifle 0.05), otherwise minor bleeding. Their damage is unchanged; no damage roll, no foot damage.
- New alert robz_bleed_noroll_has_class. BALANCE.md 0zzzzz, open items N-224.

## Map names: seven more green right-hand sizes follow the lobby limit (2026-12-05, not run in the game)

Owner 2026-12-05: "Fix the 7"

- localization/mission_multi/mod/multi.inc, Assault Zones lobby limit in brackets: Burnt 2v2 -> 4v4 (8), Astrakhan and
  Astrakhan Remixed 2v2 -> 5v5 (10), Kurchatov 2v2 -> 4v4 (8), Frozen River Winter War 3v3 -> 5v5 (10), Suburb
  Remixed 3v3 -> 5v5 (10), Rhein 4v4 -> 6v6 (12). Green kept. The 82 red play-size marks are unchanged.

## Ammunition fire: burn out by default, detonation on a roll by the load aboard (2026-12-05, not run in the game)

Owner 2026-12-05: "do the ammunition reload rework if it still needs done", the plan of the answer to
"Plan a rework of the ammo load system then based on what you stated in 162 - 1.
Extrapolate based on loads of various tanks causing more risk."

- tank/safeties/safety_fire.inc: an ammunition fire over the load gate rolls once (robz_af_start). Chance by the blast
  step of the load aboard 0.10 (step 1) to 0.40 (step 7); trucks and crates always explode. Detonation 10 to 90 s
  later, crew bails first, turret thrown. Burn-out: fast cook-off at the hatches, burnt hull at 11 s with the turret
  on, slow tail at 250 s. Was: nearly every branch ended in an explosion; fb_e detonated at once on 0.3.
- tank/general_scripts_defines.inc: pre_explosion and pre_cookoff_call over the gate go to the same roll.
- vehicle.inc: explosion does nothing on a burnt-out wreck (tag af_burn); old body renamed robz_nx_explosion.
- notes/robz-vehicle-load-gates.md: "det p" column per vehicle. BALANCE.md 0zzzzw, open item N-219.
- Not built: a direct rack hit doubling the chance (owner question).

## Map names: coloured size on the right follows the lobby limit on three maps (2026-12-05, not run in the game)

Owner 2026-12-05, asked whether the green right-hand size should stay a play size or show the lobby limit: "change it"

- localization/mission_multi/mod/multi.inc: Melting Pot 4v4 -> 5v5, Russian Summer 6v6 -> 7v7, Sainte-Mere-Eglise
  6v6 -> 8v8 (Assault Zones lobby limits 10 / 14 / 16). Colour stays green, which on RobZ names means "equals the
  limit". 89 other names with a smaller right-hand size (82 red, 7 green) are listed for the owner, not changed.

## Buy Officers bell: clock counts only buying time (2026-12-05, not run in the game)

Owner 2026-12-05: "Prep time only matters if it pauses the unit buy list. Frontlines does not but the lobby settings
for others does."

- Checked in the engine: the lobby Preparation time of battle_zones and combat holds the whole game, so the game time
  the two bell triggers count does not run until buying opens; frontline buys during its preparation and counts it.
- No value changed: the bells stay at 600 s and 2400 s of game time. The comment in
  resource/map/_robz_all_missions.inc now says why (notes/robz-all-maps-include.md, "When the clock starts").

## Own fire: rear MG bores of the half-tracks turned to the rear, BM-31 elevation (2026-12-05, not run in the game)

Owner 2026-12-05: "Some units can shoot themselves like the dodge 37mm truck. How would you fix this?" then "I think
it can also hit like attached machine guns. Build the checker and fix".

- New checker tools/selffire (tools repo): sweeps every weapon of every vehicle and gun through its limits and tests
  the bore against the own crew, riders and seat props (the bullet skips only the vehicle itself).
- Rear MG of the half-tracks shot forward through its own rear gunner (the aim bone faced forward while the gun and
  gunner face rear): aim bone turned to the rear by a def bone line on np_sdkfz251_1, _1_late, _4, _hun, _10, _9,
  _16, the body include of np_sdkfz251_1_late_single, np_sdkfz250_1 and np_sdkfz250_10; on the 251s the elevation
  limits mirrored to -15 10 so the drawn rear arc -10..+15 stays.
- np_bm31: launcher elevation 0..48 -> 10..48 (historical), the rockets no longer go through the cab.
- Dodge 37 mm truck: no bore hit found (muzzle 0.3 m from the cab heads); held for an in-game check. Riders on tanks,
  gun crews and props: held (BALANCE.md 0zzzzr).

## Historical vehicle smoke launchers on a launcher scale (2026-12-05, not run in the game)

Owner 2026-12-05: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games
scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the
smoke launchers. Add bones as needed".

- New resource/set/interaction_entity/robz_smoke_launchers.inc (included by entity.set after vehicle.inc) with 15
  launcher patterns from the research: German rear rack (5 candles dropped, 1938 to April 1942), German cups (6, Oct
  1942 to mid 1943, turret, side bones or StuG front), German close defence weapon on the roof (10, reload 4 s, from
  March 1944), Turan rear bins (5), Italian rear box (4), Soviet MDSh canisters (2, each a trail of 10 clouds over 45
  s), British 4-inch dischargers (2), British 2-inch bomb thrower (30), US 2-inch mortar M3 (18; 12 on the M4 105 mm
  and M24), Japanese Type 99 candle mounts (2, long throw).
- A launcher scale: real ranges up to 30 m stay 1 to 1 (hand throw), longer ones are compressed (to 110 m: 30 + a
  third of the rest; above: a fifth), never above the light mortar of the army. In game: cups 35 m, close defence
  weapon 33 m, 4-inch 32 m, 2-inch 57 m, Japanese candle 91 m (real 280 m), rear drops just behind the hull. 30 new fx
  files robz_smoke_launch_*.def. Smoke cloud, gravity and blast unchanged.
- 115 vehicles get a launcher by type and date (68 had one): new for early German tanks, Pz III N / L, Panther D,
  Tiger II Porsche, Luchs, Turan, M15/42 AA, T-34-85, Matilda, Daimler, Valentine, Crusader, Churchill, Cromwell,
  Comet, Ha-Go and Chi-Ha. Changed type: Tiger I and Pz IV G (cups), Panther, Tiger II, Pz IV J (roof weapon),
  Shermans (2-inch mortar, 18 rounds). Removed: Zrinyi I/II (gun smoke only), M26 / M26E4 (none).
- Fixed: Pz III N had a launcher with no bones (nothing fired), Zrinyi the same; Puma, Sherman V Tulip and M4A2(76)W
  spent two charges a press (doubled blocks); the np_sdkfz234 blocks matched nothing; the empty side launcher said
  "Smoke launched". The old calls in tank.inc, new/tank_sounds.inc and new/tank_sounds_year.inc are commented out; the
  4 old defines in vehicle.inc are marked RETIRED.
- Every new launcher keeps the auto smoke of 0zzzzu (charges, reload, ON/OFF button). Messages show the charge, e.g.
  "Smoke launched (2 of 6)". Notes: notes/robz-smoke-launchers.md; BALANCE.md 0zzzzv. [T] not run in the game.

## Tree line trees get the sniper seat and ladder (2026-12-05, not run in the game)

Owner 2026-12-05: "you can add the bones and ladder. Its simple. Just infer from the one the script already uses".

- The 10 tree copies of the tree line (robz_tree_<type> in resource/entity/service/flora_spawn) now have the sniper
  seat and ladder of the base game tree_attach: each copy has its own robz_tree_<type>.mdl = the original tree model
  plus the bones 1, door01, node_ladder_bottom, node_ladder_top and the place volume attach01; the def has the
  attach01 volume, placer and ladder boarder blocks of tree_attach.def. Mesh and stir animation are read from the
  original tree folder by relative path; the small .mtl files of each tree are copied next to the model (the game
  looks a mesh material up in the folder of the .mdl). Seat height per tree from its own volumes and mesh: see
  BALANCE.md section 0zzzzt. Falling, crushing and burning are unchanged. [T] not run in the game.

## Vehicle auto smoke button picture (2026-12-05, not seen in the game)

- New resource/interface/scene/panel_control/auto_smoke_vehicle_00..03.tga (normal, hover, pressed,
  disabled): the smoke_launcher button picture with the same amber disc and bold letter A (automatic) bottom
  left as the soldier auto smoke button. Same size and file layout as smoke_launcher. The auto_smoke_vehicle
  button no longer shows a blank stub. No game value changed. [T] not seen in game.

## Auto smoke: 20 mm blast floor for soldiers, vehicle auto smoke ON/OFF (2026-12-05, not run in the game)

Owner 2026-12-05: "The auto smoke should trigger on 20mm + energy blasts. What about adding a zone around humans,
can it trigger for only enemy bullets? This should also be added for vehicles but only for AP shells that can
actually hurt the vehicle or energies that can severely damage the tank."
After the plan: "Build the auto smoke out based on plan."

- Soldiers: a readied auto smoke grenade now goes off on a blast only from energy 0.1, the lowest figure inside
  the radius of the 20 mm HE blast. Canister rings and weaker blasts no longer set it off. Bullet hits as before.
- No near miss zone around soldiers: it can not be built safely from data (every bullet strike on the ground
  would be a blast with a grass rebuild, window breaks, commander ducks and stats), and the scripts can not tell
  an enemy bullet from a friendly one. Details: BALANCE.md 0zzzzu.
- Vehicles with smoke launchers fire them by themselves about 0.5 s after a hit that goes through (not rifle or MG
  bullets), a shell hit big enough for the class (light 20 mm and up, medium 50 mm and up, heavy 75 mm and up,
  HEAT any), or a blast above the class line (3.6 light and armoured car, 5.135 medium, 12.4 heavy); at most
  once every 20 s, only with charges left and a working crew; a charge is spent. ON from the start.
- New button auto_smoke_vehicle (vehicle auto smoke ON/OFF) on the attack bar, cell 2 2, one vehicle selected;
  nothing displaced. Picture not drawn yet (blank button). New files: set/interaction_entity/robz_asv.inc,
  interface/action/auto_smoke_vehicle.set. Changed: human.inc, vehicle.inc (define robz_asv in the 4 launcher
  defines), entity.set, panel_control/right_attack.set, localization actionbar.inc. Every player needs the same
  files (new action file).

## Buy Officers bell and text at minute 10 and 40, all multiplayer maps (2026-12-05, not run in the game)

Owner 2026-12-05:
"Add to the all mission script one done a dong song sound effect and a text popup to all players at
10 minutes and 40 minutes for them to "Buy Officers""

- The shared mission script resource/map/_robz_all_missions.inc (read by all 449 mission files) now holds two
  triggers, robz_all_buy_officers_10 and robz_all_buy_officers_40, wrapped in (mod "mp" ...): multiplayer only.
- At 10:00 and 40:00 game time every player hears two strikes of the base game alarm gong (push/ring) and sees
  the text Buy Officers at the top centre for 20 s. New text key mp/scene/robz_all_buy_officers in
  localization/dlg_mp/mod/mp/scene.inc. No game value, unit or money changed. Notes:
  notes/robz-all-maps-include.md (What the shared file holds now). Repack map.pak and the localization.

## Tree line: trees picked by the ground under them, copies of the map trees (2026-12-05, not run in the game)

Owner 2026-12-05, asked how the tree line action should match the trees of the map:
"Trees / Add a copy / Have a fall back in case it didnt spawn".

- The tree line (item "tree", entity tree_attach_line) now spawns, per tree, one of the 3 tree types that maps
  most often stand on the ground material under the line: grass, ground, snow, sand, road, country_road, rock.
  Count of 227265 map trees on 243 multiplayer maps (186 mod maps, 57 base game maps the mod does not replace).
  Any other ground keeps the plain tree_attach (with its sniper seat). Table: BALANCE.md 0zzzzt.
- 10 new tree entities robz_tree_<type> (resource/entity/service/flora_spawn): copies of the map tree defs that
  point at the original models. None has a sniper seat: the map tree models have no seat bones.
- Fallback: a script can not see that a spawn failed, so every name is checked at build time (verify.js) and every
  ground not in the table spawns tree_attach. New alert robz_tree_line_in_water (line put down on water).
- Files: set/interaction_entity/dummy.inc (tree_attach_line block), 10 new defs. Records:
  E:/arsenal-tmp/wave23/treematch.records.md.

## Axis minor guns: 41.M speed, gravity refit after the speed fixes (2026-12-05, not run in the game)

Owner 2026-12-05: "Pick the real speed for the 41.m and its vet". Owner rule: the max range of a round is its
scaled real 45 degree range, only gravity is adjusted.

- 75 mm 41.M and vet: AP and HE 450 m/s [W] (were plain AP 475 and HE 570, vet AP 425; vet HE was 450 already).
  APCR held.
- Gravity refit of the 10 rounds whose speed changed on 2026-12-05: 47/40 AP and EP, 41.M AP and HE, 41.M vet AP,
  75/18 AP, EP and HE, 90/53 vet AP and HE. Gravity x (new speed / old speed)^2, so each 45 degree range is what it
  was before the speed fixes. File ranges, elevation limits and damage not changed. 5 files. Table: BALANCE.md 0zzzzs.

## Axis minor guns: AP tables and speeds from the two surveys (2026-12-05, not run in the game)

Owner 2026-12-05: "Adjust all the axis minors problems you found".

- 18 gun files in resource/set/stuff/gun. AP tables set from sources: 90/53 and vet, 75/18, 37/40,
  75 mm 41.M (it had no AP table at all) and vet, Nimrod, Finnish 37 mm Bofors, 25 mm SA 35.
- Speeds: 47/40 AP 946 -> 755, 75/18 792 -> 450, 75 mm 41.M AP 750 -> 475, 90/53 vet 1000 -> 865.
- 47/40 EP round has its own block again (60 flat, 450 m/s); the 47/40 speed line had overwritten it.
- One table per round: Scotti takes the Breda table, 40 mm 42.M takes the 41.M AP and APCR tables.
- Dead blocks commented out (no round used them). Held items and the full table: BALANCE.md 0zzzzq.

## Auto smoke button picture (2026-12-05, not seen in the game)

- New resource/interface/scene/panel_control/auto_throw_smoke_mass_00..03.tga (normal, hover, pressed,
  disabled), 44x44 32 bit TGA like the sibling smoke buttons. Picture: the three smoke grenades and the helmet
  with smoke of throw_smoke_mass_on_self, plus an amber disc with a bold letter A (automatic) bottom left.
  The auto_throw_smoke_mass button no longer shows a blank stub. No game value changed.

## Shared mission script: the base game tutorial reads it too (2026-12-05, not run in the game)

Owner: "IF the maps are not patched out, so they are still playable. Then add them to the mod so we can do it".

- 136 base game mission files lacked the shared include line. 133 of them are patched out by the mod: 1.pat
  deletes 109 stock battle_zones.mi and combat.mi, and the mode files captureflag.set and battle_zones_8x8.set
  (19 captureflag.mi and 5 battle_zones_8x8.mi can not be offered in the lobby). Left as they are.
- Still playable: the tutorial. New resource/map/single/06_bonus/00_tutorial/0.mi = the base game file byte for
  byte plus the dated comment and (include "/map/_robz_all_missions.inc"). The rest of the tutorial still
  comes from the base game.
- Found on the way: with captureflag.set deleted, the mod own captureflag maps are not in the lobby either.
  Details: notes/robz-all-maps-include.md.

## Squad auto smoke: a readied grenade goes off when the man is hit (2026-12-05, not run in the game)

Owner: "Auto smoke is meant to auto deploy when hit or shot at."

- The auto smoke button (auto_throw_smoke_mass) no longer throws at the click. Every selected soldier with a smoke
  grenade takes one out of his pouch and readies it, up to 3 per man; the ground click only confirms the order.
- A man with a readied grenade who is hit by a bullet or caught in a blast drops it at his feet half a second
  later, at most one every 20 seconds. Shot at without a hit does not count: scripts get no event for a near miss.
- The second auto button (auto_throw_smoke_mass_on_self) left the infantry bar: it did the same as squad smoke on
  own position. The 4 squad smoke buttons now fit the 4 free cells of a soldier.
- No OFF: a readied grenade cannot go back into the pouch. The button has no ON look; a hit message shows how many
  are ready. A picture auto_throw_smoke_mass_00..03.tga is still to be made (blank button until then).
- Files: interface/action/auto_throw_smoke_mass.set, set/panel_control/right_attack.set,
  set/interaction_entity/human.inc, localization/dlg_ingame/mod/actionbar.inc. Values: BALANCE.md 0zzzzp.

## Fortification tab and seven new action icons (2026-12-05, not seen in the game)

Owner: "Then generate all the icons"; "Do 1, but heal, inject, mine in that order then the existing actions in
that group, then the remaining ones"; "Scrape should also be lower than the other trenches and holes buttons".

- New button pictures: squad smoke from a point, squad smoke on own position, 25 pdr smoke barrage, tunnel,
  tree line, scrape, engine on/off. These buttons were blank (scrape showed the shallow foxhole picture).
- The item tab is now the fortification tab: new tab picture (sandbags and wire), hover text "Fortifications
  and items". Page order: heal, injection, mine; the fortifications (scrape after the foxholes and the tunnel);
  then the other item actions. set/panel_control/right_useitem.set.
- No engine change. A fourth tab is not possible from mod files; see notes/robz-open-items.md N-204, N-208.

## One shared mission script for all maps and missions (2026-12-05, not run in the game)

Owner: "Add an include mission script file to all multiplayer maps and missions so that I can add stuff to all of
them at once."

- New resource/map/_robz_all_missions.inc: comments only (what it is, rules, a worked example), so nothing changes
  in play until something is added to it.
- All 449 .mi files of the mod (399 multiplayer, 50 skirmish) read it: one dated comment line and
  (include "/map/_robz_all_missions.inc") just before the closing brace of {mission ...}. Nothing else changed.
- Not covered: 136 base game mission files of maps the mod does not override. The map editor drops the line when
  it saves a mission. Details: notes/robz-all-maps-include.md.

## Squad smoke buttons: auto actions fixed and on the infantry bar (2026-12-04, not run in the game)

Owner: "Adjust the auto scripts and add them in to infantry bar."

- interface/action: "auto_throw_smoke_mass_on self.set" is now auto_throw_smoke_mass_on_self.set and really drops
  the smoke on the squad (effect throw_smoke_on_self, button throw_smoke_mass_on_self). It was a copy of the
  plain auto throw.
- set/panel_control/right_attack.set: auto_throw_smoke_mass and auto_throw_smoke_mass_on_self added.
- scrape.set uses its own button name scrape (picture follows); hedgehog_big pictures renamed with the
  underscore so the game finds them.
- Hint texts for the three squad smoke buttons (localization/dlg_ingame/mod/actionbar.inc).
- Not done: a fortification tab of its own. The game loads three button groups only; see open items N-204.

## Action icon for the mass smoke throw, first sample (2026-12-04, not seen in the game)

Owner: "build an MVP for one of the action buttons so I can examine it".

- New: interface/scene/panel_control/throw_smoke_mass_00.tga to _03.tga (normal, hover, pressed, disabled).
  Three smoke grenades on the base game button tile. The button showed the blank stub before.
- Six other action buttons still have no picture; see notes/robz-open-items.md N-202.

## Map names: quality colour from the owner list, S mark removed (2026-12-04, not seen in the game)

Owner: "Update only the Q color code in all multiplayer map localizations based on this list. Ignore the ones
that are white"; "you can drop the S and its color code from all maps".

- localization/mission_multi/mod/multi.inc: the coloured S is gone from all 188 map names.
- Q colour changed on 18 maps: Road to Langres, Hutor, Hutor 2, Takama, Tessel, Tessel R, Bir Hacheim, Kurchatov,
  Country Roads, Russia, Port, Pomorze, Lublin, Volga River (to yellow); Forest 2, Forest 2 Remixed, Steppe Town
  (red to orange); Hemeroulle 1219 (to green). 76 listed maps already had the listed colour.
- White rows of the list and the 50 maps not on the list keep their Q colour.

## Tow points: last 3 tractors fixed, base game models copied (wave 23, 2026-12-04, not run in the game)

- Owner: "Fix all the clips". Follow-up to the tow point entry below (job towbone).
- dodge, gmc_cckw and universal had their models only in the base game. Their .mdl text files are now copied
  from the base game (resource/entity/e2.pak) into the mod at the same path, byte for byte except the link2 bone
  translation and one dated comment line above it. Origin: Men of War: Assault Squad 2 base game files.
  Meshes, textures and animations still come from the base game (the mod already does this for 419 models).
- link2 moved straight back by the worst allowed clip + 0.1 m: dodge 0.50 m, gmc_cckw 0.60 m, universal 0.62 m.
- Allowed tractor x gun pairs that clip: 165 -> 0 (straight 89 -> 0); since towbone 5958 -> 0 of 11406.
  Beyond the tow limit (information only): 67 -> 28.
- Gun hitches left as they were (m2a1l, np_m5cannon, m5, type2_20mm, type41_mountaingun): no pair clips now.
- Notes notes/robz-tow-points.md; BALANCE 0zzzzk; open items N-196. Records E:/arsenal-tmp/wave23/towbase.records.md.

## Specialist cards keep their hand prices; devils radio at the 60 mm price (wave 23, 2026-12-04, not run in the game)

- Owner: "Things like miners, light mortars, and tankmen, radiomen, mine disposals in the singlebuys are manually
  priced since they are specialist equipment."
- 148 card lines back at their price before job priceimpl: miners 40, tank crew 37, light mortar teams 20,
  mine disposal (2-man sappers) 19, vehicle crews 19, radiomen 13. Sum 8620 -> 17065 (as before the price job).
- Each comment line marked {cost <hand>} {manual} {calc <calculator>}; card line says "hand price kept".
  Five more cards of these kinds were already manual (jap knee mortar x3 to x5, usa 1942 radioman 105 / 155).
- Owner: "the radioman for devils uses the 60mm price for the radio."
  1942 devils_brigade 435 -> 255 (radio at 20, not the 81 mm 200).
- pricecheck --check OK. Snipers, AT, flamers, engineer squads: owner not decided, unchanged.
- Rule: notes/robz-price-rule.md "Hand priced specialist cards"; BALANCE.md 0zzzzm; open items N-198.

## Infantry bullets checked for the damage randomizer, 4 moved to their calibre row (wave 23, 2026-12-04, not run)

- Owner: "Make sure new infantry bullets are tagged properly for the damage randomizer".
- How a bullet is recognised: human.inc process_bullet_hit picks its damage roll row by the tags of the ammo
  (file name parts split on dots plus the {tag} words); the weapon tags are not read there.
- All 15 new or renamed rounds since the import are tagged right: the 12 AP belts and clips carry the same
  calibre tag as their ball round, the 2 sniper HE clips land in rifle_fg, ptr_fg has no row like ptr.
- Fixed (old rounds in the row of another calibre): 7x57 and zb_vz26_mag (7.92x57) 7-62_rifle -> 7-92_rifle;
  bredasafat_belt and 7x56 (7.7x56, .303) 7-62_rifle -> 7-7_rifle. Vehicle class (robz_sa_class) unchanged.
- Left for the owner: shotgun, AT rifle, beam rounds get no roll; De Lisle fires the rifle round; SKS clip in
  the full rifle row; rifle_fg has no foot or helmet line. Table BALANCE.md 0zzzzl, open items N-197.

## Small shovel: 1x2 in the inventory, picture framed to fit (wave 23, 2026-12-04, not run in the game)

- Owner: "Change the small entrenching shovel to be 1x2 in inventory and adjust its camera view so its in
  picture".
- Item: stuff special/small_shovel (the one the breeds carry, model entity small_shovel). Other shovels
  untouched: trench_spade, tunnel_spade, spider_hole_spade (4x2), entrenching_tool*, spade_inv_*,
  body/us_haversack_shovel.
- Size: no size line (engine default 2 2) -> {size 1 2} (1 wide, 2 high).
- Picture: small_shovel.mdl preview "Stuff" fov 16.3298 -> 19.3953; camera place and aim kept. The 1x2
  picture now shows 4.81 x 11.0 model units around the 2.95 x 9.84 shovel (old view cut it off).
- 849 breeds carry one; the item now covers 2 cells, not 4, so no soldier loses room. Mass unchanged.
- BALANCE.md 0zzzzi, open items N-194.

## Helmets and gear all in the entity manager group "equip" (wave 23, 2026-12-04, not run in the game)

- Owner: "Make sure 'gear' and 'helmets' are all properly setup and in the entity manager", narrowed to
  "the helmets and gears only need to be all setup under a group in the entity manager".
- Entity manager = resource/set/entitymanager.set: a dropped item joins the first stuff group whose tags it has.
- 222 helmets and caps and 36 of 42 gear items were already in group "equip" (tags head / body).
- 6 were in no group: body/garpun, body/jelet_mac_gop_dark, packs/ita_pack1, ita_pack2, med_backpack,
  mg_backpack. Group "equip" got {tag "itemin1hand armor"} and {tag "capacity keepEntity"}: exactly those 6.
- Left for the owner: 189 helmet/cap/gear entity folders with no set/stuff item (art only); packs now
  dissolve with the other dropped equipment past 10 on the map.
- Table notes/robz-gear-and-helmets.md, open items N-195. No balance value changed (no BALANCE.md topic).

## Paramarines: Boys anti-tank rifle gunner and assistant in every squad card (wave 23, 2026-12-04, not run in the game)

- Owner: "The assitant then becomes the at rifleman. He is added to all squads. Another rifleman becomes an assistant."
- Read as: in each Paramarine squad card two plain riflemen become the Boys gunner (20 rounds) and the named
  assistant (no AT rounds); no man added, squad sizes stay as they were.
- usa/squads_43-45.set paramarines: card form squad_8 -> squad_9. Under squad_8 the assistant added by atrload
  (member9) was never read, the card spawned 11 men; now 12 as before atrload. Cost 219 -> 237.
- usa/squads_43-45.set paramarines_drop: 2 usa_paramarineb -> usa_paramarine_boys + usa_paramarine_boys_asst
  (squad_7_vehicle -> squad_9_vehicle), 11 men. Cost 263 -> 269.
- usa/squads_42.set paramarines and paramarines_drop: 2 paramarineb -> new 1942 breeds paramarine_boys and
  paramarine_boys_asst (squad_5 -> squad_7, squad_5_vehicle -> squad_7_vehicle), 12 men. Cost 215 -> 220, 265 -> 270.
- New breeds breed/mp/usa/paramarine_boys.set (M1A1 carbine, Boys, 20 rounds, as usa_paramarine_boys) and
  paramarine_boys_asst.set (copy of paramarineb); vet_6 rows in years_soldiers.set; names in desc/mod/human/usa.inc
  "Paramarine AT Infantry" (text of usa_paramarine_boys) and "Paramarine AT Rifle Asst.".
- Prices: pricecheck --sync then --check OK; live cost = new comment {cost}, oldest "was cost(N)" kept.
- BALANCE.md topic 0zzzzf (note under 0zzzz), open items N-191. Records E:/arsenal-tmp/wave23/paraboys.records.md.

## Tow points: hitches moved back so towed guns do not clip (wave 23, 2026-12-04, not run in the game)

- Owner: "Adjust the tow bones on vehicles so that they never clip with anything they can tow by their limit".
- Engine [V]: the gun origin hangs from link2 at the 3D length of link1, inside a 45 deg cone around the link2
  x axis (backward); the gun takes its close.anm travel pose. No size check in the engine; the RobZ limit is
  heavy_tow tractors for cannon_heavy guns (scripts; only the BS-3 is actually refused).
- Measured 14625 tractor x gun pairs on the 3D meshes, straight and at the widest swing. Allowed pairs that
  clipped: 5958 before (2986 even straight), 165 after, all on 3 base-game models (dodge, gmc_cckw, universal).
- 77 tractor models: link2 moved straight back by the worst clip + 0.1 m (0.34 to 1.29 m; m4a3m 1.29,
  churchill_kangaroo 1.05, 3ro 1.00, jeeps 0.76, Bedford 0.71, Sd.Kfz.251 0.82). Never sideways; tow lists kept.
- 4 guns had the eye inside their own trail: link1 moved toward the tractor on d1 0.26, 61k 0.48, maxson 0.20,
  flak38_wheeled 0.15 m (now 0.10 m short of the trail tip).
- Trade-off: many hitches now sit 0.5 to 1.2 m behind the body; the hook mesh stays, so small guns hang behind it.
- Files: 81 .mdl (one bone line each, dated comment above with the old translation). Notes
  notes/robz-tow-points.md; BALANCE 0zzzzb; open: N-187. Records E:/arsenal-tmp/wave23/towbone.records.md.

## Map 3v3_alexandria taken out; veteran Pak 43 and Guards BS-3 traverse (wave 23, 2026-12-04, not run in the game)

- Owner: "adjust the vet values of those guns accordingly. Remove alexandria from the map list".
- pak43_vet.def and bs3_guard.def: {bone "turret"} {speed 0.0008 -> 0.0011} (ratio 1.6 to the base gun kept).
- resource/map/multi/3v3_alexandria moved out of the mod to removed-maps/3v3_alexandria (repo root, not packed,
  nothing deleted). Name text in localization/mission_multi/mod/multi.inc commented out; line removed from
  resource/map/multi/filenames.txt. To bring it back: move the folder back and uncomment the name.
- BALANCE.md topics 0zzzzg (rows added) and 0zzzzh, open items N-193.

## 8.8 cm Pak 43 and 100 mm BS-3: faster gun traverse (wave 23, 2026-12-04, not run in the game)

- Owner: "increase pak43 and BS3 gun traverse from 0.0005 to 0.0007".
- entity/-vehicle/cannon/pak43/pak43.def and bs3/bs3.def: {bone "turret"} {speed 0.0005 -> 0.0007}.
- Not changed: pak43_vet.def and bs3_guard.def (own higher values already), gun_rot (elevation) speed.
- BALANCE.md topic 0zzzzg, open items N-192.

## Multiplayer spawn points: every mode of 21 maps up to its lobby size (wave 23, 2026-12-04, not run in the game)

- Owner: "Add spawns to the maps". Scope, owner: "you also need to do assault zones and frontlines for these".
  Size, owner: "Assault zones was the actual size reference you should have been using".
- Rule: each player in team slot n needs a map_point {team a|b} {order n}, else the match fails at start
  ("MapPoint not found"). Size = Assault Zones (battle_zones) lobby limit; all modes of a RobZ map share it.
- Wrong keys fixed (no new points): 3v3_alexandria both modes (east group to team b), 8v8_lombardy2 combat
  (b1-b8 said team a), 4v4_stanlingrad_2 combat (b5 -> b4), 6v6_bulge_remix2 assault zones (b6 order 2 -> 6),
  6v6_pomorze combat (a8 -> a3, a7 -> a6, b7 -> b5), 8v8_warfare_2 assault zones (a8 order 3 -> 8),
  a_frontlines/5v5_factory phase 3 (b33, b35 orders 3, 5).
- 60 new points in 18 mode files (17 maps): combat of 3v3_tobruk_outskirts, 4v4_satsinsgerad, 5v5_astrakhan,
  5v5_astrakhan_remixed, 5v5_warfare3_remix (+ its assault zones), 6v6_bulge, _remix, _remix2, _remix3,
  6v6_kalinina, 6v6_warfare_3, 6v6_westland, 8v8_country_fields, 8v8_moldova, 8v8_moldova_144mid, 8v8_warfare_2.
  Positions from the assault zones points of the same map where they exist, else the line continued.
- Check: all 534 map+mode rows covered; all 207 RobZ maps: no mode below the assault zones size, no lobby name
  <N>P off. No new modes built: the 20 maps have no frontline file, 5v5_factory has only frontline (owner).
- Files: 25 .mi under resource/map/multi, comment line above each point. Notes notes/robz-map-spawns.md,
  notes/robz-map-sizes.tsv; BALANCE 0zzzzd; open: N-189. Records E:/arsenal-tmp/wave23/spawnfix.records.md.

## Lobby map names: player count set to the real lobby limit on 4 maps (wave 23, 2026-12-04, not run in the game)

- Owner: "Adjust the localization name to change the XvX in the left half of the name to the correct amounts as well."
- Owner, scope: "you also need to do assault zones and frontlines for these".
  Covered: combat, assault zones (battle_zones) and frontline names (a_frontlines, 21 of 21 match).
  There is one name per map folder for all its modes, no per-mode text.
- Lobby names are "<N>P <Q> <S> Name <XvX> (author)"; the left part is the total player count <N>P. 4 of 188 such
  names did not match the lobby limit (map.info maxPlayers): Russy 2 6P -> 4P, Melting Pot 8P -> 10P,
  Russian Summer 12P -> 14P, Sainte-Mere-Eglise 12P -> 16P. Only the digits changed; comment line above each key.
- The coloured XvX on the right (play size, red = smaller than full) is kept; 3 green ones now read less than the
  full size (owner to say). Folders, map.info and limits unchanged.
- File: localization/mission_multi/mod/multi.inc. BALANCE 0zzzze; open: N-190. Records
  E:/arsenal-tmp/wave23/mapnames.records.md.

## Buy card prices set from their ;{price} comment lines; price rule and pricecheck (wave 23, 2026-12-04, not run in the game)

- Owner: "no you edited the wrong breed numbers. You are changing the commented line above which is the numbers soon to
  be implemented. In fact just implement them and then put the old price as a comment. Keep the old comment line but
  have a rule to keep it updated when actual prices change."
- Job mpprice (BALANCE 0zzzy) had changed nine live costs by its own sums; wrong reading. Now every buy card costs the
  {cost} of the calculator line above it: 604 card prices changed in 48 unit list files (sum over all armies 78202 ->
  66486, median -11; 186 rises, 421 falls). Each changed card line ends in "; 2026-12-04 was cost(N)".
- 30 comment lines were stale (card members changed after they were written, or the owner card rulings of 2026-11-28:
  ger2 0.8 / 0.9, rus 0.88, sapper 1.2, sequence percents): refreshed with the calculator first, then implemented.
- The nine mpprice cards (before / mpprice / now): orita 13/15/14, ger smgs2_40 14/16/14, ger2 elites 207/166/188,
  elites_para 374/299/411, storm_mech_ost 182/164/147, jap smgs2 11/13/13, smgs2b 10/13/13, rus rifle_sa 13/15/15,
  rus smgs2 12/14/14. The mpprice comment lines are gone.
- Rule: notes/robz-price-rule.md; check script build/pricecheck/pricecheck.js (--sync, --check) with its snapshot
  pricecheck.state.json; 13 priced cards without a comment line got one marked {manual}. Soldier values in
  soldiers.set are not changed (shared level_N defines). Records E:/arsenal-tmp/wave23/priceimpl.records.md.
- Files: set/multiplayer/units/<side>/*.set (48). BALANCE 0zzzzc; open: N-188.

## Minor bleeding class, worsening to major, fragment wounds by blast zone (wave 23, 2026-12-04, not run in the game)

- Owner: "All damage over 10 should cause a new minor bleeding class at 1/4 damage rate. Minor bleeding can worsen to major bleeding if the tag is prompted multiple times. Both end the same way. They cannot stack. The blast zones fragmentation percent chance should also chance bleeding based on the established realistic amounts of receiving some shrapnel"
- Two bleeding classes, one timer, no stacking. Major stays as before (7 HP at the start, 10 HP every 5 s, same
  start rolls). Minor is new: 2.5 HP every 5 s (1/4), orange "minor bleeding" report, no wound cry.
- Minor starts on every hit with a known damage over 10 that does not start major: body bullet rows (15-60 HP),
  foot rows (rand_damage2 18.75+), wire (20), falling parts (40-120), hangfire (50) and melee blows over 10
  (blow damage is the command value). Burns, drowning, falls and lethal rows do not bleed.
- Worsening: the 3rd minor start in one bleeding switches it to major; a major roll switches at once. Both end
  through bleed_end (bandage, 10 s quiet, vehicle, death), which clears every class and count tag.
- Blast: the flat 10 % bleed roll is gone. Each blast hit a man survives rolls a fragment wound by zone: near
  45 %, mid 37 %, far 30 % (bell law of notes/robz-blast-curve-proposal.md 7.2 averaged over each zone); 22 % of
  fragment wounds are major, so major per blast hit is at most 9.9 % (was 10 %). Blast scaling and zone damage
  unchanged.
- 5 named alerts (notes/robz-script-alerts.md). Sub-mod robz blast test range has its own human.inc: not changed,
  it would need the same change.
- Files: set/interaction_entity/human.inc. BALANCE 0zzzza (and 0za); open: N-186.

## Vehicle speeds at 2/3 of real, historical gears and slope limits (wave 23, 2026-12-04, not run in the game)

- Owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real. Add their historical gear ratios and slope modifiers and limits as well"
- MaxSpeed = real road speed x 2/3 on 471 tank, carrier and car defs; Goliath at the real speed. Normal = Fast =
  MaxSpeed, Slow 0.45 x. robz_crash.inc speed bands scaled the same way (real km/h entered at 2/3).
- Each vehicle got its historical gearbox as Gears / RearGears (share of top speed per gear, at most 5 in the
  engine), its historical slope limit as MaxSlope (class figure where none was found) and StartTime / StopTime
  from power and weight, so climbs and acceleration follow power to weight.
- Not changed: towed guns, planes, boats, trains, carried weapons (267 rows, listed). 90 defs are short of
  their slope limit by power and 21 have no power figure: listed, not bent. Pather profiles: proposal only.
- Files: about 450 vehicle defs and includes under entity/-vehicle, set/interaction_entity/robz_crash.inc,
  49 sub-mod copies regenerated (robz shrapnel canister). BALANCE 0zzzw; notes/robz-gearboxes-and-slopes.md;
  open: N-181.

## Anti-tank rifle loads: SAS and Paramarines, named assistants (wave 23, 2026-12-04, not run in the game)

- Owner: "give sas 20,20 in all years name a normal non specialist rifle man as an assistant."
  Owner: "Paramarines 20 in all years name a normal non specialist rifle man as an assistant."
- Read as: the Boys rifle gunner carries 20 rounds; one ordinary rifleman of the squad keeps his rifle and kit and
  becomes the named assistant (SAS: also 20 rounds; Paramarines: no rounds). No man added, card cost unchanged.
- SAS stormtroopers and stormtroopers_drop (eng, 1943-45): eng_sas_at_rifle 15 -> 20; one of the 2 eng_sas_rifle1
  is now eng_sas_at_rifle_assist "SAS Commando AT Rifle Asst." with 20 rounds.
- Paramarines (usa, 43-45 list): usa_paramarine_boys 15 -> 20; one of the 3 usa_paramarineb is now
  usa_paramarine_boys_asst "Paramarine AT Rifle Asst." without rounds. Left: paramarines_drop and the 1942
  paramarine cards (no anti-tank rifle man in them).
- Files: set/breed/mp/eng/eng_sas_at_rifle.set, eng_sas_at_rifle_assist.set (new), usa/usa_paramarine_boys.set,
  usa_paramarine_boys_asst.set (new), set/multiplayer/units/eng/squads_42-45.set, usa/squads_43-45.set,
  soldiers.set, localization desc/mod/human/eng.inc and usa.inc. BALANCE 0zzzz; open: N-185.

## MP buy prices: single buy multiplier, Ost front elite discount (wave 23, 2026-12-04, not run in the game)

- Owner: "Some single buys do not have their price modifier in mp." Six single cards cost the bare soldier MP; they now carry the
  single buy x1.15 that their siblings carry (eng smgs2, usa riflemans2, ger_ss smgs2_40): axis_minor orita 13 -> 15,
  jap smgs2 11 -> 13, jap smgs2b 10 -> 13, rus rifle_sa 13 -> 15, rus smgs2 12 -> 14, ger smgs2_40 (1944-45) 14 -> 16.
- Owner: "Ost front is missing their high tier price discount." Clarified: "ostfront is ger2". The ger2 sheet discount on its
  elite squads (owner 2026-11-28: elite jager 0.8, elite fallschirm 0.8, mech gebirgs 0.9) was only in the price
  model, never in the card costs: elites 207 -> 166, elites_para 374 -> 299, storm_mech_ost 182 -> 164.
- Same in every preset that shows the card (1943 for the two rus cards, 1944-45, 1944, 1945). Unchanged since 1.30.10
  before this fix.
- Files: set/multiplayer/units/axis_minor/squads.set, jap/squads_44-45.set, rus/squads_43-45.set, ger/squads_44.set,
  ger2/squads.set. BALANCE 0zzzy; open: N-183.

## Ricochet tables (wave 23, 2026-12-04, not run in the game)

- Owner: "Fix the auto ricochet angles to be more realistic?" Then: "leave the slope table alone for now".
- Engine read: a shell bounces only after it failed the slope test; the bounce chance is a material table keyed
  by the grazing angle; the slope test itself (OvermatchDamping) was left as it is.
- Steel: a failed shot now glances off mostly above 60 deg from the normal and rarely below 45 deg (55 % at 45 deg
  before, 20 % now; 72 % at 55 deg before, 55 % now).
- After a bounce a shell keeps far less penetration (35 % at 30 deg grazing, was 75 %); tungsten-core rounds
  (APCR, HVAP, APDS) keep almost nothing.
- Ground, rock and roads, concrete, ice, water, wood: bounce only at flat angles, as real rounds do; sand, snow and
  swamp now let a round skip at very flat angles (never before).
- Files: set/material.set, set/stuff/gun/gun.pattern, gun2.pattern, gun_art.pattern, gun2_art.pattern.
- Tables, sources and the slope comparison (proposal only): notes/robz-slope-and-ricochet.md; open: N-182;
  BALANCE 0zzzx.

## Review fixes (wave 23, 2026-12-04, not run in the game)

- Owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a
  high level." Three hostile reviews; each claimed fault was read in the files first, fixed only if it held.
- Scripts: tank knock-outs (8 places in tank.inc, the pierce knock-out) now end in a wreck (mp_destroy); a car or
  motorcycle killed by a blast with the load gate shut gets the quiet wreck; the tank hull fuel leak roll is off
  again; the Goliath blasts once; the Sturmtiger keeps only its generated blast; a burning ammunition truck or
  crate always explodes; a burned vehicle burns out properly; armoured cars throw the turret only on an
  ammunition detonation; crash wrecks keep the chassis only with a working engine; the crew bail timer stays off
  on a dead tank; MG jam modifiers are cleared again. Four new named alerts, one changed (notes/robz-script-alerts.md).
- Data: lcvp includes armor.inc; item names fixed in 7 defs (37 mm, 88 mm, 17-pdr, 32 cm incendiary rocket);
  a stray paren in blitz3_6eng_ger2; the para crate crate8_inf is an ammunition crate; ff_diesel on 91 diesel defs.
- Generator build/loadgate: all 674 local defs (was the 565 fielded), real filler kg for 22 rockets, bombs and
  launcher rounds, rounds the engine counts as 0 left out, unresolved item names reported. 156 defs rewritten;
  13 explode / burn-out answers changed (Stuka zu Fuss, Nebelwerfer 42 and s.W.G. 41 now explode). 49 sub-mod
  copies of robz shrapnel canister regenerated. Values: BALANCE.md 0zzzv. Open: notes/robz-open-items.md N-179.
- Leftovers (owner: "Fix the proven faults"): a tank knocked out by a turret kill or an engine fire now also ends
  as a wreck (mp_destroy after the crew bails); heavy tanks no longer roll spall twice for a medium high-velocity
  hit (a copied row); two empty handlers and two copied unit.reg blocks commented out. Two new alerts. Not
  changed: the M5A1 engineer tank override (its explosion already goes through the load gate; owner question),
  the fire band rule (table for the owner). N-180.

## Slow cook-off and propellant (cookoff build 1 and 2, 2026-12-04, not run in the game)

- Owner: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."; then "Handle propellants as well"; then, asked whether tanks that explode today get the slow tail too:
  "Yes, tanks too".
- Burning vehicles now cook off slowly (new set/interaction_entity/robz_cookoff.inc, generated rows
  robz_cookoff_gen.inc, both in entity.set before vehicle.inc). Build 1: every vehicle that burns out (half-tracks,
  trucks, cars, small-gun vehicles, tanks under their gate) gets single events per kind of load for up to 6 minutes
  (scale 1:10): propellant flashes, small-arms pops, 20-25 mm rounds, grenades, launcher rounds, mortar bombs,
  shells, AP mines (own blast of the item at a chance), AT mines and charges (fierce burn). One roll at the start
  may add a late mass event of what is left (0.25 for over 20 kg of AT mines and charges, 0.10 over 2 kg, 0.05 for
  grenade, rocket and bomb loads). The box is cleared at the end; no turret toss, the wreck stays.
- Build 2: tanks above their gate keep today's fast cook-off unchanged (chances, explosion, clear_inventory); a
  snapshot of the box is taken before the clear (general_scripts_defines.inc cookoff_hatch and robz_nx_cookoff)
  and the same single events run from the 250 s smoke step on. No mass event in the tail; a tank that exploded gets
  none.
- Propellant: the fill band of the ammunition fire chance (safety_fire.inc, safety_open_inside.inc) is now the
  propellant aboard, read live with min_mass rows per def (class references 40 / 60 / 190 / 275 kg). Gate, blast
  steps and the fb_e instant chance stay on the explosive count; the instant chance now needs the gate (nx_ok).
  Vehicles with grenades, mines or charges but no rounds no longer start an ammunition fire (45 defs, half-tracks,
  MG tanks, flame tanks); their load cooks off instead.
- Generator build/loadgate/loadgate_gen.js: box explosives never open the gate (option --box-explosives removed);
  cook-off and propellant tags on 411 defs in the same LOADGATE line; table columns propellant kg, box kg by kind,
  cook-off class. 29 sub-mod copies of robz shrapnel canister regenerated; the test range entity.set has the new
  include lines. Values: BALANCE.md 0zzzu. Alerts: notes/robz-script-alerts.md. Open: notes/robz-open-items.md N-178.

## Each vehicle explodes by its own load (loadgate C, 2026-12-04, not run in the game)

- Owner: "set blast loads thresholds and sizes based on individual vehicles and their base loads".
  Before: one gate per class (count 37.5 light tank, 45 medium, 54 heavy, 37.5 robz_he_load) and one class blast.
- Now: B = kg of explosive that can detonate in the base load (shells 37 mm and up, HEAT, AP bursters, mortar
  bombs, rockets; mines, charges and launcher rounds in the own box only on a vehicle with a gun). The vehicle may
  explode while its load is over max(2 kg, 0.15 x B); the dynamite of every tank and other non-B items cancel.
  B of 2 kg or less: never explodes (burns out; a gun gets the quiet wreck). Blast: 0.65 x the kg aboard on 7
  cube-root steps 2 to 160 kg, picked at the gate and again at the explosion.
- Generator build/loadgate/loadgate_gen.js (--plan / --apply / --check) tagged 424 of 565 fielded defs (68
  robz_nxt_never); new include set/interaction_entity/robz_loadgate.inc (entity.set, before vehicle.inc);
  vehicle.inc and tank.inc use it for tagged defs, untagged defs keep the class lines. 39 sub-mod copies of
  robz shrapnel canister regenerated. Table: notes/robz-vehicle-load-gates.md. Values: BALANCE.md 0zzzt.
- 46 full-load answers changed: 34 now burn out (light tanks and armoured cars with small guns, 20-30 mm flak tanks,
  Mk II / Mk III, Crusader I / II, M4A3 and T-34 variants with no gun explosive), 3 now explode (QF 17-pdr x2,
  Type 4 75 mm), 9 mortars now get the quiet wreck instead of exploding.
- Mortars (15 defs, incl. the Type 97 150 mm) always get robz_nxt_never whatever their load: the quiet wreck of
  cannon.inc (owner, standing: "small guns and mortars neither explode nor burn out").
- Ammo trucks, crates, robz_he_stock, robz_nx_free and trains unchanged. Shell blasts unchanged.
- Test range sub-mod: its copy of entity.set lacks the new include; rerun its build/fuze_test.js before using it.

## AP and HEAT rounds on the HE load scale (loadgate B1, 2026-12-04, not run in the game)

- Owner: "make sure heat and ap rounds have a realistic ammo load and scales with the he system well".
- AP, APHE and HEAT rounds now add to the vehicle load what an HE shell of their real explosive adds (count =
  8.39 x kg^0.49). Only the dead area 0 0 layer moved: shell/.presets AP macros dead layer 0, 68 ammo files got
  one load layer. What a round does at the target is unchanged. Solid shot and APCR keep their live ring
  (1.2 / 1.0), no negative layers. Pak 36, Pak 38, Raketenwerfer then exploded; QF 17-pdr (2 defs) and Type 4
  75 mm burned out (both changed again by loadgate C above). Table: notes/robz-ammo-load-counts.md. Values:
  BALANCE.md 0zzzs.

## Half-tracks set up the same way across each family (2026-12-04, not run in the game)

- Owner: "Make sure all the half-tracks are setup correctly." An audit of the 56 half-track defs found 22 points
  (X01-X22); 35 game files changed, none new. Values in BALANCE.md 0zzzr.
- Wheels: the front tyres of the np_ Sd.Kfz. 251 defs (13 files) and of the Sd.Kfz. 7 now reach a part of the
  model, so the tyre flat, tear and slow rules work on them. Sd.Kfz. 250 models (250/1, 250/11): the right front
  tyre and the right road wheels sit on the right parts (they were on the left ones).
- Classes: sdkfz250_1_single and the car copies of the np_ Sd.Kfz. 251 get the half-track wheel block wheeled_8;
  the 251/16 gets flamer_tank (flame oil fire, then burn-out); the M3 GMC (np_t15) is marked open-topped.
- Explosion gate: M3 (US) single loses robz_he_load (kit bazooka only); the car copy of the 251/10 gains it.
- Crew: the 251/9 gun place is the gunner place (it was a second driver place).
- Masses to the real gross weight [H]: US M2, M3, M5, M15A1, M3 GMC, T19, T48; np_ Sd.Kfz. 250/1, Flak 18 Sfl,
  Panzerwerfer 42 Maultier. M3 top speed 72 km/h on every def with the M3 model.
- Loads to the real stowage [H]: T48 99 rounds, 251/9 52, M16 5,000 .50, T19 8 (types as Gates of Hell).
- Held for the owner or a game test: duplicate 251 names (X04), class moves between the car and tank families
  (X06, X07, X22), the Sd.Kfz. 7/2 load, five masses without a solid figure; still open: X17-X21.

## Shrapnel and canister rounds moved to their own sub-mod (2026-12-04, not run in the game)

- Owner: "batch you can split the shrapnel and canister files into their own mod"; the owner then chose: every round
  leaves the main mod, including the old 37 mm canister. New sub-mod folder "robz shrapnel canister" (name RobZ
  Shrapnel Canister, Require robz realism mod 1.31.0). Values in BALANCE.md 0zzzq.
- Moved, 36 files: 10 rounds (37 mm US canister; 45 mm and 76 mm Soviet canister; 76 mm Soviet, 75 mm Italian,
  75 mm and 105 mm Japanese shrapnel), 11 tail effects, 11 ring carriers, the 4 files of the 37 mm round model.
  The moved model def now names the item "bullet37 us canister" (it still named the old "bullet37 canister").
- Main mod: round load lines out of 48 unit defs, each HE count back to its "was" value (total kept); 26 supply
  rows out of properties/resupply_generic.inc (each left as a dated comment line SC-S01..SC-S26).
- Sub-mod: whole copies of those 49 files WITH the round lines, made by build/gen_copies.js from the current
  main-mod file (49 of 49 equal the old files byte for byte). Rerun it after any main-mod change to one of them.
- Kept in the main mod, should do nothing without the rounds, not run [T]: gun {parameters} blocks,
  scale_canister, AI ammo rules (ammo.set), name texts, carrier scripts (dummy.inc), blast dispatcher and ring
  bands (human.inc), ring guards (cannon, flora, fortify, blast_safety).
- Blast test range: now also requires robz shrapnel canister; its entity.set copy got the 3 includes of
  2026-12-04 (robz_crash.inc, robz_sa_class.inc, robz_tear.inc) at the main-mod place. Its build scripts were
  not run.

## One piece tear rule by cause: guns, wheels, tank turrets (2026-12-04, commit fbb7d02c1, not run in the game)

- Owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally"; "The
  tear is especially important in 'cannons' and whells". 17 game files: new robz_tear.inc, 16 changed (cannon.inc,
  car.inc, moto.inc, tank.inc, general_scripts_defines.inc, entity.set, 10 defs). Values in BALANCE.md 0zzzp.
- Guns, mortars and MG stands share one blast table for shields, wheels, trail legs and the upper carriage. A
  blast rips light parts; a solid shot breaks but does not throw; a detonation throws heavy parts; a burn-out
  throws nothing. All chances [E].
- Shells let tyres down instead of throwing wheels. Wheels fly off at 0.25 when a car, truck, armoured car,
  half-track or motorcycle dies by explosion; never on a burn-out or crush. Car and motorcycle crush deaths throw
  nothing. 8-wheel vehicles stop on the 2nd torn wheel; half-tracks slow on a torn front wheel.
- Two choices made without asking the owner, easy to flip (old rows kept as comments): turrets of live tanks and
  upper carriages of live guns are no longer thrown by single hits or blasts (only on a detonation; towed guns
  also on a blast over E 9 at 0.3); a quiet gun wreck throws its wreck parts (0.5) only after a blast.
- Wreck parts 0.5 for every gun class. Wheel tags on 9 defs, flat-only tag on obice210. 11 new named alerts.
- Not done: 3 base-game-only defs, 4 mortars with wheels on the cart bone, 5 MG stands without a wheel part; model
  gaps (44 gun wrecks without parts, 49 shields on the carriage bone, and more) listed in 0zzzp.

## Smaller crate blast, engineer trucks burn out, small guns knocked out quietly (2026-12-04, commit f38dd7eee)

- Owner: "Crates should be smaller. The equivalent of 5-6 rounds of 75he."; "Engineering trucks need not
  explode"; "Small guns and mortars should not explode or burn out (how would they they have no engine)". 9 game
  files (vehicle.inc, cannon.inc, 7 defs). Not run in the game [T]. Values in BALANCE.md 0zzzo.
- Ammunition crate blast = 5.5 rounds of 75 mm HE [E]: c4 22.1 r0 0.5 r1 0.5 + c4 6.6 r0 3 r1 12 (was c4 15 +
  c4 2, the heavy tank cook-off), vehicle.inc; FX tank_die kept.
- robz_he_stock removed from the 7 engineer trucks: they burn out like other trucks, no blast.
- cannon.inc: guns, mortars and MG tripods below the gate get the quiet crash wreck instead of the burn-out (crew
  thrown off, wreck, no blast, no fire, no smoke); the vehicle fire (_burn) is refused on guns. Guns with a real
  shell load (over 37.5) still explode. Settles 0zzzn open item 1 (30 small guns).
- New alerts robz_nx_gun_wreck_on_ok and robz_nx_gun_burn_called.

## Vehicles without real explosives burn out instead of exploding (2026-12-04, commit 5e8082a1d, not run in game)

- Owner: "units that do not have meaningful amounts of explosives like half tracks should not explode"; "Ammo
  trucks and crates can explode too, assume always full for now, fairly large explosions". 204 files (5 scripts,
  199 defs), notes N-160, N-161. Values in BALANCE.md 0zzzn.
- Counts as explosive (owner-confirmed, Set 154): shells 37 mm and up, mortar bombs, rockets, mines, demolition
  charges. Not: small arms, grenades, 20-25 mm, flame fuel.
- One gate on the vehicle explosion (vehicle.inc robz_nx_check, first answer kept as tag nx_ok): boats, aircraft,
  trains, ammunition crates and tag robz_he_stock always pass; tanks by live load over 37.5 / 45 / 54 (light /
  medium / heavy) [E]; tag robz_he_load over 37.5 [E]. Everything else burns out (robz_nx_burnout): crew bails,
  fire, wreck; no blast, no turret toss, no crew throw.
- Routed through the gate: cook-off wrappers (general_scripts_defines.inc: cookoff, pre_explosion,
  pre_cookoff_call), the tank turret pierce that called _explosion, 6 armoured car / light tank blast_hit rows.
- Def tags: robz_he_load 167 (122 guns, 33 armoured cars and half-tracks, 11 cars and trucks, 1 gun carrier),
  robz_he_stock 31 (29 ammo and engineer trucks, 251/4, Goliath), robz_ammo_box 1 (crate8_art).
- Big blasts from existing values [E]: ammo, supply and engineer trucks c4 20 r0 10 r1 25 with train_die;
  ammunition crates the heavy tank cook-off (c4 15 + c4 2 r 20-30) with tank_die.
- Flame vehicles: fire only (robz_nx_flame), the 11 flame fuel blastwaves off. Fuel trucks burn out with a big fire,
  no fuel explosion. Tank hull-pierce fuel leak roll off (tank.inc); engine leak and engine fires stay.
- New alerts: robz_nx_burnout_on_ok, robz_nx_burnout_failed, robz_nx_big_load_untagged,
  robz_nx_fuel_truck_exploded.
- Open: 30 tagged guns and mortars under 37.5 at full load now burn out (Pak 36, Pak 38, 6-pdr, ZiS-2, 82 mm
  mortars and more): owner to pick a gun threshold or the robz_he_stock tag.

## AP share of the small-arms loads by nation, from sources (2026-12-04, not run in the game)

- Owner: "No use actual sources for where AP was given out"; manuals first, Gates of Hell and MACE as reference.
  Replaces the flat 20 % AP share built the same morning. 379 files (3 new), 408 load lines.
- Rule (BALANCE.md 0zzzj and 0zzzm): US vehicle, tripod and team .30 80 % from 1943 (TM 9-731B, SAR), 13 % up to
  1942 (USMC 1942); US .50 80 %; US rifle, Johnson and BAR 15 % (new AP M2 clip, magazine and table); German
  vehicle MG 40 %, elite MG kits 2 belts of 6, line kits one 50-round drum, tripods 10 % (veteran / SS 40 %);
  Soviet 7.62 17 %, DShK 90 %; UK, Japan, France, Finland 0 (all ball again); Italy 5 % [E].
- Loads in whole ammo blocks, totals kept; each changed line carries a dated comment with the source.
- Also set: 14 vehicle body files and 6 lines in another item form that the first pass missed, Soviet DT team
  kits, the US M1919A6 macro, 10 elite German MG 42 gunners.
- Unused AP rounds kept: .303, 7.7 Type 92 and Type 97, 7.5 MAS. AP text names for the 3 new US rounds owed in
  localization.

## No hit on a car fuel tank starts a fire (2026-12-04, commit a982e5d9b, not run in the game)

- Owner: "Fuel tanks should themselves not cause a fire for now. Engine fires are fine"; shells too (Set 153).
  1 file, car.inc (N-157).
- Every fire row on the car fuel tank is off, for bullets and shells; the old chances stay in dated comments.
  Engine break and engine fire rows of cars and motorcycles unchanged (values in BALANCE.md 0zzzm).
- Alert robz_pierce_fuel_called if anything still calls the fuel fire handler.

## Seat bones for tank riders and the LCVP places (2026-12-04, not run in the game)

- Owner on the dead seats (Set 151): "Add boarders to the rider seats. Add the lcvp seats. Keep the rest". 18
  files (16 mdl, 2 def), no base copies (N-156).
- Rider seats on 21 defs named link bones their models lacked, so they were dead from spawn and could not be
  boarded. Bones added on 15 models: humber, gaz67b, bm_8_24, ho-ni_3, m24, m5a1, t60, t70, grant_m3, m3grant,
  stug3g, stug3g_ace, stuh42 (seat01-02 or seat01-04), kv2 and kv-85 (seat07-09 on the rear edge). The boarder
  skips a seat whose door bone is missing, so door bones (emit3-6, on the KVs emit9-11) were added on 12 of them.
- Poses: the kv2 rider pose turned to face out; sibling bones copied as they are where a sibling model has riders
  (stug3f for the StuG III G and StuH 42, ho-ni1 for the Ho-Ni III, the gaz67 rear passenger for the gaz67b).
- No deck: Humber riders sit on the side bins over the rear wheels, gaz67b riders on the rear bench beside the MG
  gunner, bm_8_24 riders on the front track guards.
- t60.def and bm_8_24.def got the "armor" boarder animation (board_LowArmor, seat_armor), copied from t70.def; the
  riders had no climb or seated pose before.
- LCVP: place15-32 in the well deck (two inner rows 0.42 m across and a centre row, 0.74 m along), attach volumes
  copied from place1 / place2.
- Seats naming a missing bone: riders 65 -> 0, LCVP 18 -> 0, whole mod 153 -> 70. The 70 stay by owner order:
  gunner2 on closed tanks, extra gun crew seats, MG tripod seats, single cases.
- To check in the game [T]: riders sit on the surface and unload; barrel sweep over riders (m24, m5a1, t70, kv85,
  m3grant, grant_m3); bm_8_24 launcher traverse; gaz67b crowding at the MG; LCVP with 32 men at the ramp.

## Open-top floor boxes thin again; car and motorcycle bullets by calibre class (2026-12-04, not run in the game)

- Owner on the 27 mm floor boxes of the closing pass: "The floor should just be made to not interact with bullets
  no? Why are we artificially raising thicknesses"; on the cars: "Fix the cars as well". 67 files (1 new)
  (N-153, N-154).
- Thickness back: 63 op_in floor and interior boxes in 60 files came off 27 mm: 32 bay_floor back to 1, 12 older
  ot_floor back to 2, the 19 boxes new in the closing pass now 1. No op_in box is left at 27.
- tank/safeties/safety_open_inside.inc, block "opened": new {on pierce overload}. A pierce on an op_in volume runs
  no pierce row (no spall blast, crew, fire or "Destroyed beyond repair" row); every other pierce runs as before
  through {inherited}. A bullet passes the box and goes on to whatever lies behind it.
- The inside mark now skips solid shot (ap, apcr, apcbc, apc, apds, apbc): its spall blast had set off the inside
  rule. Bursting rounds with a solid-shot tag (fg, rocketlauncher, mortar_flame, sm, size_maximum) keep the mark.
- np_sdkfz8_flak: its own pierce block (new/tank_sounds_year.inc) got an op_in guard.
- Cars and motorcycles: the defines robz_sa_class / robz_sa_class_clear moved from tank.inc to the new
  set/interaction_entity/robz_sa_class.inc (entity.set reads it before car.inc). The car.inc engine and fuel tank
  rows and the moto.inc engine rows are split by the six calibre classes, plus an AT rifle row. Numbers [E]:
  BALANCE.md 0zzzk.
- Provisional: the fuel tank fire rows from bullets are being removed (owner 2026-12-04: "Fuel tanks should
  themselves not cause a fire for now. Engine fires are fine"); the fire values follow in the next entry.
- New alerts: robz_open_floor_hull_tag, robz_open_floor_bullet_burst, robz_sa_car_row_missed,
  robz_sa_moto_row_missed (notes/robz-script-alerts.md).
- Open: the comment in the 4 tank class files still says "robz_sa_class in tank.inc"; which ammo file the .50 API
  belt uses is [I] (hmgun.inc assumed).

## Small arms: tables on the LMG range scale, AP rounds, bullet rows by calibre class (2026-12-04, not run in game)

- Owner, Set 150: "Rounds and scripts"; "Also scales should be based on lmg range scaling but have ap fall off
  like now to prevent far shooting"; "So 170ish all pen goes to 0". 350 files (10 new) (N-151, N-152).
- Penetration tables: 39 table lines rewritten and 36 new blocks, all on game m = 45 + real m / 6, every round 0
  mm from game 165. Pistols and SMGs: one table per cartridge (12 blocks each in pistol.pattern and
  smg.pattern). Figures: BALANCE.md 0zzzj.
- Wrong tables fixed: MG 34 family, BESA, ZB 53, MG 13 and the MG 42 infantry belts read the AP belt on the ball
  table (new "ap" block of mgun.pattern); uber_browning (.50) read the rifle ball table (base file copied into the
  mod, now on the .50 tables); S-18/100, Vickers .50 (ball, AP, incendiary split), Solothurn, de_lisle, shotgun,
  SKS, AT rifles, carbines and the Kurz guns.
- New AP rounds: 9 .ap.ammo files (US .30-06 belt, Soviet 7.62x54R belt and DT magazine, British .303 belt,
  Japanese 7.7 strip and magazine, French 7.5 belt, Italian 8x59 belt and 8x59.ap), each a copy of its ball file
  with the ap tag. Names in localization/desc/mod/ammo/common/ammo.inc, plus "mg_mauser belt ap" (had none).
- Loads [E]: 265 vehicle and tripod lines move about a fifth of the ball to AP in whole blocks; 38 infantry MG kit
  lines get one AP belt of 100; totals and cells kept; each line has a dated "was N" comment. This flat share is
  being replaced by a sourced per-nation rule (BALANCE.md 0zzzj).
- Scripts: the bullet row of tank_light, tank_medium, tank_heavy and tank_armoredcar.inc is split into six
  calibre classes by tags (sac_pis, sac_rb, sac_rap, sac_rinc, sac_hmg, sac_hinc); the AT rifle row changed.
  tank.inc: new defines robz_sa_class / robz_sa_class_clear; the engine fire call runs only when fire_engine is
  over 0 (a worn engine had added 0.05 even at 0).
- New alerts: robz_sa_tag_stale, robz_sa_bullet_shell, robz_sa_class_unknown, robz_sa_row_missed.
- Checks: 346 weapon x ammo rows, none more than 20 % off the real figure at 100 / 300 / 500 m, none rising with
  distance, none above 0 at game 165; sdlx 0 errors; ialint the same 9 findings.

## Open tops, closing pass: floor boxes for the shell path, dead seats (2026-12-04, not run in the game)

- 78 files (N-150). Shell path test on 127 open defs (vertical, 60 and 45 degree rays, engine hole rule): a round
  falling onto a seat column counts as inside on 613 of 676 (was 557), on the bay grid 3496 of 4915 (was 3011);
  no def got worse.
- New floor boxes ot_floor (some ot_floor2) tagged op_in: marder_3m, gun_carrier_3_inch, wasp, ha-to, m2 and m4
  half-tracks, np_m5, np_t19, np_t48 (3 defs), np_m15a1, m3a1scout, zis_30, t20. m16, m20: interior box inbody
  tagged op_in. Sd.Kfz. 251/1 and Stuka: bay_floor raised from 0.70-0.78 to 0.925-0.965 m (bay grid 9 -> 20 of
  25). m15_contraereo commander: no change needed.
- History: this pass set every op_in floor box to 27 mm so bullets would stop on it; the next commit took that
  back (entry above).
- Dead seats, engine reading corrected [V code]: ePlacer::BreakSeats marks a seat whose link bone is missing as
  broken once, at spawn; it cannot be boarded and nobody is thrown out (the seven-seat entry below said the
  occupant is freed on the first model change). Sweep of 674 defs: 157 such seats in 81 defs.
- Fixed: Sd.Kfz. 251/1 commander (5 defs) {LinkBone ""}: was dead, now a boardable hidden inside seat;
  m2halftrack_2 gunner, gunner1, gunner2 and the Wanze gunner2 removed with {place remove}.
- Left: sloped bay edges on sdkfz250_1, 250_11, 234_3, 234_4 (need strip boxes); the Nimrod round hole; the other
  dead seats (riders and LCVP done in the entry above, the rest kept by the owner).

## Open tops: seat bones for seven open seats (2026-12-04, not run in the game)

- Owner (N-145): "Add bones for the models missing them". 13 files (7 mdl, 6 def), no base copies (N-147).
- Seven seats got a link bone and are now active targets: t19 commander (driver bone mirrored across the cab),
  m15_contraereo commander (turret rear centre, one link with the layers pose added), m36b1 loader, m19
  commander, crusaderaa1 and crusaderaa2 commanders, lvt4 commander (upright bone at the unused tilted "charger"
  bone). Bones sit at the height of the neighbouring crew bones, same pose. Ray test: all 7 went from "inside, no
  bone" to active, a grenade caught at each.
- Left alone: m2_2 gunner, gunner1, gunner2 (standing MG pose under a canvas top; grenades rest on the canvas);
  universal carrier gunner and np 250/7 gunner1 (dead seats); Wanze gunner2; seats under armour or not in a
  compartment (251 commanders, t20, zis30, m9053, m18, grille, marder_3h, m149).
- Engine finding [V code]: a seat whose link bone is named but missing from the model is broken on the first
  model change and its occupant freed (ePlacer::BreakSeats). Hits the 251 commander, the m2_2 gunners and the
  Wanze gunner2; open. Also open: the m15 commander misses the inside-burst box; the m19 and crusaderaa1
  commanders may clip the breech at low elevation [T].

## Open tops: mesh-screened turret tops (2026-12-04, not run in the game)

- Owner (N-145) on the mesh turrets, holes or not: "no but blast hits and fire to it should approximate the
  effect internally from the impact there". 12 files, no base copies, grenade.inc untouched (N-146).
- Sd.Kfz. 222, 223, 234/1, np 234/1, np 250/9: new volume mesh_cap in each model (2 cm box on the flat turret
  top, 2 cm inside the edge, contact and blast only, tag op_mesh_cap); turret volume tagged op_mesh_top (222,
  223, 234/1) or op_mesh_front (np 234/1, np 250/9: the roof is the front slot of turret.vol). No hole, no
  armour reshaped.
- tank/safeties/safety_open_inside.inc: a grenade counts as inside when the first blast_hit of the vehicle comes
  from op_mesh_cap; shells, mortar bombs and rifle grenades on the mesh face of the turret (hit side top or
  front); a fire bottle through a contact handler on the cap. All feed the existing inside handlers; figures in
  BALANCE.md 0zzzh, estimates [E].
- np 234/1 commander: new bone "commander" under the turret, crew.ext gives him the gunner standing pose; may
  clip with the gunner [T].
- New alerts: robz_open_mesh_no_op_top, robz_open_mesh_weak, robz_open_mesh_cap_bullet
  (notes/robz-script-alerts.md).
- Limits [I]: a grenade on the 2 cm edge or the narrow front of the np tops counts as outside; three rear facets
  of the np 250/9 turret.vol sit in the front slot, so a shell there counts as on the mesh; an AP hit on the mesh
  opens a 0.3 s window. Plan row A9.6 ("no inside-burst case" for mesh tops) is out of date.

## Open tops, models: medium tanks (2026-12-04, not run in the game)

- Owner on the open-top survey (N-139): "Do all of it for all". The fourth model job: 17 models, 28 defs, 50
  files (25 def / body includes, 14 mdl, 1 base copy crusaderaa1/crusader_40mm.mdl, 10 new .vol hole shapes)
  (N-144).
- Prop "opened" added to m19 and welberwind (all others had it). 15 new hole volumes (hole_ot_tur 8,
  hole_ot_ring 5, archer hole_ot_hull and hole_ot_bay); 14 volumes made holed on 9 models; catch box ot_holed on
  the Crusader AA Mk I; the 0.1 mm or 20 mm tops opened on m9053, m36b1, crusaderaa2 and the Achilles / M10 / M36
  ring plate. Holes are boxes or shrunk copies of the holed volume: no wall face inside a hole.
- 8 new floor boxes ot_floor tagged op_in (archer, hummel, nashorn, m12gmc, sdkfz138_1, m7, m19, m9053).
- Seat bones: loader link bone "charger" on Achilles, M10, M36 (7 defs); Ostwind rider bones seat01-04 copied
  from pz4h.mdl (same mod).
- Ray test, 55 open seat columns: a falling round counts as inside on 44 (was 0); a dropped grenade is caught on
  48. 9 stay outside (under a sloped turret wall, the m36b1 counterweight, the m7 MG ring, the turret rear over
  the engine box). M7 driver left under the 0.1 mm top. m149 taken as Semovente 149/40: crew served on the
  ground, no bay [I]. m9053: rear gun platform open, front closed.
- Confirmed: hits on op_bay top faces inside a hole are dropped by the engine, so the shell path of the inside
  burst rests on op_in volumes only.

## Open tops, models: light tanks, Kangaroo, carriers, half-tracks, scout cars (2026-12-04, not run in the game)

- Owner on the open-top survey (N-139): "Do all of it for all". Three of the four model jobs are in this entry; the
  medium tank job has its own entry above.
- Light tanks and Churchill Kangaroo (38 files, 1 base copy zsu37.mdl): new hole volumes in 14 models; Ho-Ni I and
  II, Wespe and Marder III H got volume tags only (they already caught grenades). Prop "opened" added to M15, M8,
  ZSU-37, Kangaroo and LVT-4, and taken off Ho-Ni III (taken as a closed casemate [I]). Seat bones: TACAM R-2
  seat01-03 -> seat1-3; ZSU-37 commander linked.
- Non-German carriers, car/universal and the K-50 tractor (44 files): "opened" on 28 defs; 26 new hole volumes
  in 15 models; 14 volumes reshaped (the M2 / M3 family boxes were a lid 1.6 to 2.1 m over the troops, now on the
  floor and holed). Grenades now rest at floor height (0.45 to 1.13 m). Seat bones on the gun carrier and the
  universal carrier. Ha-To cab taken as enclosed [I].
- German half-tracks and scout cars (68 files): "opened" on 42 of 44 defs; the two Sd.Kfz. 234 base defs stay
  closed (the model is the 234/2 Puma). 23 models got a catch box "bay", its hole "hole_bay" and a floor box
  "bay_floor" tagged op_in. Seat bones fixed on Sd.Kfz. 222, 234/1 and np 251/9. Mesh-screened turrets (222, 223,
  234/1, np 234/1, np 250/9): marking only, no hole.
- Left with known faults (notes N-141 to N-143): old side leaks on the M3 and Ho-Ha holes, some seats with no
  bone (no crew link), LVT-4 body not holed, the Wespe hole bottom below the holed volumes, interior boxes that a
  grenade rests on (M15, M8, Kangaroo, Grille, Marder III M).

## Open tops: inside-burst rule, armoured car contusion (2026-12-04, loose tree only, not run in the game)

- New tank/safeties/safety_open_inside.inc, block {"opened"}, included once at the end of tank.inc. It sets
  op_top for every vehicle class, runs the open-top roll for car/universal and the Wanze (no class block), and
  gives armoured cars outside the tank block the roll handlers. car.inc not edited.
- An inside burst is told two ways: grenades and molotovs through in_hole in grenade.inc; shells and mortar bombs
  when the first volume struck is tagged op_in, or op_bay on its top face. The next blast then runs the inside
  table once. Effects: BALANCE.md 0zzzg.
- safety_open.inc / general_scripts_defines.inc: the kill and destroy rows of a blast break of a 0.1 mm top on
  op_bay volumes now need blast energy over 4.
- tank_armoredcar.inc: contusion back on with the base game rows; it had been off since the first commit, with no
  reason in the files.
- New alerts: robz_open_inside_no_host, robz_open_inside_tag_stuck, robz_open_inside_no_seat,
  robz_open_inside_dead (notes/robz-script-alerts.md).
- Limits: car/universal and np_sdkfz8 have no ammunition fire handlers (crew roll only); the roll picks only the
  seats gunner, charger, commander, driver, gunner2; the engine drops bullet hits on holed volumes inside a hole
  span, so the shell path through op_bay may never fire.

## Player summary WHATS-NEW.md (2026-12-04, no game file)

- New WHATS-NEW.md at the repo root: a short section for players on each reworked system (32 systems).

## Paradrop sound: own folder and loudness class (2026-12-04, loose tree only, not run in the game)

- Owner: "Make sure it continues to loop. It should have the highest priority." sound/vehicle/paraflight.wav
  moved to sound/environment/paradrop/ with a new folder.set (tag environment, loudness "paradrop", volume 1.0).
- sound/sound.set: new class {loudness "paradrop" 150 0 100}. tank.inc: the three link_sound "flying_sound" lines
  point at "environment/paradrop"; the loop (play_sound ... 1) is unchanged.
- Measured afterwards (N-138), nothing changed: paraflight.wav is the quietest loop in the mod (average -20.7 dB).
  The volume in the folder.set is to be set by ear in a test.

## Collision rule for vehicles and guns, Set 145 (2026-12-04, loose tree only, not run in the game)

- Owner on Set 145: "145.1 all 4 / 145.2 your pick / 145.3 your pick / 145.4 your pick", after a research report
  (no WW2 source gives a speed, so every speed and chance is an estimate [E]). 182 files.
- robz_crash.inc: gun tables, a quiet wreck (no blast, smoke or cook-off), crush from 5 km/h, the engine on a
  front hit, a 3 s stall, a push. 180 gun defs carry a weight class tag robz_gun_g0 to g4 (or fixed).
- cannon.inc: a tank touching a gun no longer crushes it with the explosion call; the gun follows its class row.
  Guns get the 10 s spawn grace. Ammunition boxes are crushed quietly by a truck or anything heavier above 5 km/h.
- Could not be built: side hits (a contact knows only the front or back half), a radiator part (the engine stands
  in), a real stall action (chassis work off for 3 s instead). 203b4, 280br5 and karlthor carry tank props, so
  they run the tank table and the gun rule.
- New alerts: robz_gun_two_classes, robz_gun_unclassed, robz_crash_gun_striker_unclassed,
  robz_crash_wreck_failed. Replaces the first crash rule of the same night (entry further down). Numbers:
  BALANCE.md 0zzzc.

## New multiplayer bot; tank pits on the trench class (2026-12-04, loose tree only, not run in the game)

- Owner: "batch integrate just the non test lua scripts from here with credit" (Workshop 3756666257, AI Spawn
  Improved for RobZ 1.30.x, MIT licence). bot.lua and bot.data.lua replaced; flag_sectors.lua and gun_ratings.lua
  added. The tests folder and the rest of that mod were not taken. credit.md section 4.
- It replaces the RobZ bot (no shared code). The owner cleared script/multiplayer ("149.2 yes I did"), so
  bot.maps.lua, bot.units.lua and the 246 maps/*.lua files are deleted; the last commit that holds them is
  4f6168b11.
- 38 unit names changed to the 1.31.0 card names; all 389 names exist as cards except riflemans2(axis_minor).
- Owner "149.3 a": removed from bot.lua the printing of environment values (user name, profile and home paths) to
  game.log, the log scan that printed the profile path, and the write of aispawn_probe.txt into the game folder.
  The map name lookup stays (flag_sectors needs it; it prints nothing of the path).
- Tank pits trench_tank, trench_tank_ls, trench_tank_rs: ObstacleID "unbreakable" -> "trench_wall", as the
  trench_tank_2 pieces (owner on Set 148).

## Crush fixes, Set 146 (2026-12-04, loose tree only, not run in the game)

- Owner: "146.1 crushable / 146.2 Add to the damage script, also maybe increase some objects pather costs? /
  146.4 your pick". 102 files, 61 of them base game def copies.
- 55 of the 56 objects that no vehicle could crush now crush (who crushes what: BALANCE.md 0zzzd). eg2 (anti-tank
  hedgehog) left for the owner.
- Thick trees (trunk 0.50 m or more on the trunk volume): 36 trees (15 base, 21 mod) got props "big"; new
  flora.inc block "tree big". New alert robz_tree_big_tank_unclassed.
- Wall row of robz_crash.inc: props construction added to 10 concrete defs (137 of 270 concrete rows fire it;
  109 miss it because of props "small").
- Not built: the pather cost proposal and a fence row for small concrete and steel (they wait for the one path
  profile plan). Crates crate6/7/8 and the kitchen still break for tanks only. Wheeled vehicles keep passing
  through trees (owner: on purpose, for pathfinding).

## vehicle.inc: stray F removed (2026-12-04, loose tree only, not run in the game)

- Owner "Drop the f": set/interaction_entity/vehicle.inc line 2 read {on "_explosion"F since the first RobZ
  commit (not in the base game). The F is gone, with a dated comment. The effect of the old line was never known.

## Vehicle top speeds: real figures, one speed form (2026-12-04, loose tree only, not run in the game)

- Owner: "139.1 full speed"; governor rule (firm): "no govenor if known to not have one at that time, otherwise
  govenor". 450 files. 471 of 474 tank, carrier and car rows now read a sourced top speed; each line has a dated
  comment with its tag ([H], [H1], [E]) and the old value.
- Form: Normal = Fast = MaxSpeed, so every order reaches full road speed; Slow 0.45 x; top gear 1.
- Hand edits: motorcycles (moto.inc) and Churchills (churchill_mk_vii.inc) take the speed as an include argument
  (%maxspeed; a new def that includes them without maxspeed(N) breaks); 13 multiplayer block lines; 14 defs with
  a top gear below 1; fiat35_eng own Gears line.
- 16 base game defs copied in and set (7 in buy sets, 9 used by maps or lists). is3, pz3m, pz3m_ger2 left out.
- Open: a flat tyre caps the vehicle at Slow = 0.45 x top speed both ways (owner "147.1 leave it"); removing low
  top gears also removed slow-downs that may have been on purpose (Hungarian Tigers, Finnish T-34). Numbers:
  BALANCE.md 0zzzb.

## Soldier animations: climbing, cover, leaning; credit.md (2026-12-04, loose tree only, not run in the game)

- Owner: "batch integrate the following mods and make a credit.md file. You can ignore the no copy rule for
  theses". New credit.md at the repo root names the three mods.
- Get Over It - SDT (S.P.E.C.T.R. Development Team): 97 files added unchanged (42 def, 48 mdl, 2 ply, 2 mtl, the
  climb action, its cursor, getover_middle_1.anm). Soldiers climb fences, walls and crates; tall walls become
  boardable. One obstacle change: dot_element_omaha07.mdl Obb2 extent 16.1 -> 13. getover_middle_1.anm is also
  the LCVP crew jump-out animation.
- Six RobZ defs merged by hand with the climb lines: fence2000_3, 3a, 4, town_wall_cr2, cr3, box_metall2. RobZ
  thickness, _1vol lines and obstacles kept.
- Cover Snipe Re-animation: 10 blocks merged into properties/animation/human/human_anm.ext (kneel instead of
  turning in cover, slower fire animations, lean speed 1.2 -> 1.6; five standing fire sequences commented out).
  Its human_fsm/stand.inc is not taken (owner: drop it). human.inc not changed.
- Leaning Animation Replacement: RobZ already held its 4 animations byte for byte; credit only.

## Obstacles: wreck obstacles, trench class, ids (2026-12-04, loose tree only, not run in the game)

- Owner 140.2: "also make sure everything has the correct obstacle id". 174 wreck models got their own wreck
  obstacle sized to the hull; 22 flat wrecks let men step over.
- properties/trench_new.inc carries obstacleid trench_wall (91 defs); 7 trench cut entities lose the unbreakable
  override; Rotate added to bl45, obice210, fence_gate_1m1, 022_corner2 and 022_corner4; archangel = construction,
  sugar_001 / 002 = no obstacle; 18 base files copied in. Scotti 20 mm wreck model path case fixed.
- obscheck after the change: missing ids 34 -> 2, obstacles too big 271 -> 113, objects that hold a man off past
  their solid edge 251 -> 87.
- Open: tank ditches use trench_wall with tank cost 0, so tanks cross them. A new obstacle class that stops
  vehicles is approved (Set 148.3) but not built: it goes with the one path profile plan.

## German and SS buy cards in their own files (2026-12-04, loose tree only, not run in the game)

- Owner: "batch split up all the ger from ger_ss buys into their own groups and folders". 116 SS squad and soldier
  cards moved byte for byte into new set/multiplayer/units/ger_ss/squads_40..44.set; units_41, 42, 43, 44-45 and
  45 include them before ger_ss/vehicles. 13 old commented s(ger) lines moved into the German files.
- No price, group, button, tag or name changed; order per side unchanged. Group names stay shared by both sides
  (cooldowns are kept per player, so this changes nothing in play).

## First shared vehicle crash rule; motorcycles (2026-12-04, loose tree only, not run in the game)

- Motorcycles (moto.inc), owner: "Make the bikes not explode when touching eachother, or way too easily in
  general". Bike against bike breaks nothing; other vehicles break the touched part from 20 km/h, no explosion; a
  blast explodes a bike only from energy 3.
- Then, owner: "Make the vehicle crash more realistic and universal". New robz_crash.inc (defines, included by
  entity.set); moto.inc, car.inc, tank.inc and railway.inc call its tables; vehicle.inc gives a new vehicle a 10 s
  spawn grace (tag robz_crash_grace). No explosion or fire from contact; the fuel cistern no longer explodes at a
  touch (shots still do); test_heavy_contact is a stub with an alert.
- Alerts: robz_crash_armored_with_class, robz_crash_tank_unclassed, robz_crash_vehicle_unclassed,
  robz_crash_car_heavy_self, robz_crash_old_heavy_contact. Superseded the same night by the Set 145 rule above.

## Selection marks sized to each unit; safety pool tags (2026-12-04, loose tree only, not run in the game)

- Owner: "do 1-5 and implement it". Own selection mark: corner brackets and a front triangle, 12 size classes, 28
  new files properties/selection/robz_selbox_* (nothing from Gates of Hell). Box = hull footprint + 2 x (0.4 m +
  4 %), at least 1.8 x 1.8 m. Written on 648 vehicle and gun marks; cannon_mgun.ext and cannon_mgun_1.ext copied
  in from the base game.
- Owner: "bren tripod is off center": side shift written from 0.05 m on 48 defs; 39 MG stand defs got an own
  line. The mark is only a picture: it does not change pathfinding.
- Owner "137.1 do": safetygen wrote the front and rear rung tags {tag "sgf_<mm> sgr_<mm>"} on 381 vehicle defs
  from the armour of today (main plate = the figure over the largest area), with a dated comment;
  safety_rungs.inc regenerated. Exceptions by hand: pzkpfw756 75 / 70, churchill_avre 76.2 / 50.8.

## Ammo box wreck, Narva map, first map pictures (2026-12-03 / 2026-12-04, loose tree only, not run in the game)

- Owner: "crate_x is the only one that looks good". A destroyed ammunition box now leaves the base game crate_x
  debris instead of being deleted: new folder entity/-vehicle/ammo_box/wreck (crate_x_ammo.mdl with the root bone
  scaled 0.26, 4 meshes and 3 materials from the base game, 18 defs). cannon.inc block ammo_box: end sets tag
  destroyed and swaps the skeleton. Alert robz_ammo_box_end_twice.
- Narva (map/multi/5v5_narva/01.mi): the two T-38 entities, which have no def, are now T-26 (owner "131 do 1");
  crews, links and the intro trigger kept.
- Map pictures: recon style preview and small preview for the first 18 maps. The rest of that batch and the
  minimaps are not committed yet.

## Rocks, cobbles, sandbags, flesh, props (2026-12-03, loose tree only, not run in the game)

- Owner: "Rocks should not be 1000 they need to be the accurate thicknesses". New mod copy of
  properties/big_stone.inc (36 base defs include it): default material rock and a ray cast body area, so rocks
  read the real path through rock. Its own 1000 figures are now 20 (read only if a trace fails).
- Cobble debris (x/cobble1_x to 3_x) and mine_cave read through rock too (owner 132.2, 132.3).
- Sandbags (owner "128 yes"): one line on 12 construction sandbag defs (11 base copies) puts them on the sand
  material wear rate. Thickness readings unchanged.
- material.set: sand durability block (pierce 50, blast 1); flesh steel equivalent 0.001 (owner "drop flesh to
  1mm"; it had none, which the engine reads as 1.0).
- Props (owner Set 123): a_house_301add and hr3r_tube copied and set; belgian_gate_x, corps1, bunker_win_02, the
  Buddha statues and the hr3r_c01 entrances set.
- Gun wheels (owner "yes to the disc"): Pak 38, Pak 40 and the Soviet guns on sponge filled tyres take the disc
  wheel figure 4 (26 defs).

## Base game objects brought in line (2026-12-03, loose tree only, not run in the game)

- Owner: "Sweep the base game objects that are not already updated by the mod", then "Fix set 126 and 127". 371
  base game defs copied into the mod at the same paths and set by the mod material table; construction_generic.inc
  reads wall* volumes in the body area (base game objects only).
- Kept on purpose: solid blocks, the 22 fire and smoke helper volumes, 43 own figures capped at 100.

## Tyres, gun wheels, fortification pieces (2026-12-03, loose tree only, not run in the game)

- Owner on 122.2: "maybe keep a script to cause shot tires by classes to go damaged ...". car.inc tyre script for
  wheeled, wheeled_6, wheeled_8: a bullet, fragment or 20 mm hit makes a hole, tyres go flat, then shred while
  driving. Tags robz_tyre_combat (39 defs) and robz_tyre_solid (no def yet). Owner: "shredded can be repaired":
  a shredded tyre stays broken, not destroyed. Alerts robz_tyre_unknown_wheel, robz_tyre_two_classes,
  robz_tyre_tags_left.
- Cradles by geometry on Elefant, StuG III F and BT-5 (122.1); the 25 defs the old armour reader skipped checked
  and set.
- Gun carriage wheels by wheel type (Set 126): cannon_armor.ext wheel area durability koef 10, class wheel 0.5;
  30 defs with an own armour block got the same line; own lines for full steel, disc, spoked and cart wheels.
- Fortification pieces (owner: "flatten them like how the trenches in the trench script do"): 17 pieces, 14 of
  which had no volume and could never break, got a blast sensor box and a flattened _x model (no same-shape broken
  model exists). Damage tiers per kind in fortify.inc. Alerts robz_trench_hit_after_break,
  robz_trench_kind_clash. flora/new/bur_01-03 now read as the new_entity/fence copies (owner "130 do as you
  think").

## Wave 23 first round: barrels, wrecks, materials, apply (2026-12-03, loose tree only, not run in the game)

- Barrels: barrel = measured mean barrel wall x 0.7 [E] on 438 living defs (495 barrel volumes changed); cradles
  7 (55 changed). Rocket rails and a flame projector kept.
- Wreck fixes (owner 121.1, 121.2, 111.1 to 111.3): 1215 utility volumes that the earlier wreck job had added
  taken out of 260 wreck models, 289 unused .vol files deleted; 125 wreck gun volumes back to the original wreck
  shape; wreck barrels read the barrel figure; 28 wreck defs corrected by geometry; np_pak40_xx stand 7;
  sturmpz1_xx.def and t-38_xx.def removed.
- Variant wrecks: 73 new wreck defs borrowed from the base unit; two units by owner exception from the Valour mod
  (Skoda mountain gun, 4.2 inch mortar) where nothing else could be borrowed. 33 units still have no wreck.
- Own wreck models for the Aufklaerer 38(t) and the Kugelblitz (wreck hull + living turret, burnt sheets made
  from the living ones). sturmpz1_x, sturmpz1_xx, t-38_x and t-38_xx removed (140 files; nothing names them).
- Materials and props (static2): wound blocks for straw, ice, rock, ground, fabric, glass, misc; 17 hollow props;
  house_ru3room01 and a_house_301 parts copied and set; car.ext body_back calibre 12 gate; car1.ext (fiat35_eng)
  in line with car.ext (owner 114.4).
- Apply: mortar bipods 5, Type 90 mount 7, Type 41 shield 3, Pak 44 trails 10; armoured car tyres off the old
  class 5; spall tags of 47 AP rounds set by energy at the range end.

## Wave 22: owner answers to Sets 100 to 110 (2026-12-03, loose tree only, not run in game)

- Materials: steel, concrete, wood, straw, sand, ground, rock and ice got real steel-equivalent factors; new
  fabric, glass and misc. Tree trunks 3 -> 10. 60 log bunkers read own wall figures. Hay bales, tents, trench
  cells, concrete trenches and the earth bunker were brought to realistic readings.
- Damage scripts: 6.5 mm helmet row, no double roll for the 13 mm round, four more shield pieces, mantlet1 on
  three tankettes, gun wheels and trail legs harmless to the crew, high velocity tag on seven 75 / 76 mm rounds,
  six dead branches removed. Five new alerts (notes/robz-script-alerts.md).
- Class files: truck wear now scales with plate thickness; cargo beds read their own area; new fuel, glass and
  gun stand areas; mortar wheels 0.5. Removed, unused and not in the base game: properties/tank_addon.ext,
  tank_multyturret.ext, airborne_mp.ext.
- Soft vehicles and MG tripods: tripod legs 5; gun cradles, pedestals, rails and spare wheels that read 0 got
  figures.
- Tanks: Chi-Ha turret front, MACE (38(t) Aufklaerer Ausf. M hull tried and put back), flak cradles 7, inner faces on
  Jagdpanther, IS-2, ISU, Tiger and King Tiger set to 0.1, Calliope tubes 2, Kugelblitz turret from sources.
- Wrecks: 12 wreck defs brought to the base figures of their living vehicle; 27 more after the tank changes; 149
  base game wreck defs copied into the mod (def only) and given the living figures, since they read 0.
- Wreck models: 340 wrecks now carry the hit volumes of their living vehicle (owner: "Copy them"); meshes,
  textures and animations untouched; 173 wreck models and 76 defs copied from the base game for this. 70 wreck
  models were left as they were (bones differ). Undo script in the notes.
- Nothing here was tested in the game. See "Not yet loaded in the game".

## Armour check, wave 21: every entity group, setup faults, wrecks (2026-12-03, loose tree only, not run in game)

- Owner: "get all the entities done, don't stop". Every vehicle, gun, wreck, fortification and static object folder
  was checked for: dead volume names, misspellings, volumes that read 0, own figures hidden by a class area.
  About 900 files changed; most changes are comments and do not alter what reads in the game.
- Trails, stands, bipods and legs that read 0 now read 7 on towed guns, mortars and machine gun tripods (owner:
  "old carriage"). Tyres 0.5 on more guns and the wheeled mortars.
- Wrecks (233 defs): the armour split had left about 182 wrecks reading 0 on hull faces; they now carry the figures
  of the living vehicle.
- Tanks: Pz IV J and Panther A split by plate from Gates of Hell; IS-2 outer fuel tanks 2 -> 5; L3 tankette and
  Pz 38(t) scout mantlets no longer 0; Marder III H side shields 15 -> 10.
- Halftracks and boats: Sd.Kfz. 7/2 and Sd.Kfz. 4 on Gates of Hell figures; Sd.Kfz. 7 and Steyr RSO on Opel figures;
  LCVP sides 20 -> 6.35; M3 GMC gun shield from historical figures; several gun barrels and fuel tanks no longer 0.
- Cars and trucks: Lancia 3Ro shield 8; anti-aircraft truck mounts 2; K-50 tractor on Opel figures; engineer truck
  inventory boxes 1.
- Machine gun tripods: DS-39, Maxim, SG-43 shields 4 -> 6; ammunition boxes 0 -> 2; Type 92 tripod 3 -> 5.
- Static objects: 61 log bunkers from armor_heavy to armor_medium with grenade protection; five concrete bunker
  roofs were material wood, now concrete; hedgehog 150 -> 80; Belgian gate now 80; thin objects (nets, wire, baskets)
  read their own small thickness; hay bales 20 -> 0; Vietnam thatch roofs are straw.
- Equipment: spades 10 -> 1, magazines on real figures; helmet armour switched on or off per real item (Romanian and
  Italian paratrooper helmets on; berets, cloth and cork helmets off).
- Scripts: the vertical drive roll in tank.inc destroyed the turret drive, now the vertical drive; the breech fire
  roll named a part nothing has, now the vertical drive. Two named alerts. car1.ext shield pattern spelling fixed.
- Test range sub-mod only: knock down v3 on the 1 to 2 psi rule; one posture scale through the engine blast factors
  (kneeling 1.30, lying 2.00, lying braced 2.40, cover 2.50, cover braced 1.60).

## Armour split, wave 20: Pak double shields, Axis trucks, spelling (2026-12-03, loose tree only, not run in game)

- Pak 38 and Pak 40 (6 defs, 3 models): the spaced shield is two real 4 mm plates 25 mm apart (owner: "two").
  Shield area 8 -> 4; new thin boxes behind the shield faces and the lower apron. Apron doubling is an open question.
- Italian, Hungarian and Japanese trucks (3ro, as423, botond, fiat35, fiat626, fiataa35, isuzutx40 and variants):
  Opel Blitz figures as a family (owner: "give them opel"): body 2, cab 2, engine 1.5, wheels 0.5, fuel 2.
- np_sdkfz8 tractor: body 8 -> 2, engine 10 -> 1.5, wheels 5 -> 0.5 (owner: "blitz numbers"). Tracks 20 kept.
- guzzi-sa500: body and engine 1 -> 1.5 (owner: "bmw numbers").
- blitz3_6eng inventory box: 8 -> 1, the figure of the wooden ammunition crates.
- properties/car.ext: shield area line now names shield2* (was a misspelled name). Willys 50 and AT models: volume
  "sheild4" renamed "shield4", it now reads the shield figure 6.
- Test range sub-mod only: blast knock down v1 and v2 (20 to 57 mm rounds knock nobody down).

## Armour split, wave 19: towed guns, soft vehicles, follow-ups (2026-12-03, loose tree only, not run in the game)
- Owner: "Then keep working on the armor updates". Source order: Gates of Hell, then MACE, then historical sources,
  War Thunder wiki only as the last backup. Rule 85.1 "use actual": no class figure on gun carriages, top carriages,
  trails or stands; those keep their old values (10 / 7) and are listed as unsourced. [T]
- Towed guns, all nations (about 135 defs): barrels 7 -> 15 to 30 (50 on Moerser 18, 17 cm K 18 and Karl) and
  tyres 14 or 10 -> 0.5 (solid wheels 10), each from the same gun in Gates of Hell or MACE (owner 86.1, 86.2).
  Shields per gun, for example Pak 36 5 -> 4.5, ZiS-2 / ZiS-3 4.5 -> 8, 6 pdr / 17 pdr / 25 pdr 4 -> 8, leFH 18 and
  M-30 4 -> 10, M114 10 -> 5, BS-3 10 -> 8, Type 96 150 mm 10 -> 4 (owner 86.4), Flak 18 4 -> 10.
- Resita 75 mm: shield 4 -> 6 and a second 6 mm plate 20 mm behind each face (owner 85.2 "double"; 3 new boxes in
  resita.mdl). Solothurn body 10 -> 6. Dead shield line removed from cannone9053.def (owner 85.3).
- Soft vehicles (owner 86.6 "give accurate numbers where possible and ask about unknowns"): German, US, British
  and Soviet trucks and cars take the Gates of Hell sheet figures per def: body and bed 4 -> 1.5 to 2.5, engine
  6 -> 1.5, cab 1.5 -> 2, wheels 2 -> 0.5, fuel tank 1 -> 2. Rocket trucks: rails 6 or 10 -> 2.
  M6 GMC shield 5 -> 6.35, barrel 5 -> 20. Jeep gun shields 8 -> 6. Motorcycles 1 -> 1.5.
- Sd.Kfz. 251 copies in the car folder follow the half-track figures of wave 18 (hull 15 -> 8 / 14.5 / 10).
- Follow-ups: Sd.Kfz. 8 flak bonnet 15 -> 5, frame and platform 14.5 (owner 86.3); Turan III turret rear wall
  re-tagged (reads 25); Puma cast mantlet 10 -> 40.3 cone / 80.6 nose by re-tag of gun.vol.
- No reference, unchanged: Italian, Hungarian and Japanese trucks, gun truck shields, several Italian and Japanese
  guns, the 76 mm M1909, K-50 tractor. Type 89 15 cm shield not built (no shape to follow).

## Armour split, wave 18: Shermans, German mediums (2026-11-30, loose tree only, not run in the game)
- Owner, asked to split the remaining vehicles in waves: "yes begin doing it token efficently while maintaining
  accuracy". Same method as the built tanks: Gates of Hell figures in real mm, cast factor, inner faces 0.1, layered
  mantlets; every changed line has a dated comment with the old value. [T]
- Shermans with the 75 mm and 105 mm (11 defs): M4A3 nose 38 -> 103.5 upright / 44.3 curve, glacis 51 -> 63.5,
  turret front 76 -> 69.2, sides 51 -> 44.3, mantlet 89 -> 82.7; M4A4 nose 51 -> 44.1; old model (M4, M4A1, M4A2):
  own volume blocks; mud guards 5 (the Tulip had 35).
- Late Shermans (11 defs): M4A3E8 and Fury turret 64 -> 56.4, mantlet 83.8; Jumbo nose 102 -> 139.7, glacis
  114 -> 101.6, upper sides 38 -> 76.2, lower sides 76 -> 38.1; Firefly turret front 69.2, mantlet 89 -> 44.3, a
  plate block that read 0 now reads 25.4; M4A1(76)W cast glacis 56.4, cast sides 32.3.
- German mediums (14 defs and incs, 8 .vol side re-tags): Panzer III E / F and Panzer IV D / E / F: glacis, roof,
  belly at their real plates, the gun mantlet (it read 0) now 20 / 35 / 50; StuG III E, F, F/8 and StuG IV: thin
  glacis deck, roof and belly (StuG IV glacis 80 -> 20, roof 30 -> 10), the StuG III F hull volume declared at all;
  Nashorn and Hummel: compartment walls 20 / 30 -> 10, open top 0.1, gun shield 15.
- German heavies (8 defs, 3 models with 6 new box volumes, 1 .vol re-tag): Panther D mantlet 100 -> 94.7; Tiger II
  early turret front 110 -> 100, belly 40 -> 25; Jagdtiger per plate (glacis 50, lower front 100), mantlet 500 ->
  200; Elefant and Sturmtiger fronts as base plate + bolted-on plate in two layers (200 -> 100 + 100; 100 + 50);
  captured KV-1: add-on plates as own boxes, turret 75 -> 100.2, engine deck 30.
- T-34 family (19 defs and incs, 11 .vol side re-tags): T-34-85 turret 90 / 75 / 75 / 22 -> 83.8 / 68 / 45.2 /
  16.4, mantlet 83.8; T-34 1940 to 1942 turret 52 -> 45 (welded) or 46.2 (cast), upper hull side 40 (it read the
  belly 16 / 22), deck 16; SU-85 / SU-100 / SU-122 fronts 45 / 75 / 45, mantlets 75 / 75 / 65 -> 45.2 / 68 / 45.2.
- KV family and Soviet light tanks (25 defs, data only): KV-1 lower front 94.0, glacis 75 -> 54.9, sides 75 -> 90,
  cast turret 75 -> 100.2; KV-2 nose 75 -> 90, mantlet 110 -> 90; KV-85 nose 100 -> 75.3, turret 94.7; KV-1S, KV-8,
  SU-152 (mantlet 60 -> 94.7); T-70 glacis 15 -> 35; SU-76M, BT-7, BT-7A, T-26, ZiS-30 at their real thin plates.
- Not done in these: M36B1, mine roller Sherman, engine boxes of Nashorn, Hummel, Panzer IV E, SU-100; the same
  hull side fault on the built T-34 1941 (t34_2); SU-152 lower hull; BT-5 hull. Details: BALANCE.md topic 0zzr.
- Wave 18b, US tanks (13 defs, data only): M26 Pershing cast hull glacis 102 -> 96.9, sides 76 -> 69, mantlet
  114 -> 110.5; M26E4 boiler plates 13, mantlet 127 -> 110.5; M3 Lee and Grant belly 51 -> 25, mantlet 76 -> 38.1,
  cast turrets; M3 Stuart early front 29 -> 44.4; M8 HMC lower nose 38 -> 63.5, open top 0.1; M24 belly 19; LVT(A)(4)
  front 38 -> 12.7. M15/42 contraereo: only the open top (no source for the rest).
- Wave 18b, German light carriers (11 defs and incs, 5 .vol side re-tags): Ostwind and Wirbelwind hull per plate
  (glacis 20, belly 10, roof 12), turrets 25 / 16; Grille M, Grille H and Marder III M hull front 50 -> 15,
  compartment walls 10; Marder III H glacis 15 -> 12; Wespe walls 20 -> 15, glacis 30 -> 20; sIG 33 B casemate sides
  30 -> 50; Kugelblitz with the Panzer IV J hull. Open tops read 0.1. Goliath skipped.
- Wave 18b, US tank destroyers and carriers (15 defs, data only): M10 glacis 51 -> 38.1, turret front 35 -> 57.15,
  deck 9.5; M36 turret 32 / 127 -> 31.7 all round, bustle 127 -> 25.4; M36B1 own volume blocks; M18 hull 32 / 8 ->
  12.7; M7 nose 64 -> 44.1, superstructure sides 38 -> 12.7; M12 sides 19 -> 38.1; mine roller Sherman nose 64 ->
  44.1, driver hoods 0 -> 32.3 / 44.1 / 15.9; M19 reads its own values. Open tops read 0.1.
- Owner "74.2 a": the 1942 M10 has no counterweights: its two counterweight volumes are switched off for shells,
  blasts and thrown things (m10wolverine_42.def). The model still shows them. "74.1 a": M10 upright nose faces
  stay 44.1.
- Wave 18b, British tanks (24 files, data only): Churchill VII nose 152 -> 139.7, sides 95 -> 82.55 / 57.15;
  Churchill IV family driver plate 89, sides 50.8 / 38.1; AVRE on the Mk IV figures; Comet sides 43 -> 36.1,
  turret 102 / 63.5; Challenger sides 51 -> 29, turret sides 20 -> 63; Crusader hull front 20 / 34.3, sides
  27 -> 14; Crusader III per plate; Achilles engine deck 223 -> 10, counterweights 43.3; Archer nose 60 -> 20;
  Matilda I sides 30 -> 60. Open tops read 0.1.
- Wave 18b, left-overs and Set 72 answers (22 defs and incs, 2 .vol re-tags, 4 .mdl with 11 new boxes): engine
  boxes of Nashorn, Hummel, Panzer IV E, SU-100 on their own plates; OT-34 hull per plate; SU-152 lower hull box
  60 / 40; SU-76M glacis 25, lower nose 30; M4A3 nose 44.1 on all three nose slots ("correct to gates"); M4A1 hull
  lines name the volume the model has; bolted-on plates of Panzer IV E, StuG III F/8 and StuG IV G each as an own
  30 or 20 mm box over a 50, 30 or 20 base plate ("each layer"), totals unchanged.
- Wave 18c, Italian tanks (10 defs, data only; no Gates of Hell file, class figures moved onto the right face):
  L3/35 front plates 10 -> 13, roofs 13 -> 6; P26/40 turret front 45 -> 60, roof 60 -> 20; M11/39 turret roof
  30 -> 7; Semovente 75/18 nose 50 -> 30, belly 15 -> 6; open gun platforms and inner faces 0.1.
- Wave 18c, Hungarian, Romanian, Finnish (15 defs, data only): Turan I hull sides 30 -> 25, rear 50 -> 25; Zrinyi
  roof 22 -> 13; Toldi I front 20 -> 13; BT-42 sides 13 -> 15, turret 20 -> 15, gun 15 -> 30; BM-8-24 front
  35 -> 20, rails 15 -> 2.5; TACAM T-60 sides 10 -> 15; TACAM R-2 glacis 25 -> 16, open top 0.1. Nimrod as it was.
- Wave 18c, Japanese tanks (18 defs, data only; no Gates of Hell file): Chi-Ha sides 15 -> 20 / 25, rear 7 -> 20,
  glacis 15 -> 12; Chi-He sides 30 -> 25 / 20, glacis 30 -> 12, turret sides 45 -> 25; Chi-Nu roof 22 -> 12; Chi-To
  rear and glacis 35 -> 20; Ha-Go glacis 12 -> 9; Ho-Ni shield front 10 -> 25; open tops 0.1. No unsourced figure
  rose. SS-Ki as it was.
- Source order for plate figures (owner: "Use mace goh mod for another reference. War thunder wiki isn't the best but
  can give more info."): Gates of Hell [G], then the MACE mod [M], then the War Thunder wiki [W] as the weaker one.
- Wave 18d, German armoured cars (11 defs, 4 .vol re-tags, [G]): 222 / 223 walls 8 -> 9, turret 15 -> 10; 234 family
  roofs 18 / 13 -> 0.1 inner faces, belly 5 -> 8; Puma turret front now 30 (read 10); np_231 hull read 0, now armoured.
- Wave 18d, German half-tracks (13 folders, [G] and [M]): np 251 plates 15 -> 8 sides, 14.5 nose, 10 driver plate;
  250 driver plate 14.5 -> 10; Wanze own figures front 20, sides 10; Sd.Kfz. 8 flak cab 8 -> 14.5, shield 25 -> 10.
- Wave 18d, other nations (8 files): Lancia 15 -> 9; AB 41 turret sides 9 -> 8 [W]; Csaba hull 10 -> 7 [W]; Type 93
  roofs 6 -> 4 [M]; Ho-Ha fronts 12 -> 8 [M]; Ha-To walls 12, deck 8 [M]; Panhard gun 7 -> 20 [G].
- Wave 18d, Allied armoured cars and half-tracks (31 files, [G]): half-track walls 6.35, windscreen and radiator
  armour 12.7, open tops 0.1; M8 / M20 roof 6.35; Staghound turret front cast 38.6, mantlet 25; Humber hull 10, roof 8,
  floor 4; Daimler front 16 -> 14; carriers tub 10, open tops 0.1. BA-11 as it was.
- Churchill IV family (mk4, mk4_42, Mk V CS, Mk IX, Kangaroo), owner "75.1 yes": the 63.5 pannier wall is now its
  own thin plate on each side (two new boxes in four models); the hull side behind stays 38.1.
- Challenger, owner "75.4 yes": belly re-tagged to the bottom slot of body.vol, bottom 29 -> 10; roof keeps 20.
- Archer nose stays 20 (Gates of Hell). Crusader AA II turret stays 50.8: no lower source found.
- Sourced pass, Italian tanks (8 defs, [W]): L3 fronts 13 -> 14, rears 10 -> 8; P26/40 turret front 60 -> 50;
  Semovente 90/53 hull front 40 -> 30, sides 20 -> 25; Semovente 75/18 hull rear 25 -> 27.
- Sourced pass, Hungarian tanks (6 defs, [W]): Turan I 1944 turret sides 30 -> 25; Turan III hull front 80 -> 75,
  sides 30 -> 35; Toldi hull rear 13 -> 9.
- Sourced pass, Japanese tanks (18 defs, [M] MACE): Chi-Ha hull lower side 20 -> 25, front deck 12 -> 25, belly
  8 -> 12, mantlet 35; Ho-Ni I / II shield front 25 -> 50; Chi-To cheeks 35 -> 50, rear 20 -> 35; Chi-He upper rear
  8 -> 20; Ho-Ri hull front 120, casemate front 200; Chi-Ri glacis 35 -> 20. SS-Ki as it was.
- SS-Ki, owner "77.8 yes": split by plate (six re-tagged volume copies in the mod folder): sides 8, front and rear 25,
  roof and floor 10 [M]; it read 25 / 10 on every face before.
- Chi-Ha 57, owner "77.9 adjust both to 32": turret front 25 -> 32, the same as the Ke-Nu that carries that turret.
- Historical check of the War Thunder wiki figures (owner: "The war thunder is only a backup if you cant find
  historical sources or nothing in goh or mace"), 11 defs: P26/40 turret front back to 60; Turan III hull sides 25;
  Semovente 75/18 hull rear 25; Semovente 90/53 platform sides 10; Semovente 149/40 hull sides 14; M11/39 hull rear 8;
  Nimrod hull sides 10, rear 7. AB 41 hull front 15 confirmed.
- Ho-Ri (both defs), owner "do whatever you think is best wit the hori": casemate front 200 -> 125 (the one figure
  that is not from a game). Hull front 120 and mantlet unchanged.
- Puma (2 defs) and Sd.Kfz. 234/1, owner "77.6 yes": the glacis is its own plate of 15 (Gates of Hell); it read 30
  together with the nose before. Done by re-tagging body.vol, no model change.
- Set 78 (owner: "78.1 historical", "do as you think best for the rest of the 78 set"): Crusader AA II turret 30
  front, 14 sides, 17 rear (was 50.8 all round); Turan III turret front 75; M11/39 turret 30 front, 14 sides and
  rear; Nimrod hull front 13; historical roofs and bellies on the M11/39, all Turans, Semovente 149/40 and 90/53.

## Canister past the range end, fifth build (2026-11-30, test range only, not run)

- Owner: "73.3 rarer". Past the range end the canister chance falls off as before, but no longer to nothing at
  about 1.2 x: every ring there keeps at least 1 in 100, up to 1.5 x the range end; beyond that nothing.
- 37 mm: 0.02 / 0.01 / 0.01 at 95 / 103 / 111 m (range end 78 m). 76 mm: 0.02 / 0.01 at 118 / 132 m (range end 95 m).
- Four new ring codes (p 0.01 to 0.04) and their bands in the test copy of human.inc. Main mod not touched.

## Shrapnel plan 2, steps 1 and 2 (2026-11-30, test range only, not run)
- Owner: "The shrapnel is not setup properly for both artillery and indirect. Plan this." then "build the shrapnel
  plan". Built in the blast test range sub-mod by build/shrapnel_v2.js; the main mod is not changed.
- The ZiS-3 shrapnel shell now bursts 16.5 m short of where it lands, on any arc: its tail drops a probe every
  50 ms, the probe that lands with the shell gives the fall line, and 29 blast spheres laid along that line are
  the ball cone (8 degrees half-angle). A man in the cone rolls once per burst; chance 0.90 near the line before
  the landing point, 0.50 at it, 0.05 at 37 to 63 m past it on a flat shot. A steep shot gives a small patch.
- New test round "bullet76 rus robz_shr_lob" on the lane ZiS-3: slow and high, to see the steep case.
- New alerts robz_shrapnel2_probe_not_deleted, robz_shrapnel_ring_no_band, robz_shrapnel_ring_code_above_band.

## Canister, second test build: drag, time step, harmless shell, ring look (2026-11-30, test range only, not run)
- Owner after the first working test: "a bit inconsistent even into a group and long range. Also needs to keep going
  passed max range The actual bullet should not be killing stuff. You can drop the smoke trail. All the subzones
  need to look like an array of bullets fx".
- Found in the engine code: flying bodies are slowed by air drag (time constant 2 s), so every ring fired short of
  its place (17 % at the last ring); and in multiplayer ring points can only sit one 50 ms step of flight apart.
- Built for the 37 mm in the blast test range (build/canister_v2.js): ring times with the drag in them, a slow and a
  fast carrier, rings from 3.5 m, the pattern carried on past the range end to 149 m with a fading chance, the shell
  harmless, no smoke trail, dirt kicks scattered over every ring.
- The main mod is not changed yet: 37, 45 and 76 mm there keep the old rings until the owner has seen this build.
- Same day, fourth build, owner: "the bullets in the skeletons are spinning, way to large, and not numerous enough.
  Cannister is also still killing way passed its max range". The carriers are pushed through their centre (no
  spin); each is drawn as a round cloud of 6 cm balls, 122 (37 mm) or 200 (76 mm) per model; past the range end the
  chance is tapered (76 mm: about 0.4 expected kills per shot on the lane past 95 m, was 3 to 4; none from 115 m);
  ring kills on the 76 mm lane print their row. The bare multiplayer map of the sub-mod is removed (owner: "72.1
  yes"). Not run in the game.
- Same day, third build, owner: "cannister is good", "only have a chance to kill at 150% of max range", "the fx of
  the shell is there for caniser, which it needs to not be, the actual skeleton of the dummy canister boxes need to
  look like a giant array of bullets", "sharpnel needs an artillery piece to test". The pattern ends at 1.5 x the
  range end (37 mm 117.5 m, 76 mm 142.5 m); the flying shell has no model; each carrier is drawn as an array of ball
  meshes; the dirt kicks are off; a ZiS-3 with shrapnel stands beside the T-34 on the lane. Not run in the game.
- Same day, owner: "Setup the 76 cannisters and shrapnel in the test. With a big group of enemy infantry to target".
  The same build for the 76 mm canister (gun file 76mm_f34, pattern to 193 m), the 76 mm shrapnel carrier with its
  delays corrected for the drag (tail speed 200, burst at 0.505 s), and a new lane on the range with a 76 mm unit
  and a field of enemy infantry. Test range only, not run.

## Canister and shrapnel: the tail effect was never attached (2026-11-30; 37 mm ran on the test range)
- Owner, after firing canister on the test range: "the zones are not working". No ring was ever started.
- Cause: all canister and shrapnel blocks hung their tail effect on a bone "basis". The shell model
  (howitzer_shell) has no such bone, and the engine leaves a tail off without a message when the bone is missing.
  So the invisible carrier that makes the rings was never created, for any canister or shrapnel round.
- Fix: the bone is "root" now, in 23 lines of 17 gun files under set/stuff/gun (37, 45, 75, 76, 105 mm) and in
  the test range copy of 37mm_m3 (5 lines) with its generator build/fuze_test.js.
- The test range is copied to the game. The packed main mod in the game does not have the fix until a new pack.

## Blast test range: mission load fix (2026-11-30, sub-mod only, load after the fix not yet seen in the game)
- The test mission stopped the game on load with "unexpected token" (0.mi line 50). The placed anti-personnel
  mine carried the keys Player and MID, which only men, vehicles and guns may carry in a mission file.
- Fixed in resource/map/single/robz_blast_test/blast_range/0.mi and in the generator build/post.js (a plain
  entity gets Position, xform and its tags only). No main mod file changed.

## Small arms against soft vehicles, MG mounts and gun shields (2026-11-30, loose tree only, not run in the game)
- Owner: "the old robz damage script system was not setup to handle rifle caliber bullets, it specifically raised
  armor to prevent this. So that needs to be realistically handled". Set 59 answered "59.1 b" (real plates on soft
  parts, a bullet branch, rifle calibre no longer wears truck bodies). [T]
- Scripts, 2 files (car.inc, moto.inc): a bullet through a truck, car or motorcycle engine stops it 10 in 100,
  repairable, no fire (owner "59.3 b"; was 30 in 100 kill plus fire on trucks and cars, nothing on motorcycles).
  Incendiary bullets add a fire 10 in 100. A worn fuel tank burns 10 in 100 for ball and AP bullets (was 50).
  Shells, 20 mm and AT rifles unchanged. New alert robz_smallarms_shell_tag; no flag, no tag added.
- Penetration tables, 27 in 25 weapon files (owner "59.4 a, also do all small arms bullet penetrations"): pistol to
  AT rifle from real figures [I] on the mod's gun scale (real 500 m = 62.5 m in the game, Claude's reading). Rifle
  ball 6 mm close, 3 mm at 62.5; MG 42 AP 13.5 close, 4 at 125. None longer; one value rose (Type 97 at 250, 5 -> 9).
- Plates, 64 files (car.ext, 2 moto includes, 61 unit defs), 120 units, 651 volume rows: truck and car body 4 mm,
  engine 6, cab 1.5, wheels 2 (motorcycles too); body takes no wear below calibre 12 (the interim for "59.2").
- MG tripods and stands 10 -> 3 mm with the calibre 12 gate, 38 units (owner "59.6 a").
- Gun shields per gun, 18 units (owner "59.7 a"): Pak 36 5, Pak 38 and Pak 40 8, 53-K 4.5, M-42 7, ZiS-3 and
  ZiS-2 4.5 mm [I].
- Set 56 / 57 values again (owner "59.8 a"): AS.42 deck 15 -> 4, GAZ-AA pedestal 8 -> 4, Sd.Kfz. 251/16 flame
  shields 15 -> 8, DShK barrel 7 kept.
- Tracks unchanged at 15 / 20 / 30 mm (owner "59.5 leave it dynamic now, add to notes").
- Wear system: owner "59.2 plan a new wear system on top of the rng": PLAN ONLY, not built (note section 12).
- Held for the owner: zgkw303f kept at 20 mm, Sd.Kfz. 7 / 8 tractors, field-gun wheels, shields without a source;
  questions Set 62 (Q-83) and Set 63 (Q-84).
- Tank family: the bullet part of "59.1 b" is in the safety block of the same day (BALANCE.md 0zzp).
- Details: BALANCE.md topic 0zzq; notes/robz-small-arms-vs-armour.md sections 11 and 12.

## Safety system: open tops and hatches, fire by cause (2026-11-30, loose tree only, not run in the game)
- Owner: "A" (start the safety packages that do not wait on the blast range test). tank.inc and two new script
  files under set/interaction_entity/tank/safeties/ (safety_open.inc, safety_fire.inc). [T]
- Open tops, a commander turned out and a man getting in or out can be killed or hurt by a near burst. Only an
  open-topped vehicle can be stunned 2 to 3 s by the pressure (owner "60.6 a"; E1 and E2 no longer). Wounds are a
  stand-in until the crew injury package exists; the 3 s stun stand-in stays (owner "60.5 b").
- The "opened" marker on 14 open-topped unit defs (M10, M36, M18, Achilles, Grille, M12 GMC, Crusader AA) (owner
  "60.4 a"); Bishop and ZSU-37 held (their defs are only in the base game paks, owner question open).
- Fire by cause: ammunition fire by rack zone (where the ammunition is) and load = knocked out and dead; 0.34 per
  pierce at a normal load (0.425 x share; was 0 to 0.5 by shell size). Owner "60.1 is it realistic not to factor
  shell size/type/hit location? Should half it for now": halved from the first build (0.68); instant detonation
  0.3 not halved. A shell size / type factor is proposed, not built (owner decision open).
- Owner "60.2 c for now, note it": AT rifle, 20 mm and small APCR rounds keep their old ammunition fire chance;
  review fix by Claude, same reading: the armoured car bullet row (old 0.05) too. Noted for a second look with the
  size / type factor. Classes whose old chance was 0 still start none.
- Engine fire (owner "60.3 a"): petrol 0.10 per engine pierce for bullets, AT rifles and 20 mm, 0.25 for other
  rounds; diesel x 0.4 [I]; worn engine +0.05; half are put out. Electrical fire small, mostly put out.
- Owner "59.1 b": the AI-only crew loss on a worn-through plate no longer runs for bullets.
- 2026-11-30 owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the ammunition
  is for the most part" - the storage-type factor is removed; the rule goes by rack position and load.
- No blast size changed. 14 alerts robz_open_* and robz_fire_* plus robz_tank_break_bullet_shell; 42 new tags (was
  46; fire 26), no new flag.
- Details: BALANCE.md topic 0zzp.

## Damage model left-overs: AS.42 deck, mine rollers, DShK barrel (2026-11-30, loose tree only, not run in the game)
- Owner: "57.1 adjust it properly either direction / 57.2 add realistic shears and thicknesses to that and the t34m /
  57.3 a". 7 game files. [T]
- as423: the engine deck plate body4 belongs to the body (was the engine); a deck hit no longer breaks the engine by
  itself.
- Mine rollers (m4a3m, m4a3m_eng, m4a3m_eng_single, t34m, t34m_single): drums get real thickness (Sherman 76 mm,
  T-34 30 mm; were 1500 / 150 mm) and a part "roller" that breaks by a hit that goes through or by blast wear (1 in
  10 per strong blast); broken drums vanish, a repair puts them back. tank.inc block "mine_exploder"; three new
  alerts robz_roller_*. A broken roller still sets mines off (engine side, held).
- dshk_stank: barrel 0 mm -> 7 mm, part gun, as the other machine gun stands.
- Details: BALANCE.md topic 0zzo.

## Armour sheet pictures in the repo (2026-11-30, reference only, no game file)
- Owner: "Put all the armor split images you generated in a the high level folder if the robz repo."
- New folder armour-sheets at the repo root: 164 pictures of the armour volumes and plate values on the tank
  models, with a README. shown (59, as sent to the owner), first-30 (26), sheet-fixes (15), splits (64, before and
  after per split job).
- Not copied: the close-up working views of the first batches.

## Blast rework F-long in the blast test range (2026-11-30, blast test range only, not run in the game)
- Built ONLY in the sub-mod "robz blast test range": the RobZ mod's blast files are untouched. Sub-mod files:
  resource/properties/robz/weapon.inc, resource/set/interaction_entity/human.inc, 174 ammo files, build/blast_f/ (tool
  copies), README.md (F section and test plan); 4 alert rows in notes/robz-script-alerts.md. Static check only
  (fcheck.js ALL PASS). [T]
- Each round gets one ladder layer listed first; one shared table of 32 rungs decides one roll per man per burst (lock
  tag blast_f_lock, 0.05 s); strong events still go to blast_hit_main as today (owner "51.1 a", W2 on).
- 20-30 mm rounds get their own sure-kill core (owner: "Give 20mm itd own sure kill zone based on those around it"):
  0.79 m for all 13 rounds of the class, from a calibre fit of the 37-57 mm shells capped by the neighbours' core /
  radius ratio.
- Main mod: patch-mod.js only run on a copy (176 patched, 0 refused, fcheck ALL PASS); re-hashed after the plan 50
  renames, and the sub-mod copies of ptr.fg, 8cm_wurfgranate and bullet37.us.zenite.fg removed for the new names.
- Details: BALANCE.md topic 0zzn.

## Damage model fixes on nine vehicles (2026-11-30, loose tree only, not run in the game)
- Owner: "56.1 sure / 56.2 a / 56.3 a". Nine def files, lines added only. [T]
- GAZ-AA quad Maxim: the invisible 0 mm sideboard volume no longer takes shots (shots above the bed used to knock the
  truck out); the gun pedestal is an 8 mm body plate (was 0 mm, no part); the rear-rear wheels count as rear wheels.
- Wheels that could not be broken can now be shot out: Panhard (panhard_rom), Dodge WC-55, BA-11 (two wheels),
  Sd.Kfz. 250/7 (front wheels).
- Engine pierces now damage the engine: Pz.Kpfw. 756 (second engine volume), Type 93 scout car (engine doors).
- Breda 20 mm stand: the invisible 0 mm MG volume beside the gun no longer takes shots. Sd.Kfz. 251/16: flamethrower
  shields 0 -> 15 mm.
- Still open (model work or owner choice): as423 body plate, DShK stand barrel, long gun volumes, Fiat 35 engines,
  Isuzu and Daimler Mk II rear wheels, hull meshes with no volume.
- Details: BALANCE.md topic 0zzm.

## Shells: bouncing rounds, HE speeds, AP spall blast (2026-11-30, loose tree only, not run in the game)
- Owner: "54.1 default / 54.2 drop this question / 54.3 as suggested / 54.4 b". 23 places in 11 files. [T]
- 54.1: the Soviet 120 mm HE and fire bombs and the German fire rockets burst once where they land (tag fg on
  mortar120.rus.hefg, no_ricochet on mortar120.rus.inc and nebel.incendiary); the 120 mm HE bomb now bursts on a man
  or on water too.
- 54.2: dropped, no change.
- 54.3: HE of the KwK 37 / StuK 37 (570 -> 420 m/s), leIG 18 (380 -> 221), 4.5 inch howitzer (370 -> 308) and the
  Italian 47/32 AP (900 -> 630) at their real speed, gravity lowered so the longest range is kept; Skoda mountain gun
  arty mode 349 -> 115.17 m/s, gravity 49.6134 -> 5.40290, range 250 kept.
- 54.4 b: generic.inc: the AP spall blast on steel moved from {on bullet_hit} to a new {on pierce} block; a shell that
  bounces off no longer hurts men beside the tank. New alert robz_ap_steel_blast_smoke_round.
- 2026-11-30, tool file read by no game exe: resource/properties/robz/range_scale.rules.inc line 119, the why-text of
  the infantry_gun exception for skoda_75mm_gebirgskanone_2 now states the owner 54.3 change (speed_lowarc 115.17 m/s,
  gravity 5.4029, range 250, direct aim kept).
- Skoda mountain gun, taken back the same day. Owner, asked why the barrage speed changed, then:
  "Whatever the skoda should actually be". The 54.3 slow-down was Claude's suggestion and took the gun off the
  infantry-gun rule of 2026-11-28 (speed 1 x real muzzle velocity, gravity fitted). Arty mode
  (skoda_75mm_gebirgskanone_2) is back at speed 349, gravity 49.6134, range 250. Direct mode
  (skoda_75mm_gebirgskanone): HE speed 380 -> 349 (380 was a leIG 18 copy; the real muzzle velocity is 349), gravity
  fg 10 -> 8.434972 and wp 4 -> 3.373988 so the longest range is kept; AP and HEAT speeds unchanged (no real figure
  in the notes). The rule file exception text says so. Not run in the game [T].
- Details: BALANCE.md topic 0zzl.

## Resupply: missing ammo, captured ammo, limits (2026-11-30, loose tree only, not run in the game)
- Owner: Set 45 "45.1 a" (captured or lend-lease ammo at 10 x the cost), "45.2 raise or lower", "45.3 yes"; Set 49
  "49.1 normal", "49.2 cap to load", "49.3 a", "49.4 a"; Set 50 "50.1 a", "50.2 a", "50.4 fix", 50.3 "yes raise the
  limit"; "52.1 a"; "Set 53 default". Checked with the resupply simulator only. [T]
- Ammo trucks and boxes now refill 112 ammo types that no supply vehicle gave before (124 were missing). Infantry
  included: Italian tank crew pistols, Breda MG, German rifle grenades AP2 / AP3, Japanese Type 99 HE grenade, radio
  operator flares on every side.
- German trucks and boxes refill captured Soviet weapons (Kosaken and Ost troops: DP-27, Mosin, PPSh; captured
  T-34/76 and T-34/85 shells, DT drums). Soviet trucks and boxes refill captured German weapons (partisans and home
  guard: MG drums, MP40, Mauser) and lend-lease US / British kit (Grant, Sherman M4A2 and M4A2 76 shells, Browning
  belts, PIAT). US boxes refill the Boys rifle and the 76 mm smoke shell. Axis minor boxes refill Italian / Hungarian
  AA rounds, the 37 mm and 25 mm French gun of the Panhard, the Reibel MG and the special AP / HEAT rounds of Turan,
  Zrinyi, Semovente, BT-42.
- Captured and lend-lease ammo costs 10 x the home price; its lines stop at the largest start load of the units of
  that side that carry the round (60 lines, Set 49.2; each says its old limit in the comment). Axis minor German ammo
  lines (flare mortar, MG belt, Walther) stay at the normal price ("49.1 normal").
- Fixed 13 supply lines that gave nothing because of misspelt ammo names (axis minor KwK 37 short 75 mm, Soviet 20 mm
  and 85 mm, the APCBC line of the Resita gun).
- US bazooka supply lines ask for the bazooka AP rocket by name; before, they could pick the Italian Brixia mortar
  round first. Same for the small US ammo box (no rostered unit carries it).
- Box or truck limits raised where a unit could never get back to its start load: Obice 210 shells, Crusader AA,
  German 20 mm HE (Wirbelwind, Flakvierling, Sd.Kfz. 251/17, Pz I flak), Chi-Ri HE, Isuzu AA truck, T-60, Type 41
  mountain gun HE, DShK AP belts on IS-2 / ISU-152, M18 recoilless (Set 45). Set 49.4: Italian 20 mm AA plain 200 ->
  1720 (2 lines; 100 before Set 45), Hungarian 20 mm AA plain 200 -> 1354 (2 lines; 100 before Set 45), Japanese 75
  mm aphe3 10 -> 48, US art box 37 mm AP 10 -> 79 and HE 10 -> 55. Set 50.3, special ammo boxes: German HEAT 150 mm
  3 -> 9, Soviet WP 76 mm 10 -> 12, US WP 75 mm 10 -> 16, US WP 75 mm (M8) 10 -> 16. Set 52.1: Long Tom APHE 155 mm 3
  -> 6 in the US artillery box and the GMC artillery truck.
- Set 50.1 / 50.2 / 53 (patch50.js, 37 files, each re-read right before its write): 9 ammo files renamed with git mv
  (sniper_clip.mauser_fg, sniper_clip.mosin_fg, ptr_fg, bullet20_ita.zenite.ap, bullet20_hun.zenite.ap,
  bullet40_hun.zenite.ap, 8cm_wurfgranate.fg, bullet37.us_aa.zenite.ap, bullet37.us_aa.zenite.fg); 13 ammo file
  lines, 2 fillings, 13 kits, 3 price words, 11 mission lines, 18 text lines, 3 np_m15a1 def lines, 4 resupply word
  lines, 19 new resupply lines. Snipers and AT riflemen (held in Sets 45 and 49) now get their special rounds back;
  G41 and the other AT rifles no longer load them; Grant, Stuart and M3 37 mm guns no longer load US AA rounds; the
  Hungarian 40 mm round gains the ap tag [I]; old saves lose renamed stacks [I]. Comment notes that name the old files
  are not updated.
- Blast test range sub-mod still holds ptr.fg, 8cm_wurfgranate and bullet37.us.zenite.fg under the old names (to be
  rebuilt).
- Not changed: main guns end one loaded magazine short after a refill (39 rows, "Set 53 default": they stay); pak44
  (game test first), nebel41 (vanilla file), Goliath, 16 supply lines whose meant ammo can not be told.
- Details: BALANCE.md topic 0zzk.

## Accuracy on the move: class blocks, car guns, 20 mm guns (2026-11-30, loose tree only, not run in the game)
- Owner: "44.1 block of class", "44.2 down to tank settings", "44.3 b"; Set 48 "As suggested except / 48.5 the pz 2
  should probably be as no? / 48.6 the number was given worse abm on purpose / 48.13 fix the t19 to gun equivalent";
  Set 55 "55.1 a / 55.2 a". [T]
- Every gun now has the moving-accuracy block of its class (44.1). Guns that had no moving penalty now get one:
  Crusader AA 40 mm, T48 57 mm GMC (3 versions), T12 75 mm GMC, T19 105 mm HMC, Japanese towed 47 mm, 57 mm, Type 4
  75 mm (and elite).
- KV-1 1940, KV-1 1941, KV-1S, KV-1S 1942 main guns used the machine-gun block; now the KV-1 tank block. L3/35 C 20 mm
  and M15 Contraereo quad 20 mm used machine-gun blocks; now the anti-aircraft block.
- Same gun, same block: Jagdpanther (and SS) and Nashorn (and SS) as Elefant; SU-152 as ISU-152; Sd.Kfz.138/1 direct
  fire as Grille; Achilles as Archer; Ho-Ni III as Chi-Nu; Chi-He as Chi-Ha 47; Churchill V CS as the Cromwell 95 mm;
  TACAM T-60 as the SU-76 (48.1); Cromwell IV and VII as the Churchill VII (48.2); Hungarian Tiger as the German Tiger
  (48.3); Hungarian Panther as the Panther G (48.4).
- Guard, veteran and elite copies one step above their base: IS-1 guard, IS-122 guard, KV-85 guard, KV-1S guard,
  M90/53 veteran, PaK 38 elite, 25 pdr veteran, Resita elite. The Hungarian veteran Tiger stays one step up.
- Vehicle machine guns that had no moving penalty now have the machine-gun block: StuG III G (base, vet, ace), StuG
  IV (base, vet), StuH 42 (base, vet), sIG 33 B, M3 Grant, M4A1 76 W (and eng), M4A3E8, LCVP, M4 half-track,
  Sd.Kfz.250/1 and 251/1 W copies, AS 42, Schwimmwagen, M15A1 twin .50.
- Big guns on cars and half-tracks moved from the loose car block to the tank ladder (44.2): BA-11, M8, Daimler (3),
  Sd.Kfz.234/3, 234/4 (and copies), Sd.Kfz.250/10 and 251/10 copies, Sd.Kfz.8 88 mm, T19 direct fire, Staghound (3),
  Sd.Kfz.234/2 (2), 251/9 and Sd.Kfz.8 Flak copies; Sd.Kfz.250/11 28 mm too (48.7). armoredcar.ext gains the tank
  blocks abm_low_v4 and abm_medium.
- Towed anti-aircraft guns use the vehicle anti-aircraft figures while moving or traversing (44.3 b); the towed 40 mm
  Bofors and 37 mm 61-K join them (48.9).
- 20 mm guns: Set 44 put the Pz II L and the Sd.Kfz.234/1 (and its np copy) on the low tank block of the Pz 38(t)
  Aufklaerer and T-60; Set 48.5 took the Pz II L back to the anti-aircraft block, and Set 55.2 moved the Aufklaerer,
  T-60, 234/1 and its np copy there too. Every 20 mm gun on tanks and armoured cars is now on the AA block (tanks
  through tank_unarmed.ext, cars through armoredcar.ext); fiataa35 and isuzutx40_aa keep their own blocks.
- T19 (48.13): direct fire uses the direct howitzer block of the self-propelled 105 / 150 mm carriers (copied into the
  T19 file, since the car files have none); indirect keeps the howitzer block, as on the M7. The unused abm_medium_v2
  stays defined in the T19 file.
- 203 mm B-4 and 280 mm Br-5: the direct-fire place uses the howitzer block of the indirect place (48.8).
- No change: Humber 15 mm Besa (48.6), 48.10-48.12, 37 mm Bofors and Hungarian 20 mm Solothurn (anti-tank guns, 55.1
  a), 88 mm Flak 18 / 36.
- Details: BALANCE.md topic 0zzj.

## Canister and shrapnel carrier tails fixed (2026-11-29, loose tree only, not run in the game)
- Found by the canister grid job, fixed by Claude (T-49). The 11 tail files of the mod (fx/weapon/canister_tail_37 /
  45 / 76, shrapnel_tail_* x8) and 4 test range tails had {speed 0} in the emission area and no radius: rate 0 may
  never end the emit loop (an endless spawn, a freeze, on the first canister or shrapnel shot) [I], and the default
  radius 1 m started the carrier 1 m off the shell's line, often in the ground.
- Fix: {speed 0} removed (one carrier, then stop), {radius 0.01} added (0 is guarded in AS64 only). Generators
  wave1/canister/build.js and wave7/shrapnel/build.js patched; script E:/arsenal-tmp/wave10/grid/rate0fix.js,
  originals rate0fix_orig. First game test: one shot, watch for a freeze and where the carrier starts. [T]
- Details: BALANCE.md topic 0zzi.

## Armour split, more tanks; IS-2 nose (2026-11-29 / 2026-11-30, loose tree only, not run in the game)
- Owner: "40.1 approved"; "Assume goh is right"; IS-2 nose "46.1 a" (2026-11-30). Gates of Hell figures, cast
  formula, inner faces 0.1, layered mantlets; every changed line has a dated comment with the old value. [T]
- Panzer III J, L and Flammpanzer III split: glacis 25, roof and deck 16, belly and overhang floor 15 (J) / 16 (L,
  flame), inner faces 0.1; Flammpanzer nose 50 -> 80 (50 + 30 welded on); Panzer III L spaced front plates 30 -> 20;
  flame skirts 8 -> 5. New cupola (50, top 10), turret bin zip1 (5) and nose spare track detail6 (10) boxes on all
  three. 3 .mdl (3 volumes each), 6 .vol (8 SIDE bytes each).
- Panzer III M (pz3_m_body.inc) split as the J / flamer: glacis 30 -> 25, overhang floor 16, inner faces 22 -> 0.1;
  pz3_m__body1/2.vol 8 SIDE bytes each (now the same files as the flamer's).
- Jagdpanzer IV L/48 (both defs, body .inc): early 60 mm figures; lower nose 50, gun housing 75, mantlet 80 -> 68.0
  (cast, layered), casemate rear 30, engine rear 22, roof and belly 20, skirts 5.
- Hungarian Tiger I E (and veteran): the pz6e figures: driver plate and nose 102, glacis 62, sides 82 / lower 62,
  roof 26, turret roof 40, mud guards 4.
- Pz 38(t) Aufklaerer: hull as the 38(t) Ausf G (glacis 12, lower side 15, rear 15 / 8, roof and belly 8, engine
  8 / 15 / 15 / 10); body2.vol 4 bytes re-tagged; mantlet stays 0 (inside the turret).
- IS-1 and IS-122 (and guard): driver plate 60 -> 117.4, glacis 90 -> 53.0, lower nose 120 -> 94.7, cast turret 94.7
  all round, mantlet layered at 100.
- ISU-152 (and guard): split as the ISU-122 (upper nose 60, roof strip 30, sides 90, superstructure nose 65), mantlet
  60 -> 94.7; isu152/body2.vol 2 faces re-tagged. ISU-152 and ISU-122 (6 defs): macro front 90 -> 0, so the gun
  housing reads 65 (was 90) and the engine bulkhead 20.
- IS-2 (6 defs): upper nose 117.4 -> 94.7, the straight-nose glacis at cast 100 ("46.1 a"; the first check of
  2026-11-29 had kept 117.4).
- Details: BALANCE.md topic 0zzh.

## Armour sheet fixes: IS-122, Hetzer tracks, Aufklaerer barrel (2026-11-29, loose tree only, not run in the game)
- IS-122 (owner: "is122 ... is all messed up on the armor views"): the armour boxes of the hull, turret and gun shield
  now sit on the tank as on the IS-1 (5 volume transforms in is122.mdl, no .vol written); before, the hull armour was
  upside down and back to front (front read 60 mm, rear 120 mm) and the turret armour floated above it. Its gun barrel
  volume moved 6.5 units back onto the barrel, length unchanged (owner: "you arent lenthening it, just moving it to the
  right place"). IS-122 guard uses the same model.
- Hetzer, Hetzer SS, Flammpanzer 38, Hetzer ger2 (owner: "hetzer tracks look off"): the track hit areas follow the
  shape of the track instead of a square block (4 new .vol outlines, 2 .mdl); shells under the nose and behind the
  rear wheels no longer hit a track that is not there.
- Aufklaerungspanzer 38(t) (owner: "the aufk is missing its gun"): the 2 cm barrel can be hit now. Its barrel hit
  volume was a short stub hidden inside the turret; it now has the barrel volume of the Sd.Kfz. 234/1, whose turret it
  carries.
- Sweeps for the owner (list only): shared .vol placements (47 wrong by a box test) and 25 sheets with square track
  blocks. [T]
- Details: BALANCE.md topic 0zzg.

## Canister grid test round, design D (2026-11-29, blast test range only, not run in the game)
- Test range: a second 37 mm canister round "cgrid" (design D): 5 carriers on a level fan that grow their catch box
  with set_skeleton at 15, 30 and 50 m and delete on the first thing they touch; kills stay as chance discs through
  the unchanged human.inc canister_ring dispatcher. Two new lanes: dhouse (house corner) and dhull (Pz II F hull).
  Every 37 mm lane gun carries 10 cgrid beside 10 canister. The mod itself is unchanged.
- Found on the way, for the owner: C's tails use emissionarea {speed 0} (possible endless emission) and no
  {radius 0} (the carrier starts up to 1 m off the line). D's tail avoids both. Study section 13. Fixed in the mod
  the same day (block "Canister and shrapnel carrier tails fixed").
- Details: notes/robz-canister-study.md section 13; test steps: notes/robz-shrapnel-fuze-test.md section 8. No BALANCE
  topic: nothing in the mod changes.

## Blast scale write taken back (2026-11-29, loose tree only, not run in the game)
- W10 blastscale: written into the RobZ mod on 2026-11-29 (run1, run2, run3) and taken back the same day; blast files =
  originals. Undo sets kept: robz realism mod 1.31.0.arsenal-undo/blastscale-20261129-run{1,2,3}. No BALANCE topic.

## HE wear breaks parts; burst inside the plate (2026-11-29, loose tree only, not run in the game)
- HE hits that wear the armour can now also damage parts, with a report line for each: fittings (vision blocks,
  periscopes, hatches), the turret ring (jammed or bent), the gun barrel, the gun sight, the transmission, the
  torsion bars and the engine. Bent rings, barrels, transmissions and engines lost this way are not repaired by a
  repair truck. Chances other than the fittings are the job's own [I], for the owner to check.
- A heavy HE shell that bursts inside the plate no longer adds spall on top of its own heavy wear.
- Set 41 (owner "41.1 raise it / 41.2 take them"): a near miss by a medium or large HE shell no longer wears a tank
  through its outer ring; only the core of the burst does (wear pool guard 3.5 -> 3.6). The module chances stand for
  the first game runs.
- Details: BALANCE.md topic 0zzf.

## HE wear pool replaces the old blast counter (2026-11-29, loose tree only, not run in the game)
- Armour wear (HE): the old blast counter and blast safety are replaced by a hidden wear pool, one for the
  front and one for the rear of each vehicle. Hits from the side, roof or rear wear the rear pool. A vehicle
  worn through is knocked out: the crew bails out and the vehicle is destroyed ("Knocked Out From Armor Wear"). [T]
- Knocked Out From Total Damage (pierce counter) now also destroys the vehicle after the crew has left. [T]
- Until the unit rung tags arrive (W13) every tank uses the median armour of its class.
- The two blast counter fixes of BALANCE.md topic 0zzb stay in the retired files but no longer run; the old
  "Armor Fatigue" knock-out is gone with the counter.
- Shell shatter: the Cromwell engine-deck side plates armor1 / armor2 are named on the no-roll side of rule R1
  (they already got no roll).
- Five new named alerts (robz_pool_*, robz_blast_counter_retired_call, robz_pierce_ko_twice).
- Details: BALANCE.md topic 0zze.

## Spall only from hits that do not go through (2026-11-29, loose tree only, not run in the game)
- Owner: "31.4 drop" and "31.1 keep".
- Tank damage: a shell that goes through the armour no longer rolls spall, HE seat kills or the spall knock-out on
  top of its own penetration damage. Spall and its crew losses come only from hits that stay outside. [T]
- The old armour-hit steps are gone (1st hit a report, 2nd a hull or turret break, 3rd the tank dead), with their
  extra spall rolls for 100 mm and bigger shells. The penetration counter and early bailing are unchanged.
- A shell that shatters (BALANCE.md topic 0zzb) went through, so it gives no spall either.
- Frees 7 script flag names (flag table 120 of 128). Four new named alerts (robz_spall_*).
- Details: BALANCE.md topic 0zzd.

## Multiplayer set-up audit fixes (2026-11-29, loose tree only, not run in the game)
- Names: 147 soldier types on buyable cards got a name line (audit F1); wording from the same role on the same side,
  every word capitalised; 5 are guessed [I]. Files: localization/desc/mod/human/<side>.inc.
- Names: 4 vehicle names added (audit F2): mg42_lafette_ss, mg34_lafette_ger2, mg42_lafette_ger2, m149_vet (the
  last guessed [I]).
- Set-up: 4 misspelt soldier roster names corrected in soldiers.set (eng_elite_tankman,
  jap_elite_vehicle_supporter, axm_rom_vet_tankman2_single, axm_hun_tankmancommander_single); the
  years_soldiers.set copy of mp/eng/elite_tankman commented out (same macro, figures unchanged).
- Set-up: 6 soldier entries added in soldiers.set (rus_guard/elite_tankman, elite_tankman2, usa/elite_tankman,
  elite_tankman2, rus/rus_tankman2_single, jap/elite_ig1h); ger/flamer and ger_ss/vehicle_supporter written into
  units_44-45.set (that list does not read years_soldiers.set).
- Set-up: 10 vehicle entries added (vehicles_x.set 6, rus/vehicles_43 2, rus/vehicles_44-45 1, ger/vehicles_44 and
  _45 1 each) with the twin figures; 3 twins guessed [I].
- Capitals (F5): Botond, Resita, axm_ita_tankCommander (4 lines), ger_pzgren_mg42Assist lowercased so card CP and
  score totals find them (the engine compares exactly). No file rename needed. [T]
- Details: BALANCE.md topic 0zzc.

## Name texts: capitals, one spelling per thing, variants, layout (2026-11-29, loose tree only, not run in the game)
- Case pass: capital on every word of 1170 name lines in desc/human, desc/entity and desc/squad (owner 36.1 a, link
  words too: W/, Di, De, Zu, Of, With). Units, calibres, model codes (sFH, leFH, sIG) and (t) / (r) suffixes kept.
  Check: verify, 4885 keys kept, 0 lost.
- Forms pass: one spelling per thing on 210 lines (owner 36.2): SdKfz, PzKpfw, "Ausf. X", 75mm / 15cm, 2x for Dual,
  "Mod. 1943", 'Nickname', "W/ X", typos (Ammunition, Gvardeets, sIG, D.Kfz. -> SdKfz). [T] in game.
- Variant words (owner 36.3 a): units "X [Veteran]" / [Elite] / [Ace], cards "Veteran X"; 37 lines, incl. the 15
  ger2 Fallschirmjaeger soldiers. [T] in game.
- 293 name lines moved from vanilla parts to their mod parts (text now differs from the game); 2 mod lines moved to
  vanilla parts (text now equals the game). Context line [vanilla] -> [changed]. Check: lnglayout 24 = 24.
- New parts with include lines in desc.lng: desc/mod/human/special.inc, desc/mod/entity/unlisted/inventory.inc,
  desc/mod/entity/unlisted/marine.inc. Check: verify.
- Layout: role groups in human parts, side blocks in desc.lng human/mp, side groups in squad/unlisted.inc and
  entity/unlisted/*.inc. Buy-list parts kept. Check: layout re-run = no change.
- Texts only; no gameplay value changed, no BALANCE topic. Tools, lists and undo: E:\arsenal-tmp\wave9\names\
  (node apply.js --undo undo/layout2, then undo/forms, then undo/case, in that order).

## Blast counter typos fixed, shell shatter only on main plates (2026-11-29, loose tree only, not run in the game)
- Blast counter (owner: "fix"): the +1 step no longer leaves a stray total 3 on the vehicle (a wrong tag name in the
  remove), and the step for a second 8-class blast on the same face now finds its row (the test named a tag nothing
  adds): 8 + 8 = 16, past 10, so a medium tank is knocked out by armour fatigue instead of staying at 80 %. [T]
  Later the same day the whole blast counter was retired for the wear pool (W12, BALANCE.md topic 0zze): these two
  fixes stay in the retired files but no longer run.
- Shell shatter (owner: "the shatter chance only happens to uncapped, and only thick plates"; "28.1 do R1 for now is
  fine"): uncapped rounds now roll shatter only on the main plates (hull body, turret, mantlet volumes). Skirts,
  spare tracks, stowage bins, MG shields, cupolas, tracks, engine decks, gun barrels and all other volumes cost
  only their millimetres. R2 (thickness by round class through per-face tags) is the later rule. [T]
- Details: BALANCE.md topic 0zzb.

## Japanese HE rifle grenade (2026-11-29, loose tree only, not run in the game)
- Owner: "use mace as reference". New Type 99 HE rifle grenade (Type 99 hand grenade, 300 g, 58 g picric) and a
  new launcher, Type 99 rifle with the Type 100 grenade discharger: range 95 m (real max on the Type 99 rifle),
  blast of the Type 99 hand grenade. Names in the English desc parts; range scale group "grenade". [T]
- Carriers: a new HE rifle grenadier (6 rounds) replaces one rifleman in the two 1942-43 Japanese rifle squads;
  squad size 15 and cost 160 unchanged. The 1944-45 squads keep the Type 2 HEAT grenadier for now. [T]
- Details: BALANCE.md topic 0zza.

## Blast values after corrected fillers, three mod fillers (2026-11-29, loose tree only, not run in the game)
- Owner: "yes" / "one ring" / "take the mods" (fragment inputs 21.1 to 21.3).
- Blast values recomputed by the mod's filler lines: Japanese 12 cm 7.3 -> 6.7, Japanese 15 cm 11.9 -> 14.2,
  Japanese 37 mm 1.8 -> 1.9, Soviet 120 mm OF-843A 4.0 -> 6.8, 5 cm Type 89 grenade 1.0@3-6 -> 1.2@2.8-5.0 with
  a 0.1 outer layer. Two {mass} comments now name the projectile of the fragment seed. [T]
- Fillers from MACE (Gates of Hell mod): Japanese 105 mm Ho-Ri 2.3 -> 2.52 kg (6.5 -> 6.6), 90 mm mortar 1.0 ->
  1.5 kg (5.7 -> 5.9), 15 cm mortar 4.07 -> 7.0 kg (7.9 -> 10.2). [T]
- Japanese 37 mm HE takes the 0.058 kg filler of the second MACE file: 0.537 kg of metal, one fragment ring in the
  rules seed (the fragment system is not built). Ranges unchanged.
- Details: BALANCE.md topic 0zz.

## 3.7-inch rows, KwK 30 speed, two masses, Littlejohn price (2026-11-29, loose tree only, not run in the game)
- Owner: "use gohs" / "yes" / "set 1130", "Keep" / "match its price to staghound 1".
- QF 3.7-inch AA: AP shot and SAP penetration now the Gates of Hell figures: shot 170/159/143/126/110 mm
  (was 150/137/123/109/97), SAP 153/136/117/101/87 mm (was 135/117/101/87/77); shot damage 150 -> 170.
- 20 mm KwK 30 (defs pz2f, sdkfz222, np_sdkfz231, np_sdkfz250_9; also the KwK 38 L/55 that inherits it: pz2l,
  pzkpfw38t_aufk, sdkfz234_1, np_sdkfz234_1): muzzle velocity 780 -> 800 m/s, as the Flak 38.
- 28/32 cm Nebelwerfer 41 launcher: mass 800 -> 1130 kg (real empty weight); crew and reload kept.
- Type 4 Ha-To: mass 24 t -> 14.3 t (real).
- Daimler Littlejohn: price as the Staghound I, 210 -> 250 (1943-44) and 250 -> 300 (1945).
- Details: BALANCE.md topic 0zy.

## Small armour plates: study fixes and new hit boxes (2026-11-29, loose tree only, not run in the game)
- Owner: "if they have a hit box and or armor then they need to be in the split"; new boxes (def comments): "if they
  can stop an he shell or affect pen keep them"; cupolas count as turret: "yes". Figures from Gates of Hell; spare
  tracks at half the steel value; cast parts by the cast formula ("4.1 As recommended"). [T]
- List A fixes (21 files, 26 replacements, each with a dated comment): StuG III G (3 defs) and StuH 42 (2) nose spare
  track detail7 0 -> 10 (it had no armour entry); Panzer IV H and G (6) turret bin zip1 6 -> 5; T-34/76 (3) detail5
  15 -> 10; Panzer III N (3) and J (2) zip1 6 -> 5, detail6 7.5 -> 10; Valentine III (2) zipr1 6 -> 4; Matilda II
  shield1 / shield2 22 -> 25. Cromwell track-guard ends stay 10.
- Cast values the formula pass missed: T-34/76 turret2 top 12.1 -> 12.2 (3 defs); Hetzer (ger2) mantlet rear 48.4
  -> 53.0.
- New hit boxes (.mdl box + def line; no .vol written): cupolas on Tiger I E and H (73.2), Tiger II H (150.0),
  Panther G (80), Panzer III J / N / M (50), StuG III G / StuH 42 (30, counted as body), Panzer IV H / G (50), Panzer
  II F and 38(t) B (15), IS-2 (83.8), Matilda II (68.0); Tiger I exhaust guards and Tiger I H front / rear mud guard
  pieces (4); T-34/76 and OT-34 fenders and fuel tanks (5); IS-2 and ISU-122 fuel tanks (5), ISU-122 front mud guards
  (4); Cromwell IV / VI / VII / VIII engine side plates (25, front 14, bottom 32); Tetrarch tail fuel tank (4);
  Panzer IV H and both Brummbar models spare road wheels (20); spare tracks on Panzer I B (7.5), Panzer III M (10),
  Jagdpanther both sides (10), Hetzer ger2 (7.5), Brummbar early nose (7.5); Luchs front spaced plate (20); Hetzer
  family roof MG shield (10); Panzer III M turret bin (5).
- Fixed volumes: Tiger I E bin zip1 6 -> 5; Tiger I H turret2 box renamed zip1 (bin, 5 all, no longer a turret hit),
  shieldl4 on its own bone (was hung on shieldr4); Tetrarch track guards zipl1 / zipr1 6 -> 4.
- Files per pass (.mdl / .def / .inc; some files in more than one pass): List A 21 (+ 4 follow-up), pilot 23,
  Panzer III 16, Panzer IV 10, light 12, Allied 23, last group 14. CRLF and cp1251 bytes kept, braces balanced.
  Static proof only: armour tables (0 unexpected), ray tests, looked-at sheets, ialint unchanged.
- Details: BALANCE.md topic 0zx.

## Card data faults fixed, six hero cards rebuilt (2026-11-29, loose tree only, not run in the game)
- Owner: "Just fix the mod data reader and we will regenerate them later". 91 card faults, all in the data (the game
  builds the same broken name); 84 fixed in the first pass, the held cards settled in a second pass with the owner's
  answers. Every changed line carries a dated comment with the owner's words and the old text.
- Phantom members dropped: 14 card lines (31 Banzai steps in one row) moved to the macro with one slot less, so no
  "mp/<side>/NNN" entity is asked for; the same men spawn. [T]
- Misspelt breed names fixed (side prefix added or removed, one candidate each): usa radioman_105 / radioman_155
  (1942 cards that spawned nobody), the Jumbo hero's para3 assistant, a Bersaglieri MG slot (count 0), the eng elite
  tankman on the Cometa and Achilles elite cards, the jap elite vehicle supporter on two hero guns. [I] by name. [T]
- Typo fix: define v229 "%9" -> "%n9" and a count on the Sturmkampfgruppe's Panzerschreck pioneer: each halftrack
  now carries one. [T]
- Second pass (owner answers): Volksgrenadier Sturm platoon gets a Panzerschreck pair ("its multiple volks grens plus
  a pznershreck"); Beutepanzer T-34/85 crew only ("they should be tank crew"); Wasp 2 crew in both year files ("wasp
  should just have to the two tank crew"); AT rifle grenade squad 4 grenadiers + 4 assistants + 4 riflemen ("it
  should just be rifle men, riflegrenadiers, and the rifle grenadier assts. I dont know the specifics"); PTR
  detachment 1 PTRS + 2 PTRD + 3 assistants ("it should be one with a ptrs, 2 with a ptrd, and 3 assistants");
  Paratrooper platoon 34 men in both year files, 1945 card cost 6 -> 7 ("27.1 go with 34 men, increase its price by
  1"; "29.1 yes"). [T]
- New breeds: rus_at_rifle_ptrs (PTRS) and jap_rifle_grenadier_asst, with roster keys and name texts; no price line
  yet [I].
- Held: 47 defines that glue ")" to the last member (game run of sturmkampfgruppe_hero first); imperial guard c2
  question. Hero card price comments are stale until pricecalc is run again.
- Details: BALANCE.md topic 0zw.

## Shrapnel rounds, KT-28 speeds, canister follow-ups (2026-11-29, loose tree only, not run in the game)
- New shrapnel rounds with a fixed time fuze (burst 89 m, zone to 180 m), stage 1: Soviet 76 mm divisional, tank and
  regimental guns, Finnish 76 K/02, Italian 75/27, Japanese Type 90 75 mm and Type 91 105 mm direct fire (owner D
  "yes"). New set/stuff/shell bullet76.rus / bullet76.rusreg / bullet76_rus / bullet75_ita / bullet75.jap /
  bullet105.jap .shrapnel.ammo (6); carriers entity/service/slicer/shrapnel_carrier_{76,76l11,76reg,76reg43,76mtn,
  75ita,75jap,105jap}.def and tails entity/fx/weapon/shrapnel_tail_*.def (8 each). [T]
- set/interaction_entity/dummy.inc: 8 carrier scripts {"shrapnel_carrier_*"} (19 rings x 2 layers, end 1.45 s);
  human.inc:719 alert robz_shrapnel_ring_with_source in the blast_hit dispatcher. [T]
- set/stuff/gun: {parameters "shrapnel"} in 76mm_zis3, _zis3_vet, _f32, _f34, _f34_vet, _zis5_vet, _l11, _kt26,
  _m43, _1909, 75mm_m75_27, 75mm_type90, 105mm_type91_2 (13), range / speed / gravity = the gun's HE values.
- Fix: shrapnel block gravity is the HE gravity of the gun's preset (1.5 or 4; was 10) and the carrier arcs follow.
- Fix: shrapnel rings burst 1 m (0.5 m regimental KT-28 / 105 mm) over the carrier line, not 5 cm (offset in engine
  units, 266 ring lines).
- Unit loads, shrapnel out of HE by year (owner S1 "yes"), totals kept: 29 defs (ZiS-3 x4, SU-76 x2, T-34 x7, KV-1
  x8, BT-7A 10, M1943, 76 K/02, 75/27, Type 90, Ho-Ni I, Ho-Ni II, Type 91 105 mm).
- properties/resupply_generic.inc: 12 rows (rus / rusreg shrapnel, rusreg canister, ita, jap 75 and 105 shrapnel);
  properties/robz/range_scale.rules.inc: group "shrapnel" {aim zone}; set/target/ammo.set:433-434 shrapnel kept
  against men once loaded by hand.
- Text: localization/desc/mod/ammo rus/shell.inc (3 shrapnel keys + "bullet76 rusreg canister"), ita (1), jap (2).
- KT-28 (76mm_kt26) speeds from Gates of Hell (owner "use goh"): HE 390, HEAT 290 m/s (was 370 for all), shrapnel
  370; gravity 4.4441 / heat 2.4573 keep the 45 degree range; range 180 kept.
- Regimental canister (owner "add canister data"): new bullet76.rusreg.canister.ammo; KT-28 block at 390 m/s, 95 m;
  KT-28 tank now carries 4 canister rounds (taken from HE, owner 30.4 "as reccomended").
- Soviet 76 mm tank and divisional guns: canister muzzle speed raised to the HE speed (680, L-11 615; was 550); the
  F-34 and ZiS-5 veteran guns now carry the parent's canister block (they had range 200 and the AP table).
- Canister removed from the ZiS-3 (and SU-76), M1943 regimental gun and Italian 37/40 (owner Set 32), rounds back to
  HE; 45 mm canister faster (20-K 640, M-42 735 m/s; was 550).
- Fix: US 37 mm guns (M3, Stuart, Grant, Greyhound, WC-55) get canister from supply again
  (bullet37.canister.ammo renamed bullet37.us.canister.ammo, text key "bullet37 us canister").
- Horten's canister speed not applied (owner "use hortens speed"): no usable muzzle velocity in it.
- Blast test range sub-mod only: fuze test set (build\fuze_test.js, robz_test_fuze.inc, 4 test rounds on 37mm_m3,
  test sheet notes/robz-shrapnel-fuze-test.md). No RobZ file.
- Tools repo tools/rangescale: new aim "zone" (lib.js, rangescale.js, seed group, test section 11).
- Details: BALANCE.md topic 0zv.

## Calliope rocket below its AP, Goliath charge class (2026-11-29, loose tree only, not run in the game)
- Calliope rocket ranked below its 75 mm AP against tanks, light tanks and armoured cars (owner: "lower calliope
  rocket below its ap specifically"): a {disable} row sends it out of each class block, a one-row block at the end
  gives it priority 0. The Sherman Calliope now fires AP (and HE) at armour first; the rockets when the gun has no
  usable round or is busy. Other rockets, and the Calliope against men, cars and guns, are unchanged. [T]
- Goliath charge gets the class shell_maximum (owner: "fit it into where it would fit"): 100 kg charge, the top HE
  class. Its direct hit on a vehicle now runs the shell_maximum fg blocks (armoured car and light tank destroyed,
  medium / heavy tank spall, crew, fire rolls), tank.inc spall cook-off rows, cannon.inc turret tear; the AI ranks it
  with "shell_maximum fg" against armour. Blast and mass unchanged. [T]
- Details: BALANCE.md topic 0zu.

## Armour split into real plates, cast factor, mantlets, gun barrels, tracks (2026-11-29, loose tree only, not run in the game)
- Owner: "split them"; "Assume goh is right"; "If versions are different and the only option in robz then just
  bring the info over and note it"; "Spaced plates are their own thing."; "Build the cast factor in but comment it".
- Armour split, form (a) data only, some form (b) .vol re-tags: the class macro's side (and top) argument set to 0 in
  the def so each volume's own plate values are read (proof: E:\arsenal-tmp\wave5\armour\MACRO0.md), those values
  set to the Gates of Hell figures of the same tank or a named other version. Tanks: Panther G, Jagdpanther, Tiger II
  H (with veteran and ace), Tiger I E and H, T-34/76 1942, Panzer IV H and G, Hetzer, Jagdpanzer IV, Panzer II F and
  Luchs, M5A1 Stuart, Tetrarch, StuG III G, StuH 42, Valentine III, Matilda II, Panzer I B and I, Cromwell IV / VI /
  VII / VIII, Brummbar (both models), 38(t) B, T-60, Panzer III N / M / J, IS-2, ISU-122.
- Cast parts: first nominal x 0.8063 (Cromwell: the volume's own factor); then the Gates of Hell cast formula at a
  75 mm shell on 43 split defs / incs (owner "As recommended"): heavy cast plates go up (130 mm 104.8 -> 129.3,
  120 mm 96.8 -> 117.4), thin ones barely move (8 mm 6.5 -> 6.4).
- Roofs, bellies, engine decks and inner walls mostly go down; some fronts and sides go up (pz6e driver plate 62 ->
  102, M5A1 lower front 29 -> 63.5); skirts and mud guards mostly 8 or 10 -> 5 (Tiger I 4). turret_drive first pinned
  at its old values, then set to 0 on 38 split defs / incs ("3.2 0"; old value kept on the line, "0 for now store
  otherwise"); pz4g / pz4h x6, pz6e x5, pz6h, pz6bh x2 still read some turret area sides.
- Mantlets: "The mantlet should assume the full thickness over both sections ..." gave Jagdpanther 250 and Tiger II
  161.3 (200 cast); superseded the same day by the layered rule ("... there is a plate behind the mantlet then use
  layered plates ..."): Panzer III 50 -> 30, IS-2 100, ISU-122 80.6 (94.7 by the cast formula). Mantlet job:
  mantlets with a plate behind them use layered armour: Jagdpanther 250 -> 120 mm, Tiger II 161.3 -> 88.7 mm (105.9
  by the cast formula), StuG III G / StuH 42 80 -> 50 mm (the plate behind still counts). Brummbar mantlet (both
  defs) 88.7 -> 250.0, the Gates of Hell nominal 250 ("3.3 as the rules declared").
- A pierced mantlet on these tanks (Tiger E/H, Panther G, Pz IV G/H, Pz III, Hetzer, T-34, IS-2, ISU-122, Brummbar,
  Jagdpanzer IV, and others) damages the gun only: no internal spalling, no crew loss, no turret break. Mantlets with
  no plate behind: "3.1 it should be treated as turret", decided, not built yet.
- Gun barrel pass (owner: "4 change it"): 12 class macro lines in properties/tank_unarmed.ext, gun barrel to the
  Gates of Hell figure (most classes 35 -> 25 or 45 -> 30, Sturmtiger 45 -> 80), each with a dated comment.
- TRACKS ON EVERY TANK: track thickness 6 -> 15 / 20 / 30 per class macro in properties/tank_unarmed.ext ("5.2 change
  to gates"): 15 light, 20 medium and most assault guns, 30 heavy and heavy tank destroyers; every tank in the mod.
- T-60 hull rear 25 -> 15 ("5.5 rec"). 17 hidden inner faces to 0.1 (Brummbar 14, Panzer IV G x3 body1 top) ("5.9
  remove inner wall if pen is the same").
- Left: form b / c work (new or re-tagged volumes) listed per tank; shared engine values unchanged.
- Later the same day (Wave 7b; owner "3.1 it should be treated as turret", "3.2 0", "2.3 yes"): mantlets with no armour
  plate behind them now count as turret: a pierce can hurt turret crew, start a fire, tear or break the turret, and
  counts toward the vehicle's damage total. The internal turret drive box no longer carries turret armour (0 mm on every
  tank). The damage counter no longer logs "No Row For This Total" on a vehicle's first counted hit.
- Later the same day (mantletB; owner "fix it", "yes"): four tanks (OT-34, Panzer III J, Panzer III L, Panzer III M
  flame) had a mantlet with no armour; it now has its real thickness (45 / 30 mm) and a pierce damages the gun only, as
  on the other layered mantlets. The Hungarian Tiger E mantlet is 129.3 mm like the other Tiger E (was 120). Tracks
  follow Gates of Hell per vehicle where it differs from the class: 15 mm on the M5A1, M24, Marders, Hetzer, SU-76 and
  Wespe; 20 mm on the KV family, the Panthers and the Jumbos; 30 mm on the ISU-122, ISU-152, SU-152 and Elefant.
- Later (wave 11, owner "40.1 approved"; "46.1 a"): Panzer III M glacis 30 -> 25 and inner faces 0.1; IS-2 upper nose
  117.4 -> 94.7; ISU-122 macro front 90 -> 0 (gun housing 65). See the block "Armour split, more tanks; IS-2 nose".
- Details: BALANCE.md topic 0zt (tracks: section 17; later pass: section 18; Wave 7b and mantletB: section 19).

## Class tags for the classless rounds, big HE, HE rockets, AZh ampoule (2026-11-29, loose tree only, not run in the game)
- Owner: "2 yes" (class tags for the classless rounds); then "Big he set / 1 Add as needed / 2 it's fire only".
- 3.7-inch APDS now carries shell_big_apcr; 30 mm, 37 mm German and 2-pdr Littlejohn APCR carry shell_minimum (each
  had a class name nothing read).
- 21 cm Italian, 28 cm F-674 / F-674K and 60 cm heavy shells get the HE type tag fg; every HE shell of 183 mm and up
  (7.2-inch, 203 mm B-4 and M1, 21 cm German and Italian, 28 cm Br-5 both, 290 mm petard, 60 cm Karl both) carries
  shell_maximum, as the 150-170 mm HE: a direct hit on a vehicle does what a 15 cm HE hit does.
- AZh ampoule: fire only; it never pierces now and bursts into fire where it hits (no class).
- 120 mm Soviet incendiary bomb unchanged (incendiary type, its tag is incendiary_med).
- HE rockets carry damage classes like the HE shells (owner: "Rockets are added to the classrrs"): shell_maximum for
  the Type 4 20 cm, Type 3 30 cm, M-31, 28 cm and 21 cm Nebelwerfer, 15 cm Nebelwerfer and Panzerwerfer, Sturmtiger;
  shell_verybig for the Calliope 4.5-inch M8 and the M-13 Katyusha. Kept: RS-82, Land Mattress, RP-3 Tulip, 32 cm
  incendiary rocket.
- Details: BALANCE.md topic 0zs.

## Named error alerts in scripts (2026-11-29, loose tree only, not run in the game)
- Owner: "Also add to rules and for this to add error alerts to any scripts where something unexpected could
  happened. All named and described, be thorough."
- Standing rule: error alerts in every RobZ script, named and described; rule, mechanism, naming, tester use and the
  list in notes\robz-script-alerts.md (new). Mechanism: `{con "ROBZ-ALERT <name>: ..."}`, a game.log line, no flag name.
- Run-time alerts: robz_canister_ring_no_band (human.inc), robz_pierce_class_missing (penetration_safety.inc, logs the
  ERROR 2), robz_spallgate_no_volume (tank.inc spall gate). Static checks: 8 rounds without a penetration class found.
- Second pass, low-cost alerts (owner: "1 yes"): robz_canister_carrier_not_deleted, robz_canister_ring_with_source,
  robz_canister_ring_code_above_band, robz_ring_guard_sourced (8 guards), robz_pierce_class_both_big.
- Damage-check reports renamed (owner: "3 yes but give them more appropriate names") and logged: ERROR 1 -> "Damage
  Check: No Total Damage Tag" (robz_damage_check_no_total), ERROR 2 -> "Hit Check: Round Has No Damage Class",
  ERROR 3 -> "Damage Counter: No Row For This Total" (robz_damage_counter_no_row, 30 places in 12 files).
- Details: BALANCE.md topic 0zr.

## Spall limited to body, turret and engine hits (2026-11-29, loose tree only, not run in the game)
- Owner: "Spall should be limited to body, engine, and turret hits"; then "For the mantlet set / 1 yes" (a mantlet
  hit counts as a turret hit).
- Tank damage: spall and the crew kills of non-penetrating shell hits (including the HE seat kills) now happen only on
  hull (body), turret and engine hits; a hit on the gun mantlet counts as a turret hit. Tracks, wheels, gun, skirts
  and spaced plates no longer kill crew this way. Chances unchanged. One gate block in tank.inc (entity tag
  "spall_zone", no flag name).
- Owner: "The mantlet is not excluded it should be always considered the turret". The older turret spall rows now
  also run on every mantlet hit, not only on the 13 units whose mantlet is tagged turret. Chances unchanged.
- Details: BALANCE.md topic 0zq.

## Canister rounds (2026-11-29, loose tree only, not run in the game)
- Canister for the US 37 mm M3 / M5 / M6 and the Soviet 45 mm and 76 mm guns (design C): a real bullet plus one
  invisible carrier that fires timed chance rings sized to the real ball pattern, ending at 78 / 87 / 95 m.
- Taken from the HE count of each unit that carries it (totals kept); resupply rows; localization; range-scale group "canister".
- Targeting: kept against men in the open or in bushes, HE for men in cover, AP / HE for vehicles; never loaded by
  itself, bots never use it.
- Ring-energy guards in blast_safety, fortify, cannon, dummy and flora. Rings duck tank commanders and break windows
  on purpose (owner), no guard there.
- Details: BALANCE.md topic 0zp.

## Masses of shells, ammunition and weapons (2026-11-29, loose tree only, not run in the game)
- Owner: "Use the 100 kg Goliath load", "Fill correct shell masses"; then "3 handle ALL weapon and ammo masses to the
  best of your ability through the established pipe".
- Goliath blast from the spec curve for the 100 kg charge (63.5 / 28.6), soldier kill radius held at 31.1 m.
- Ammunition: 225 shell, mortar and rocket masses, then 213 items in a second pass, set to the complete round / one
  cartridge / the grenade as thrown; hand grenades get their own line instead of the pattern's 1 kg. Several heavy
  rounds now over 110 kg (no pickup by one man).
- Weapons: 173 items carry their real empty mass; mounted weapons left (no effect). 44 breed sets cross a stamina band.
- Tables: notes\robz-shell-masses.tsv, notes\robz-weapon-masses.tsv. Details: BALANCE.md topic 0zo.

## Duplicate rounds merged, AA speeds, short Soviet 76 mm and 3.7-inch rounds (2026-11-29, loose tree only, not run in the game)
- Owner: "Merge the rounds if they are the exact same gun and rounds"; then "it probably had its own rounds check
  goh"; "3.7-inch APCBC to solid and semi then".
- 5 duplicate round files folded into their twins (pz1 and one ground model repointed); towed 3-inch M5 fires the
  3-inch rounds; one real-based M93 HVAP row; Nimrod 36M speed 881; ammo strings of the BT-7A, T48 GMC and 155 mm GPF
  narrowed.
- AA speeds at the real AP muzzle velocity: Flak 38 (and quad) 800, Type 2 830, Scotti quad 830.
- KT-28 (BT-7A) and the 1943 regimental gun fire their own 76.2x167R rounds (new tag rusreg, HE and HEAT).
- QF 3.7-inch: the APCBC round (no source) replaced by the solid AP shot and a new SAP round; loads and resupply split.
- Details: BALANCE.md topic 0zn.

## Big-calibre no-filler class (2026-11-29, loose tree only, not run in the game)
- Owner: "Add the big caliber no filler and fit it in design".
- New class tag `shell_big_no_filler` (85-105 mm solid shot): pierce odds in the four tank files, safety counter step
  6, treated like shell_big by the size readers. The 25-pdr AP and the 3.7-inch AP shot carry it.
- Details: BALANCE.md topic 0zm.

## Rounds audit follow-up (2026-11-29, loose tree only, not run in the game)
- Owner: "Add a new little John armored car"; "yes and add a duplicate for 44 with slightly adjusted pricing"; "For
  the little John and other remember goh used its own scales".
- Littlejohn Daimler (mk2daimler_lj, 1944-45): APSV Mk II only (52), cost 210 / 250, gun on the RobZ scales (range
  tier 170, 1189 m/s, 124 / 103 / 86 / 71 / 59). Hero cards isu_122_hero and elite_is_2_hero 1945 only; new 1944
  copies isu_122_hero_44 (7.0 SP) and elite_is_2_hero_44 (19.0 SP) with BR-471.
- Italian 75 mm EP 70 mm on every 75 mm gun (75/34 was 72); 7.5 cm smoke for the KwK 37 / StuK 37 / K51 on six units;
  t34_3_fin_vet ammo strings fixed; 57mm_type2 in the range scale rules (exception).
- Details: BALANCE.md topic 0zl.

## Blast test range and notes (2026-11-29, no mod data changed, not run in the game)
- New sub-mod `robz blast test range`: one single-player mission on a flat map, lanes of targets and a gun line per tier.
- Notes: blast redesign spec (notes\robz-blast-redesign-spec.md, plan only, being revised); canister study (notes\robz-canister-study.md).
- Details: BALANCE.md topic 0zk.

## Captured equipment: one rare round (2026-11-29, loose tree only, not run in the game)
- Owner: "Limit all captured equipment to 50 percent chance of one rare round."
- Captured equipment (TACAM T-60, TACAM R-2, Finnish T-34-85 and its veteran) carries one rare round instead of
  five; the four rounds went to plain AP (totals kept). New shared macro `properties/robz/captured.inc`
  (`captured_rare`).
- The owner's 50 % chance is not possible in the engine; only the one-round limit is in.
- Details: BALANCE.md topic 0zj.

## Rounds audit, Axis side (2026-11-29, loose tree only, not run in the game)
- Owner: "Add the other shells. Gates of hell base is a great reference to what shells were available at what time.
  If there are differences then split the model by year."
- 20 mm HE for the Italian, Hungarian and Polish 20 mm guns; Italian EP hollow charge for the 47/32, 47/40, 75/18,
  75/32 and 75/34 (the 75/34 EP that the P40 already loaded now exists); BT-42 HEAT; I Gr 39 Hl/A on both Grille;
  Finnish 37 mm Bofors loses its APCR; nation tags on four gun fillings; 1941 PaK 36 card (pak36_41) without the
  Stielgranate 41.
- Details: BALANCE.md topic 0zi. Audit: notes\robz-rounds-audit-axis.md.

## Rounds audit, Allied side (2026-11-29, loose tree only, not run in the game)
- Owner: "Add the other shells. Gates of hell base is a great reference to what shells were available at what time.
  If there are differences then split the model by year." Then: "Do the 2lb he then"
- M61 on eight 75 mm units, M62 on two 76 mm units, 95 mm smoke on three CS tanks, 2-pdr APCBC + HE from 1943 (new
  mk2daimler_43, mk7_43; mk3_43 APCBC only), no M112 on the M114 howitzer, no HEAT on the 1942 ZiS-3.
- New units split by year: 1942 KV-1 / KV-1S, 1944 IS-2 / ISU-122 (BR-471) and 1941-42 M-30 without the later
  rounds. Totals kept.
- Details: BALANCE.md topic 0zh.

## Nebelwerfer 41 (28/32 cm) and Ha-To muzzle blast (2026-11-29, loose tree only, not run in the game)
- Owner: "Nebelwerfer 42 is actually the 28/32 so change it and its name and local as such." Ha-To: "Muzzle blast
  no smoke"; "Correct wrong shell masses".
- nebel42 weapon (unit nebelwerfer42) is now the 28/32 cm Nebelwerfer 41: speed 47.85, gravity 0.686887, range 230
  (was 105.6 / 3.34541 / 250); names "28/32 cm Nebelwerfer 41" on the unit, SS card and weapon; new info text; rocket
  rule exception removed. Identifiers stay.
- Ha-To: heavy-mortar muzzle blast (muzzle_maximum_nodust) instead of rocket launch smoke, death blast kept; 30 cm
  bomb mass 170 kg (was 60).
- Details: BALANCE.md topic 0zg.

## Blast values by filler (2026-11-29, loose tree only, not run in the game)
- Owner: answers to the blast proposals ("Change the Goliath to 47 and such.", "Adjust", "12 per item"), then "For
  sturmtiger and others adjust to fit cubic then".
- Filler fixes from robz-blast-proposals.md sections 2-6: 8 cm R-Sprgr, Tulip, 32 cm Flamm (burster only), Goliath
  47 / 18.6; tier fixes for 13 small-calibre files and 114 mm fin, 100 mm and 95 mm; value fixes 76 mm (US both 2.0,
  Soviet art 3.4), 50 mm, 47 mm Type 1, 75 mm Type 5, Stielgranate ring, 75 mm HEAT, 85 mm, 15 cm Gr 19, 120 mm
  F-843, BL 4.5, leFH 18, 122 / 120 mm HEAT; small mortars ordered by filler.
- Grenades OTO, Breda, Hungarian, Kasapanos 2 / 4 kg, No. 73, Type 3, Hafthohlladung; mod copies of base
  antitank.mine (40) and type3at.grenade (5.0); OF-843A ring now "add"; dead apcr layers removed; dated notes under
  the design tables; house comments corrected.
- Large blast blocks on the cube-root curve from the 28 cm block: Sturmtiger, 60 cm Karl light and heavy, M-31,
  Type 4 20 cm, 210 mm ita, 290 mm Petard, off-map 240 mm. The Type 4 20 cm rocket and the 210 mm ita were first set
  by the filler lines (13 and 24.7), then refitted to the cube root (27.5 and 27.2) the same day.
- Details: BALANCE.md topic 0zf.

## Ha-To: real muzzle velocity and range, heavy mortar (2026-11-29, loose tree only, not run in the game)
- Owner: "Also update the hato with the following real information to be converted - Muzzle Velocity. 189.3 m/s
  (621 ft/s) - Maximum Range. 3,000-3,145 meters. It was also a heavy mortar not a rocket"
- Type 4 Ha-To 30 cm mortar: speed 100 -> 62.469 (0.33 x 189.3 m/s), gravity 3.84275 -> 1.49959 (265 m at 45 deg).
  Range stays 265 m, now from the heavy-mortar line (226.5 + 12.33 per real km of 3145 m).
- Heavy mortar, not rocket: fire sound katyusha_burst -> mortar_heavy, no rocket smoke trail on the bomb, names
  "300mm Type 3 heavy mortar" and "300mm Type 3 mortar bomb", class line and card text say mortar.
- File and key names (t4_30cm, 30cm_rocket) are historical and kept. Mass, tags and the def prop are left (reasons in
  the balance file).
- Details: BALANCE.md topic 0ze.

## Calliope rocket and Ha-To filler (2026-11-29, loose tree only, not run in the game)
- Owner: "use the heavier rocket for the calliope. Ha-to is to be 50kg of filler."
- Calliope 4.5-in rocket: blast value 5.0 -> 5.9 (M8A3 with 2.31 kg of filler in place of the plain M8 with 1.95 kg).
- Type 4 Ha-To 30 cm: blast energies 35 -> 40 and 16 -> 18 (50 kg of filler, the mod's own figures for the
  28 cm rocket with 49.9 kg). Radii unchanged.
- Details: BALANCE.md topic 0zd. Audit that found both: notes\robz-filler-audit-other.md.

## Vehicle damage schemes filled in (2026-11-29, loose tree only, not run in the game)
- Owner: "Copy near identical units in robz. Check valour for axis minors missing structs. Generate the rest."
- Of 168 units with no damage picture under the unit card (or a broken one), 136 now have a working one:
  24 use the picture of the same vehicle in RobZ (registry line only), 16 Italian, Hungarian, Bulgarian
  and Finnish units use the Valour mod's picture (9 folders copied unchanged), 96 got a generated picture.
- Left as before: 29 props and spawners (ammo boxes, crates, kitchen, trailer, airdrops, off-map smoke,
  303_bren_tripod_aa with no unit file);
  besa_stan and zb53_stan (the generator drew no parts; they keep the mg42 tripod picture).
- type92_stan: the old 24-bit scheme.bmp (no part mask, it won over any .tga) is deleted and a generated
  picture with body and shield parts takes its place (owner's order, 2026-11-29).
- Some parts on 22 generated units still never light (listed in the note).
- Details, scores and lists: notes\robz-structure-scheme-fill.md.

## Weapon jam: gun only, legs free (2026-11-28, loose tree only, not run in the game)
- Owner: "Allow soldiers to do things but prevent them from firing that exact weapon until it's fixed resume from where they left off." Resume: "Both". Then: "per gun model, only still with jammed gun in hand".
- Weapon jam reworked (owner approved 2026-11-28): a jam no longer locks the soldier's legs or
  plays a looping animation. He can move, go prone, take cover, throw grenades and draw another
  gun; only the jammed gun model will not fire until it is cleared.
- Clearing takes the same time as before (4-15 s, mean about 8.6 s) but only counts while he
  stands still with the jammed gun in hand; moving, switching guns, a vehicle seat or a knock-out
  pause it, and it goes on from where it stopped.
- Fixed: an interrupted jam could leave a soldier with no gun and no legs for the rest of the
  match, and a stuck "fixed" tag could stop all later jams.
- Fixed: flamethrowers, grenades and bazookas kept the last gun's "jammable" tag and could jam.
- The jam is shown: "jammed" and a dry click at the moment it happens and when he draws the
  jammed gun; "jammed - keep still to clear" every 3 s while he holds it and cannot work;
  "clearing jam" when he starts or goes on; the clearing animation keeps going while he works
  (the script starts it again, so it can never hold him) and stops at once when he moves.
  Switch jam_loop_animation in the jam options: 1 = keeps going (default), 0 = one-shot.
  No marker above the head: none of the game's markers means a jam.
- New file set\interaction_entity\human_jam_models.inc (generated by
  notes\tools\jam-models-gen.js, 232 gun models); jam chances per shot are unchanged.
- Known limit: the jam stays with the soldier and the gun model, not the gun item.
- Known limit: the order is not given back; after clearing, click the target again.
- Anti-tank rifles (PTRD, PTRS, PzB 39) count as rifles and can jam, as before.
- Every value and file: BALANCE.md section 0zc. What to try in the game: notes/robz-test-bleed-bandage-jam.md.

## At least 5 bandages on every breed (2026-11-28, loose tree only, not run in the game)
- Owner: "All breeds should have at least 5 bandages".
- Bandages: every soldier carries at least 5 bandages (owner ruling 2026-11-28). 697 breeds changed in 696 files
  (resource\set\breed\mp\**, plus the shared include mp\ger\_body\jager_rifle.inc).
- 109 breeds that had none (tankmen and tank commanders, sappers and engineers, miners, flamers, officers,
  kamikaze, two AT riflemen, one squad leader) now carry `{item "bandage" 5}`, placed last in their kit.
- 588 breeds with 2, 3 or 4 bandages now carry 5. Breeds with 5 or more (492) are unchanged.
- No price or card cost changes (the price model prices bandages at 0). Soldiers are 0.3 to 1.5 kg heavier.
- Undo: robz realism mod 1.31.0.arsenal-undo\bandage5-20261128.
- Every value and file: BALANCE.md section 0zb. What to try in the game: notes/robz-test-bleed-bandage-jam.md.

## Bleeding: self-stop, shown at once; fire mode after crew shock (2026-11-28, loose tree only, not run in the game)
- Owner: "if soldier is still, has not fired, and is not hit then bleeding will stop."
- Bleeding shows at once: red "bleeding" report and the wound voice at the hit, not 5 s later.
- Bleeding takes 7 HP at the hit, so the Heal order is always offered for a bleeding man.
- Drain unchanged: 10 HP every 5 s. New bleed rolls on a man who already bleeds no longer
  delay the next tick.
- Any heal that starts stops the bleeding at once ("bleeding stopped - bandaged").
- Bleeding stops by itself when the man has been still (any stance), has not fired and has
  not been hit for 10 s (6 s until 2026-12-04; "bleeding stopped - kept still"). No bandage used, no health back.
  The 10 s is one number in human.inc, {on "bleed_quiet_reset"}.
- Death, boarding a vehicle and AI control end bleeding through one handler; no tag or timer
  is left behind. AI men and men in vehicles still do not bleed.
- Fix: after crew shock, cannons and SP guns came back in the "gun" fire mode whatever the
  player chose (tank/general_scripts_defines.inc tested a variable instead of the tag).
- Console lines for counting: robz_bleed start / bandaged / quiet / died.
- Undo: .arsenal-undo\bleedfix-20261128 and .arsenal-undo\gunmodefix-20261128.
- Every value and file: BALANCE.md section 0za. What to try in the game: notes/robz-test-bleed-bandage-jam.md.

## Small shovel: name, mass and model (2026-11-28, loose tree only, not run in the game)
- Owner: "replace the small_shovel entity with this model, localize it, set mass to 1kg."
- The small shovel now has a name in the inventory, "Small shovel", with a second tooltip line ("Infantry entrenching tool, 1 kg. Digs a shallow scrape to lie in."). Before, the game had no text for it and showed the raw key.
- It weighs 1 kg instead of 16 kg; each of the 844 breed files that carries it is 15 kg lighter. No price changed (the shovel is free).
- Model: the shovel is now a spade on its own, the model `inf_spade_rus` of GodnyMod (author Igetfer), in place of the vanilla shovel-and-sandbags kit. The item now points at the `small_shovel` entity and the entity at the item, so the model shows in the inventory, on the ground and in the hand. The eight files of the old kit copy were removed from the entity folder.
- Every value and file: BALANCE.md section 0z. Undo tag shovel-20261128.

## Gun elevation at the real limits of the gun on its mount (2026-11-28, loose tree only, not run in the game)
- Owner: "Yes, all four". Only elevation limits changed; ranges, speeds, gravity and traverse are as they were.
- M7 Priest (both entities): barrel -5/+50 -> -5/+35 (Mount M4); the aim bone `foresight1`, which added +-15 deg to the shot, fixed at 0. Shot -20/+65 -> -5/+35.
- Grille SdKfz 138/1: -3/+42 -> 0/+73. Grille Ausf. M (`tank_light/grille`, not one of the four, same vehicle and gun; owner: "Keep it"): -5/+60 -> 0/+73.
- 76 mm M1943: -8/+28 -> -8/+25. Skoda 75 mm M.15: -15/+25 -> -10/+50 (the first line had the wrong sign and was corrected the same day).
- Reach: the M7 howitzer mode no longer reaches 380 m without 8.7 deg of hull tilt (about 357 m on flat ground); M1943 about 203 of 265 m. The SdKfz 138/1 and the Skoda now reach their file range.
- Every value: BALANCE.md section 0y; sources: notes/robz-elevation-history.md. Undo tag elevhist-20261128.

## Every adaptive-aim weapon now on direct aim (2026-11-28, loose tree only, not run in the game)
- Owner: "make all of the adaptive aim howitzers direct"; infantry guns and the Type 4 30 cm mortar: "Yes they should be direct as well".
- 34 howitzer files: direct aim, `speed` 0.33 x the real muzzle velocity, `gravity` fitted so the range is reached at 45 deg (as the barrage group); seven sky box guns reach their range at 32.9 to 35.3 deg. Range unchanged.
- 6 infantry gun files: direct aim, speed 1 x real muzzle velocity kept, gravity fitted to 45 deg. Type 4 30 cm mortar: new group `mortar_direct`, range 265 and speed 100 kept.
- Rules: groups `howitzer` and `infantry_gun` on direct aim, new group `mortar_direct`, macros regenerated; the five howitzer presets now `{aimtype direct}`. Adaptive-aim files left: 0.
- Five units cannot elevate to the 43.71 deg the full range needs (worst: Skoda 75 mm, 250 -> about 192 m; 76 mm M43, 265 -> about 220 m), computed.
- Every value: BALANCE.md section 0x. Undo tag howdirect-20261128.

## Rocket artillery at one third of the real muzzle velocity (2026-11-28, loose tree only, not run in the game)
- Owner: "the rocket artillery feels really fast" and "Okay set them to 1/3 for the rocket artillery". Now in line with the barrage mode of the field guns (0.33 x real muzzle velocity).
- 19 rocket launcher files: `speed` 0.33 x the real muzzle velocity (47.85 to 117.15 m/s, was 145 to 355); `gravity` multiplied by 0.33 squared, so range, launch angle and the top of the arc stay and the flight takes about 3 times as long (Katyusha at 330 m: 1.18 -> 3.58 s, computed).
- Rules: group `rocket` `speed_scale` 1 -> 0.33; `scale_rocket` regenerated. AT launchers not changed.
- Every value: BALANCE.md section 0w. Undo tag rocketthird-20261128.

## Cannons hold a fixed traverse arc (2026-11-28, loose tree only, not run in the game)
- Rule (owner): no cannon turns in place on its own; each holds a fixed arc, set up like its related guns.
- 20 defs changed, traverse only: 21 cm Moerser 18 and 17 cm Kanone 18 (+-10 deg), 25-pdr and veteran (+-10 deg), Land Mattress (+-30 deg), Nebelwerfer 42 and sWG 41 (+-27 deg), Type 4 20 cm and elite (+-30 deg), Brixia 45 mm mortar (+-25 deg, every mode); carriage locked, own turret arc kept: Nebelwerfer 41 (2 defs), Raketenwerfer 43, Solothurn, 37 mm Bofors AT; carriage locked, mount keeps 360 deg or its model arc: 40 mm Bofors, 3.7 cm Flak 36, Breda 35, 2 cm Flak 38 on wheels, Type 98/2.
- Moerser, 17 cm and Land Mattress also got `{Rotate}` on the place `gun`, so the crew re-lays past the arc by itself as on the related guns.
- Still turning in place in single player and coop: 76 cannons whose lock is multiplayer only, as in the stock game. Owner decision 2026-11-28: the lock stays multiplayer only.
- Table in BALANCE.md (0v); survey and engine reading in notes/robz-cannon-traverse.md. Undo tag cannonarc-20261128.
- Second pass, same day (undo tag cannonarc2-20261128): owner "Make the model changes required. Light mortars can rotate 360." Seven models got a new vertical bone `traverse` above the carriage, so the carriage stays still in multiplayer and only the gun or launch frame turns: 21 cm Moerser 18 and 17 cm Kanone 18 (+-10 deg), 7.5 cm leIG 18 (+-12), Type 41 mountain gun (+-15), 76 mm M1909 (+-12, had no traverse before), Land Mattress (+-30), Nebelwerfer 42 (+-27), sWG 41 (+-27). Six animations re-based so their motion is unchanged; no mesh edited.
- Brixia 45 mm mortar: the +-25 deg lock of the first pass was taken out again (360 deg).
- Not changed: Skoda 75 mm Gebirgskanone (needs a mesh split) and Type 4 20 cm (needs two animations rebuilt); both keep their arc on the whole carriage. Open owner call: sWG 41, the real frame had no traverse.

## Hero cards: named after their titles, price lines above the squad heroes (2026-11-28, loose tree only, not run in the game)
- Rename: 161 of 171 hero cards are now `<title>_hero(<side>)`, e.g. `hero_tiger_ace(ger_ss)` -> `tiger_ace_hero(ger_ss)`, `hero1(usa)` -> `paradropped_m8_howitzer_hero(usa)`. The 31 Banzai cards share one title: `banzai_hero(jap)`, `banzai_2_hero(jap)` to `banzai_31_hero(jap)`. 10 cards named after an entity model are left.
- With the names: the text keys in `localization/desc/mod/hero` and `localization/info/mod/hero`, 591 picture files (moved, none copied), the Banzai pattern in `price_model.inc`, card names in comments. No value of a card changed. Undo tag heronames-20261128.
- Price lines: 84 `;{price {rule hero_squad} ...}` comment lines above the squad-based hero cards in the vehicles files (member sum from the breed prices; the cost stays in special points and is not compared). 19 lines carry a note on what is missing: breeds without a file, a breed without a price, vehicles outside the sum, member slots with count 0. Comments only. Undo tag heroprice-20261128.
- Full lists: notes/robz-hero-names.md.

## Buy card pictures: renamed cards find their picture again (2026-11-28, loose tree only, not run in the game by the tools)
- Fault: the cards renamed to `<name>(<side>)` (and `hero_...`) asked for a picture under the new name; the pictures were still under the old names, so 138 cards showed the stub picture. Seen by the owner in the SS hero menu.
- Fix: 582 picture files added to `interface/scene/unit_icon/` under the new card names for 147 cards (390 files copied inside the mod, 192 from the stock game). Old files kept. No card value changed.
- 9 of the 147 showed the stub before the rename too: a picture made for them sat under a name the card never used.
- 13 cards still have no picture; they had none before either. Full lists: notes/robz-card-pictures.md.
- Undo tag cardicons-20261128.

## 17 cm Kanone and 21 cm Moerser: barrel tube in line with the shot (2026-11-28, not run in the game)
- `entity/-vehicle/cannon/morser18/morser.mdl`: the `gun` bone held a yaw of 0.066 deg that its child bones undid, so the front tube pointed 0.87 m to the side of the shot line at 760 m. The bone is square now; the shot line and the volumes did not move. `recoil.anm` and `gun_r.anm` re-keyed to match. BALANCE.md section 0u.
- Undo tag gunline-20261128.

## Howitzer presets: the fixed upward tilt of every shot removed (2026-11-28, not run in the game)
- `set/stuff/gun/.presets`: `SpreadYadjust` 0.5 -> 0 in the five `range_*_howitzer` presets (38 weapons). The key tilted every shot up by 0.5 degrees on top of the aim solution, so shells landed long (17 cm Kanone: about 6 m at 760 m, about 10 m at 380 m). BALANCE.md section 0t.
- The random spread is unchanged.
- Undo tag spreadtilt-20261128.

## Rockets and launchers at their real muzzle velocity, three weapon fixes, PIAT arc (2026-11-28, not run in the game)
- Owner order: fix the three off weapons, drop the unused, give rockets their real muzzle velocity and adjust gravity to keep the scale, lower the PIAT arc by half the difference to the bazooka. Every value: BALANCE.md section 0r.
- 19 rocket launcher files: `speed` is the real muzzle velocity (145 to 355 m/s, was 100, 60 or 200); `gravity` multiplied by (new speed / old speed) squared, so range, launch angle and the top of the arc stay and only the flight time gets shorter. calliope and nebel were first put on the group gravity 3.
- 5 anti-tank launcher files the same way: bazooka 105 -> 81 (bazooka_m9 and doublebazooka follow), Panzerschreck 130 -> 110, Raketenwerfer 43 130 -> 140, Type 4 120 -> 160, Faustpatrone 30 -> 28.
- PIAT: new file `set/stuff/bazooka/piatrocket.weapon` (the mod had none, the stock file was used): gravity 2.5 -> 1.5246, launch angle at 75 m 9.29 -> 5.60 degrees.
- Zrinyi II gun `105mm_40_43m`: range 220 240 -> 190 190, speed 835 -> 448, damage values of the StuH 42 in place of those of the 10.5 cm K 18.
- Dropped: `nebel2.weapon`, `nebel3.weapon` (no unit fires them; undo tag unused-20261128).
- Rules: group `rocket` in `range_scale.rules.inc` now reads speed = real muzzle velocity, gravity = the arc of speed 100 with gravity 3 (`scale_rocket` takes the real range and the velocity). Tool: tools/rangescale, gravity mode `arc`.
- Undo tag rocketmv-20261128.

## Weapon scales by class, scale groups and scale macros (2026-11-28, not run in the game)
- Every weapon file (635, now 633) was put in a class and compared with real data: notes/robz-weapon-scales.md (13 groups, how each sets its range, speed and gravity, and every exception with its reason), data in notes/robz-weapon-scales-real.tsv.
- The groups are now a file in the mod that anyone can edit: `resource/properties/robz/range_scale.rules.inc` (no game exe reads it). Tool: tools/rangescale (`groups`, `calc`, `check`, `set`, `apply`, `doc`, `undo`), also as a card in the ARSENAL GUI and as MCP tools.
- New macros in `resource/properties/robz/range_scale.inc` (generated from the rules, included by the gun and reactive `.presets`): `("scale_barrage" real_m(13290) mps(680))` gives range, speed and the gravity that reaches the range at 45 degrees; `scale_howitzer`, `scale_infantry_gun`, `scale_mortar_heavy`, `scale_rocket` take the real max range.
- No weapon value changed, so BALANCE.md has no new entry. No weapon file calls the new macros yet. MACROS.md was made again.
- Two barrage files that no unit used were dropped from the mod (owner: drop the unused): `set/stuff/gun/90mm_m90_53_2` and `set/stuff/gun/155mm_long`. Undo tag unused-20261128.
- README.md (the Workshop page text) has a new block "Range scales": artillery 1/30 of the real max range at 45 degrees, tank and anti-tank guns about 1/8 of the real effective direct fire range, mortars about 1/10, rockets about 1/15, small arms and launchers by class.
- Four weapons are off their group rule and not changed yet (raketenwerfer43, 105mm_40_43m, calliope, nebel); proposed fixes are in notes/robz-weapon-scales.md.
- Undo tag rangescale-20261128 (the two `.presets` lines are marked `RANGESCALE`).
- Wording (owner, 2026-11-28): outside artillery a game range stands for the effective range against the weapon's typical target, not its maximum range. The group titles in `range_scale.rules.inc`, the Range scales block of README.md and notes/robz-weapon-scales.md say this now. No weapon value changed.
- Real data read from sources for 105mm_40_43m (448 m/s, 10.4 km; the file carries the values of the 10.5 cm K 18), calliope (M8 rocket, 3.7 to 4.2 km, 270 m/s) and nebel (28/32 cm rocket, 1.9 to 2.2 km, 145 m/s): notes/robz-weapon-scales.md, section State. The fixes are proposed there, not applied.

## Launch below 45 degrees for the units that hit the sky box (2026-11-28, not run in the game)
- Owner decision: "launch angle below 45 degrees only for sky box hitting units". The engine removes a shell above 204.8 m of world height, and gravity cannot lower an arc launched at 45 degrees (its top is a quarter of the range).
- Cause of the lost shells: near a 45 degree launch part of the spread rolls leave at 54 to 55 degrees and top out about 30% higher than the aimed arc. 20 howitzer places lost shells on the worst roll with the gun on ground up to 40 m (8 of them on ground at height 0).
- Howitzers: 18 weapon files in `set/stuff/gun` got a larger default aim range (`{range A R}`, max range unchanged), from the Long Tom (760 -> 1040) down to the 155 mm M114 (500 -> 565). The engine then fires the far shots at 32 to 40 degrees instead of 45. Per-ammo lines keep the old aim range for range marks, AI and damage falloff.
- Direct barrage guns: 128mm_pak44_2 gravity 8 -> 9.51 (max range at 31.13 degrees), 75mm_type90_2 gravity 10 -> 10.25 (max range at 43.39 degrees). This is the largest launch angle that keeps the worst roll under the ceiling.
- After the change the rescan finds no place that loses a shell. Five maps have ground above 40 m and are not covered.
- Every changed line is marked `SKYFIX`; revert list: notes/robz-skyfix-revert.md; values: BALANCE.md topic 0s; undo tag skyfix-20261128.

## Gravity of the direct barrage guns (2026-11-28, not run in the game)
- Owner ruling: a gun reaches its max range at 45 degrees, max ranges do not increase, only gravity is adjusted.
- 19 direct barrage weapons (`gun1_2`) got a fitted gravity, one marked line per file (`GRAVFIT`): for example ZiS-3 10 -> 11.66, Sherman 75 mm 6 -> 6.99, 88 mm Flak 12 -> 15.23, su122 8 -> 7.54. Range and launch speed are unchanged. Values: BALANCE.md topic 0g; revert list: notes/robz-gravfit-revert.md; undo tag gravfit-20261128.
- Two more guns would go over the shell ceiling at 45 degrees and were fitted below it (entry above).

## Gun aim chain audit and vehicle quirks (2026-11-28, audit only, not run in the game)
- Every weapon place on the vehicles, cannons, MG tripods and mortars (1196 places of 562 defs) was measured against the Panther G: aim bone, joints, tilt, limits, range. List: notes/robz-gunaxis.md, tables notes/robz-gunaxis.tsv, notes/robz-gunaxis-arty.tsv and notes/robz-vehicle-quirks.tsv.
- Owner rule (2026-11-28): max range is the scaled range at a 45 degree launch, reached by gun elevation plus tilt of the whole unit; short elevation limits are historical and by design. Against that rule: 41 places, mostly the `gun1_2` barrage guns, have a range of 71 to 92% of their 45 degree range (su122: 106%); 39 arc places and 15 flame throwers need tilt or cannot reach their range on level ground (by design for the guns).
- Shell ceiling: the engine removes a shell above 204.8 m of world height. The aimed arcs of the Long Tom (760 and 790 m) and the 17 cm Kanone (760 m) topped out 5 to 13 m under it on ground at height 0; with spread they went over it (entries above).
- Also found: all four gun patterns use an aiming tolerance of 0.1 degrees (the game uses 2); 63 places have a tilted aim chain the game does not have; 12 MG places name a foresight bone the model lacks; 15 places take their foresight from another weapon. The 17 cm Kanone shares its model with the 21 cm; three small things are out of line on it (a 0.066 degree yaw between barrel and shot line = 0.87 m at 760 m, a fixed 0.5 degree upward spread tilt on all howitzer presets, and a recoil animation that moves the cradle off the bore). They show only as drift at long range. Not fixed.
- Barrage guns against real data: range and muzzle velocity mostly are the real ones at a scale of 1/30; what is off for the direct barrage guns is gravity (range reached at 25 to 30 degrees, not 45). A few ranges and velocities differ. Per case: note, Finding 5, and notes/robz-barrage-real.tsv. Gravity was fitted (entry above); the ranges and velocities were not changed.
- Shots more than 2 degrees off the aim: causes are in the note, Finding 6.
- The gravity fit and the lower launch for the sky box units were applied (entries above). Other choices are in the note.

## Owner rulings of 2026-11-28: prices, veteran rifles, sequences, year folders (not committed, not run in the game)
- Price model: Panzerfaust add-on prices quartered; StG 44 family in carbines high; MG 42 in MG high; FG 42 in a new high auto rifle tier (owner confirmed); 7 new veteran rifles and the 1940-43 officers added. The model file is read by no game exe.
- Card rules in the model: scalings per card (ger2 elite Jaeger and elite Fallschirmjaeger 0.8, mechanized Gebirgsjaeger 0.9 with the Sd.Kfz. 250 add-on at the 251 price, Soviet partisans 0.88, sappers 1.2), buy sequences as percent of buy 1, one-man multipliers unchanged.
- New macros card_price / card_price_bare (units/_macros.inc): a card's pricing inputs inside (mod "price" ...), for the GUI and a later engine function. Three sample lines (elites_para, storm_mech_ost, smgsv4). No gameplay change intended; both exes must skip them [T].
- Veteran rifles: every bolt-action main weapon on a breed that starts at rank 2, 3 or 5, or has rifle skill 6 or higher, is the veteran rifle (17 + 48 breeds). 7 new veteran rifles. Each veteran rifle has one bolt class. svt40_s_vet made faster than its base.
- SS: the 7 breeds that had a free rank 1 (table ss, start 1) moved to the standard or elite table; higher start ranks kept.
- Infantry buy sequences: all 7 are now 5 buys of buy 1's squad, discount averaged over the 5. 9 new cards. The Type 89 discharger section is a stand-alone card. Texts and bot lists updated.
- 1940-43 officer cards cost 0 (were 200).
- soldiers.set: 21 duplicate price rows removed (first of each pair); prices unchanged.
- Year folders pilot: mp/ger/grenadier_stg_43 moved to mp/ger/43/; mp/ger/jager_rifle copied into mp/ger/42/ and mp/ger/43/ from a shared body. The full move is planned, not applied.
- Every value is in BALANCE.md, topic 0.

## Veteran and elite vehicles and cannons (2026-11-19)
- 16 veteran and elite tanks and cannons now follow the owner's rules: faster reload, start and turn, better gears, turret speeds.
- 13 gun files changed and 3 new vet / elite guns were added.
- Elite cannons have their own, harder-to-see vision terms and turn macros.

## Sniper rifles (2026-11-19)
- mosin_s bolt cycle 2.8 s -> 1.4 s.
- m1903a4_vet is now built on the real Springfield instead of a generic pattern (it had the Mosin model and no sound).

## Price model, small shovels and the 60 mm call-in (2026-11-19)
- A price model file and price comment lines were added for the price calculator. The game does not read the model file.
- Owner rules in the model: throwable CP a fifth of before, small shovel free, Panzerfaust charged by the chance of carrying it, Panzerfaust 100 in the high tier, fg42_sc an auto rifle, m3_carbine a special carbine. The 60 mm call-in keeps CP 5 (the earlier change to 2 is withdrawn).
- Every priced breed now carries exactly one small shovel: 800 breeds got one, and two Sturmgrenadier breeds that listed it twice now carry one. The shovel is free, so no price changed.
- One real price change: the 60 mm mortar call-in radioman (usa_devil_brigade_radio) now costs 20 MP instead of 75, as on the owner's sheet.
- Hero (SP) cards no longer get a computed MP comment line.

## Soldier breeds (2026-11-18 / 2026-11-19)
- All MP breeds (about 1200) were remapped to the owner's rules: skills, health and stamina by role and level, crew ladders, charge troops, leaders and assistants.
- 1159 breeds changed values. A second pass levelled squads, moved tank gun skill to crews, set stamina regeneration and split the Kaukopartio flamer.
- Kit bugs were fixed: wrong pistol ammo, wrong rifle on a Japanese MG assistant, odd ammo counts.
- Grenade items now use one naming form ("grenade X").

## Bug fixes in cards, vehicles and props (2026-11-17 / 2026-11-18)
- Squad cards: broken members removed, wrong breed names fixed, Japanese 1944-45 rifle squads use the Type 99 MG team.
- Price rows: two breeds that had no price got one; bogus rows removed.
- Vehicles: Fiat 35 trucks and crate8 supply boxes now resupply; wrong MG ammo and grenade names in some vehicle boxes fixed; Nimrod driver boarding fixed.
- 23 jungle and palm trees got their missing include back.
- Game presets: the super_persh unit limit now uses the right separator.
- SDK auto fixes changed the ricochet tables of ground, ice and water and the environment of three maps.

## Cleanup and file structure (2026-11-17 to 2026-11-19, no value change)
- Text files were reformatted and repeated blocks moved into shared macros (breeds, kits, guns, volumes, squad cards).
- Vet and elite guns now inherit from their base gun with `{from}`.
- Squad cards got unique names with the side in brackets; the bot scripts follow the new names.
- Each step was checked against a full macro expansion: no value changed.

## Localization (2026-11-16 to 2026-11-18)
- README added. Localization files split into smaller files and many texts fixed.
- Some card titles fixed, for example "Guards Bazooka team".

## Open
- Gravity fit and lower launch for the sky box units: not run in the game; to check, fire a ZiS-3 barrage at max range from a slope, and a Long Tom at max range from high ground while watching for lost shells. Open owner points for the guns: the few ranges and velocities off the real values, the three 17 cm fixes, ground height to design for (40 m used).
- Nothing of 2026-11-28 has been loaded in the game: starting the game from the tools was switched off. Open owner points: percent-list rule for sequences, 1940-43 officer cooldown and CP, type89_section cost, knee mortar first buy 40 against model 20, em3_vet priced below em3, split of shared card files per year.
- Nothing is verified in the game yet.
- Some effects are not determined (ricochet tables, map look, unit limit, two old prices, bolt tags). See BALANCE.md, "Not determined".
- One paratrooper breed (usa_elite_101st_para4) has a full kit, so its new shovel may be dropped in the game; this needs a test.
- The 60 mm call-in radioman still has CP 2 in the game, while the model says 5.
