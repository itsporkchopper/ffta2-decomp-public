# Constructed menu unit storage

The 284-byte Unit record is constructed from script-indexed
configuration. The entry builder appends it in the existing mode-1
path and hands the resulting menu entry to ItemInfo and sprite setup.
Two roster loops use the same Unit stride. The first word after the
record belongs to the menu context, at 0x02143de8. The separate 16-byte
span stays anonymous because some of its bytes still lack established
roles.
[Exact name review](ov011_party_ccc_prefix_01_report.md)
[Boundary contract](ov011_party_ccc_prefix_01_author_boundary_contract.json)
[Original eligibility review](ov011_party_ccc_prefix_01_peer_verdict.json)

An isolated installed DSD run checked 238 objects, 2,226 normalized
relocations, and all 300 byte lookups. The source spelling change
preserves its declarations, including the wider view through the
neighboring context.
[Isolated layout receipt](ov011_party_ccc_prefix_01_root_layout_fixture_post_dfc_receipt.json)
[Source projection](ov011_party_ccc_prefix_01_author_source_ABI_projection.json)
[Evidence archive](ov011_party_ccc_prefix_01_archive.json)
