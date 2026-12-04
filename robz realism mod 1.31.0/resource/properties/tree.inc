game_entity
(include "seasons.inc")
{volume "bole"
	{able {touch 0} {visible 0}}
	{thickness 10}	; 2026-12-03 owner 100.3 "yes": was 3; Gates of Hell properties/tree.inc bole 10 [G]
}
{volume "crown"
	{able
		{contact 0} {contact_ground 0}
		{bullet 0} {obstacle 0}
		{overlap 1}
		{touch 0}
	}
	{density 0.007}
}
{simulatorId "pillar"}
{collider 	"tree"}
{obstacleID "tree"}
{mass 200}
{props "tree" "slow_on_crush"}
;	{NoCastShadows}
;	{NoGetShadows}
{volume defaultmaterial "wood"}
{lodclass "decor_medium"}
