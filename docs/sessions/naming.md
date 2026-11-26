# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main 2f696356. Scope03 landed 99 bindings, with 424 exact edits
across nine sources and all 20 OV011 data exports verified (7470fda9).
The ROM matches the original byte for byte.

The preceding gate at e7aa17a3 landed ten sprite lifecycle and runtime
header names. Its 36-byte header and the separate 16-byte state and
32-byte heap-side spans retain their observed extents.

Live coverage is 3698/9961 named symbols, 3673 registry entries,
3288 canonical rows (3193 accepts and 95 drops), and 8671 scoped
bindings across 52 maps.

Both helper batches are applied and await the ROM gate: 23 names,
55 native source matches, 158 C identifier edits and 23 moves
(72f76f8e). The window-hide acceptance preserves its old drop.

Expected coverage after landing is 3721/9961 named symbols, 3696
registry entries, 3311 canonical rows (3216 accepts and 95 drops),
and 8671 scoped bindings. Sprite/list scope and Helpers05 are active.

All 7626 functions and 1508502 code bytes match latest main.
Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.
Root owns native checks, Git, config, caches, and docs. Investigators
write ignored evidence.
