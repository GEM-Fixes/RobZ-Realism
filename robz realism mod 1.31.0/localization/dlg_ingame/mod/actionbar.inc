; actionbar/* : keys this mod changed or added
; mod part
; changed from vanilla
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": button key of hedgehog_actual.set. Name was "Deploy a anti-vehicle hedgehog"; no action line before
{"hedgehog" "Anti-Vehicle Hedgehog"}
{"hedgehog"
{"action" "A soldier with a hedgehog kit squats down for about 20 seconds and sets up a small steel hedgehog at the clicked spot"}
{"usage" "After clicking the button, click the location to place an anti-vehicle hedgehog, or hold the right mouse button and drag to turn it (only stops light tanks and smaller)"}
}
; 2026-12-05 owner: "Do 1": the item tab is now the fortification tab
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": name was "Fortifications and items"; the base game block of this key (name "Use item" and a
;   usage line) is taken out of dlg_ingame/vanilla/actionbar.inc, so the key is defined once (it was defined twice)
{"browse_useitem" "Fortifications And Items"}
{"browse_useitem"
{"action" "Open the page with fortifications, healing, mines and other item actions"}
{"usage" "Click the button, then the action you want: heal, inject and mine first, then the fortifications (each needs its kit or shovel), then the other item actions"}
}
; new
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": launchers now differ by vehicle and year (robz_smoke_launchers.inc).
;   Was: name "Smoke launcher", action "Will launch a smoke grenade from the selected vehicle", no usage line
{"smoke_launcher" "Smoke Launcher"}
{"smoke_launcher"
{"action" "Fires one smoke charge from the launcher this vehicle really had in its year. Rear racks, bins and Soviet canisters drop the smoke just behind the hull (the canisters lay a trail while the tank moves); German cups, the German close defence weapon on the roof and British 4-inch dischargers throw it about 32 to 35 m; British and US 2-inch mortars about 57 m; Japanese candle mounts about 91 m. From 2 to 30 charges by type; only the roof weapon and the 2-inch mortars reload, in 3 to 4 seconds"}
{"usage" "Select one vehicle and click the button: it fires at once, there is no target click. The message over the vehicle shows the charge used, for example Smoke launched (2 of 6), and Smoke grenades empty when none is left"}
}
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": name was "Engine ON/OFF toggle"
{"enginetoggle" "Engine ON/OFF Toggle"}
{"enginetoggle"
{"action" "Toggle the engine on and off"}
}
; 2026-12-04 owner: "Adjust the auto scripts and add them in to infantry bar": hint texts for the squad smoke buttons
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": names of the 3 squad smoke buttons had small letters ("Squad smoke screen",
;   "Squad smoke screen from a point", "Squad smoke on own position")
{"throw_smoke_mass" "Squad Smoke Screen"}
{"throw_smoke_mass"
{"action" "Every selected soldier with a smoke grenade throws one towards the clicked point"}
}
{"throw_smoke_mass_from_point" "Squad Smoke Screen From A Point"}
{"throw_smoke_mass_from_point"
{"action" "Every selected soldier with a smoke grenade moves to the clicked point and throws one from there"}
}
{"throw_smoke_mass_on_self" "Squad Smoke On Own Position"}
{"throw_smoke_mass_on_self"
{"action" "Every selected soldier with a smoke grenade drops one at their feet"}
}
; 2026-12-05 owner: "Auto smoke is meant to auto deploy when hit or shot at.": hint for the auto smoke ON button
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": blasts count only from the 20 mm shell up (human.inc, energy 0.1); a fourth grenade goes off at once.
;   Was: name "Squad auto smoke ON"; action "...Hit by a bullet or caught in a blast, he drops a readied grenade at his
;   feet, at most one every 20 seconds"; usage without the sentence on the fourth grenade
{"auto_throw_smoke_mass" "Squad Auto Smoke ON"}
{"auto_throw_smoke_mass"
{"action" "Every selected soldier with a smoke grenade readies one, up to 3 each. Hit by a bullet, or caught in a blast at least as strong as a 20 mm shell, he drops a readied grenade at his feet half a second later, at most one every 20 seconds and not while inside a vehicle. Near misses do not set it off"}
{"usage" "Click the button, then any point on the ground: the men stay where they are. Each click readies one more grenade from the pouches; a man who already has 3 ready drops the new one at his feet at once. There is no OFF: a readied grenade stays ready until it is used"}
}
; 2026-12-05 owner: "Build the auto smoke out based on plan." (autosmoke2): hint for the vehicle auto smoke ON/OFF button
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": the button works on the press (NotifySelect, eInterfaceActionCustom.cpp:86-105), not on a
;   ground click. Was: name "Vehicle auto smoke ON/OFF"; usage "Select one vehicle, click the button, then any point on
;   the ground. The message over the vehicle says ON or OFF. With more than one vehicle selected the click does nothing.
;   Rifle and machine gun fire never sets it off"
; 2026-12-06 owner (launcherfix round 3): "Auto deploy smoke should be off by default": action text was "ON from the start."
{"auto_smoke_vehicle" "Vehicle Auto Smoke ON/OFF"}
{"auto_smoke_vehicle"
{"action" "Switches the automatic smoke launch of this vehicle on or off. OFF from the start for your own vehicles, the first click turns it ON (vehicles of the computer keep it ON). When ON, the vehicle fires its smoke launchers by itself about half a second after a hit that goes through, a shell hit big enough to hurt it, or a heavy blast; at most once every 20 seconds, while charges are left and the crew can work the launcher"}
{"usage" "Select one vehicle and click the button: it switches at once, there is no target click. The message over the vehicle says Auto smoke ON or Auto smoke OFF; a vehicle without launchers says so. With more than one vehicle selected the button does nothing. Rifle and machine gun fire never sets it off"}
}
{"call_84_smoke" "25LB Smoke Barrage"}
{"call_84_smoke"
{"action" "Click once in position to call off map battery of 8 25LB guns each firing 3 smoke shells each"}
}
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": button key of commander_hatch.set. Name was "Commander mode"
{"hatch" "Commander Mode"}
{"hatch"
{"action" "Switches the commander in or out of the hatch"}
{"usage" "Has three modes. up: commander is always up. down: commander is always down. active: commander goes down under fire, but is otherwise up"}
}
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": name was "Direct/Indirect fire mode"
{"gun_mode" "Direct/Indirect Fire Mode"}
{"gun_mode"
{"action" "Switch the main gun to direct or indirect firemode"}
{"usage" "After switching gun use the direct / indirect main gun in the secondary weapon slot."}
}
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": name was "Burst/full auto fire mode"
{"burst_mode" "Burst/Full Auto Fire Mode"}
{"burst_mode"
{"action" "Switch the main gun(autocannon) and MGs from full auto to burst mode"}
{"usage" "For full auto/burst mode: Forces the gun to use bursts or allow full auto when firing"}
}
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": fortification names with a capital on every word (were "Big foxhole", "Deep foxhole",
;   "Shallow foxhole", "Long trench"). trench_deep is the button key of hedgehog.set, trench_long of barbwire.set
{"trench_bighole" "Big Foxhole"}
{"trench_bighole"
{"action" "Build a foxhole big enough to fit several soldiers (to place: hold right mouse button and drag in the direction you want it to face)"}
}
{"trench_deep" "Deep Foxhole"}
{"trench_deep"
{"action" "Build a deep foxhole for one soldier to sit in (to place: hold right mouse button and drag in the direction you want it to face)"}
}
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": trench_low and scrape had the same name and text. Both lay the same shallow cover at each
;   man (human.inc install_cover); trench_low needs the sandbag kit (Shovel and bags), scrape the small shovel.
;   Was for both: name "Shallow foxhole", action "Build a shallow foxhole for one soldier to lie in (to place: select
;   soldiers and click anywhere and they will build to individual place and orientation.)"
{"trench_low" "Shallow Foxhole"}
{"trench_low"
{"action" "Every selected soldier with Shovel and bags drops flat and builds a shallow foxhole to lie in at his own spot, without standing up (to place: select soldiers and click anywhere and they will build to individual place and orientation.)"}
}
{"scrape" "Shovel Scrape"}
{"scrape"
{"action" "Every selected soldier with a small shovel drops flat and scrapes a shallow cover to lie in at his own spot, without standing up. The same cover as the Shallow Foxhole button, dug with the small entrenching tool instead of the sandbag kit (to place: select soldiers and click anywhere and they will dig at their own place and facing.)"}
}
{"trench_long" "Long Trench"}
{"trench_long"
{"action" "Build a long trench for several soldiers (to place: hold right mouse button and drag in the direction you want it to face)"}
}
{"tunnel" "Tunnel"}
{"tunnel"
{"action" "Build a tunnel 300m in length to appear behind the enemy. One directional, enter one side building point and go to the other, then exit. (to place: hold right mouse button and drag in the OPPOSITE direction you want it to face)"}
}
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": trees now follow the ground and have the sniper seat and ladder (dummy.inc tree_attach_line).
;   Was: name "Camouflaged Trees", action "Build a line of 5 trees with camoflauged positions up high. (to place: hold
;   right mouse button and drag in the direction you want it to face)"
{"tree_line" "Camouflaged Tree Line"}
{"tree_line"
{"action" "Plants a line of 5 trees, each with a sniper seat up high and a ladder to it; uses one Camouflaged Platform and takes about 45 seconds. The kind of tree follows the ground under the line: firs and pines on grass, ground, snow and rock, palms on sand, poplars on roads; other ground gives the plain tree (to place: hold right mouse button and drag in the direction you want it to face)"}
}
; 2026-12-05 owner: "Are all the actions have proper descriptions now?": name was "Deploy a anti-tank hedgehog"; no action line before
{"hedgehog_big" "Anti-Tank Hedgehog"}
{"hedgehog_big"
{"action" "A soldier with a hedgehog kit squats down for about 60 seconds and sets up a large steel hedgehog at the clicked spot; the kit is used up"}
{"usage" "After clicking the button, click the location to place an anti-tank hedgehog. (hold shift and left click to deploy in a queue)"}
}
