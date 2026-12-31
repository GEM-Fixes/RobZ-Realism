{sound "hit/medium/metal_heat"}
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
	{attenuation0 0.1}
	{attenuation1 2}
	{radius 270}
	{effectonground}
	{offset 0 0 30}
}
{#+ particleview central
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 0}
		}
		{particleinit
			{speed 0}
			{lifetime 5}
		}
		{timetolive 0.1}
		{totalparticles 1}
		{#+ particlesinblock 1}
	}
	{mover
		{damping 0.92}
		{gravity
			{value 0.01}
		}
	}
	{visualizer
		{stage
			{sprite "$/explosion/exp_muzzle_01"
				{timer
					{mode play }
					{duration -1}
				}
				{scale 1
					{## linear
						{min 0.5}
						{max 4}
					}
				}
				{preturn 90 90}
				{light 1
					{linear
						{min 0.5}
						{max 0}
					}
				}
			}
		}
	}
}
{#+ spriteview halo
	{sprite "$/flash/halo01"
		{timer
			{mode }
			{duration 0.2}
		}
		{scale 9}
		{light 1
			{linear
				{min 0.4}
				{max 0}
			}
		}
	}
	{halo}
	{notifyowner}
	{autovisible}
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
		{highlight 0xffffffff}
		{timer
			{duration 0.6 0.1}
		}
	}
	{attenuation0 0.08}
	{attenuation1 1.2}
	{radius 100}
	{effectonground}
	{offset 0 0 20}
}
{#+ particleview sparks
	{generator
		{emissionarea
			{radius 2.5 2.5}
			{alpha0 90 90}
			{alpha1 90 90}
		}
		{particleinit
			{speed 0.05 0.05}
			{lifetime 2.275 0.875}
		}
		{timetolive 0.01}
		{totalparticles 68}
		{particlesinblock 68}
	}
	{mover
		{damping 1}
		{gravity
			{value 0.15}
		}
		{collisions
			{terrain}
			{restitution 1}
			{once}
			{objects}
		}
	}
	{visualizer
		{stage
			{flags trace }
			{sprite "$/particle/metal_drops1"
				{timer
					{mode play }
					{duration 9}
				}
				{scale 0.225 0.075}
				{highlight 0xffffb12a}
				{light 1
					{linear
						{min 1}
						{max 0}
					}
				}
			}
		}
	}
}
{#+ particleview smoke
	{## delay 0.1}
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 180}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 4 4}
			{lifetime 3.25 0.25}
		}
		{timetolive 0.1}
		{totalparticles 8}
		{particlesinblock 8}
	}
	{mover
		{damping 0.81}
		{gravity
			{value 0.03}
		}
	}
	{visualizer
		{stage
			{sprite "$/smoke/smokesmal4b_30"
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
				{scale 1
					{linear
						{min 0.495 0.135}
						{max 2.34 0.18}
					}
				}
				{visibility 1
					{linear
						{min 0.944}
						{max 0}
					}
				}
			}
			{sprite "$/smoke/smoke_g04a"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 90 90}
				{turn 1
					{linear
						{min 0}
						{max 0 200}
					}
				}
				{scale 1
					{linear
						{min 0.225 0.045}
						{max 0.234 0.018}
					}
				}
				{visibility 1
					{linear
						{min 0.58}
						{max 0}
					}
				}
				{highlight 0xff202020}
			}
			{sprite "$/smoke/smoke_g04b"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 20}
				{turn 1
					{linear
						{min 0}
						{max 0 50}
					}
				}
				{scale 1
					{linear
						{min 0.225 0.045}
						{max 0.234 0.018}
					}
				}
				{visibility 1
					{linear
						{min 0.58}
						{max 0}
					}
				}
			}
		}
	}
}
{#+ particleview smoke2
	{## delay 0.1}
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 180}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 5 3}
			{lifetime 4.05 0.45}
		}
		{timetolive 0.1}
		{totalparticles 8}
		{particlesinblock 8}
	}
	{mover
		{damping 0.9}
		{gravity
			{value 0}
		}
		{collisions
			{terrain}
		}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_loop"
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
				{scale 1
					{linear
						{min 0.675 0.225}
						{max 1.404 0.036}
					}
				}
				{visibility 1
					{linear
						{min 0.472}
						{max 0}
					}
				}
				{highlight 0xffacacac}
			}
		}
	}
}
{#+ particleview explosion
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 0}
		}
		{particleinit
			{speed 2 2}
			{lifetime 1}
		}
		{timetolive 0.1}
		{totalparticles 8}
		{#+ particlesinblock 8}
	}
	{mover
		{damping 0.92}
		{gravity
			{value 0.01}
		}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/explosion/boom2"
				{timer
					{mode play }
					{duration 1}
				}
				{scale 1
					{linear
						{min 0.1}
						{max 0.6}
					}
				}
				{preturn 180 180}
				{light 1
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
			}
		}
	}
}
{#+ particleview explosion2
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 0 20}
		}
		{particleinit
			{speed 1 1}
			{lifetime 0.5}
		}
		{timetolive 0.1}
		{totalparticles 6}
		{#+ particlesinblock 6}
		{axisz}
	}
	{mover
		{damping 0.99}
		{gravity
			{value 0.01}
		}
		{nodependonwind}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/explosion/boom2"
				{timer
					{mode play }
					{duration 0.5}
				}
				{scale 1
					{linear
						{min 0.1}
						{max 0.6}
					}
				}
				{preturn 180 30}
				{light 1
					{linear
						{min 1}
						{max 0.7}
					}
				}
				{visibility 1
					{linear
						{min 1}
						{max 0}
					}
				}
			}
		}
	}
}
{#+ particleview smoke2
	{## delay 0.1}
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 180}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 4 4}
			{lifetime 4.05 0.45}
		}
		{timetolive 0.1}
		{totalparticles 6}
		{particlesinblock 6}
	}
	{mover
		{damping 0.9}
		{gravity
			{value 0}
		}
		{collisions
			{terrain}
		}
	}
	{visualizer
		{stage
			{sprite "$/_bmp/smoke/smokeend_loop"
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
				{scale 1
					{linear
						{min 1.125 0.675}
						{max 1.8 0.36}
					}
				}
				{visibility 1
					{linear
						{min 0.472}
						{max 0}
					}
				}
				{highlight 0xffacacac}
			}
		}
	}
}
{#+ particleview sparkles
	{generator
		{emissionarea
			{radius 0}
			{alpha0 180 180}
			{alpha1 180 180}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 12 5}
			{lifetime 1.5 0.5}
		}
		{totalparticles 28}
		{particlesinblock 28}
		{timetolive 0.1}
	}
	{mover
		{damping 0.95}
		{gravity
			{value 0.2}
		}
		{collisions
			{terrain}
			{restitution 0.3}
		}
	}
	{visualizer
		{stage
			{sprite "$/particle/oskolki"
				{light 1
					{linear
						{min 2}
						{max 0}
					}
				}
				{timer
					{mode play }
					{duration -1}
				}
				{scalex 0.55 0.25}
				{scaley 0.25 0.05}
			}
			{sprite "$/particle/oskolkim"
				{light 1
					{linear
						{min 2}
						{max 0}
					}
				}
				{timer
					{mode play }
					{duration -1}
				}
				{scalex 0.45 0.25}
				{scaley 0.15 0.05}
			}
			{flags trace }
		}
	}
	{notifyowner}
}
{#+ particleview shock
	{generator
		{totalparticles 1}
		{emissionarea
			{radius 0}
		}
		{particleinit
			{speed 0}
			{lifetime 0.2}
		}
		{particlesinblock 1}
		{timetolive 0.01}
	}
	{offset 0 0 10}
	{visualizer
		{stage
			{sprite "$/flash/supershock"
				{timer
					{mode play }
					{duration -1}
				}
				{scale 1
					{linear
						{min 0.1}
						{max 5}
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
				{preturn 90 90}
			}
		}
	}
	{notifyowner}
}
{#+ particleview "smoke black"
	{## delay 0.1}
	{generator
		{emissionarea
			{radius 20 20}
			{alpha0 0}
			{alpha1 180}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 1 1}
			{lifetime 5.775 1.375}
		}
		{timetolive 0.1}
		{totalparticles 12}
		{particlesinblock 12}
	}
	{mover
		{damping 0.98}
		{gravity
			{value 0.001}
		}
	}
	{visualizer
		{stage
			{##+ sprite "$/smoke/smokesmal4b_30"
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
				{scale 1
					{linear
						{min 0.495 0.135}
						{max 2.52 0.36}
					}
				}
				{visibility 1
					{linear
						{min 0.944}
						{max 0}
					}
				}
			}
			{sprite "$/smoke/smoke_g04a"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 90 90}
				{turn 1
					{linear
						{min 0}
						{max 0 400}
					}
				}
				{scale 1
					{linear
						{min 0.27 0.09}
						{max 0.432 0.144}
					}
				}
				{visibility 1
					{linear
						{min 0.526 0.175}
						{max 0}
					}
					{## peak
						{min 0}
						{max 1}
					}
				}
				{highlight 0xff202020}
			}
			{##+ sprite "$/smoke/smoke_g04b"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 0 20}
				{turn 1
					{linear
						{min 0}
						{max 0 50}
					}
				}
				{scale 1
					{linear
						{min 0.225 0.045}
						{max 0.234 0.018}
					}
				}
				{visibility 1
					{linear
						{min 0.58}
						{max 0}
					}
				}
			}
		}
	}
}
{#+ particleview "smoke gray"
	{## delay 0.1}
	{generator
		{emissionarea
			{radius 20 20}
			{alpha0 0}
			{alpha1 180}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 1 1}
			{lifetime 5.775 1.375}
		}
		{timetolive 0.1}
		{totalparticles 12}
		{particlesinblock 12}
	}
	{mover
		{damping 0.98}
		{gravity
			{value 0.001}
		}
	}
	{visualizer
		{stage
			{sprite "$/smoke/smokesmal4b_70"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 90 90}
				{turn 1
					{linear
						{min 0}
						{max 0 400}
					}
				}
				{scale 1
					{linear
						{min 1.8 0.9}
						{max 3.24 1.08}
					}
				}
				{visibility 1
					{linear
						{min 0.866 0.217}
						{max 0}
					}
				}
			}
		}
	}
}
{#+ particleview "smoke gray light"
	{## delay 0.1}
	{generator
		{emissionarea
			{radius 10 10}
			{alpha0 0}
			{alpha1 180}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 1 1}
			{lifetime 5.775 1.375}
		}
		{timetolive 0.1}
		{totalparticles 8}
		{particlesinblock 8}
	}
	{mover
		{damping 0.98}
		{gravity
			{value 0.001}
		}
	}
	{visualizer
		{stage
			{sprite "$/smoke/smokesmal4b"
				{timer
					{mode play }
					{duration -1}
				}
				{preturn 90 90}
				{turn 1
					{linear
						{min 0}
						{max 0 400}
					}
				}
				{scale 1
					{linear
						{min 1.8 0.9}
						{max 3.24 1.08}
					}
				}
				{visibility 1
					{linear
						{min 0.472 0.118}
						{max 0}
					}
				}
			}
		}
	}
}
{#+ particleview sparkles2
	{generator
		{emissionarea
			{radius 0}
			{alpha0 2.5 2.5}
			{alpha1 15 15}
		}
		{particleinit
			{speed 20 10}
			{lifetime 0.35 0.15}
		}
		{totalparticles 28}
		{particlesinblock 28}
		{timetolive 0.1}
	}
	{mover
		{damping 0.95}
		{gravity
			{value 0.2}
		}
		{collisions
			{terrain}
			{restitution 0.3}
		}
	}
	{visualizer
		{stage
			{sprite "$/particle/oskolki"
				{light 1
					{linear
						{min 2}
						{max 0}
					}
				}
				{timer
					{mode play }
					{duration -1}
				}
				{scalex 0.55 0.25}
				{scaley 0.25 0.05}
			}
			{sprite "$/particle/oskolkim"
				{light 1
					{linear
						{min 2}
						{max 0}
					}
				}
				{timer
					{mode play }
					{duration -1}
				}
				{scalex 0.45 0.25}
				{scaley 0.15 0.05}
			}
			{flags trace }
		}
	}
	{notifyowner}
}
{##+ particleview "smoke dust"
	{delay 0.1}
	{generator
		{emissionarea
			{radius 0}
			{alpha0 0}
			{alpha1 180}
			{distributionlaw sphere}
		}
		{particleinit
			{speed 8 8}
			{lifetime 7.5 2.5}
		}
		{timetolive 0.1}
		{totalparticles 12}
		{particlesinblock 12}
	}
	{mover
		{damping 0.81}
		{gravity
			{value 0.01}
		}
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
				{scale 1
					{linear
						{min 3 1}
						{max 5 1}
					}
				}
				{visibility 1
					{linear
						{min 0.9}
						{max 0}
					}
				}
			}
		}
	}
}
