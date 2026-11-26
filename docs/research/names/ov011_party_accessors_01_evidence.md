# OV011 menu unit list and sprite functions

Nine names cover list accessors, setup, script-template unit
construction, entry construction, and projected sprite animation.
The getter and builder data flow supports the MenuUnitList operation
names. The policy word at context offset 0x140 still lacks an
established meaning.
[Reviewed names and held getter](ov011_party_accessors_01_reviewed.tsv)
[Independent review](ov011_party_accessors_01_report.md)

Template-unit initialization uses the roster-property average with
flags zero and then performs the existing record-byte bounds tests.
The original underdeclared animation attachment ABI is preserved.
[Reason clarification](ov011_party_accessors_01_reason_erratum.json)

The accessor projection composes with the independently reviewed
constructed-unit boundary and name. All twelve affected C sources
matched after the nine file moves.
[Constructed-unit evidence](ov011_party_ccc_prefix_01_evidence.md)
[Native matches](ov011_party_accessors_01_native_receipt.json)
[Evidence archive](ov011_party_accessors_01_archive.json)
