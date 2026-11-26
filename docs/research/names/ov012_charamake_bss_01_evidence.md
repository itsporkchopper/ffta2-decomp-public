# CharaMake state pointer

`gCharaMakeState` names the four-byte pointer at `0x021375c0`.
The generated BSS boundary at `0x021375c4` covers the adjacent
four bytes. Their purpose remains unknown. The pointer's pointee is
allocated separately.
[Reviewed name](ov012_charamake_bss_01_reviewed.tsv)
[Boundary application](ov012_charamake_bss_01_boundary_application.json)

The isolated DSD preview compared 77 objects and 480 normalized
relocations. It preserved the 32-byte BSS section and the existing
successor `gNameEntryWindow` at `0x021375c8`. The boundary was
installed before applying the ordinary alias. All three consumers
passed the native match check.
[DSD preview](ov012_charamake_bss_01_dsd_preview.json)
[Independent fixture review](ov012_charamake_bss_01_independent_fixture.json)
[Native matches](ov012_charamake_bss_01_native_receipt.json)
[Evidence archive](ov012_charamake_bss_01_archive.json)

The full ROM build passed at `74756120`. The linked pointer and
anonymous tail each occupy four bytes, and all 26 OV012 data exports
matched the expected addresses, sizes, and types. The final DSD check
verified all 77 objects and 480 relocations after the alias.
[Full ROM verification](ov012_charamake_bss_01_full_gate.json)
[Post-alias DSD check](ov012_charamake_bss_01_post_alias_dsd_receipt.json)
