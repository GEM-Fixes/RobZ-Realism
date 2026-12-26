{"marder2_toss tank"
	{on "_explosion"
		{if not "crush"
			{tags add "ammo_overload"}
		}
	}
}

{"marder2_look tank"
	{on spawn
		{if not tagged "m2_look"
			{tags add "m2_look"}
			{if rand 0.34
				{tags add "m2_net"}
				{bone cut "look_bush_body"}
				{bone cut "look_bush_turret"}
				{bone cut "look_bush_gun"}
				else rand 0.5
				{tags add "m2_bush"}
				{bone cut "look_net_body"}
				{bone cut "look_net_turret"}
				{bone cut "look_net_gun"}
				else
				{tags add "m2_plain"}
				{bone cut "look_net_body"}
				{bone cut "look_net_turret"}
				{bone cut "look_net_gun"}
				{bone cut "look_bush_body"}
				{bone cut "look_bush_turret"}
				{bone cut "look_bush_gun"}
			}
		}
	}
}

{"marder_2"
	{on spawn
		{link_sound "ls_gun_50to76_cal_75mm_pak40_s_mid" "weapon/shot/layered/cannons/50to76_cal_75mm_pak40_s/mid/"}
		{link_sound "ls_gun_50to76_cal_75mm_pak40_s_far" "weapon/shot/layered/cannons/50to76_cal_75mm_pak40_s/far/"}
	}
	{on fire "gun"
		{play_sound "ls_gun_50to76_cal_75mm_pak40_s_mid"}
		{play_sound "ls_gun_50to76_cal_75mm_pak40_s_far"}
	}
}

{"marder_2_ger2"
	{on spawn
		{link_sound "ls_gun_50to76_cal_75mm_pak40_s_mid" "weapon/shot/layered/cannons/50to76_cal_75mm_pak40_s/mid/"}
		{link_sound "ls_gun_50to76_cal_75mm_pak40_s_far" "weapon/shot/layered/cannons/50to76_cal_75mm_pak40_s/far/"}
	}
	{on fire "gun"
		{play_sound "ls_gun_50to76_cal_75mm_pak40_s_mid"}
		{play_sound "ls_gun_50to76_cal_75mm_pak40_s_far"}
	}
}

{"marder2_toss tank"
 {on bullet_hit inherit
  {if stuff "shell"
   {if component "trackleft"
    {if work "trackleft" {components "trackleft" break} {damage_report "trackleft" "component/track_broken"}}
   else component "trackright"
    {if work "trackright" {components "trackright" break} {damage_report "trackright" "component/track_broken"}}
   }
  }
 }
}
