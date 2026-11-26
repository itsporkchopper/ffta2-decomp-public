# Staff Roll texture names

Three reviewed names identify the fixed texture basename, the initial
cycling texture basename, and the format string for its replacements.
The original 12-, 12-, and 40-byte exports keep their full extents.
The bytes after each terminator remain uninterpreted. Both affected C
files matched natively.
[Reviewed decisions](staffroll_data_recon_01_reviewed.tsv)
[Native check](staffroll_data_recon_01_native_receipt.json)

Two timing owners stay unnamed. The four-byte export serves as the base
of an indexed view that crosses into the adjacent 216-byte owner. That
owner ends before a 32-byte section gap. The last word's role remains
unproved.
[Unresolved owners](staffroll_data_recon_01_author_unresolved.tsv)
[Linked baseline](staffroll_data_recon_01_linked_baseline.json)

[Author evidence](staffroll_data_recon_01_author_evidence.md)
[Independent review](staffroll_data_recon_01_report.md)
[Evidence archive](staffroll_data_recon_01_archive.json)
