# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Main bd74064b landed two ClanPub functions, nine menu widget functions
and 64 scoped bindings. The ROM gate verified 31 source hashes, 11
function extents and 538 data exports (b78eb588). All 7626 functions and
1508502 code bytes match. ROM SHA-1
7ec7646c527be6af87e3c7ab0ed454f952842001. The refreshed asm resolves
MenuWidget_GetListPresetCode and its gMenuWidgetListPresetFirstRecordType
literal.

Coverage is 4667/9966 global symbols, 4642 registry entries, 4257 canonical
rows (4162 accepts, 95 drops), and 11715 scoped bindings across 81 maps
(beb6fe94). OV007 has 193/295 functions and 65/93 data names. Scope64
reproduced 355 edits, including 22 whole fields and eight associated
tags. Two scope owners needed no edits, and 145 declarations were retained.

At 331700f5 the first preset record type byte landed after the anonymous
split ROM proof (d2ce5231). The two-byte tail remains anonymous (682a78fc).
The latest linked baseline is linked_baseline_bd74064b.json (048ffde0)
under ov007_clan_preset_round_01/. Widget functions are under
ov007_widget_grid_round_02/.

The 226c mixed data owner remains 24 bytes. Future 16+6+2 semantics
(c66810ec, c2c6d097) and copied DSD (0fce0385) passed. Two true consumer
sources plus the display-variant source are bridged to bd74064b (27a22c8e);
current linked bounds are fa0a3e36. Refresh the copied DSD, exact staged
guard and independent review before installation. Retain the two-byte
anonymous tail, source base and bias. Canonical BSS row345 stays held.

Continue fresh OV007 names using names.py next; the round has a tracked
hold screen and current ranked outputs. Root owns native checks, Git,
config, caches and docs. Investigators write ignored evidence.
