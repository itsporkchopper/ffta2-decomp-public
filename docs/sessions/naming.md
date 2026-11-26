# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main db015df5 landed 14 OV000 transform and graphics functions,
seven Shop, Item Menu and audio data names, and 48 graphics and effects
bindings. The ROM gate checked 53 sources, 14 function extents and 430
data exports (e0d797d4). All 7626 functions and 1508502 code bytes match.
Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.

Coverage is 4438/9961 global symbols, 4413 registry entries, 4028
canonical rows (3933 accepts and 95 drops), and 10797 scoped bindings
across 70 maps (bb013852).

OV000 has 29/81 functions named. OV008 has all 70 functions named and
21/35 data names. The Shop main-choice storage has a two-byte tail with
an open role. The EfxMap owner has seven unclassified bytes, and the
other open effects and RTC labels have precise reasons in the data hold
table. The earlier overlay, script and menu holds also have separate
records.

At f52416dc 24 effects and menu names and 89 Name Entry bindings landed
(21446a12). At a03963f3 nine globals and 41 Auction Sub bindings landed
(e7c8e0c1). World Map has names for all 59 data symbols and 108/116
functions.

Current receipts and linked baseline are in data_transform_scope_round_01/.
Root owns native checks, Git, config, caches and docs. Investigators
write ignored evidence.
