# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main a14bc547. Four OV011 DSL resource and sprite names landed
with ten exact source hashes, all 19 data exports, and original ROM
equality (c8b64027). The four-byte heap ID keeps a separate 32-byte
anonymous tail.

The preceding two gates landed six OV011 data names, 24 OV011
function names, five transition presets, and 176 Title and Staff
Roll bindings. The combined proof ac32af8b covers 60 affected
sources, 24 linked function bounds, and all 18 then-current data
exports (8976e493).

Current coverage is 3676/9960 named symbols, 3651 registry entries,
3266 canonical rows (3171 accepts and 95 drops), and 8475 scoped
bindings across 50 maps.

Ten reviewed OV011 names await the full ROM gate. All twelve
affected C files matched (aeb8ab3a), with nine moves. The 284-byte
constructed Unit export keeps a separate anonymous 16-byte tail.
After landing, expected global coverage is 3686/9961.

A 97-binding OV011 scope map passed exact scratch checks in ten
files and is in independent review. The next comparator group has
two supported names and eleven evidence holds in review.

All 7626 functions and 1508502 code bytes match latest main.
Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.
Root owns native checks, Git, config, caches, and docs. Investigators
write ignored evidence.
