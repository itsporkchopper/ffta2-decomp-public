# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main 9f8c8273. Two unit-sort comparator names and 97 scoped
bindings landed with 24 exact source hashes, two function bounds,
all 20 OV011 data exports, and ROM equality (8c27cb6e).

The preceding gate at 8ae84214 landed nine OV011 list/sprite
functions and gMenuConstructedUnit, with twelve source hashes
and nine original function bounds (c45c4060). The 284-byte Unit
record keeps an adjacent anonymous 16-byte span.

Coverage is 3688/9961 named symbols, 3663 registry entries, 3278
canonical rows (3183 accepts and 95 drops), and 8572 scoped
bindings across 51 maps.

Nine sprite-context, task, heap and queue function names passed
independent review (27aefa76). The existing 36-byte runtime
header at 02143ca8 is in independent review. Its separate callback
and scene identity remain held. Scope03 current briefs and deeper
comparator-key research are underway.

All 7626 functions and 1508502 code bytes match latest main.
Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.
Root owns native checks, Git, config, caches, and docs. Investigators
write ignored evidence.
