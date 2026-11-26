# OV011 transition, resource, and comparator data

The six reviewed names cover the five-pointer window transition table,
one entry texture key, three resource names, and the unit comparator
table. The comparator table contains thirteen callbacks and two null
slots across 60 bytes. The four-byte section gap follows the table.
[Transition and resource reviews](ov011_party_data_recon_01_initialized_reviewed.tsv)
[Comparator review](ov011_party_data_recon_01_sort_reviewed.tsv)

The five separately stored transition records each contain two slots.
Their distinct selector meanings remain unresolved. The descriptor
fields used by the caller occupy bytes 0 through 9, and the caller's
natural ARM32 record size is 12 bytes.
[Unresolved records](ov011_party_data_recon_01_initialized_research_holds.tsv)
[Record layout clarification](ov011_party_data_recon_01_initialized_record_layout_precision.json)

All four affected source files matched natively. The relocations,
binary extents, types, and calling conventions are preserved by
identifier substitutions.
[Native checks](ov011_party_data_recon_01_native_receipt.json)
[Linked data baseline](ov011_party_data_recon_01_linked_baseline.json)
[Exact review decision](ov011_party_data_recon_01_ready_receipt.json)

The full build at `87e0c4da` reproduced the original ROM byte for byte
and verified four source hashes and all 18 linked OV011 data exports.
[Full ROM verification](ov011_party_data_recon_01_full_gate.json)
