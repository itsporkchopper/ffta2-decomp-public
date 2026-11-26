# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main 229dc814 landed 11 OV007 functions, nine data names and
49 scoped widget bindings. The ROM gate checked 38 sources, 11 function
extents and 458 data exports (181408ec). All 7626 functions and 1508502
code bytes match. Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.

Coverage is 4485/9961 global symbols, 4460 registry entries, 4075
canonical rows (3980 accepts and 95 drops), and 10917 scoped bindings
across 72 maps (8e2d52f1).

OV007 has 66/295 functions and 10/88 data names. Four selected functions
remain open, including the main call that may resolve to OV007 or OV011.
The 14-byte list transition and 20-byte text-choice message prefixes
have verified bounds. The mixed-context BSS block at 0x02142970 and
other two selected data holds remain open in the frontier record.

At 01771f2b 14 OV007 widget helpers, 13 scene and UI data names and 71
widget bindings landed (aa9569ec). The raw message-request program ID
and three heap preset modes remain open. At db015df5 14 transform
functions, seven data names and 48 graphics bindings landed (e0d797d4).

Current receipts and linked baseline are in clan_pub_frontier_round_01/.
Root owns native checks, Git, config, caches and docs. Investigators
write ignored evidence.
