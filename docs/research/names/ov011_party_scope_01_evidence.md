# Party Menu scoped naming

The reviewed map names 9 parameters, 72 locals, 40 private types, and
108 fields across 16 functions. Six associated tags also changed.
Of 536 recorded declarations, 301 retain their original spellings.
[Exact map](ov011_party_scope_01_map.tsv)
[Independent reconstruction](ov011_party_scope_01_report.md)
[Field audit](ov011_party_scope_01_field_independent_sdk_report.md)

The global renames changed references in six of these files before the
scoped pass. All 536 declaration entries were identical across that
stage. The scratch and applied sources match the independent projection
of 1,450 identifier edits and passed token, AST, and native checks.
[Global reference bridge](ov011_party_scope_01_source_alias_bridge.json)
[Scratch check](ov011_party_scope_01_rebind_check_receipt.json)
[Applied source check](ov011_party_scope_01_rebind_apply_receipt.json)

In `PartyMenu_ProcessTask`, `messageId` describes the local message-phase
access to offset `0x5f0`. The choice task also writes its result to that
physical slot in a separate phase. The per-file name describes the
message writes and constructor read.
[Phase qualification](ov011_party_scope_01_author_phase_precision_phase_alias_precision.md)
[Evidence archive](ov011_party_scope_01_archive.json)

The full build at `965ca6bf` reproduced the original ROM byte for byte
and verified all 16 scoped source hashes. A linked-export check also
verified that the 30 previously renamed functions and all 18 OV011 data
exports kept their addresses, sizes, and types.
[Full ROM verification](ov011_party_scope_01_full_gate.json)
[Linked exports](ov011_party_scope_01_post_scope_linked_exports.json)
