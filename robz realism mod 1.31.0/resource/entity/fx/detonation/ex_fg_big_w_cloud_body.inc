; mushroom cloud of ex_fg_big_w: %0 compass direction it leans to, %1 tilt in degrees
(define "ex_fg_big_w_cloud"
	{#+ particleview "cloud stem"
		{generator
			{totalparticles 46}
			{particlesinblock 46}
			{emissionarea
				{radius 22 22}
				{alpha0 0 3}
				{alpha1 7 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 6.4 6.1}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.97}
			{gravity
				{value -0.012}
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
					{scale 1
						{npower
							{min 1.9 0.3}
							{max 4.3 0.5}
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
			{totalparticles 30}
			{particlesinblock 30}
			{emissionarea
				{radius 14 14}
				{alpha0 17 3}
				{alpha1 24 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 11.4 0.9}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.97}
			{gravity
				{value -0.012}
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
					{scale 1
						{npower
							{min 1.3 0.2}
							{max 4 0.5}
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
			{totalparticles 36}
			{particlesinblock 36}
			{emissionarea
				{radius 14 14}
				{alpha0 0 4}
				{alpha1 16 3}
				{distributionlaw disk}
				{psi %0 5}
				{theta %1}
			}
			{particleinit
				{speed 13.2 1.6}
				{lifetime 6.5 1}
			}
			{timetolive 0.1}
			{axisz}
		}
		{mover
			{damping 0.97}
			{gravity
				{value -0.012}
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
					{scale 1
						{npower
							{min 1.6 0.3}
							{max 5 0.6}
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
