# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Main 331700f5 names the first OV007 preset record type byte. The two-byte
tail stays anonymous, and the adjacent text-variant count byte stays
bounded at one byte. All 296 installed DSD objects and 1731 relocations
passed, followed by an anonymous original-ROM gate (d2ce5231) and the
final named ROM (f00eb3d2), 538 exports with bounds 682a78fc, and the
fresh linked baseline 331700f5 (c5daa808). SHA-1
7ec7646c527be6af87e3c7ab0ed454f952842001. The refreshed asm shows
the new label at the original 021361d4 literal.

Coverage is 4656/9966 global symbols, 4631 registry entries, 4246 canonical
rows (4151 accepts, 95 drops), and 11651 scoped bindings across 80 maps
(57d0d691, unchanged from dc2904a5). OV007 has 182/295 functions and
65/93 data names. At dc2904a5 the prior widget flow gate (ce663f57)
verified 51 sources, 17 function extents and 537 data exports.

The current working round is ov007_clan_preset_round_01/. Two ClanPub
function names and 64 scoped bindings await independent review. Scratch
scope checks passed across nine files (b4a027b2). A separate Data14
review is documenting whole-owner holds and a possible 226c split lead.
No other data boundaries are authorized. Canonical BSS row345 stays held.

Scope, function and data investigators write ignored evidence. Root owns
native checks, Git, config, caches and docs. Use names.py next and the
round's next_function_packs for subsequent OV007 sources.
