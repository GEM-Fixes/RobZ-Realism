(include "moto.inc" maxspeed(56.67) gears(0.331 0.551 0.771 1) reargears(0.047) maxslope(40) starttime(6.2) stoptime(30))	; 2026-12-04 speed23 hand edit (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 56.67 km/h = 2/3 x real 85 km/h [H1] passed to moto.inc; was maxspeed(85) (set 2026-12-04, real figure) | 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of motorcycle 4F, no reverse BMW R12, M-72, Guzzi Alce (moto_4sp), 4 forward [E]: real 28.1 46.8 65.5 85 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real). Reverse: no reverse gear on the real bike [H]; the engine always has one (eChassisVehicle.cpp:1349-1356, default = full speed), so a walking pace of about 4 km/h real [E], the rider pushing back. Slope: steepest slope 40 deg [H1] (83.9 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113). StartTime 6.2 s: power to weight 94.7 hp/t (18 hp [H1], 0.19 t [H1]): pull in top gear = 0.85 x P / (m x 0.89 x V real 85 km/h, middle of the top gear) = 2.87 m/s2, less rolling 0.035 x g [E]; StartTime = game top / (pull - rolling). StopTime 30 s: rolling resistance 0.035 x g [E] = 0.34 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it, capped at 30 s [E]: it is also the coasting slow-down, so the low gears pull a little more than real
{extender "inventory"
	{Box
		{item "mg42" filled {user "mgun"}}
		{item  "ammo mg_mauser drum" 500 }
	}
}
{texmod "ger"}
