# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main 8976e493. Twenty-four OV011 function names, five transition
presets, and 176 Title and Staff Roll bindings landed after six earlier
OV011 data names. Latest proof ac32af8b covers all 60 affected sources,
24 linked function bounds, 18 linked data exports, and ROM equality.

Current coverage is 3672/9959 named symbols, 3647 registry entries,
3262 canonical rows (3167 accepts and 95 drops), and 8475 scoped
bindings across 50 maps.

Four further OV011 data names are waiting on the full ROM gate.
They cover two DSL keys, the sprite context, and its four-byte heap
ID. All ten affected sources match (546da92c). The reviewed DSD
boundary retains the anonymous 32-byte tail. After this gate, expect
3676/9960 named symbols, 3651 registry entries and 3266 canonical rows.

Investigation of the 300-byte export at 02143ccc proved a 284-byte
unit record followed by mixed menu state. The isolated layout
fixture for the prospective split passed (15de7e57). No alias or
production boundary is applied there. The historical bt_status hold
still requires a qualified identity.

All 7626 functions and 1508502 code bytes match latest main.
Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.
Root owns native checks, Git, config, caches, and docs. Investigators
write ignored evidence.
