; robz_selbox_decal_off.inc: one selection mark (a ground decal) sized per unit by tools/selbox.
; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it.")
; args: name (view tag), tex (the .ebm of a size class), sx (PreScaleX, across), sy (PreScaleY, along), ox (PreShiftX, units, + = forward).
; PreTurn 90 puts the top row of the picture at the front. The fore/aft shift is PreShiftX: the DecalView offset is not turned with the unit.
{DecalView %name
	{visible 0}
	{Sprite %tex
		{Light 1}
		{PreScaleX %sx}
		{PreScaleY %sy}
		{PreTurn 90}
		{PreShiftX %ox}
	}
	{offset 0 0 1}
	{ground}
	{layer alpha}
	{dynamic}
	{useDirection}
	{NoGetShadows}
}
