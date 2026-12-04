; robz_selbox_decal_xy.inc: one selection mark (a ground decal) sized per unit by tools/selbox.
; 2026-12-04 selbox (owner: "bren tripod is off center but otherwise looks good")
; args: name (view tag), tex (the .ebm of a size class), sx (PreScaleX, across), sy (PreScaleY, along), ox (PreShiftX, units, + = forward), oy (PreShiftY, units, along the model Y axis).
; PreTurn 90 puts the top row of the picture at the front. The shifts are PreShiftX and PreShiftY: the DecalView offset is not turned with the unit.
{DecalView %name
	{visible 0}
	{Sprite %tex
		{Light 1}
		{PreScaleX %sx}
		{PreScaleY %sy}
		{PreTurn 90}
		{PreShiftX %ox}
		{PreShiftY %oy}
	}
	{offset 0 0 1}
	{ground}
	{layer alpha}
	{dynamic}
	{useDirection}
	{NoGetShadows}
}
