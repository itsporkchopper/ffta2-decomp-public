# Naming campaign

Goal active. Production changes use agent/naming.
Evidence is under build/research/names/naming-pass1/.

Latest main dc2904a5 landed 17 OV007 functions, 12 data names and
100 scoped bindings. The ROM gate verified 51 sources, 17 function extents,
and 537 tracked data exports (ce663f57). All 7626 functions and 1508502
code bytes match. Original ROM SHA-1 7ec7646c527be6af87e3c7ab0ed454f952842001.
The refreshed asm cache resolves MenuWidget_RefreshEntryContentPanel.

Coverage is 4655/9965 global symbols, 4630 registry entries, 4245 canonical
rows (4150 accepts, 95 drops), and 11651 scoped bindings across 80 maps
(57d0d691). OV007 has 182/295 functions and 64/92 data names.

Evidence is under ov007_widget_flow_round_01/. The linked baseline
linked_baseline_dc2904a5.json (58a9b121) covers 537 data exports.
Scope100 reproduced 506 edits in ten sources, with 32 fields, two
macro captures and 111 retained declarations. The panel update matched
after both edit groups. Two function roles and five data roles remain open.

The 28e6 preset owner has a conditional 1+2 byte split lead (255f7f1a).
The original index bias and two-byte anonymous tail are required.
Source bridge f775089b pins all three consumers at dc2904a5. Refresh
the exact stage, namespace, relocation and installed DSD proofs before
the anonymous ROM gate and byte alias. Canonical BSS row345 stays held.

At 673a0e20 the 2968 BSS split landed as a four-byte indexed-message-host
pointer and four-byte tail, with the adjacent 20-byte owner preserved.
Continue with high-reference OV007 names using names.py next. Root owns
native checks, Git, config, caches and docs. Investigators write ignored
evidence.
