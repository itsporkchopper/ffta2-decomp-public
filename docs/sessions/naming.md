# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main e4269b4a. OV008 landed its last 20 function names and 14 data
names. EFX instance creation landed 81 scoped bindings. The ROM gate
verified 45 exact sources, 20 function extents and 385 data exports
(a436718b). All 70 OV008 functions are named. Twenty data symbols remain.

At 330bf38d, sixteen script functions landed with 18 exact source checks,
16 function extents and 385 data exports (f724665d). Twenty-seven script
candidates stay held. The faster integration gate took 48 seconds.

At 020accc7, Auction Sub and sprite lifecycle landed 25 functions and
199 scoped bindings with a byte-identical ROM (199f9e42). Two numeric
windows stay held. Line selectors distinguish the two Draw f10 fields.

At 22ed1642, DTCM and OV008 landed 44 names with 138 World Map overview
bindings and a byte-identical ROM (0f092df2). Eleven DTCM extents stay held.

Landed coverage is 4224/9961 named symbols, 4199 registry entries,
3814 canonical rows (3719 accepts and 95 drops), and 10285 scoped
bindings across 63 maps.

OV004 data Pack001 has 18 proposals and nine prior-drop resolutions for
peer review. Pack002 has four proposed names and one held BSS tail.
Pack003 has 18 native-checked function candidates, including prior holds.

All ITCM functions are named. Three OV006 data extents remain held.
The nine remaining OV003 holds were rechecked (3f81dcf4).
All 7626 functions and 1508502 code bytes match latest main.
Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.
Root owns native checks, Git, config, caches, and docs. Investigators
write ignored evidence.
