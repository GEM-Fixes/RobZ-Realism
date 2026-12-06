{extension "/properties/piece.ext"}
{simulation {able 0}}
{constrain none}
{props "smoke"}
{obstacleID "nothing"}
{collider "smokezone"}
{volume "body"
	{sphere 106.8318}
	;{able }  ;{contact 1}{able clear}{density 0}{visible 1}
	{bone "basis"}
{material "dummy"}	; 2026-12-05 owner: "add some transparent material": was commented out. dummy is an empty material, the same values as the engine default, so shots and sight pass as before (collider smokezone and able unchanged)
}
{body
	{proper body}
	{permit body}
}
