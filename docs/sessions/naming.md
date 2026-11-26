# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main a5ef7591 landed 12 OV007 functions, 10 data names and
63 scoped names. The ROM gate checked 36 sources, 12 function extents
and 485 data exports (e75b8581). All 7626 functions and 1508502 code
bytes match. Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.

Coverage is 4528/9961 global symbols, 4503 registry entries, 4118
canonical rows (4023 accepts and 95 drops), and 11074 scoped names
across 74 maps (d407266b). OV007 has 88/295 functions and 31/88 data names.

Latest evidence is in ov007_callbacks_round_01/. The linked baseline
linked_baseline_a5ef7591.json (e5c2ddc2) covers all 485 data exports.
The latest scope review reproduced 278 edits and preserved 100 declarations.
The scoped row-visibility edits preceded its table alias. Two older
shared-callback holds and one visibility-group hold have exact resolutions.

Two data boundary candidates cover 240+6 and 14+6 bytes. The isolated
DSD preview checked 296 objects and 1731 relocations (e1e400b0).
Boundary follow-up proposes names for both heads and tails (7080799f);
the five-source current bridge (77cb39dd) binds the post-alias inputs.
The four names still need independent semantic review and guarded split
installation with a fresh native and linked ROM proof.

At eb589e6f 10 OV007 functions, 11 data names and 94 scope names
landed (7447e48b). Continue with the boundary candidates and remaining
high-reference OV007 functions and data via names.py next.
Root owns native checks, Git, config, caches and docs. Investigators
write ignored evidence.
