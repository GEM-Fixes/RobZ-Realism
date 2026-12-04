;SDL
game_entity
{props "trench"}
{obstacleid "trench_wall"}	; 2026-12-04 owner: "140.2 also make sure everything has the correct obstacle id" - trench class like properties/trench.inc (men 22, cannon 100, tank 0, wheeled -1); before: no id, the shape was not in the pather
{collider "construction"}
{extender "land_patch"

	{TerrainType "road" "bridge"}
}
(include "/properties/robz/volumes.inc")

