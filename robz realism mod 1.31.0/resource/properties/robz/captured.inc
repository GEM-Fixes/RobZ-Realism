; robz captured equipment: the rare round of a captured gun (one place for all captured units)
; defines: captured_rare
;
; 2026-11-29 owner: "Limit all captured equipment to 50 percent chance of one rare round."
; Rare round = APCR / HVAP / APDS, or HEAT where it was the gun's scarce special round; never AP, APHE or HE.
; Applied now: the safe half only. Every captured unit carries ONE rare round; the rounds taken off went to
; its plain AP count, so the stowage total is unchanged.
; Not applied: the 50 % chance. The engine has no way to give or take one item of a vehicle's load by chance:
;   - an inventory {item} line has no chance field (eInventoryBox.cpp:482-531, eStuffObject.cpp:100-116)
;   - no interaction action adds or removes one item; clear_inventory empties the whole box and the fuel
;     (eIA_Actor.cpp:1280-1290); explode_inventory only blasts, it removes nothing (eIA_GameEntity.cpp:1092-1120)
;   - the MP unit sets have no random pick between two defs
; {if rand} itself would be safe (synced, runs in the quant), it just has nothing to act on.
; Resupply: a supply truck or box fills the main gun up to this def's own count (eSupplyZoneExtender.cpp:394-399,
; 459-471), so a truck gives back at most this one round [V code, T in a match].
; To change the count later: edit the {item} count below (0 = no rare round at all).
;
; captured_rare: {item}
;   ammo - the rare round's item tags, as in the def's box
;   e.g. ("captured_rare" ammo("bullet76 rus apcr"))
(define "captured_rare"
	{item %ammo 1}		; 2026-11-29 captured kit: one rare round (owner: 50 % chance of one; chance not possible, see above)
)
