# Party Menu windows, equipment, roster, and sprites

Thirty reviewed function names describe message and choice windows,
equipment previews and counts, roster entries, cursor input, ability rows,
and sprite update and palette work. Direct construction and caller evidence
supports the shared sprite and palette names.
[First group](ov011_party_recon_01a_reviewed.tsv)
[Second group](ov011_party_recon_01b_reviewed.tsv)

The inventory update is subject to the existing cap and possible failure.
The list-message handler can request its message even when the help-close
gate is clear. The original source and calling conventions are preserved
by identifier substitutions.
[Reason review](ov011_party_recon_01a_reason_precision.json)
[First independent review](ov011_party_recon_01a_report.md)
[Second independent review](ov011_party_recon_01b_report.md)

The role of bank zero remains open. The separate selection and map-view
helper needs a stronger operation-level contract. Prior unresolved
proposals remain in the historical records.
[Bank-zero hold](ov011_party_recon_01a_author_held.tsv)
[Selection hold](ov011_party_recon_01b_author_unresolved.tsv)

The aliases move 30 function source files. All 48 affected sources
passed native comparison.
[Native verification](ov011_party_recon_01_native_receipt.json)
[First evidence archive](ov011_party_recon_01a_archive.json)
[Second evidence archive](ov011_party_recon_01b_archive.json)

The full build at `4fcaafbf` reproduced the original ROM byte for byte.
The gate also checked 48 source hashes and the original linked bounds
of all 30 renamed functions.
[Full ROM verification](ov011_party_recon_01_full_gate.json)
