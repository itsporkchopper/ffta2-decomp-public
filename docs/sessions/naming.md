# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main 673a0e20 landed 16 OV007 functions, one BSS pointer name and
64 scoped names. The ROM gate verified 40 sources, 16 function extents,
and 523 tracked data exports (ae0da1dc). All 7626 functions and 1508502
code bytes match. Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.

Coverage is 4626/9965 global symbols, 4601 registry entries, 4216 canonical
rows (4121 accepts, 95 drops), and 11551 scoped names across 79 maps
(a2220a3f). OV007 has 165/295 functions and 52/92 data names.

Evidence is under ov007_bss_host_round_01/. The linked baseline
linked_baseline_673a0e20.json (2fb9ac40) covers 523 data exports. The
2968 BSS split passed actual DSD and byte lookups (42e90224) and the
anonymous intermediate ROM (308b86e2). Final bounds 4155deef verify the
4-byte indexed-message-host pointer, the 4-byte anonymous tail and the
20-byte successor. Canonical row345 remains preserved.

Scope64 reproduced 390 edits in eight files, with 25 whole fields and
97 retained declarations across nine reviewed owners. Two files matched
after both edit groups. Two widget record roles remain open.

At ceff7b07 the callback-detail tranche landed 15 functions, four data
names and 67 scoped names (5b647c9b). Continue with other high-reference
OV007 functions and data using names.py next. Root owns native checks,
Git, config, caches and docs. Investigators write ignored evidence.
