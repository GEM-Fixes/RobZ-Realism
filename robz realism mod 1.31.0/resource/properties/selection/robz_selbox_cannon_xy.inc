; robz_selbox_cannon_xy.inc: the cannon selection marks (active and selected) of tools/selbox.
; 2026-12-04 selbox (owner: "bren tripod is off center but otherwise looks good")
(include "robz_selbox_decal_xy.inc" name("selection_active") tex(%tex) sx(%sx) sy(%sy) ox(%ox) oy(%oy) )
(include "robz_selbox_decal_xy.inc" name("selection_selected") tex(%tex) sx(%sx) sy(%sy) ox(%ox) oy(%oy) )

; as the base cannon.inc: the arrow over a linked gun
{bone "visor"
	(include "linked.inc" off(0) scale(0.7))
}
