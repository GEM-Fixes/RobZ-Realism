; robz_late.inc, AS64's copy: script lines that only one version of AS64 reads. Included last by entity.set, nothing may follow.
; 2026-12-24 owner: "They should be remembered by a save" (the running timers of the scripts). Was: no file.
; A save names a running timer by the number of its line, counted over all scripts. A line that AS64 1.2.31 reads and 1.3.0 skips moves every
;   timer behind it when a save of 1.2.31 is loaded in 1.3.0. So such lines stand here, and none of them starts a timer.
; Replaces the file of the same name in the mod's root, which holds no line. The original game and Classic read these lines in dummy.inc and
;   cannon.inc, at the places marked as "keys 1". as64twin.js --check compares both.
; Goes when AS64 1.3.0 or later is the stable release (N-930): then this file and its root copy are empty.
(mod not "as64_enhanced"
{"tractor"
	{on accelerate on
		{if tagged "heavy_tow"
			else
			{spawn "tow_checker" "link2"}
		}
	}
}
{"bs3"
	{on contact
		{if effector "tow_checker"
			{unlink_trailer}
		}
	}
}
)
