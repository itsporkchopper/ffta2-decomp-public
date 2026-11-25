# CharaMake scoped naming

The reviewed map names 38 locals, six private types, ten fields, and two
parameters across ten translation units. Thirty-nine declaration rows stay
raw. The changes cover 322 identifier tokens. No associated tags were renamed.

The independent reviewer reconstructed all ten generated files, reversed the
322 edits, and confirmed the original hashes. The native check passed in all
ten files. The applied source hashes agree with the independently reviewed
scratch files. [Scope map](charamake_locals_01_map.tsv)
[Native check](charamake_locals_01_rebind_check_receipt.json)
[Application check](charamake_locals_01_rebind_apply_receipt.json)

In `CharaMake_HandleChoiceStepWindowMessage`, `advanceInputBits` starts with
the result of `Pad_GetPressed()`, which can already equal 1. The explicit
assignment of 1 requires touch flag bit 2 and a valid touch position.
[Author clarification](charamake_locals_01_advance_input_evidence_precision.json)
[Independent clarification](charamake_locals_01_independent_sdk_early_evidence_precision.json)

[Semantic plan](charamake_locals_01_semantic_plan.json)
[Field spans](charamake_locals_01_field_spans.json)
[Held declarations](charamake_locals_01_holds.json)
[Early review](charamake_locals_01_independent_sdk_early_report.md)
[Final review](charamake_locals_01_independent_sdk_final_report.md)
[Reconstruction proofs](charamake_locals_01_independent_sdk_final_proofs.json)
[Preserved evidence manifest](charamake_locals_01_independent_sdk_final_durable_requirements.json)
