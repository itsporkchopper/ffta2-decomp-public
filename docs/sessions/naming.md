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

The 300-byte export at 02143ccc holds a 284-byte Unit record followed
by 16 bytes of mixed context state. Review8 sealed the coverage
(664cc776), and the current isolated fixture verified the proposed
boundary (100137a9). The exact prefix name and nine adjacent OV011
function proposals are in review or preparation. No production
change is applied to that export. The historical bt_status hold
still requires a qualified identity.

All 7626 functions and 1508502 code bytes match latest main.
Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.
Root owns native checks, Git, config, caches, and docs. Investigators
write ignored evidence.
