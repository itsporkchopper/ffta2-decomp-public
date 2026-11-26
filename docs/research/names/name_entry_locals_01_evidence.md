# Name Entry scoped naming

The reviewed map names 45 parameters, 14 locals, 15 private types, and
30 fields across 21 functions. One associated struct tag also changed.
Of 202 declaration observations, 97 retain their original names.
[Exact scope map](name_entry_locals_01_map.tsv)
[Declaration accounting](name_entry_locals_01_author_declaration_accounting.json)

Global renames changed references in six of these functions before the
scoped pass. All 202 declaration entries were byte-identical across that
stage. The native checks and both scratch and applied source hashes
agree for the 492 scoped identifier edits.
[Source bridge](name_entry_locals_01_source_alias_bridge.json)
[Root scratch check](name_entry_locals_01_rebind_check_receipt.json)
[Root application](name_entry_locals_01_rebind_apply_receipt.json)

The independent review reconstructed all 21 scratch files. The second
review checked 30 field spans and retained the original signedness,
gate ordering, and hidden operands.
[Independent review](name_entry_locals_01_report.md)
[Field and type review](name_entry_locals_01_name_entry_locals_01_field_peer_b1_report.md)
[Evidence archive](name_entry_locals_01_archive.json)
