{any
	{translate_damage 7}		; damage multiplier for landmines
	{cover_hitchance 1}   		; the probability of hitting a soldier behind cover
	{crawl_hitchance 1}  		; the probabiltiy of hitting a soldier in crawl position
	{cover_damage 0.7}  		; damage when protected by cover

	{vehicle_burst 1.5}			; increase timeout between bursts for all vehicles
	{cover_mgun_burst 1}		; increase bullet count in 1 burst of soldier with mgun in horizontal cover
	{cover_mgun_delay 1}		; decrease timeout between bursts of soldier with mgun in horizontal cover

	{cover_efficiency			; how cover efficiency will drop with distance
		0		0
		5		0.15
		15		0.75
		25		1.00
	}
	{blast_crawl 2.00}			; simply lying on the ground. 2026-12-03 owner "one scale" (posture_v1.js): was 1.25; lying man takes blast ranges at 1/2
	{blast_cover 2.50}          ; in cover from protected side. 2026-12-03 owner "one scale" (posture_v1.js): was 1.50; cover from the burst side cuts the blast ranges to 1/2.5
	{blast_crawl_prepared 2.40}	; lying on the ground & waiting for explosion. 2026-12-03 owner "one scale" (posture_v1.js): was 1.75; braced lying man, 1/2.4
	{blast_cover_prepared 1.60}	; in cover not from protected side, but waiting for explosion. 2026-12-03 owner "one scale" (posture_v1.js): was 2.00; cover open to the burst side shields less than true cover, 1/1.6
	{blast_squat 1.30}			; on the knees. 2026-12-03 owner "one scale" (posture_v1.js): was 1.15; kneeling man, 1/1.3

	;{mounted_mgun 3}
	{death_delay_min 280}		; min bleeding out time in seconds
	{death_delay_max 300}		; max bleeding out time in seconds
}
