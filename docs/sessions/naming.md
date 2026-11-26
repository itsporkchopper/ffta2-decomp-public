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

Two helper batches have 23 function candidates. Their combined
preview covers 55 C sources, including three exact overlaps with
Scope03 (de01049a). Helpers04 has final independent approval for
14 names. Helpers03 is completing independent review.

The sort-key follow-up archives eleven holds (297cc913). Sixteen
sprite and unit-list functions are in the next scoped investigation.

All 7626 functions and 1508502 code bytes match latest main.
Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.
Root owns native checks, Git, config, caches, and docs. Investigators
write ignored evidence.
