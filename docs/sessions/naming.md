# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main 0c461fa7 landed 17 OV007 functions, four split data names and
134 scoped names. The ROM gate verified 44 sources, 17 function extents
and 487 data exports (d4c89bc4). All 7626 functions and 1508502 code bytes
match. Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.

Coverage is 4549/9963 global symbols, 4524 registry entries, 4139 canonical
rows (4044 accepts, 95 drops), and 11208 scoped names across 75 maps
(3ac3e916). OV007 has 105/295 functions and 35/90 data names.

Current evidence is in ov007_boundary_and_widget_round_01/. Its linked
baseline linked_baseline_0c461fa7.json (d195893e) covers all 487 checked
exports. The intermediate anonymous split ROM passed before the aliases
(6b927720); live DSD installation preserved 296 objects/1731 relocations
(887fd9f4). The final four linked split bounds are recorded at ea40fd45.

The latest scoped review reproduced 922 edits, 53 field spans and one
private macro capture across six files. It narrowed two coordinate names
to renderX/renderY, and kept 327 raw declarations. The three sources with
both edit types matched after scope-first application. Two function roles
remain open in this tranche, including the raw map-control callback.

Continue with other OV007 high-reference data and function owners using
names.py next. At a5ef7591 the prior callback tranche landed 12 functions,
10 data names and 63 scoped names (e75b8581).
Root owns native checks, Git, config, caches and docs. Investigators
write ignored evidence.
