{sound "detonation/wob_he_s2"}
{#+ spriteview shock1
	{sprite "$/flash/supershock"
		{visibility 1
			{npower
				{min 0.2}
				{max 0}
				{pow 2}
			}
		}
		{scale 6.77
			{npower
				{min 0.2}
				{max 1}
				{pow 0.8}
			}
		}
		{timer
			{mode play }
			{duration 0.1}
		}
		{preturn 90 90}
		{highlight 0xff696969}
	}
	{## layer grounddynamic}
	{offset 0 0 10}
	{autovisible}
	{notifyowner}
}
{##+ spriteview flash1
	{sprite "$/flash/flash_g03"
		{timer
			{mode }
			{duration 0.1}
		}
		{preturn 90 90}
		{scale 2
			{linear
				{min 0.8}
				{max 1.2}
			}
		}
		{light 1
			{linear
				{min 0.6}
				{max 0}
			}
		}
	}
	{halo}
	{notifyowner}
	{autovisible}
}
{##+ spriteview halo1
	{#+ sprite "$/flash/flash_g03"
		{timer
			{mode }
			{duration 0.1}
		}
		{## scale 1}
		{light 1
			{linear
				{min 0.1}
				{max 0}
			}
		}
		{scalex 4.8}
		{scaley 2.4}
	}
	{halo}
	{notifyowner}
	{autovisible}
}
{##+ particleview sparkles1
	{generator
		{totalparticles 30}
		{particlesinblock 30}
		{emissionarea
			{radius 5 5}
			{alpha0 10}
			{alpha1 0}
			{psi 0}
			{theta -40}
		}
		{particleinit
			{speed 6 1}
			{lifetime 0.4 0.1}
		}
		{axisz}
		{timetolive 0.1}
	}
	{mover
		{gravity
			{value 0.05}
		}
		{damping 0.96}
		{## collisions
			{terrain}
			{restitution 0.5}
		}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/particle/metal_drops1"
				{timer
					{mode play }
					{duration -1}
				}
				{scalex 1
					{linear
						{min 1}
						{max 0.1}
					}
				}
				{scaley 0.055 0.005}
				{## highlight 0xfffe9939}
				{light 1
					{linear
						{min 1}
						{max 0}
					}
				}
			}
		}
	}
	{notifyowner}
}
{##+ particleview sparkles1
	{generator
		{totalparticles 30}
		{particlesinblock 30}
		{emissionarea
			{radius 5 5}
			{alpha0 10}
			{alpha1 0}
			{psi 120}
			{theta -60}
		}
		{particleinit
			{speed 7 3}
			{lifetime 0.4 0.1}
		}
		{axisz}
		{timetolive 0.1}
	}
	{mover
		{gravity
			{value 0.05}
		}
		{damping 0.96}
		{## collisions
			{terrain}
			{restitution 0.5}
		}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/particle/metal_drops1"
				{timer
					{mode play }
					{duration -1}
				}
				{scalex 1
					{linear
						{min 1}
						{max 0.1}
					}
				}
				{scaley 0.055 0.005}
				{## highlight 0xfffe9939}
				{light 1
					{linear
						{min 1}
						{max 0}
					}
				}
			}
		}
	}
	{notifyowner}
}
{##+ particleview fuzzy_small
	{generator
		{emissionarea
			{radius -10}
			{alpha0 0}
			{alpha1 25 15}
		}
		{particleinit
			{speed 2.5 0.5}
			{lifetime 1.075 0.175}
		}
		{timetolive 0.01}
		{totalparticles 15}
		{particlesinblock 15}
		{axisz}
	}
	{mover
		{damping 0.97}
		{## gravity
			{value 0.1}
		}
		{nodependonwind}
	}
	{visualizer
		{stage
			{flags trace }
			{#+ sprite "$/explosion/bum"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 1}
						{max 0}
						{pow 5}
					}
				}
				{##+ scale 1
					{npower
						{min 1 0.2}
						{max 1.85 0.35}
						{pow 0.5}
					}
				}
				{preturn 90}
				{highlight 0xfff7e5d0}
				{scalex 0.75
					{linear
						{min 0.1}
						{max 0.55 0.05}
					}
				}
				{scaley 0.75
					{linear
						{min 0.2}
						{max 0.35 0.05}
					}
				}
			}
			{sprite "$/explosion/bum"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 1}
						{max 0}
						{pow 5}
					}
				}
				{##+ scale 1
					{npower
						{min 1 0.2}
						{max 1.85 0.35}
						{pow 0.5}
					}
				}
				{preturn 90}
				{highlight 0xfff7e5d0}
				{scalex 0.75
					{linear
						{min 0.1}
						{max 0.4 0.05}
					}
				}
				{scaley 0.75
					{linear
						{min 0.2}
						{max 0.35 0.05}
					}
				}
			}
		}
	}
	{notifyowner}
	{offset 0 0 0}
}
{##+ particleview fuzzy_centre
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 0}
		}
		{particleinit
			{speed 1}
			{lifetime 1.4}
		}
		{timetolive 0.01}
		{totalparticles 1}
		{particlesinblock 1}
		{axisz}
	}
	{mover
		{damping 0.92}
		{## gravity
			{value 0.1}
		}
		{nodependonwind}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/explosion/bum2"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 1}
						{max 0}
						{pow 5}
					}
					{## linear
						{min 1}
						{max 0}
					}
				}
				{##+ scale 1
					{npower
						{min 1 0.2}
						{max 1.85 0.35}
						{pow 0.5}
					}
				}
				{preturn 90}
				{highlight 0xffffe5d0}
				{scalex 2
					{npower
						{min 0.05 -0.05}
						{max 0.5}
						{pow 0.4}
					}
				}
				{scaley 2
					{npower
						{min 0.2}
						{max 0.6}
						{pow 0.5}
					}
				}
			}
		}
	}
	{notifyowner}
}
{##+ particleview fuzzy_centre2
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 0 5}
		}
		{particleinit
			{speed 0.1}
			{lifetime 1.25}
		}
		{timetolive 0.01}
		{totalparticles 1}
		{particlesinblock 1}
		{axisz}
	}
	{mover
		{damping 0.92}
		{## gravity
			{value 0.1}
		}
		{nodependonwind}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/explosion/bum2"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 1}
						{max 0}
						{pow 10}
					}
					{## linear
						{min 1}
						{max 0}
					}
				}
				{##+ scale 1
					{npower
						{min 1 0.2}
						{max 1.85 0.35}
						{pow 0.5}
					}
				}
				{preturn 90}
				{highlight 0xfff7e5d0}
				{scalex 2
					{npower
						{min 0.05}
						{max 0.45}
						{pow 0.4}
					}
				}
				{scaley 2
					{npower
						{min 0.1}
						{max 0.65}
						{pow 0.5}
					}
				}
			}
			{##+ sprite "$/explosion/ground_exp3"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 1}
						{max 0}
						{pow 3}
					}
				}
				{preturn -90}
				{highlight 0xff595959}
				{scalex 1
					{npower
						{min 0.1}
						{max 1.4 0.4}
						{pow 0.5}
					}
				}
				{scaley 1
					{linear
						{min 0.5}
						{max 1.5}
					}
				}
			}
			{##+ sprite "$/explosion/bum_one_var"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{## npower
						{min 1}
						{max 0}
						{pow 3}
					}
					{linear
						{min 1}
						{max 0}
					}
				}
				{scale 1
					{npower
						{min 0.9 0.2}
						{max 1.15 0.15}
						{pow 0.5}
					}
				}
				{preturn -90 -20}
				{highlight 0xff808080}
			}
		}
	}
	{notifyowner}
	{offset 0 0 -20}
}
{##+ particleview "dust afterexp2"
	{## delay 0.15}
	{generator
		{totalparticles 10}
		{particlesinblock 10}
		{emissionarea
			{radius 75 75}
			{alpha0 30}
			{alpha1 90}
			{speed 0.4}
		}
		{particleinit
			{speed 1}
			{lifetime 7.5 2.5}
		}
		{axisz}
		{timetolive 7}
	}
	{offset 0 0 -10}
	{mover
		{gravity
			{value -0.005}
		}
		{damping 0.955}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/smoke/smokesmal4"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 90}
				{turn 1
					{linear
						{min 0}
						{max 0 250}
					}
				}
				{scale 1
					{linear
						{min 1.5 0.5}
						{max 2.5 0.5}
					}
				}
				{visibility 1
					{peak
						{min 0}
						{max 0.2}
					}
				}
				{highlight 0xffdec9ab}
			}
		}
	}
}
{##+ particleview dust1
	{##+ delay 0.03}
	{generator
		{totalparticles 50}
		{emissionarea
			{radius 0}
			{alpha0 90}
			{alpha1 90}
		}
		{particleinit
			{speed 1 1}
			{lifetime 5}
		}
		{axisz}
		{particlesinblock 50}
		{timetolive 0.1}
	}
	{offset 0 0 10}
	{mover
		{gravity
			{value 0.002}
		}
		{damping 0.98}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 90 90}
				{turn 1
					{linear
						{min 0}
						{max 0 100}
					}
				}
				{scale 1.1 0.125
					{linear
						{min 0.15}
						{max 0.3 0.05}
					}
				}
				{visibility 1
					{linear
						{min 0.35 0.15}
						{max 0}
					}
				}
				{highlight 0xffebc9a0}
			}
		}
	}
	{notifyowner}
}
{##+ particleview "dust mid"
	{## delay 0.15}
	{generator
		{totalparticles 20}
		{particlesinblock 20}
		{emissionarea
			{radius 20 20}
			{alpha0 0}
			{alpha1 0}
		}
		{particleinit
			{speed 6 4}
			{lifetime 3.5 0.5}
		}
		{axisz}
		{timetolive 0.1}
	}
	{offset 0 0 200}
	{mover
		{gravity
			{value -0.005}
		}
		{damping 0.8}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 90}
				{turn 1
					{linear
						{min 0}
						{max 0 120}
					}
				}
				{scale 4
					{linear
						{min 0.1}
						{max 0.7 0.1}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.6}
					}
					{linear
						{min 0.3 0.1}
						{max 0}
					}
				}
				{highlight 0xffffc765}
			}
		}
	}
}
{##+ particleview "dust up"
	{generator
		{totalparticles 30}
		{## particlesinblock 30}
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 20}
			{speed 3}
		}
		{particleinit
			{speed 3 3}
			{lifetime 3.5 1.5}
		}
		{axisz}
		{timetolive 0.3}
	}
	{offset 0 0 100}
	{mover
		{gravity
			{value -0.005}
		}
		{damping 0.94}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 60}
					}
				}
				{scale 4
					{linear
						{min 0.1}
						{max 0.35 0.05}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.4}
					}
					{linear
						{min 0.4}
						{max 0}
					}
				}
				{highlight 0xffffd7ab}
			}
		}
	}
	{## delay 0.2}
}
{##+ particleview "dust up"
	{generator
		{totalparticles 20}
		{particlesinblock 20}
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 12.5 12.5}
			{## speed 3}
		}
		{particleinit
			{speed 6 4}
			{lifetime 3.5 1.5}
		}
		{axisz}
		{timetolive 0.01}
	}
	{offset 0 0 0}
	{mover
		{gravity
			{value -0.005}
		}
		{damping 0.92}
		{## nodependonwind}
	}
	{visualizer
		{#+ stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 60}
					}
				}
				{scale 4
					{linear
						{min 0.075 0.025}
						{max 0.4}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.4}
					}
					{## linear
						{min 0.5}
						{max 0}
					}
					{npower
						{min 0.4}
						{max 0}
						{pow 4}
					}
				}
				{highlight 0xffffd7ab}
			}
		}
	}
	{## delay 0.2}
	{## delay 0.1}
}
{##+ particleview "dust up2"
	{generator
		{totalparticles 20}
		{particlesinblock 20}
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 5 5}
			{## speed 3}
		}
		{particleinit
			{speed 4.5 1.5}
			{lifetime 4.5 0.5}
		}
		{axisz}
		{timetolive 0.01}
	}
	{offset 0 0 50}
	{mover
		{gravity
			{value -0.005}
		}
		{damping 0.95}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 30}
					}
				}
				{scale 4
					{linear
						{min 0.05}
						{max 0.35 0.05}
					}
				}
				{visibility 1
					{peak
						{min 0}
						{max 0.4}
					}
					{## linear
						{min 0.5}
						{max 0}
					}
					{##+ npower
						{min 0.4}
						{max 0}
						{pow 4}
					}
				}
				{highlight 0xffffd7ab}
			}
		}
	}
	{delay 0.5}
	{## delay 0.1}
}
{##+ particleview explosion
	{## delay 0.05}
	{generator
		{totalparticles 3}
		{particlesinblock 3}
		{emissionarea
			{radius 5 5}
			{alpha0 22.5 22.5}
			{alpha1 22.5 22.5}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 0.1}
			{lifetime 1}
		}
		{axisz}
		{timetolive 0.1}
	}
	{offset 0 0 -5}
	{mover
		{gravity
			{value -0.001}
		}
		{damping 0.98}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/explosion/exp_muzzle_01"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 50}
				{##+ turn 1
					{linear
						{min 0}
						{max 0 80}
					}
				}
				{##+ scale 0.3
					{##+ linear
						{min 0.1}
						{max 0.25 0.05}
					}
				}
				{##+ visibility 1
					{linear
						{min 0.3 0.2}
						{max 0}
					}
				}
				{highlight 0xfffec96e}
				{light 1
					{linear
						{min 0.5}
						{max 0}
					}
				}
				{scalex 1.136}
				{scaley 0.994}
			}
		}
	}
}
{##+ particleview "explosion spirte2-----"
	{## delay 0.1}
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 0}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 0}
			{lifetime 0.5}
		}
		{timetolive 0.1}
		{totalparticles 1}
		{particlesinblock 1}
	}
	{mover
		{damping 0.97}
		{gravity
			{value 0}
		}
		{collisions
			{## terrain}
		}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/explosion/Exp2"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{scale 0.8}
				{light 1
					{linear
						{min 1}
						{max 0}
					}
				}
			}
			{##+ sprite "$/smoke/sm03"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 100}
					}
				}
				{scale 1
					{linear
						{min 0.35 0.05}
						{max 0.65 0.15}
					}
				}
				{visibility 1
					{linear
						{min 0.25 0.15}
						{max 0}
					}
				}
				{highlight 0xffc8c8c8}
			}
		}
	}
}
{#+ particleview sparkles1
	{generator
		{totalparticles 30}
		{particlesinblock 30}
		{emissionarea
			{radius 5 5}
			{alpha0 15 15}
			{alpha1 15 15}
			{psi 0 180}
			{theta 40 40}
		}
		{particleinit
			{speed 6.5 2.5}
			{lifetime 0.5 0.1}
		}
		{axisz}
		{timetolive 0.1}
	}
	{mover
		{gravity
			{value 0.05}
		}
		{damping 0.96}
		{## collisions
			{terrain}
			{restitution 0.5}
		}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/particle/metal_drops1"
				{timer
					{mode play }
					{duration -1}
				}
				{scalex 1
					{linear
						{min 1}
						{max 0.1}
					}
				}
				{scaley 0.055 0.005}
				{## highlight 0xfffe9939}
				{light 1
					{linear
						{min 1}
						{max 0}
					}
				}
			}
		}
	}
	{notifyowner}
}
{##+ particleview sparkles1	; 2026-12-11 owner: "Some ground hit fx seem to happen multiple times and or are assigned to be disproportionately large" / "Do the proposed fixes to the fx." (job groundfx): byte-identical copy of the view at line 982, off. Was: {#+ particleview sparkles1} (live)
	{generator
		{totalparticles 30}
		{particlesinblock 30}
		{emissionarea
			{radius 5 5}
			{alpha0 15 15}
			{alpha1 15 15}
			{psi 0 180}
			{theta 40 40}
		}
		{particleinit
			{speed 6.5 2.5}
			{lifetime 0.5 0.1}
		}
		{axisz}
		{timetolive 0.1}
	}
	{mover
		{gravity
			{value 0.05}
		}
		{damping 0.96}
		{## collisions
			{terrain}
			{restitution 0.5}
		}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/particle/metal_drops1"
				{timer
					{mode play }
					{duration -1}
				}
				{scalex 1
					{linear
						{min 1}
						{max 0.1}
					}
				}
				{scaley 0.055 0.005}
				{## highlight 0xfffe9939}
				{light 1
					{linear
						{min 1}
						{max 0}
					}
				}
			}
		}
	}
	{notifyowner}
}
{#+ particleview "dirt-up"
	{generator
		{totalparticles 50}
		{particlesinblock 50}
		{emissionarea
			{radius 3}
			{alpha0 55 25}
			{alpha1 55 25}
		}
		{particleinit
			{speed 4 3}
			{lifetime 3}
		}
		{timetolive 0.1}
		{axisz}
	}
	{mover
		{damping 1}
		{gravity
			{value 0.1}
		}
		{collisions
			{once}
		}
		{nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/particle/grunt2"
				{turn 1
					{linear
						{min 0 100}
						{max 0 300}
					}
				}
				{timer
					{mode play }
					{duration -1}
				}
				{scale 0.24 0.1}
			}
			{sprite "$/particle/grunt2"
				{turn 1
					{linear
						{min 0 150}
						{max 0 300}
					}
				}
				{timer
					{mode play }
					{duration -1}
				}
				{scale 0.28 0.075}
			}
		}
	}
	{notifyowner}
}
{#+ particleview "dust area"
	{generator
		{totalparticles 50}
		{emissionarea
			{radius 0}
			{alpha0 90}
			{alpha1 90}
		}
		{particleinit
			{speed 15 15}
			{lifetime 5}
		}
		{axisz}
		{particlesinblock 50}
		{timetolive 0.1}
	}
	{offset 0 0 3}
	{mover
		{gravity
			{value -0.001}
		}
		{damping 0.8}
		{collisions
			{terrain}
			{objects}
		}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 90 90}
				{turn 1
					{linear
						{min 0}
						{max 0 100}
					}
				}
				{scale 0.15 0.05
					{linear
						{min 1.8}
						{max 2.5}
					}
				}
				{visibility 1
					{linear
						{min 0.875 0.125}
						{max 0}
					}
				}
				{highlight 0xffac9173}
			}
		}
	}
	{notifyowner}
}
{##+ particleview "dirt up"
	{delay 0.1}
	{generator
		{totalparticles 20}
		{particlesinblock 20}
		{emissionarea
			{radius 0}
			{alpha0 15 15}
			{alpha1 15 15}
		}
		{particleinit
			{speed 2 1}
			{lifetime 3.5 0.5}
		}
		{axisz}
		{timetolive 0.1}
	}
	{offset 0 0 5}
	{mover
		{gravity
			{value 0.05}
		}
		{damping 1}
		{nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/explosion/ground_exp2a"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 60}
					}
				}
				{scale 4
					{linear
						{min 0.1}
						{max 0.225 0.025}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 1}
					}
					{linear
						{min 1}
						{max 0}
					}
				}
				{highlight 0xffc1a899}
			}
		}
		{stage }
	}
}
{##+ particleview explosion
	{## delay 0.05}
	{generator
		{totalparticles 6}
		{particlesinblock 6}
		{emissionarea
			{radius 5 5}
			{alpha0 22.5 22.5}
			{alpha1 22.5 22.5}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 0.1}
			{lifetime 1}
		}
		{axisz}
		{timetolive 0.1}
	}
	{offset 0 0 -5}
	{mover
		{gravity
			{value -0.001}
		}
		{damping 0.98}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/explosion/exp_muzzle_01"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 45}
				{##+ turn 1
					{linear
						{min 0}
						{max 0 80}
					}
				}
				{##+ scale 0.3
					{##+ linear
						{min 0.1}
						{max 0.25 0.05}
					}
				}
				{##+ visibility 1
					{linear
						{min 0.3 0.2}
						{max 0}
					}
				}
				{highlight 0xfffec96e}
				{light 1
					{linear
						{min 0.5}
						{max 0}
					}
				}
				{scalex 0.71}
				{scaley 0.568}
			}
		}
	}
}
{#+ spriteview halo1
	{sprite "$/flash/halo03"
		{timer
			{mode }
			{duration 0.1}
		}
		{scale 3.125}
		{light 1
			{linear
				{min 0.5}
				{max 0}
			}
		}
		{## scalex 1.5}
		{## scaley 0.75}
	}
	{halo}
	{notifyowner}
	{autovisible}
}
{#+ spriteview shock1
	{sprite "$/flash/supershock"
		{visibility 1
			{npower
				{min 0.8}
				{max 0}
				{pow 2}
			}
		}
		{scale 6.77
			{## npower
				{min 0.1}
				{max 2}
				{pow 0.8}
			}
			{linear
				{min 0}
				{max 1}
			}
		}
		{timer
			{mode play }
			{duration 0.12}
		}
		{preturn 90 90}
		{## highlight 0xff696969}
	}
	{## layer grounddynamic}
	{offset 0 0 10}
	{autovisible}
	{notifyowner}
}
{#+ particleview sparkles
	{generator
		{totalparticles 50}
		{particlesinblock 50}
		{emissionarea
			{radius 5 5}
			{alpha0 67.5 22.5}
			{alpha1 67.5 22.5}
			{## psi 80}
			{## theta 30}
		}
		{particleinit
			{speed 30 10}
			{lifetime 0.15 0.1}
		}
		{axisz}
		{timetolive 0.1}
	}
	{mover
		{gravity
			{value 0.05}
		}
		{damping 0.96}
		{## collisions
			{terrain}
			{restitution 0.5}
		}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/particle/metal_drops1"
				{timer
					{mode play }
					{duration -1}
				}
				{scalex 1
					{linear
						{min 5.5 4.5}
						{max 0.1}
					}
				}
				{scaley 0.055 0.005}
				{## highlight 0xfffe9939}
				{light 1
					{linear
						{min 1}
						{max 0}
					}
				}
			}
		}
	}
	{notifyowner}
}
{#+ particleview "dust up"
	{generator
		{totalparticles 30}
		{particlesinblock 30}
		{emissionarea
			{radius 0}
			{alpha0 15 15}
			{alpha1 15 15}
			{## speed 3}
		}
		{particleinit
			{speed 7 7}
			{lifetime 6.5 0.5}
		}
		{axisz}
		{timetolive 0.01}
	}
	{offset 0 0 0}
	{mover
		{gravity
			{value 0.02}
		}
		{damping 0.9}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 60}
					}
				}
				{scale 1
					{linear
						{min 1.8}
						{max 2}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.4}
					}
					{linear
						{min 1}
						{max 0.5}
					}
					{## npower
						{min 0.4}
						{max 0}
						{pow 4}
					}
				}
				{highlight 0xffac9173}
			}
		}
	}
	{## delay 0.2}
	{## delay 0.1}
}
{##+ particleview "dust up actual-"
	{generator
		{totalparticles 20}
		{particlesinblock 20}
		{emissionarea
			{radius 0}
			{alpha0 30 30}
			{alpha1 30 30}
			{## speed 3}
		}
		{particleinit
			{speed 1.05 0.95}
			{lifetime 8 2}
		}
		{axisz}
		{timetolive 0.01}
	}
	{offset 0 0 0}
	{mover
		{gravity
			{value -0.005}
		}
		{damping 0.98}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 100}
					}
				}
				{scale 4
					{linear
						{min 0.2 0.05}
						{max 0.55 0.15}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.45 0.15}
					}
					{linear
						{min 0.45 0.15}
						{max 0}
					}
					{## npower
						{min 0.4}
						{max 0}
						{pow 4}
					}
				}
				{highlight 0xff927b61}
			}
		}
	}
	{## delay 0.2}
	{## delay 0.1}
}
{##+ particleview "testing-"
	{generator
		{emissionarea
			{radius 0}
			{alpha0 5 5}
			{alpha1 5 5}
		}
		{particleinit
			{speed 0.1}
			{lifetime 3}
		}
		{timetolive 0.01}
		{totalparticles 1}
		{particlesinblock 1}
		{axisz}
	}
	{mover
		{damping 1}
		{## gravity
			{value 0.1}
		}
		{nodependonwind}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/explosion/ground_exp3"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 0.9}
						{max 0}
						{pow 10}
					}
					{## linear
						{min 1}
						{max 0}
					}
				}
				{##+ scale 1
					{npower
						{min 1 0.2}
						{max 1.85 0.35}
						{pow 0.5}
					}
				}
				{preturn 90}
				{highlight 0xfff7e5d0}
				{scalex 0.25 0.05}
				{scaley 0.55 0.05}
				{## scale 0.5}
			}
			{##+ sprite "$/explosion/ground_exp3"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 1}
						{max 0}
						{pow 3}
					}
				}
				{preturn -90}
				{highlight 0xff595959}
				{scalex 1
					{npower
						{min 0.1}
						{max 1.4 0.4}
						{pow 0.5}
					}
				}
				{scaley 1
					{linear
						{min 0.5}
						{max 1.5}
					}
				}
			}
			{##+ sprite "$/explosion/bum_one_var"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{## npower
						{min 1}
						{max 0}
						{pow 3}
					}
					{linear
						{min 1}
						{max 0}
					}
				}
				{scale 1
					{npower
						{min 0.9 0.2}
						{max 1.15 0.15}
						{pow 0.5}
					}
				}
				{preturn -90 -20}
				{highlight 0xff808080}
			}
		}
	}
	{notifyowner}
	{## offset 0 0 -20}
}
{##+ particleview "testing1-"
	{generator
		{emissionarea
			{radius 0}
			{alpha0 20.5 9.5}
			{alpha1 20.5 9.5}
		}
		{particleinit
			{speed 0.1}
			{lifetime 3}
		}
		{timetolive 0.01}
		{totalparticles 1}
		{particlesinblock 1}
		{axisz}
	}
	{mover
		{damping 1}
		{## gravity
			{value 0.1}
		}
		{nodependonwind}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/explosion/ground_exp3"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 0.9}
						{max 0}
						{pow 10}
					}
					{## linear
						{min 1}
						{max 0}
					}
				}
				{##+ scale 1
					{npower
						{min 1 0.2}
						{max 1.85 0.35}
						{pow 0.5}
					}
				}
				{preturn 90}
				{highlight 0xfff7e5d0}
				{scalex 0.25 0.05}
				{scaley 0.55 0.05}
				{## scale 0.5}
			}
			{##+ sprite "$/explosion/ground_exp3"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 1}
						{max 0}
						{pow 3}
					}
				}
				{preturn -90}
				{highlight 0xff595959}
				{scalex 1
					{npower
						{min 0.1}
						{max 1.4 0.4}
						{pow 0.5}
					}
				}
				{scaley 1
					{linear
						{min 0.5}
						{max 1.5}
					}
				}
			}
			{##+ sprite "$/explosion/bum_one_var"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{## npower
						{min 1}
						{max 0}
						{pow 3}
					}
					{linear
						{min 1}
						{max 0}
					}
				}
				{scale 1
					{npower
						{min 0.9 0.2}
						{max 1.15 0.15}
						{pow 0.5}
					}
				}
				{preturn -90 -20}
				{highlight 0xff808080}
			}
		}
	}
	{notifyowner}
	{## offset 0 0 -20}
}
{##+ particleview "dust ground rotate"
	{## delay 0.15}
	{generator
		{totalparticles 8}
		{particlesinblock 8}
		{emissionarea
			{radius 0}
			{alpha0 85 5}
			{alpha1 85 5}
		}
		{particleinit
			{speed 1 0.5}
			{lifetime 10}
		}
		{axisz}
		{timetolive 0.1}
	}
	{offset 0 0 10}
	{mover
		{gravity
			{value 0}
		}
		{damping 0.99}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 150}
					}
				}
				{scale 1
					{linear
						{min 1 0.5}
						{max 1.5}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.6}
					}
					{linear
						{min 0.85 0.15}
						{max 0}
					}
				}
				{## highlight 0xffebc9a0}
				{## highlight 0xff85715b}
				{highlight 0xff6c5b49}
			}
		}
	}
}
{##+ particleview "dust ground rotate"
	{## delay 0.15}
	{generator
		{totalparticles 8}
		{particlesinblock 8}
		{emissionarea
			{radius 0}
			{alpha0 85 5}
			{alpha1 85 5}
		}
		{particleinit
			{speed 1 0.5}
			{lifetime 10}
		}
		{axisz}
		{timetolive 0.1}
	}
	{offset 0 0 10}
	{mover
		{gravity
			{value 0}
		}
		{damping 0.98}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 150}
					}
				}
				{scale 1
					{linear
						{min 1.5 0.5}
						{max 2}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.6}
					}
					{linear
						{min 0.7 0.2}
						{max 0}
					}
				}
				{## highlight 0xffd9b994}
				{highlight 0xff9b8771}
				{## highlight 0xff6c5b49}
			}
		}
	}
}
{##+ particleview "dust ground"
	{## delay 0.15}
	{generator
		{totalparticles 15}
		{particlesinblock 15}
		{emissionarea
			{radius 0}
			{alpha0 85 5}
			{alpha1 85 5}
		}
		{particleinit
			{speed 2 1}
			{lifetime 11 3}
		}
		{axisz}
		{timetolive 0.1}
	}
	{offset 0 0 10}
	{mover
		{gravity
			{value -0.001}
		}
		{damping 0.96}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 90}
				{turn 1
					{linear
						{min 0}
						{max 0 250}
					}
				}
				{scale 4
					{linear
						{min 0.2 0.05}
						{max 0.65 0.05}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.6}
					}
					{linear
						{min 0.35 0.15}
						{max 0}
					}
				}
				{highlight 0xffebc9a0}
			}
		}
	}
}
{#+ particleview "explosion spirte2"
	{## delay 0.1}
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 0}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 0}
			{lifetime 0.5}
		}
		{timetolive 0.1}
		{totalparticles 1}
		{particlesinblock 1}
	}
	{mover
		{damping 0.97}
		{gravity
			{value 0}
		}
		{collisions
			{## terrain}
		}
	}
	{visualizer
		{stage
			{sprite "$/explosion/exp_muzzle_02"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{scale 8.52
					{linear
						{min 0.25}
						{max 0.45}
					}
				}
				{light 1
					{linear
						{min 0.5}
						{max 0}
					}
				}
				{## highlight 0xffffe5ae}
				{highlight 0xffffc053}
			}
			{##+ sprite "$/smoke/sm03"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 100}
					}
				}
				{scale 1
					{linear
						{min 0.35 0.05}
						{max 0.65 0.15}
					}
				}
				{visibility 1
					{linear
						{min 0.25 0.15}
						{max 0}
					}
				}
				{highlight 0xffc8c8c8}
			}
		}
	}
}
{#+ particleview "smoke ground"
	{## delay 0.15}
	{generator
		{totalparticles 3}
		{particlesinblock 3}
		{emissionarea
			{radius 0}
			{alpha0 45 45}
			{alpha1 45 45}
		}
		{particleinit
			{speed 0.75 0.25}
			{lifetime 8 2}
		}
		{axisz}
		{timetolive 0.1}
	}
	{offset 0 0 10}
	{mover
		{gravity
			{value -0.005}
		}
		{damping 0.96}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 90}
				{turn 1
					{linear
						{min 0}
						{max 0 250}
					}
				}
				{scale 4
					{linear
						{min 0.2 0.05}
						{max 0.55 0.05}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.6}
					}
					{linear
						{min 0.45 0.15}
						{max 0}
					}
				}
				{highlight 0xffc7c7c7}
			}
			{#+ sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 90}
				{turn 1
					{linear
						{min 0}
						{max 0 250}
					}
				}
				{scale 4
					{linear
						{min 0.2 0.05}
						{max 0.65 0.05}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.6}
					}
					{linear
						{min 0.45 0.15}
						{max 0}
					}
				}
				{highlight 0xffc7c7c7}
			}
			{#+ sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 90}
				{turn 1
					{linear
						{min 0}
						{max 0 250}
					}
				}
				{scale 4
					{linear
						{min 0.2 0.05}
						{max 0.65 0.05}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.6}
					}
					{linear
						{min 0.35 0.15}
						{max 0}
					}
				}
				{## highlight 0xffebc9a0}
			}
		}
	}
}
{#+ particleview "fuzzy sides"
	{generator
		{emissionarea
			{radius 0}
			{alpha0 70 10}
			{alpha1 70 10}
		}
		{particleinit
			{speed 0.5}
			{lifetime 0.25}
		}
		{timetolive 0.01}
		{totalparticles 10}
		{particlesinblock 10}
		{axisz}
	}
	{mover
		{damping 0.99}
		{## gravity
			{value 0.1}
		}
		{nodependonwind}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/explosion/bum2"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 0.5}
						{max 0}
						{pow 3}
					}
					{## linear
						{min 1}
						{max 0}
					}
				}
				{##+ scale 1
					{npower
						{min 1 0.2}
						{max 1.85 0.35}
						{pow 0.5}
					}
				}
				{preturn 90}
				{## highlight 0xfff7e5d0}
				{scalex 2
					{npower
						{min 0.01}
						{max 0.2}
						{pow 0.4}
					}
				}
				{scaley 2
					{npower
						{min 0.01}
						{max 0.25 0.05}
						{pow 0.5}
					}
				}
				{highlight 0xffa99d90}
			}
			{##+ sprite "$/explosion/ground_exp3"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{npower
						{min 1}
						{max 0}
						{pow 3}
					}
				}
				{preturn -90}
				{highlight 0xff595959}
				{scalex 1
					{npower
						{min 0.1}
						{max 1.4 0.4}
						{pow 0.5}
					}
				}
				{scaley 1
					{linear
						{min 0.5}
						{max 1.5}
					}
				}
			}
			{##+ sprite "$/explosion/bum_one_var"
				{timer
					{mode play }
					{duration -1}
				}
				{visibility 1
					{## npower
						{min 1}
						{max 0}
						{pow 3}
					}
					{linear
						{min 1}
						{max 0}
					}
				}
				{scale 1
					{npower
						{min 0.9 0.2}
						{max 1.15 0.15}
						{pow 0.5}
					}
				}
				{preturn -90 -20}
				{highlight 0xff808080}
			}
		}
	}
	{notifyowner}
	{offset 0 0 0}
}
{#+ particleview fragments
	{generator
		{totalparticles 50}
		{particlesinblock 50}
		{emissionarea
			{radius 5 5}
			{alpha0 70 20}
			{alpha1 70 20}
			{## psi 80}
			{## theta 30}
		}
		{particleinit
			{speed 37.5 12.5}
			{lifetime 0.625 0.125}
		}
		{axisz}
		{timetolive 0.1}
	}
	{mover
		{gravity
			{value 0.1}
		}
		{damping 1}
		{collisions
			{terrain}
			{restitution 0.5}
		}
	}
	{visualizer
		{stage
			{sprite "$/particle/pieces2"
				{timer
					{mode play }
					{duration -1}
				}
				{## highlight 0xfffe9939}
				{scale 0.055 0.045}
				{visibility 1}
				{preturn 0 180}
			}
		}
	}
	{notifyowner}
}
{#+ particleview "dust area"
	{generator
		{totalparticles 50}
		{emissionarea
			{radius 0}
			{alpha0 90}
			{alpha1 90}
		}
		{particleinit
			{speed 15 15}
			{lifetime 10}
		}
		{axisz}
		{particlesinblock 50}
		{timetolive 0.1}
	}
	{offset 0 0 3}
	{mover
		{gravity
			{value -0.001}
		}
		{damping 0.8}
	}
	{visualizer
		{stage
			{sprite "$/smoke/smokesmal4a"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 90 90}
				{turn 1
					{linear
						{min 0}
						{max 0 100}
					}
				}
				{scale 0.15 0.05
					{linear
						{min 0.75 0.25}
						{max 1.75 0.25}
					}
				}
				{visibility 1
					{linear
						{min 0.875 0.125}
						{max 0}
					}
				}
				{highlight 0xffac9173}
			}
		}
	}
	{notifyowner}
}
{#+ particleview "dust up"
	{generator
		{totalparticles 3}
		{particlesinblock 3}
		{emissionarea
			{radius 0}
			{alpha0 15 15}
			{alpha1 15 15}
			{## speed 3}
		}
		{particleinit
			{speed 17.5 2.5}
			{lifetime 6.5 0.5}
		}
		{axisz}
		{timetolive 0.01}
	}
	{offset 0 0 0}
	{mover
		{gravity
			{value 0.02}
		}
		{damping 0.9}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_lightloop"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 60}
					}
				}
				{scale 1
					{linear
						{min 2}
						{max 3}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.4}
					}
					{linear
						{min 1}
						{max 0.5}
					}
					{## npower
						{min 0.4}
						{max 0}
						{pow 4}
					}
				}
				{highlight 0xffac9173}
			}
		}
	}
	{## delay 0.2}
	{## delay 0.1}
}
{#+ particleview "dust up layer"
	{generator
		{totalparticles 30}
		{particlesinblock 30}
		{emissionarea
			{radius 0}
			{alpha0 15 15}
			{alpha1 15 15}
			{## speed 3}
		}
		{particleinit
			{speed 7 7}
			{lifetime 10}
		}
		{axisz}
		{timetolive 0.01}
	}
	{offset 0 0 0}
	{mover
		{gravity
			{value 0}
		}
		{damping 0.9}
		{## nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/smoke/smokesmal4"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 180}
				{turn 1
					{linear
						{min 0}
						{max 0 60}
					}
				}
				{scale 1
					{linear
						{min 1.8}
						{max 2}
					}
				}
				{visibility 1
					{## peak
						{min 0}
						{max 0.4}
					}
					{linear
						{min 1}
						{max 0}
					}
					{## npower
						{min 0.4}
						{max 0}
						{pow 4}
					}
				}
				{highlight 0xffc8b8a0}
			}
		}
	}
	{## delay 0.2}
	{## delay 0.1}
}
{#+ lightview
	{type point}
	{animator
		{scale 1
			{linear
				{min 1}
				{max 0.5}
			}
		}
		{visibility 1
			{linear
				{min 1}
				{max 0}
			}
		}
		{highlight 0xffedb0}
		{timer
			{duration 0.53 0.1}
		}
	}
	{attenuation0 0.15}
	{attenuation1 0.9}
	{radius 250}
	{effectonground}
	{offset 0 0 30}
}
