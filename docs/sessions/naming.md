# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main 9325e7d5. Auction OV004 landed 22 data names, including 12
append-only resolutions preserving exact old drops. Both C sources and
385 linked exports verified on the byte-identical ROM (cf69ea11).
OV004 has 47 named data symbols and two held data addresses.

At e4269b4a, OV008 landed its last 20 functions and 14 data names, and
EFX landed 81 scoped bindings. The gate verified 45 exact sources and
385 data exports (a436718b). All 70 OV008 functions are named.

At 330bf38d, sixteen script functions landed with 18 exact source checks
(f724665d). Twenty-seven candidates stay held. The faster gate took 48s.

At 020accc7, Auction Sub and sprite lifecycle landed 25 functions and
199 scoped bindings with a byte-identical ROM (199f9e42).

Landed coverage is 4246/9961 named symbols, 4221 registry entries,
3836 canonical rows (3741 accepts and 95 drops), and 10285 scoped
bindings across 63 maps.

OV004 functions Pack003 has 11 proposals and seven holds in peer review.
Pack004 has 15 native-checked owners, with fresh exact receivers.
Auction UI has 115 proposed bindings across four files.

All ITCM functions are named. Eleven DTCM and three OV006 extents remain
held. The nine OV003 holds were rechecked (3f81dcf4).
All 7626 functions and 1508502 code bytes match latest main.
Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.
Root owns native checks, Git, config, caches and docs. Investigators
write ignored evidence.
