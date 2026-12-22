; robz_bullet_spent.inc: the spark and dust of a round with no penetration left, on what it hits. This copy holds no handler.
; 2026-12-22 owner: "Build both" (asked: sparks and dust for bullets out of penetration). Was: no file.
; AS64 loads as64/resource/set/interaction_entity/robz_bullet_spent.inc in place of this file; the handlers {on "bullet_spent"} are there.
;   Only AS64 calls that event. A handler here would take one of the 255 events a unit may have in the original game, and some tanks
;   are at 253 (N-793).
(define "robz_bullet_spent_as64"	; no caller: keeps the file from being empty
	{con "robz_bullet_spent.inc: the handlers are in the as64 folder"}
)
