; ============================================================================================================
; robz_asv.inc - vehicle auto smoke: the hit hooks for every vehicle (RobZ Realism 1.31.0, AS64)
; ============================================================================================================
; 2026-12-05 owner: "Build the auto smoke out based on plan."
;   (job autosmoke2, part 3). Earlier: "This should also be added for vehicles but only for AP shells that can
;   actually hurt the vehicle or energies that can severely damage the tank."
; New file. Included LAST by entity.set, so the block below is the highest level for every vehicle. Its handlers
;   have no overload: the engine runs all lower levels first (the damage, as before), then this one.
; What it does: on a hit it calls the custom events robz_asv_bullet / robz_asv_pierce / robz_asv_blast. Those are
;   defined only on vehicles with smoke launchers, by the define "robz_asv" in vehicle.inc, which every launcher
;   define (smoke_launcher_3_sides, _ger_turret, _ger_hull, _usa_turret) expands. A vehicle without launchers has no
;   such handler, and a call to a missing handler does nothing (limits INT-04 [V]). A vehicle that gets a launcher
;   define later is covered with no more script work.
; Tags (no flag names): robz_asv_off (auto smoke OFF; no tag = ON, the default), robz_asv_cd (20 s cooldown),
;   robz_asv_has (set by the first ON/OFF click of a launcher vehicle; keeps the message below quiet).
; 2026-12-06 owner (launcherfix round 3): "Auto deploy smoke should be off by default" (comment only here): a player vehicle (user_control)
;   is OFF by default and ON only with tag robz_asv_on, set by its button (vehicle.inc define robz_asv). AI and bot
;   vehicles keep the rule above (no robz_asv_off = ON). Was: ON by default for every vehicle.
; Alerts:  none here (see vehicle.inc define robz_asv)
; Records: E:/arsenal-tmp/wave23/autosmoke2.records.md; notes: BALANCE.md 0zzzzu, notes/robz-script-alerts.md
; All of it [T].
; 2026-12-06 owner: "the auto smoke needs to delay in its response of at least 5 seconds" "needs to be stopped if the tank bails or the hull becomes destroyed or damaged"; corrected the same day: "The smoke countdown does not start until the stun or knockdown ends"
;   (job autosmoke) Each hit hook also calls robz_asv_watch (vehicle.inc define robz_asv): a pending launch (a 5 s
;   countdown that starts when any stun has ended)
;   is dropped when the hull is broken or destroyed or the crew bails. [T]
; ------------------------------------------------------------------------------------------------------------

{"vehicle"
	{on bullet_hit
		{call "robz_asv_bullet"}	; 2026-12-05 owner: "Build the auto smoke out based on plan." (autosmoke2): non-penetrating shell hit test, launcher vehicles only. Was: none
		{call "robz_asv_watch"}	; 2026-12-06 owner: "needs to be stopped if the tank bails or the hull becomes destroyed or damaged" (job autosmoke): drop a pending auto smoke launch if this hit broke the hull or the crew is bailing (launcher vehicles only). Was: none
	}
	{on pierce
		{call "robz_asv_pierce"}	; 2026-12-05 owner: "Build the auto smoke out based on plan." (autosmoke2): penetrating hit test, launcher vehicles only. Was: none
		{call "robz_asv_watch"}	; 2026-12-06 owner: "needs to be stopped if the tank bails or the hull becomes destroyed or damaged" (job autosmoke): drop a pending auto smoke launch if this hit broke the hull or the crew is bailing (launcher vehicles only). Was: none
	}
	{on blast_hit
		{call "robz_asv_blast"}	; 2026-12-05 owner: "Build the auto smoke out based on plan." (autosmoke2): blast energy test, launcher vehicles only. Was: none
		{call "robz_asv_watch"}	; 2026-12-06 owner: "needs to be stopped if the tank bails or the hull becomes destroyed or damaged" (job autosmoke): drop a pending auto smoke launch if this hit broke the hull or the crew is bailing (launcher vehicles only). Was: none
	}
	{on "robz_auto_smoke_vehicle"	; 2026-12-05 owner: "Build the auto smoke out based on plan." (autosmoke2): the ON/OFF button on a vehicle without launchers. A launcher vehicle runs its own toggle first (lower level, adds robz_asv_has), so this stays quiet there
		{if not tagged "robz_asv_has"
			{damage_report "body" "component/robz_asv_no_launcher"}	; 2026-12-05 owner: "Are all the actions have proper descriptions now?" "And are localized": text moved to localization dlg_ingame/mod/component.inc, was the plain text No smoke launchers: no auto smoke
		}
	}
}
