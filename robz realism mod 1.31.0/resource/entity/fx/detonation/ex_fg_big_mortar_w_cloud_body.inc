; mushroom cloud of ex_fg_big_mortar_w: %0 compass direction it leans to, %1 tilt in degrees
(define "ex_fg_big_mortar_w_cloud"
	{#+ particleview "cloud stem"
		{generator
			{totalparticles 34}
			{particlesinblock 34}
			{emissionarea
				{radius 14.3 14.3}
				{alpha0 0 3}
				{alpha1 7 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 4.16 3.965}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.97}
			{gravity
				{value -0.0078}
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
					{scale 0.65
						{npower
							{min 1.235 0.195}
							{max 2.795 0.325}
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
			{totalparticles 22}
			{particlesinblock 22}
			{emissionarea
				{radius 9.1 9.1}
				{alpha0 17 3}
				{alpha1 24 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 7.41 0.585}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.97}
			{gravity
				{value -0.0078}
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
					{scale 0.65
						{npower
							{min 0.845 0.13}
							{max 2.6 0.325}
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
			{totalparticles 27}
			{particlesinblock 27}
			{emissionarea
				{radius 9.1 9.1}
				{alpha0 0 4}
				{alpha1 16 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 8.58 1.04}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.97}
			{gravity
				{value -0.0078}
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
					{scale 0.65
						{npower
							{min 1.04 0.195}
							{max 3.25 0.39}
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
