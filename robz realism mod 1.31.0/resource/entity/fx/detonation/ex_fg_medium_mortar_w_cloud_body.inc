; mushroom cloud of ex_fg_medium_mortar_w: %0 compass direction it leans to, %1 tilt in degrees
(define "ex_fg_medium_mortar_w_cloud"
	{#+ particleview "cloud stem"
		{generator
			{totalparticles 23}
			{particlesinblock 23}
			{emissionarea
				{radius 12.32 12.32}
				{alpha0 0 3}
				{alpha1 7 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 3.584 3.416}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.9099}
			{gravity
				{value -0.0074}
			}
		}
		{visualizer
			{stage
				{sprite "$/_bmp/smoke/smokeend_lightloop_slow"
					{timer
						{mode play }
						{duration -1}
					}
					{preturn 0 180}
					{scale 0.4
						{npower
							{min 0.532 0.084}
							{max 1.204 0.14}
							{pow 0.5}
						}
					}
					{visibility 1
						{npower
							{min 1}
							{max 0}
							{pow 2}
						}
					}
					{highlight 0xfff5faff}
				}
			}
		}
	}
	{#+ particleview "cloud rim"
		{generator
			{totalparticles 15}
			{particlesinblock 15}
			{emissionarea
				{radius 5.6 5.6}
				{alpha0 17 3}
				{alpha1 24 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 6.384 0.504}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.9099}
			{gravity
				{value -0.0074}
			}
		}
		{visualizer
			{stage
				{sprite "$/_bmp/smoke/smokeend_lightloop_slow"
					{timer
						{mode play }
						{duration -1}
					}
					{preturn 0 180}
					{scale 0.4
						{npower
							{min 0.364 0.056}
							{max 1.12 0.14}
							{pow 0.5}
						}
					}
					{visibility 1
						{npower
							{min 1}
							{max 0}
							{pow 2}
						}
					}
					{highlight 0xfff5faff}
				}
			}
		}
	}
	{#+ particleview "cloud cap"
		{generator
			{totalparticles 18}
			{particlesinblock 18}
			{emissionarea
				{radius 5.6 5.6}
				{alpha0 0 4}
				{alpha1 16 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 7.392 0.896}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.9099}
			{gravity
				{value -0.0074}
			}
		}
		{visualizer
			{stage
				{sprite "$/_bmp/smoke/smokeend_lightloop_slow"
					{timer
						{mode play }
						{duration -1}
					}
					{preturn 0 180}
					{scale 0.4
						{npower
							{min 0.448 0.084}
							{max 1.4 0.168}
							{pow 0.5}
						}
					}
					{visibility 1
						{npower
							{min 1}
							{max 0}
							{pow 2}
						}
					}
					{highlight 0xfff5faff}
				}
			}
		}
	}
)
