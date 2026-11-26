# OV011 menu sprite heap ID

The four bytes at 0x02143dfc store the raw heap ID supplied by task
initialization. The animation allocator and Task_Create consume that
word as a heap ID. The existing source types and calling convention
remain in place.
[Independent review](ov011_party_dfc_boundary_01_report.md)
[Exact bounded name](ov011_party_dfc_boundary_01_reviewed.tsv)

The boundary at 0x02143e00 keeps the trailing 32 bytes anonymous.
The installed DSD fixture compared all 238 emitted objects and 2,226
normalized relocations. The symbol extents and assembly lookups
changed only at the reviewed span.
[Isolated boundary check](ov011_party_dfc_boundary_01_root_preview_receipt.json)
[Evidence archive](ov011_party_dfc_boundary_01_archive.json)
