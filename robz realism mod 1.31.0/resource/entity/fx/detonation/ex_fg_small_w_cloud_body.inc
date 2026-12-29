; mushroom cloud of ex_fg_small_w: %0 compass direction it leans to, %1 tilt in degrees
(define "ex_fg_small_w_cloud"
	{#+ particleview "cloud stem"
		{generator
			{totalparticles 23}
			{particlesinblock 23}
			{emissionarea
				{radius 22.88 22.88}
				{alpha0 0 3}
				{alpha1 7 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 6.9888 6.6612}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.9099}
			{gravity
				{value -0.0144}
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
					{scale 0.52
						{npower
							{min 1.0374 0.1638}
							{max 2.3478 0.273}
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
				{radius 7.28 7.28}
				{alpha0 22.95 4.05}
				{alpha1 32.4 4.05}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 12.4488 0.9828}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.9099}
			{gravity
				{value -0.0144}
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
					{scale 0.52
						{npower
							{min 0.7098 0.1092}
							{max 2.184 0.273}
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
				{radius 7.28 7.28}
				{alpha0 0 5.4}
				{alpha1 21.6 4.05}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 14.4144 1.7472}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.9099}
			{gravity
				{value -0.0144}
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
					{scale 0.52
						{npower
							{min 0.8736 0.1638}
							{max 2.73 0.3276}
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
