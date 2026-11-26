# OV011 DSL resources and sprite context

The three names identify the BtStatus and Help resource keys passed to
the localized DSL loader and the global pointer to the menu sprite
resource cache and animation manager. The pointer's allocation, task
updates, accessors, and final free and clear support its role.
[Reviewed names](ov011_party_data_recon_02_reviewed.tsv)
[Independent review](ov011_party_data_recon_02_report.md)
[Loader transfer evidence](ov011_party_data_recon_02_author_abi_site_precision.json)
[Evidence archive](ov011_party_data_recon_02_archive.json)

The resource keys retain their exact storage and zero suffix bytes.
The historical BtStatus scene hold stays separate from the key.
The 300-byte unit construction export remains held. The original
36-byte BSS hold is retained in the research history alongside the
separately reviewed split.
[Preserved research holds](ov011_party_data_recon_02_author_unresolved.tsv)
[Bounded heap-ID evidence](ov011_party_dfc_boundary_01_evidence.md)

The full ROM build at `a14bc547` verified ten source hashes and all 19
OV011 linked data exports. It reproduced the original ROM byte for byte.
[Full ROM verification](ov011_party_data_recon_02_full_gate.json)
