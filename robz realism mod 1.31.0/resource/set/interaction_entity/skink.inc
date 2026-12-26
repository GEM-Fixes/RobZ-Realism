{"skink_damage tank"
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
   {if explosive_amount 48.95
    {delay 7.25
     {if able "exploded"
      {if not "turret_teared" {call "tear_turret_high"}}
     }
    }
   }
  }
 }
}

{"skink_damage tank"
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
