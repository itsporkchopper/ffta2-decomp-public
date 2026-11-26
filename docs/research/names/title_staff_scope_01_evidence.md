# Title and Staff Roll scoped naming

The reviewed map covers 21 parameters, 44 locals, 35 private types, and
76 fields across 18 files. The 20 source snapshots contain 643 recorded
declarations, of which 467 retain their original names. Two Title files
required no edits. The nine macro definitions covered by the review
retain their exact text.
[Exact map](title_staff_scope_01_map.tsv)
[Independent reconstruction](title_staff_scope_01_report.md)

The sequence start call consumes the low eight bits of the sequence
index, while the activity query consumes the full 32-bit value. This
per-call distinction is preserved by the renaming.
[ABI precision](title_staff_scope_01_author_sdk_ABI_width_precision.json)

The scratch and applied sources agree with the independent projection
of all 803 identifier edits. All 18 passed token, AST, and native checks.
[Scratch verification](title_staff_scope_01_rebind_check_receipt.json)
[Applied verification](title_staff_scope_01_rebind_apply_receipt.json)
[Evidence archive](title_staff_scope_01_archive.json)
