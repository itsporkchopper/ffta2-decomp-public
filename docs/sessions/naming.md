# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main eb589e6f landed 10 OV007 functions, 11 data names and
94 scoped names. The ROM gate checked 37 sources, 10 function extents
and 472 data exports (7447e48b). All 7626 functions and 1508502 code
bytes match. Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.

Coverage is 4506/9961 global symbols, 4481 registry entries, 4096
canonical rows (4001 accepts and 95 drops), and 11011 scoped names
across 73 maps (c7581b5a). OV007 has 76/295 functions and 21/88 data names.

The latest scope review rebuilt all 375 edits over eight files and
accounted for 124 retained declarations. Scope edits preceded the
preview collector alias in MenuWidget_SetupUnitPreviewList.c. This
round leaves six entry/state wrappers and three data roles open.
The data holds are the 80-byte and 24-byte objects with open tails
and the 16-byte transition with an open panel operation.

At 229dc814 11 OV007 functions, nine data names and 49 scoped names
landed (181408ec). Four function labels and three data labels remain
open in that frontier, including the dual-overlay call and shared BSS.

The current linked baseline is clan_pub_lists_round_01/linked_baseline_eb589e6f.json
(6c23942c). The refreshed asm cache uses landed aliases. Continue with
OV007 high-reference callbacks and their data using names.py next.
Root owns native checks, Git, config, caches and docs. Investigators
write ignored evidence.
