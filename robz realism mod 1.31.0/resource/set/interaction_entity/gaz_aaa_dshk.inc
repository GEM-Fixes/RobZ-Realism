{"gaz_aaa_dshk car"
 {on bullet_hit inherit
  {if stuff "shell"
   {if component "wheelleft1" {if work "wheelleft1" {components "wheelleft1" break}}}
   {if component "wheelleft2" {if work "wheelleft2" {components "wheelleft2" break}}}
   {if component "wheelright1" {if work "wheelright1" {components "wheelright1" break}}}
   {if component "wheelright2" {if work "wheelright2" {components "wheelright2" break}}}
  }
 }
}
