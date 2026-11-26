# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main a03963f3 landed nine globals and 41 Auction Sub scoped
bindings. The globals name World Map depth storage, four EventScript
opcodes, three Auction table readers and the sub-BG tilemap update queue.
The ROM gate checked 25 source hashes, eight function extents and 425
data exports (e7c8e0c1). All 7626 functions and 1508502 code bytes match.
Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.

Coverage is 4393/9961 global symbols, 4368 registry entries, 3983
canonical rows (3888 accepts and 95 drops), and 10660 scoped bindings
across 68 maps (a3f98de1).

World Map has names for all 59 data symbols and 108/116 functions. The
remaining eight functions, 11 Auction labels, 15 Name Entry and 10
Wireless labels have explicit evidence gaps in overlay_frontier_01_held.tsv.
Seven EventScript cases have unresolved unit property or slot bit roles.
OV005 has 73/74 functions and 14/15 data labels named. The per-area flag
query, six bytes of the 22-byte counter preset and the upper word of the
shared main 8-byte value remain unclassified.

At 230bf757 two numeric-window handlers and their transition tables,
the six-choice flag query and 39 wireless bindings landed (c14f1fcd).
At 2dbd810e 31 Auction Sub and main aliases landed (3276121c).

The current review outputs and the fresh main reference ranking are in
near_complete_round_01/. Use the ranking with the current registry and
prior holds when selecting the next main batch. Root owns native checks,
Git, config, caches and docs. Investigators write ignored evidence.
