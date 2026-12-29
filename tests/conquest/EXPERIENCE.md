# Conquest experience work log

Base 28fb9bc2d8fe3c1829ff59f320e4aec70ca3cc50 on main. Work on codex/conquest-experience.
The owner approved implementation after the Conquest-Research graphic. Cover all battalions, attached companies and combat sections, including support weapons, cannon and artillery crews. Keep existing skins and kits. Additional formations are optional only for meaningful variety.

experience.json records 760 setting matches in 30 sectors. Each entry gives a profile, evidence type, source keys and interpretation. The percentages are game design estimates for final skill, never measured historical distributions. Study covers 100 distinct formations. Roster uses role estimates. Hold requires a fallback. Preserve sector differences where possible.

Implementation checklist

* Read tests/conquest/check_conquest_data.py for Atlas, Mod, Shop, read_battalions and read_sections. Baseline has 628 named year entries, 41 generic battalions, 642 attached companies and 274 sections including logistics.
* Transfer rus_3_airborne (43), rus_9_guards_airborne (44,45) and rus_48_churchill (42,43) and their supply to rus_guard. The 42 Volga window includes January 1943. A Guards parent alone does not make the 32nd Tank Brigade Guards.
* Use Conquest-only variants. Effective skill is base plus the highest starting rank bonus with score <= 0 in set/ability/veterancy.set. Apply resource/set/multiplayer/units/price_model.inc including weapon tier, team and transport rules. Preserve fixed equipment prices. Avoid altering ordinary multiplayer.
* Validate generated cards, supply, portraits, years, army tags, and costs. Recheck after make_conquest_lists.py. A partial checkout lacks map and localization assets. Full engine spawn testing requires AS64.
