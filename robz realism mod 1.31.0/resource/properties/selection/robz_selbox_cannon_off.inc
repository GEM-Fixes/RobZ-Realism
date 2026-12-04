; robz_selbox_cannon_off.inc: the cannon selection marks (active and selected) of tools/selbox.
; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it.")
(include "robz_selbox_decal_off.inc" name("selection_active") tex(%tex) sx(%sx) sy(%sy) ox(%ox) )
(include "robz_selbox_decal_off.inc" name("selection_selected") tex(%tex) sx(%sx) sy(%sy) ox(%ox) )

; as the base cannon.inc: the arrow over a linked gun
{bone "visor"
	(include "linked.inc" off(0) scale(0.7))
}
