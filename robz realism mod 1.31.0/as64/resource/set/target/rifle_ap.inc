; as64-keys copy: read by AS64+ (Enhanced) instead of resource/set/target/rifle_ap.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
; Rifle-calibre armour-piercing rounds (7.62, 7.92, .30-06, .303, 8x59: every round with the words "bullet" and "ap") against armoured cars and
; light tanks. Included by ammo.set in both classes. 2026-12-24 owner: "Fix all of these", on the finding that vehicle machine guns never fired them at armour.
; They go through 13 to 14 mm near and 8 mm at 130 m, so they are of use at short range and against the sides only. AS64+ (feature carriedRounds)
; lets a rule that names a part hold only while the bullet hurts that part. The game, Classic and older AS64 cannot tell: they would fire at any
; range, waste the belt and give the vehicle away. So the rows stand in the as64 copy of this file alone, and there is no row without a part.
		; as64-keys 1 begin: 2026-12-24 AS64+ only, not in the root file
		(mod "as64_enhanced"
		{"bullet ap" 					{volume "engine"}}
		{"bullet ap" 					{volume "body"}}
		)
		; as64-keys 1 end
