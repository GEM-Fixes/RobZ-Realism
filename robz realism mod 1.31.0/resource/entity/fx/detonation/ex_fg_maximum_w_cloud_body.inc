; mushroom cloud of ex_fg_maximum_w: %0 compass direction it leans to, %1 tilt in degrees
(define "ex_fg_maximum_w_cloud"
	{#+ particleview "cloud stem"
		{generator
			{totalparticles 55}
			{particlesinblock 55}
			{emissionarea
				{radius 29.7 29.7}
				{alpha0 0 3}
				{alpha1 7 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 8.64 8.235}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.97}
			{gravity
				{value -0.0162}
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
					{scale 1.35
						{npower
							{min 2.565 0.405}
							{max 5.805 0.675}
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
			{totalparticles 36}
			{particlesinblock 36}
			{emissionarea
				{radius 18.9 18.9}
				{alpha0 17 3}
				{alpha1 24 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 15.39 1.215}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.97}
			{gravity
				{value -0.0162}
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
					{scale 1.35
						{npower
							{min 1.755 0.27}
							{max 5.4 0.675}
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
			{totalparticles 43}
			{particlesinblock 43}
			{emissionarea
				{radius 18.9 18.9}
				{alpha0 0 4}
				{alpha1 16 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 17.82 2.16}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.97}
			{gravity
				{value -0.0162}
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
					{scale 1.35
						{npower
							{min 2.16 0.405}
							{max 6.75 0.81}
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
