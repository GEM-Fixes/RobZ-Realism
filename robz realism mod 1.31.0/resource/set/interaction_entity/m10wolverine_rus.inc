{"m10_rus_look tank"
	{on spawn
		{if not tagged "m10r_look"
			{tags add "m10r_look"}
			{if rand 0.3333
				{tags add "m10r_net"}
				{bone cut "look_bush_body"}
				{bone cut "look_bush_turret"}
				{bone cut "look_bush_gun"}
				else rand 0.5
				{tags add "m10r_bush"}
				{bone cut "look_net_body"}
				{bone cut "look_net_turret"}
				{bone cut "look_net_gun"}
				else
				{tags add "m10r_plain"}
				{bone cut "look_net_body"}
				{bone cut "look_net_turret"}
				{bone cut "look_net_gun"}
				{bone cut "look_bush_body"}
				{bone cut "look_bush_turret"}
				{bone cut "look_bush_gun"}
			}
			{if tex_mod "1"
				else tex_mod "d"
				else rand 0.3333
				{delay 0.1
					{tex_mod "2b"}
				}
				else rand 0.5
				{delay 0.1
					{tex_mod "2a"}
				}
			}
		}
	}
}

{"m10_rus_damage tank"
 {on "tear_turret_low" overload
  {if able "exploded"
   {if tagged "nx_ok" {call "tear_turret_high"} else {inherited}}
  else {inherited}}
 }
 {on "cut_parts" inherit
  {if able "exploded"
   {if tagged "nx_ok" {if not "turret_teared" {call "tear_turret_high"}}}
  }
 }
 {on "robz_ck_start" inherit
  {if tagged "nx_out"
   {if explosive_amount 25.5
    {delay 7.25
     {if able "exploded"
      {if not "turret_teared" {call "tear_turret_high"}}
     }
    }
   }
  }
 }
}

{"m10_rus_damage tank"
 {on bullet_hit inherit
  {if stuff "shell"
   {if volume "trackleft"
    {if work "trackleft" {components "trackleft" break} {damage_report "trackleft" "component/track_broken"}}
   else volume "trackright"
    {if work "trackright" {components "trackright" break} {damage_report "trackright" "component/track_broken"}}
   }
  }
 }
}
