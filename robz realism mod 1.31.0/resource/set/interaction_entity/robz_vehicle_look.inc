; robz_vehicle_look.inc - camouflage net, bushes or a plain vehicle, and the engine sounds of the Marder II
; 2026-12-26 owner: "Update the marder, m10, and skink to robz standards with tags, props, and conform to script". Included by the end of robz_load.inc. Was: marder_2.inc and m10wolverine_rus.inc in
;   the middle of entity.set. Gone with them: track damage by every shell and a turret thrown off by every explosion; both units follow the general rules now (tank.inc, robz_cookoff.inc).
;
; robz_look_cut: takes one part off the model.   ("robz_look_cut" args look_net_body)
;   Runs on every load of a save too, so a part that came back goes again.
(define "robz_look_cut"
	{if bone "%0" visible {bone cut "%0"}}
)
; robz_look_net_bush: one vehicle in three has the net, one the bushes, one neither. The tag keeps the choice in a save.
;   Tags: robz_look_net, robz_look_bush, robz_look_plain
(define "robz_look_net_bush"
	{on spawn
		{if tagged "robz_look_net"
			else tagged "robz_look_bush"
			else tagged "robz_look_plain"
			else rand 0.3333
			{tags add "robz_look_net"}
			else rand 0.5
			{tags add "robz_look_bush"}
			else
			{tags add "robz_look_plain"}
		}
		{if not tagged "robz_look_net"
			("robz_look_cut" args look_net_body)
			("robz_look_cut" args look_net_turret)
			("robz_look_cut" args look_net_gun)
		}
		{if not tagged "robz_look_bush"
			("robz_look_cut" args look_bush_body)
			("robz_look_cut" args look_bush_turret)
			("robz_look_cut" args look_bush_gun)
		}
	}
)
{"marder_2 tank"	; also marder_2_ger2, by its prop marder_2
	("wespe_sound")	; Panzer II chassis, as the Marder III. Was: the prop "wespe", which also played the far shots of the 105 mm howitzer
	("burn_by_engine" args 0.3)
	("robz_look_net_bush")
}
{"m10wolverine_rus tank"
	("robz_look_net_bush")
}
