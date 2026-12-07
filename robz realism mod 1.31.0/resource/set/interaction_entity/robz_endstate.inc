; ============================================================================================================
; robz_endstate.inc - the end-state popups: one clear line per vehicle when it dies or its crew leaves
;   (RobZ Realism 1.31.0, AS64)
; ============================================================================================================
; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and
;   its about to die." and "knocked out can pop up after hull destroyed" (job popfix1, diagnosis popup1).
;   New file, defines only; included by entity.set right after robz_crash.inc, before every caller (vehicle.inc,
;   tank.inc and its tank/ includes, cannon.inc, robz_karl.inc). Was: each death path printed its own words
;   ("Knocked out", "Destroyed beyond repair", "Ammunition fire: knocked out", "crew bailing" in red or white,
;   "Burnt out", ...), and a later hit on a wreck could still print a knock-out line.
;   Records: E:/arsenal-tmp/wave23/popfix1.records.md, diagnosis E:/arsenal-tmp/wave23/popup1.records.md
;
; Text and guards only: no chance, damage or timing value is changed by this file or its callers.
; Everything in this file needs an in-game test [T].
;
; HOW THE POPUP WORKS (engine, read only)
;   {damage_report "<part tag>" "<key or text>"}: shown to the local player for his own units only, 5 s.
;   A second line on the same entity and the same part tag within 1 s REPLACES the first one.
;   The end lines below use their own part tags, so no other hit line can replace them:
;     end        the one end line of the vehicle (a later wreck line within 1 s replaces a knock-out line:
;                the final state wins)
;     end_fire   "Wreck On Fire", so it never replaces the end line
;   Texts are keys in localization/dlg_ingame/mod/component.inc (component/robz_end_*), colour in the text.
;
; THE LINES
;   key                          colour   text                                  define
;   component/robz_end_ko        red      Knocked Out: Crew Bailing             robz_end_ko
;   component/robz_end_fire      orange   Knocked Out: On Fire, Crew Bailing    robz_end_fire
;   component/robz_end_bail      yellow   Crew Bailing: Vehicle Intact          robz_end_bail
;   component/robz_end_abandoned grey     Abandoned: Can Be Recrewed            robz_end_abandon_check
;   component/robz_end_wreck     red      Destroyed: Wreck                      robz_end_wreck
;   component/robz_end_wreck_fire orange  Wreck On Fire                         robz_end_fire (on a wreck)
;
; TAGS (no flags)
;   robz_end     the vehicle has its end line (knock-out, fire knock-out or wreck): no other end line but the
;                wreck line and the wreck fire line
;   robz_end_w   the wreck line was shown (once per vehicle)
;   robz_eab     the abandoned line was shown; cleared by a new bail or when a crew is aboard again
;
; ALERTS (ROBZ-ALERT, console and game.log)
;   robz_end_ko_on_dead     a knock-out line was asked on a vehicle that already has its end line: no popup.
;                           Expected often in play (later hits on a wreck): a log of the old bug, not an error.
;   robz_end_bail_on_dead   an intact-bail line was asked on a vehicle that is knocked out or destroyed: no popup.
; ============================================================================================================


; ------------------------------------------------------------------------------------------------------------
; KNOCK-OUT
; ------------------------------------------------------------------------------------------------------------

; robz_end_ko: the vehicle is knocked out and the crew leaves. Once per vehicle.
(define "robz_end_ko"
	{if tagged "robz_end"
		{con "ROBZ-ALERT robz_end_ko_on_dead: a knock-out popup was asked on a vehicle that already has its end line, no popup, in robz_endstate.inc robz_end_ko"}
		else
		{tags add "robz_end"}
		{tags remove "robz_eab"}
		{damage_report "end" "component/robz_end_ko"}
	}
)

; robz_end_fire: the vehicle is knocked out by fire and the crew leaves. On a wreck (robz_end_w) only the
;   "Wreck On Fire" line, on its own part tag. On a vehicle already knocked out but not yet a wreck: nothing
;   (its wreck line follows; no alert, a second fire cause on a dying vehicle is normal, for example the
;   vehicle burn called inside the burn-out).
(define "robz_end_fire"
	{if tagged "robz_end_w"
		{damage_report "end_fire" "component/robz_end_wreck_fire"}
		else not tagged "robz_end"
		{tags add "robz_end"}
		{tags remove "robz_eab"}
		{damage_report "end" "component/robz_end_fire"}
	}
)


; ------------------------------------------------------------------------------------------------------------
; CREW LEAVES, VEHICLE INTACT
; ------------------------------------------------------------------------------------------------------------

; robz_end_bail: the crew bails out of a vehicle that is not knocked out. Never on a dead vehicle.
(define "robz_end_bail"
	{if tagged "robz_end"
		{con "ROBZ-ALERT robz_end_bail_on_dead: an intact-bail popup was asked on a vehicle that already has its end line, no popup, in robz_endstate.inc robz_end_bail"}
		else tagged "destroyed"
		{con "ROBZ-ALERT robz_end_bail_on_dead: an intact-bail popup was asked on a vehicle tagged destroyed, no popup, in robz_endstate.inc robz_end_bail"}
		else
		{tags remove "robz_eab"}
		{damage_report "end" "component/robz_end_bail"}
	}
)

; robz_end_abandon_check: no crew able to work the vehicle, and it is not knocked out or destroyed: say once
;   that it can be recrewed. Callers: tank.inc 0.5 s after the pierce crew kill rolls (after a same-hit
;   knock-out has set its tag), and tank/general_scripts_defines.inc crew_bail_timer where select comes back.
;   A crew aboard again clears robz_eab, so the line can show again after a later loss.
(define "robz_end_abandon_check"
	{if not operatable
		{if not tagged "robz_end"
			{if not tagged "destroyed"
				{if not tagged "robz_eab"
					{tags add "robz_eab"}
					{damage_report "end" "component/robz_end_abandoned"}
				}
			}
		}
	else
		{tags remove "robz_eab"}
	}
)


; ------------------------------------------------------------------------------------------------------------
; WRECK
; ------------------------------------------------------------------------------------------------------------

; robz_end_wreck: the vehicle is a wreck (mp_destroy, explosion). Once per vehicle. Sets robz_end at once, so a
;   knock-out line asked in the same moment or later (a spall row one tick after the wreck, a hit on the wreck)
;   gives only the robz_end_ko_on_dead alert. The tag destroyed still comes 2 s later from mp_destroy (unchanged).
(define "robz_end_wreck"
	{if not tagged "robz_end_w"
		{tags add "robz_end_w"}
		{tags add "robz_end"}
		{damage_report "end" "component/robz_end_wreck"}
	}
)
