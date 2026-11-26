# Proposed names (2026-11-23)

Historical proposals, with verification decisions recorded separately.
The initial high-confidence pass applied 247 names; these input tables
retain the original symbols so old research remains traceable.
Four agents read matched sources, ROM disassembly and reference counts
for about fifteen minutes each and wrote one row per symbol:

    kind  symbol  proposed_name  confidence (high|medium|low)  evidence

- `A_sdk.tsv`: main 0x02000000-0x0201d9d0 (NitroSDK, MSL, runtime).
- `B_main_low.tsv`: main game code 0x0201d9d0-0x02090000.
- `C_main_high.tsv`: main game code from 0x02090000, and itcm.
- `D_overlays.tsv`: what each overlay is, then names inside them.

Coverage is the most-referenced symbols of each slice, not the whole
slice. Low rows are mechanical names where the game meaning is not
established. SDK names in A and the WM/WH names in D's ov013 rows come
from the agents' recall of the NitroSDK API checked against the code,
not from a reference in the repo. Before applying a name, reread its
evidence; apply through `tools/renames.txt` and the gated build.


## Naming campaign

`verified-2026-11-23.tsv` records independently checked rows, no header:
`kind`, `symbol`, `final_name`, `verdict` (keep/fix/drop), `reason`.
The ledger is an append-only decision history. A later accepted row may
resolve an earlier drop when new evidence closes the recorded gap. Retain
the old drop and link the separately reviewed resolution; accepted rows
keep unique old-symbol identifiers. Historical drop counts therefore include
resolved decisions; currently unresolved symbols exclude later acceptances.
A drop preserves an evidence gap; it is not a name to apply. Symbol names
in evidence may be historical: use `python3 tools/rename.py which NAME`.
`evidence-2026-11-23-sdk-main.md` and
`evidence-2026-11-23-tables-overlays.md` preserve semantic evidence for the
first groups. `locals_heap_map.tsv` and `locals_heap_evidence.md` document
parameter/local/field/helper decisions and their exact scopes. Further verification groups are tracked in
`docs/sessions/naming.md` and `build/research/names/naming-pass1/`.

The scope includes function/global names and parameters, locals and known
structure fields. Renames must describe proven behavior or data ownership;
an address, field offset or unexplained flag number is not a useful name.
Short loop indices and vector components need no cosmetic expansion.
Change identifiers only, retaining types, layout, declarations and logic.
Apply cross-tree names through `tools/rename.py`, run the selftests, and
land only through the original-ROM SHA-1 gate. A build proves unchanged
output; independent semantic review establishes whether the names are right.

## Evidence corrections

[Allocator contract erratum](allocator-contract-erratum-2026-11-24.md) corrects three Script12 alignment subclaims while preserving the historical reports, accepted names and ledger.

[EFX tracker history correction](efx_extra_06_independent_history_erratum.md) records the earlier research drop and paired cleanup proof. [Unit reason corrections](unit_extra_01_independent_erratum.md) narrow the compact initialization and no-actor placement contracts. [Checkpoint 25 evidence](evidence-2026-11-24-efx-node-unit.md) preserves the original reports, independent reviews and remaining leads.

[Unit capture-count erratum](unit_extra_02_independent_erratum.md) distinguishes the initial and complete source captures. [Checkpoint 26 evidence](evidence-2026-11-24-unit-efx-elements.md) preserves all original reports, independent reviews and remaining leads; exact research closures accompany it in [EFX hold evidence](efx_extra_07_prior_hold_resolution.json) and [Unit lead evidence](unit_extra_02_research_lead_closures.json).

[Unit cost reason correction](unit_extra_03_independent_erratum.md) preserves the exact BattleCalc forwarding contract. [EFX update ordering correction](efx_extra_08_independent_erratum.md) preserves accumulator advancement before emission suppression. [Checkpoint 27 evidence](evidence-2026-11-24-unit-efx-runtime.md) includes complete reports, leads and exact historical/provenance companions.

[Checkpoint 28 evidence](evidence-2026-11-24-unit-extra04.md) preserves the full Unit operation and scoped-binding reports, all remaining leads, and exact historical receipts. [Scoped bindings](unit_locals_05_map.tsv) retain the final 200-declaration selection; [selection history](unit_locals_05_independent_chronology_receipt.json) preserves clear-only row counts, the two useful half locals and the corrected replay input paths.

[Processed-cell counter correction](ui_extra_01_independent_errata.md) records callbacks returning zero before the render skip. [Checkpoint 29 evidence](evidence-2026-11-24-ui-lists-loads.md) preserves all UI reports, remaining leads and historical closures. [Scoped bindings](ui_locals_01_map.tsv) contain 310 primary rows; [scope chronology](ui_locals_01_independent_chronology.md) records 22 linked record tags, all three draft-map stages and the two processed-cell naming corrections. Compiler input and backend receipts remain separate historical records.

[Checkpoint 30 evidence](evidence-2026-11-24-ui-registry-render.md) preserves the UI registry/render and actor animation reports and remaining leads. [UI sort correction](ui_extra_02_independent_erratum.md) records parented-entry collection before prefix sorting. [Unit name and reason corrections](unit_extra_05_independent_erratum.md) narrow vertex-color behavior, override gates, loader return paths and callback data. [UI scoped bindings](ui_locals_02_map.tsv) add 146 primary rows; [scope chronology](ui_locals_02_independent_chronology.json) preserves the discarded two-flag draft and 11 linked record tags as a separate metric.

[Checkpoint 31 evidence](evidence-2026-11-24-ui-ops-unit-bindings.md) preserves complete UI operation and actor scope reports, remaining leads and historical records. [Actor scoped bindings](unit_locals_06_map.tsv) add 151 primary identities and five linked tags counted separately. [UI selection history](ui_extra_03_early_component_chronology.json) records the root-filter correction before freeze; [ABI evidence](ui_extra_03_abi_proofs.json) preserves the literal tail adapter, omitted matrix operand and ignored queue status. [Number formatting history](ui_extra_03_number_reason_chronology.json) distinguishes nonnegative input from unchecked width arithmetic.

[Checkpoint 32 evidence](evidence-2026-11-24-unit-ops-ui-bindings.md) preserves actor operation and UI scope reports, retained leads and exact preselection history. [UI scoped bindings](ui_locals_03_map.tsv) add 444 primary identities, with ten linked tags counted separately. [Field audit](ui_locals_03_field_audit.json) checks actual ARM offsets and widths; [selection chronology](ui_locals_03_plan_chronology.json) retains four raw list fields and the timing-unit correction. [Unit history](unit_extra_06_independent_history.json) preserves the mixed-rate hold and stronger rate/pulse closures, including gated palette restoration and buffer-ownership limits.

[Checkpoint 33 evidence](evidence-2026-11-24-unit-bindings-ui-ops.md) preserves 34 UI operation names, actor binding reports and both held UI investigations. [Actor scoped bindings](unit_locals_07_map.tsv) add 242 primary identities and 14 linked tags counted separately. [Count erratum](unit_locals_07_manifest_count_erratum.json) and [chronology](unit_locals_07_chronology.json) retain the frozen summary correction and bounded macro type-token proof. [UI prior leads](ui_extra_04_prior_leads_closure.json) preserve the six original research rows in four unchanged tables; [ROM context precision](ui_extra_04_rom_context_precision.json) distinguishes BSS bounds from initialized bytes.

[Checkpoint 34 evidence](evidence-2026-11-24-ui-bindings-unit-tasks.md) preserves 24 Unit task names and 275 UI primary bindings, with eight linked tags counted separately. [Final UI plan](ui_locals_04_final_semantic_plan.json) and [field audit](ui_locals_04_field_audit.json) retain the corrected byte/record counter roles and actual field offsets; the initial 276-binding plan remains separately preserved by [chronology](ui_locals_04_plan_chronology.json). [Native parser precision](landing34_ui_native_parser_precision.json) distinguishes all 34 successful compiler workers from the original failing result parser. [Unit history](unit_extra_07_history_closure.json) embeds both exact old Script05 research rows and their stronger presentation-only closures; [Unit chronology](unit_extra_07_chronology.json) preserves six Reload-to-Switch name corrections and the original evidence stages.

[Checkpoint 35 evidence](evidence-2026-11-24-unit-bindings-ui-operations.md) preserves 31 UI operation names and 378 Unit primary bindings across 24 owners. [Unit scope history](unit_locals_08_history.json) and [prefix history](unit_locals_08_render_prefix_history.json) retain the 377-to-378 decision: all 20 bytes support a record-prefix name, while the separate eight-byte position field remains raw. [Type capture plan](unit_locals_08_macro_capture_plan.json) proves 48 separately counted tags, including three connected forward declarations. [UI macro proof](ui_extra_05_macro_proofs.json) retains two same-global function captures and their seven calls with unchanged per-file types; [ABI proof](ui_extra_05_abi_proofs.json) preserves hidden register forwarding and ignored selectors. [UI retained holds](ui_extra_05_retained_holds.json) embeds the original seven tables and keeps both new and all earlier holds.

[Checkpoint 36 evidence](evidence-2026-11-24-unit-action-ui-bindings.md) preserves 21 Unit operation names and 135 UI primary bindings across 28 owners, with ten associated tags counted separately. [UI scope plan](ui_locals_05_semantic_plan.json) and [field audit](ui_locals_05_field_audit.json) retain 46 complete field spans and the raw mixed fields. [Validity evidence](ui_locals_05_binding_evidence_supplement.json) limits touch-coordinate writes to valid returns. [Unit revision history](unit_extra_08_semantic_revision_history.json) narrows the displacement callback stage; [macro metric precision](unit_extra_08_macro_metric_precision.json) distinguishes one EBLOCK definition, two alias tokens and six expansions. [UI review chronology](ui_locals_05_independent_core_chronology.json) preserves completed graph checks and metadata-only recovery; all six Unit holds remain in the [exact lead table](unit_extra_08_unresolved.tsv).

[Graphics transfer, encoded text and integer power names](evidence-2026-11-25-graphics-transfer-text-power.md) records six accepted aliases and the remaining accessor hold. [ABI evidence](ui_extra_06_abi_proofs.json) preserves the queue remainder and callback operands. [Historical decisions](ui_extra_06_retained_history.json) preserves the prior exclusions.

[Item Info stat tilemap pointers](evidence-2026-11-25-item-info-stat-tilemap-pointers.md) records the 84 byte member view, the automatic 96 byte interval, and the three original relocations.

[EFX audio archive cache boundary](evidence-2026-11-25-efx-audio-archive-cache.md) records the 288 byte cache and its four unnamed trailing bytes, with [dsd export evidence](efx_archive_cache_boundary_01_dsd_fixture.json).

[Battle action and visual bindings](evidence-2026-11-25-battle-action-visual-bindings.md) records 359 primary names and six linked tags. The [declaration map](unit_locals_09_map.tsv) gives each exact scope.

[Clan Pub window and entry operations](evidence-2026-11-25-clan-pub.md) records 12 accepted names, six open functions and the [evaluation count correction](clan_pub_extra_01_independent_erratum.json).

[EFX sequence, command and resource pointers](evidence-2026-11-25-efx-current-pointers.md) records six four-byte globals and the six anonymous BSS boundaries that keep their tails outside the names.

[Clan Pub state and shared menu widget operations](evidence-2026-11-25-clan-pub-menu-widgets.md) records ten accepted aliases and four open functions. [Review chronology](clan_pub_extra_02_reason_chronology.json) preserves the two reason corrections.

[Five bounded BSS names](evidence-2026-11-25-bounded-bss-owners.md) records the proved sizes and anonymous tails. The [sort-center X resolution](bounded_bss_remaining_01_sort_x_resolution.json) retains the original drop and records its separately approved acceptance.

[Sound player array and Auction input rectangles](evidence-2026-11-25-nns-players-auction-input.md) records the 1,152-byte NNS owner with retained member views and the 96-byte rectangle table.

[Party Menu operations](evidence-2026-11-25-party-menu.md) records 13 names, three open functions and six preserved historical holds.

[Clan Pub operation bindings](evidence-2026-11-25-clan-pub-bindings.md) records 68 primary bindings, two associated tags and the exact reviewed [scope map](clan_pub_locals_01_map.tsv).

[World Map cursor, effects, routes and Auction operations](evidence-2026-11-25-world-map-continued.md) records 11 names, one menu hold and the separate rename and build phases for the tracked sidecar.

[Save Menu slots and save-record operations](evidence-2026-11-25-save-menu.md) records 12 names, three support-only helpers and the retained slot-rewrite compiler override.

[World Map cursor and route bindings](evidence-2026-11-25-world-map-bindings.md) records 153 bindings, 15 associated tags and the exact reviewed [scope map](worldmap_locals_01_map.tsv).

[Save Menu scoped naming](save_menu_locals_01_evidence.md) records 66 bindings in eight functions with [the exact reviewed map](save_menu_locals_01_map.tsv), [the touch flag clarification](save_menu_locals_01_independent_b1_evidence_precision.json), and [the applied source checks](save_menu_locals_01_rebind_apply_receipt.json).

[UI object message templates](ui_message_templates_01_evidence.md) records seven reviewed initialized-data aliases and six matching consumers.

The [combined Save Menu and UI template ROM gate](save_scope_ui_templates_gate.json) passed at `4a251572`. All fourteen source hashes and all seven linked UI export records match their proofs.

[Remaining Save Menu functions](save_menu_recon_02_accepted_evidence.md) records the three approved aliases, the original hold, the status-byte closure, and [ten native matches](save_menu_recon_02_native_receipt.json).

[CharaMake function names](charamake_recon_01_accepted_evidence.md) and [Name Entry function names](name_entry_recon_01_accepted_evidence.md) record 24 independently reviewed OV012 aliases. All 26 affected functions match in [the combined native check](ov012_charamake_nameentry_native_receipt.json).

The [combined Save Menu, CharaMake, and Name Entry ROM gate](ov009_ov012_combined_gate.json) passed at `9dec009f`. All 36 affected sources and the 27 linked function addresses and sizes match their proofs.

[Title function names](title_recon_01_accepted_evidence.md) records the final fourteen OV010 names and [all fifteen affected native matches](title_recon_01_native_receipt.json).

[Name Entry helper names](name_entry_recon_02_accepted_evidence.md) records 21 independently reviewed aliases and [32 native matches](name_entry_recon_02_native_receipt.json).

The [Title ROM gate](title_recon_01_gate.json) passed at `931d3fdc`. All fourteen linked function bounds and fifteen source hashes match their proofs.

[CharaMake scoped naming](charamake_locals_01_evidence.md) records 56 bindings across ten owners, with [the exact reviewed map](charamake_locals_01_map.tsv), [independent reconstruction](charamake_locals_01_independent_sdk_final_verdict.json), and [the applied source checks](charamake_locals_01_rebind_apply_receipt.json).

The [combined Name Entry and CharaMake ROM gate](name_entry_charamake_scope_gate.json) passed at `b8d233ba`, with 42 affected source hashes and 21 exact linked function bounds.

[Title resource names](title_data_recon_01_evidence.md) records four reviewed basenames, the native match for their consumer, and the remaining data owner with an unknown four-byte tail.

The [Title resource ROM gate](title_data_recon_01_gate.json) passed at `a3368f9e`. All four renamed exports and the remaining anonymous export kept their linked addresses, sizes, and types.

[Name Entry window operations and transition records](name_entry_remaining_01_evidence.md) records 24 reviewed function names, four transition records, and three precise holds. All 32 affected source files matched natively.

[Staff Roll texture names](staffroll_data_recon_01_evidence.md) records three reviewed basenames and two timing owners with open bounds or roles. Both affected functions matched natively.

The [Name Entry window and transition ROM gate](name_entry_remaining_01_gate.json) passed at `05d10950`, with 32 exact source hashes, 24 exact function bounds, and all 24 affected or retained data exports verified.

[Name Entry scoped naming](name_entry_locals_01_evidence.md) records 104 bindings across 21 files and one associated tag. The 492 edits passed token, AST, and native checks and were reconstructed independently.

[OV012 message IDs and resource names](ov012_data_recon_02_evidence.md) records five reviewed data aliases with three native matches. The separate resource-load and lookup names retain their original storage.

The [combined Name Entry, Staff Roll, and OV012 data ROM gate](ov012_ov015_name_entry_scope_gate.json) passed at `d1591a35`. All 26 affected source hashes and 29 linked data exports match their proofs.

[Name Entry input table research](ov012_input_tables_01_held.tsv) records two address anchors within mixed records. The [CharaMake BSS preview](ov012_charamake_bss_01_dsd_preview.json) verified the proposed four-byte pointer boundary in isolated DSD fixtures.

[CharaMake state pointer](ov012_charamake_bss_01_evidence.md) records the reviewed four-byte pointer and separate anonymous tail. All three affected functions matched natively.

[Party Menu windows, equipment, roster, and sprites](ov011_party_recon_01_evidence.md) records 30 reviewed function names and two evidence gaps. All 48 affected C files matched natively.

[Party Menu scoped naming](ov011_party_scope_01_evidence.md) records 229 primary bindings across 16 files and six associated tags. Independent reconstruction matched all 1,450 identifier edits.

[OV011 transition, resource, and comparator data](ov011_party_data_recon_01_evidence.md) records six reviewed data names and the five unresolved transition-preset identities.

[Title and Staff Roll scoped naming](title_staff_scope_01_evidence.md) records 176 reviewed bindings across 18 files and 803 independently reconstructed identifier edits.

[OV011 menu and sprite functions](ov011_party_recon_02_evidence.md) and
[window transition presets](ov011_party_presets_01_evidence.md) record
24 function names and five data names. The global names were applied
with 42 native matches and 24 source moves.

The [combined OV011, Title, and Staff Roll ROM gate](ov011_title_staff_combined_gate.json)
passed at `8976e493`. All 60 affected source hashes and 42 linked export
bounds agree with their recorded inputs.

[OV011 DSL resources and sprite context](ov011_party_data_recon_02_evidence.md)
records three data aliases. The independently reviewed [menu sprite heap ID](ov011_party_dfc_boundary_01_evidence.md)
occupies four bytes and precedes the 32-byte anonymous BSS range.
All ten changed files passed their [native checks](ov011_party_data_recon_02_native_receipt.json).

The [OV011 DSL and sprite data ROM gate](ov011_party_data_recon_02_full_gate.json)
passed at `a14bc547`, with ten exact source hashes and 19 linked exports.

[OV011 menu unit list and sprite names](ov011_party_accessors_01_evidence.md)
cover nine functions. The [constructed menu unit](ov011_party_ccc_prefix_01_evidence.md)
covers the 284-byte Unit record and keeps the 16-byte adjacent span anonymous.
All twelve affected C sources matched natively.

[OV011 unit sort comparators](ov011_unit_sort_functions_01_evidence.md)
cover the assigned-number and descending growth-stage callbacks. The
historical assigned-number hold is preserved in the append-only ledger.

The [OV011 menu unit list and record ROM gate](ov011_unit_list_and_record_full_gate.json)
passed at `8ae84214`. It verified 12 source hashes, nine function
bounds, and all 20 OV011 data exports.

[OV011 Party Menu scoped naming](ov011_party_scope_02_evidence.md)
records 97 bindings in ten files. Independent reconstruction reproduced
all 405 identifier edits and verified 38 field spans.

The [OV011 comparators and scoped naming ROM gate](ov011_sort_and_scope_full_gate.json)
passed at `9f8c8273` with 24 exact source hashes, two function bounds,
and all 20 OV011 data exports.

[OV011 sprite lifecycle](ov011_menu_sprite_lifecycle_01_evidence.md)
and the [menu unit list runtime header](ov011_party_ca8_header_01_evidence.md)
cover ten reviewed names. All 26 affected sources matched, with nine
function moves and the existing 36-byte header extent.

The [OV011 sprite lifecycle and runtime header ROM gate](ov011_lifecycle_and_header_full_gate.json)
passed at `e7aa17a3`. It verified 26 source hashes, nine function
bounds, the 36-byte header, and all 20 OV011 data exports.

The [follow-up unit sort key review](ov011_unit_sort_keys_02_report.md)
records the exact property, comparator and consumer behavior for the
eleven unresolved keys. The [reviewed holds](ov011_unit_sort_keys_02_reviewed.tsv)
remain research records.

[OV011 Party Menu scope03](ov011_party_scope_03_evidence.md)
records 99 bindings in nine files. Independent reconstruction reproduced
424 edits and checked 34 field spans.

The [scope03 ROM gate](ov011_party_scope_03_full_gate.json) passed at
`2f696356`. It verified nine source hashes and all 20 OV011 data exports.

[OV011 Party Menu helpers](ov011_party_helpers_combined_evidence.md)
records 23 reviewed names, 55 native source comparisons, and the
append-only resolution of the linked-window hide hold.

The [Party Menu helper ROM gate](ov011_party_helpers_combined_full_gate.json)
passed at `2e4b8155`. It verified 55 C source hashes, 23 function bounds,
and all 20 OV011 data exports.

[OV011 sprite and unit-list scoped naming](ov011_menu_sprite_scope_01_evidence.md)
records 58 bindings across twelve files. Independent reconstruction
reproduced all 187 identifier edits and verified 25 field spans.

The [sprite and unit-list scoped ROM gate](ov011_menu_sprite_scope_01_full_gate.json)
passed at `0715f630`. It verified twelve exact source hashes and all
20 OV011 data exports.

[More OV011 Party Menu helpers](ov011_party_helpers_05_evidence.md)
records twelve reviewed names, 25 native source matches, and the
exact distinction between the two observed staging entries.

[OV003 World Map helpers](ov003_worldmap_helpers_02_evidence.md)
records five reviewed names, nine native source matches, and nine
held candidates.

The [OV011 and OV003 helper ROM gate](ov011_ov003_helpers_full_gate.json)
passed at `53497664`, verifying 34 C source hashes, seventeen function
bounds, and all 79 OV011 and OV003 data exports.

[OV003 World Map cursor scoped naming](ov003_worldmap_cursor_scope_02_evidence.md)
records 127 bindings, 32 field spans, and 470 reproduced identifier edits.

[OV003 World Map resource key storage](ov003_worldmap_data_03_evidence.md)
records 36 reviewed data names, exact linked storage bounds, and
sixteen append-only resolutions. The depth-table owner stays held.

The [World Map cursor scope ROM gate](ov003_worldmap_cursor_scope_02_full_gate.json)
passed at `5eb41d00`, verifying twelve exact C source hashes and
all 79 linked data exports.

The [World Map resource key ROM gate](ov003_worldmap_data_03_full_gate.json)
passed at `26584983`, verifying three exact C source hashes and
all 79 linked data exports against the preceding build.

[World Map event and auction helpers](ov003_worldmap_helpers_03_author_b1_evidence.md)
records eleven function names and the existing hold on the three-choice menu.
The [independent review](ov003_worldmap_helpers_03_independent_sdk_verdict.json)
and [application receipt](ov003_worldmap_helpers_03_root_apply_receipt.json)
cover sixteen affected C files and 52 identifier substitutions.

[OV011 party menu helper bindings](ov011_party_helpers05_scope_01_author_review8_evidence.md)
records 140 names across 11 files. The
[review](ov011_party_helpers05_scope_01_independent_sdk_verdict.json)
reproduced 783 identifier edits and verified 63 field spans.

The [World Map helper and party menu ROM gate](ov003_helpers03_ov011_scope140_full_gate.json)
passed at `3dc1a124`, verifying 27 exact C source hashes,
eleven function extents, and 117 linked data exports.

[Save Menu storage](ov009_save_menu_data_01_author_b1_evidence.md)
records ten reviewed aliases across seven resource keys, two buffer
pointers, and a backup lock ID. The two-byte return-code export
remains open pending evidence for its second byte.

The [Save Menu ROM gate](ov009_save_menu_data_01_full_gate.json)
passed at `199e6a5c`, verifying six C source hashes and 117 linked
data exports.

[World Map route flag tests](ov003_worldmap_frontier_04_independent_sdk_report.md)
records two names backed by route and cursor callers. Eight function
holds and both earlier ledger rows are preserved.

[Auction helpers](ov004_auction_helpers_07_author_b1_evidence.md)
records thirteen function names and two historical holds. The
[joint application receipt](ov003_frontier04_ov004_auction07_application.json)
verifies 23 affected C files and the six sidecar edits expected during landing.

[Name Entry resource descriptors](ov012_final_storage_01_independent_sdk_report.md)
records the name for eight 8-byte descriptor records. The linked
symbol ends before the section gap. Fourteen other OV012 data exports
remain open.

The [World Map, Auction, and Name Entry ROM gate](ov003_frontier04_ov004_auction07_ov012_full_gate.json)
passed at `141d5291`, verifying 24 C source hashes, fifteen function
extents, and 166 linked data exports. The [route-tree sidecar receipt](ov003_worldmap_frontier_04_sidecar_gate.json)
verifies the six additional identifier substitutions during landing.

[Further Auction helpers](ov004_auction_helpers_08_author_b1_evidence.md)
records thirteen reviewed names and two retained holds. The
[application receipt](ov004_auction_helpers_08_root_apply_receipt.json)
verifies native matches across 21 affected C files.

[World Map helper bindings](ov003_worldmap_helpers03_scope_01_author_review8_final_evidence.md)
records 76 scoped names for node effects, bidder lists and auction
state. The [application receipt](ov003_worldmap_helpers03_scope_01_root_apply_receipt.json)
verifies 408 identifier edits across eleven C files.

The [Auction and World Map ROM gate](ov004_auction_helpers08_ov003_scope76_full_gate.json)
passed at `ef02c7df`, verifying 32 exact C source hashes, thirteen
function extents, and 230 linked data exports.

[Auction movement and input helpers](ov004_auction_helpers_09_author_b1_evidence.md)
records fourteen function names and one earlier hold. The
[application receipt](ov004_auction_helpers_09_root_apply_receipt.json)
verifies 50 identifier edits across 19 native-matched C files.

The [Auction movement and input ROM gate](ov004_auction_helpers_09_full_gate.json)
passed at `da623f71`, verifying 19 C source hashes, fourteen function
extents, and 289 linked data exports.

[Main language, effect, and script storage](main_ranked_pack002_author_sdk_evidence.md)
records 27 reviewed data names and five retained MSL holds. The
[application receipt](main_ranked_pack002_root_apply_receipt.json)
verifies 54 identifier edits across 18 native-matched C files.

[Battle script argument formats](main_ranked_pack003_author_sdk_evidence.md)
records 32 reviewed names for the format storage passed to the script
decoder. The [application receipt](main_ranked_pack003_root_apply_receipt.json)
verifies 64 identifier edits across 32 native-matched C files.

The [main data ROM gate](main_ranked_pack002_003_full_gate.json)
passed at `519d289f`, verifying 50 C source hashes and 289 linked data
exports, including the original addresses and sizes of all 59 aliases.

[DGT test input](main_ranked_pack001_author_b1_evidence.md) records the
four-byte source and 31 separate questions about linked object extents.
[Item graphics and heap BSS](main_ranked_pack004_author_sdk_evidence.md)
records 19 storage names and eight holds. Their [application receipt](main_ranked_pack001_004_application.json)
verifies 20 symbol replacements and native matches in 14 C files.

The [DGT and BSS ROM gate](main_ranked_pack001_004_full_gate.json)
passed at `dcc7e1bc`, verifying 14 C source hashes and the original
addresses, sizes, and linked types of 289 data exports.

[Main function frontier](main_function_frontier_01_author_b1_evidence.md)
records 17 reviewed names, including effect relocation and queue
helpers, and three holds. The [application receipt](main_function_frontier_01_root_apply_receipt.json)
verifies 63 identifier edits in 34 native-matched C files.

[Battle script scoped bindings](main_battle_script_format_scope_01_author_sdk_evidence.md)
records 144 new names and 70 earlier bindings retained in place. The
[application receipt](main_battle_script_format_scope_01_root_apply_receipt.json)
verifies 417 identifier edits across 31 native-matched C files.

The [main function and battle script ROM gate](main_function_frontier01_scope144_full_gate.json)
passed at `b567ccbd`, verifying 65 C source hashes, 17 function extents,
and 289 linked data exports.

[Main function frontier 02](main_function_frontier_02_independent_sdk_report.md)
records 21 reviewed function names and three holds. The
[MSL and DGT storage review](main_ranked_pack001_base_storage_001_prefix_independent_sdk_evidence.md)
records 31 base-address names. The prior boundary findings and the 73
unclassified trailing bytes remain documented. Their
[application receipt](main_function_frontier02_prefix31_application.json)
verifies 52 names and native matches across 57 C files.

The [main function and base storage ROM gate](main_function_frontier02_prefix31_full_gate.json)
passed at `247e653a`, verifying 57 C source hashes, 21 function extents,
and 321 linked data exports.

The ItemInfo and heap pass names 172 scoped bindings across 11 files.
All 830 identifier edits matched natively, including 11 macro spellings.
See the [review](main_item_info_storage_scope_01_report.md),
[scope map](main_item_info_storage_scope_01_map.tsv),
[history correction](main_item_info_storage_scope_01_final_precision.json)
and [application proof](main_item_info_storage_scope_01_root_apply_receipt.json).

The [ItemInfo and heap ROM gate](main_item_info_storage_scope_01_full_gate.json)
passed at `d96a1119`, verifying all 11 source hashes and 321 linked data
exports against the byte-identical rebuilt ROM.

The main data review approved 12 symbols and recorded 20 holds. The
second-quadrant sine/cosine name identifies the existing interior view.
See the [main data review](main_data_frontier_05_report.md).

The OV007 review approved 12 functions in the Clan Pub and menu widget
code and recorded four holds. The application matched all 52 C files
affected by both batches. See the [OV007 review](ov007_clan_menu_frontier_01_report.md)
and [application receipt](main_data_frontier05_ov007_application.json).

The [main data and OV007 ROM gate](main_data_frontier05_ov007_full_gate.json)
passed at `aea4e148`, verifying 52 C source hashes, 12 function extents,
and 338 linked data exports.

The World Map lifecycle pass names 245 scoped bindings across five C
files, with nine associated record tags. All 1,050 source identifier
edits matched natively. See the [scope map](ov003_worldmap_lifecycle_scope_03_map.tsv),
[independent review](ov003_worldmap_lifecycle_scope_03_final_report.md)
and [application receipt](ov003_worldmap_lifecycle_scope_03_root_apply_receipt.json).

The [World Map lifecycle ROM gate](ov003_worldmap_lifecycle_scope_03_full_gate.json)
passed at `0be3ea38`, verifying all five source hashes and 338 linked
data exports against the byte-identical rebuilt ROM.

The Item Menu pass names 234 scoped bindings across five C files,
with ten associated record tags. All 1,243 identifier edits matched
natively, including two identifiers in the `WAITC` macro definition.
See the [scope map](main_item_menu_list_scope_01_map.tsv),
[independent review](main_item_menu_list_scope_01_report.md), and
[application receipt](main_item_menu_list_scope_01_root_apply_receipt.json).

The [Item Menu ROM gate](main_item_menu_list_scope_01_full_gate.json)
passed at `7a265c38`, verifying all five source hashes and 338 linked
data exports against the byte-identical rebuilt ROM.

The OV006 review approved 37 functions and 13 resource-key symbols for
the World Map overview. Three storage extents remain held. The dispatcher
evidence records the runtime slot and the pre-existing C qualifier.
See the [OV006 review](ov006_overlay_frontier_01_report.md).

The ITCM review approved 21 function names covering transfers, rectangle
operations, interrupts, and reset. The combined application matched 66
source files and verified all five affected assembly envelopes. See the
[ITCM review](itcm_remaining_symbols_01_report.md),
[application receipt](ov006_itcm_application.json), and
[assembly checks](ov006_itcm_assembly_checks.json).

The [OV006 and ITCM ROM gate](ov006_itcm_full_gate.json) passed at
`363c9a1a`, verifying 66 source hashes, 58 function extents, and 338
linked data exports against the byte-identical rebuilt ROM.

The OV008 review approved 16 shop and eight shared item-preview
function names. The application matched 32 registered sources. It also
verified the identifier projection and exact inverse for the dormant C
draft that shares the registered assembly file's symbol. See the
[OV008 review](ov008_shop_frontier_01_report.md),
[application receipt](ov008_shop_frontier_01_root_apply_receipt.json),
and [registered assembly check](ov008_shop_frontier_01_root_assembly_check_receipt.json).

The [OV008 ROM gate](ov008_shop_frontier_01_full_gate.json) passed at
`26626fd4`, verifying 32 registered source hashes, 24 function extents,
and 370 linked data exports against the byte-identical rebuilt ROM.

The DTCM review approved 20 names for existing storage and bounded
views. Eleven symbols remain held, including the split stack spans,
the CP15 descriptor, and the relocation scratch tail. All 28 affected
sources matched natively. See the [review](dtcm_data_frontier_01_report.md)
and [application receipt](dtcm_data_frontier_01_root_apply_receipt.json).

The World Map overview pass names 138 scoped bindings across five C
files, with 15 associated record tags. The exact edits matched natively
and preserve the record layouts and existing ABI. See the
[scope map](ov006_world_map_overview_scope_01_map.tsv),
[independent review](ov006_world_map_overview_scope_01_final_report.md),
and [application receipt](ov006_world_map_overview_scope_01_root_apply_receipt.json).

The second OV008 review approved 20 shop and four shared Item Menu
function names. All 38 affected production sources matched. The dormant
C draft's reference edits were verified by exact inverse. See the
[review](ov008_shop_frontier_02_report.md),
[application receipt](ov008_shop_frontier_02_root_apply_receipt.json),
and [registered assembly check](ov008_shop_frontier_02_root_assembly_check_receipt.json).

The [combined DTCM, OV008, and overview ROM gate](dtcm_ov008_overview_full_gate.json)
passed at `22ed1642`. It verified 71 production source hashes, 24
function extents, and 370 linked data exports on the byte-identical ROM.

The Auction Sub pass names 25 OV005 functions covering background graphics
loads, menu windows, flag and counter lists, and item preview transfers.
Two numeric-window functions remain held pending evidence of the displayed
values. All 31 affected C sources matched after the identifier changes.
See the [reviewed names](ov005_auction_sub_frontier_01_reviewed.tsv),
[independent review](ov005_auction_sub_frontier_01_verdict.json),
and [application receipt](ov005_auction_sub_frontier_01_root_apply_receipt.json).

The sprite resource and animation pass names 199 bindings and three
associated tags across five functions. Line-qualified field selectors
separately identify the animation command data and texture address in
`SpriteAnimLayer_Draw`. The first full check caught an alpha name collision.
The effective map gives the computed local its own name, `effectiveAlpha`.
All five revised sources passed token, Clang AST, and native match checks.
See the [scope map](main_sprite_lifecycle_scope_01_map.tsv),
[independent review](main_sprite_lifecycle_scope_01_verdict.json),
and [application receipt](main_sprite_lifecycle_scope_01_root_apply_receipt.json).

The [combined Auction Sub and sprite ROM gate](auction_sprite_full_gate.json)
passed at `020accc7`. It verified 36 source hashes, 25 function extents,
and 385 linked data exports on the byte-identical rebuilt ROM.

The main script pass names 16 functions across the script built-ins,
battle natives, event opcodes and value queries. Its review uses the
actual dispatch tables and register arguments to distinguish wrappers
with the same instruction shape. Twenty-seven candidates remain held,
including indistinguishable setters and unresolved game policies. All 18
affected C files matched after the renames. See the
[reviewed names](main_script_twins_frontier_01_reviewed.tsv),
[dispatch and ABI evidence](main_script_twins_frontier_01_abi_and_dispatch.json),
and [application receipt](main_script_twins_frontier_01_root_apply_receipt.json).

The [main script ROM gate](main_script_twins_frontier_01_full_gate.json)
passed at `330bf38d`. It verified 18 source hashes, 16 function extents,
and 385 linked data exports on the byte-identical rebuilt ROM.

Integration scans registered old names as fixed strings and replays the
ordered Perl rules from a file. The gate took 48 seconds after the change.
The preceding gate took 431 seconds. Each link took 41 seconds. The
[scanner review](integrate_registry_scan_01_verdict.json) covers both
ripgrep and the grep fallback.

The final OV008 function pass names 20 Shop and Item Menu routines. It
covers message windows, recipe ingredients, list state, and preview
resources. All 70 OV008 functions now have names. The accompanying data
pass names 14 transition descriptors, callbacks, and load states.
`data_ov008_02139b04` remains held because two of its twelve linked bytes
have no established role. All 41 affected C files matched, including the
files shared by the two passes. See the [function review](ov008_remaining_functions_01_reviewed.tsv),
[data review](ov008_remaining_data_01_reviewed.tsv), and
[joint application receipt](ov008_remaining_symbols_01_root_apply_receipt.json).

The effect instance pass names 81 bindings and five associated tags in
four C files. The review establishes allocation and resource-group roles,
resource pool slots, and handles used during instance creation. The scope
map keeps the unused argument and mixed data views in the source with their
original identifiers. See the [scope map](main_efx_instance_scope_01_map.tsv),
[field spans](main_efx_instance_scope_01_numeric_spans.json), and
[application receipt](main_efx_instance_scope_01_root_apply_receipt.json).

The [combined OV008 and effect instance ROM gate](ov008_efx_full_gate.json)
passed at `e4269b4a`. It verified 45 source hashes, 20 function extents,
and 385 linked data exports on the byte-identical rebuilt ROM.

The OV004 Auction data passes name 22 linked owners used for texture and
layout keys and script argument formats. Twelve appended accepts resolve
older drops for the verified storage roles. All original rows and the
unclassified trailing bytes remain intact. The two affected C files
matched after the renames. See the [first review](ov004_auction_data_01_reviewed.tsv),
[second review](ov004_auction_data_02_reviewed.tsv), and
[ledger receipt](ov004_auction_data_01_02_ledger_receipt.json).

The [Auction storage ROM gate](ov004_auction_data_01_02_full_gate.json)
passed at `9325e7d5`. Both changed C sources and 385 linked data exports
were verified on the byte-identical rebuilt ROM. OV004 has 47 named data
symbols and two anonymous data symbols.

The third OV004 Auction packet names eleven functions for projected
sprite position, polygon ID, packed color blending, progress thresholds,
texture creation, and bidder slot count transfers. Three names resolve
old research holds using the verified draw and texture paths. Seven
function candidates and the eight-byte `data_ov004_0213dd80` owner stay
held. All 21 affected C files matched after composing the earlier data
renames. See the [reviewed names](ov004_auction_functions_03_reviewed.tsv),
[research hold resolutions](ov004_auction_functions_03_research_hold_resolutions.json),
and [application receipt](ov004_auction_functions_03_root_apply_receipt.json).

The [third Auction function ROM gate](ov004_auction_functions_03_full_gate.json)
passed at `91f1b47f`. It verified 21 source hashes, eleven function extents,
and 385 linked data exports on the byte-identical rebuilt ROM.

The Auction UI pass names 115 bindings in four functions that handle the
main auction state, bidder display, progress counters, and round exit
choices. The revised map calls the progress flag `counterUpdatePerformed`
because a capped update can leave the value unchanged. The two member
macros retain their exact structure field references. All 837 identifier
edits passed token, Clang AST, and native match checks. See the
[effective map](ov004_auction_ui_scope_01_map.tsv),
[independent review](ov004_auction_ui_scope_01_verdict.json), and
[application receipt](ov004_auction_ui_scope_01_root_apply_receipt.json).

The [Auction UI scope ROM gate](ov004_auction_ui_scope_01_full_gate.json)
passed at `dc84129b`. All four source hashes and 385 linked data exports
were verified on the byte-identical rebuilt ROM.

The fourth OV004 Auction function pass names 13 operations for bidder
results, textured indicators, effect creation, and count transfers. The
review closes the earlier count-transfer reset hold and records the
observed register bit and the separation between a stop request and
later cleanup. Two candidates remain held. All 19 affected C files
matched. See the [reviewed names](ov004_auction_functions_04_reviewed.tsv),
[review precisions](ov004_auction_functions_04_reason_precision.json), and
[application receipt](ov004_auction_functions_04_root_apply_receipt.json).

The [fourth Auction function ROM gate](ov004_auction_functions_04_full_gate.json)
passed at `b0d80840`. The rebuilt ROM was byte-identical, with 19 source
hashes, 13 function extents, and 389 data exports verified.

The first OV013 wireless data pass names four storage bases. The port
callback spans three adjacent linked labels. The tail storage has 12 bytes
with unresolved use, and the game-info staging storage has 16. All four
linked extents were preserved. Both affected C files matched. See the
[reviewed aliases](ov013_wireless_data_01_peer_reviewed.tsv),
[independent review](ov013_wireless_data_01_peer_verdict.json), and
[application receipt](ov013_wireless_data_01_root_apply_receipt.json).

The main dispatcher now uses `WorldMapMini_Run` for the call it makes
after requesting overlay 6. The original branch address is shared by
overlays 6 and 13. The correction changes the declaration and call
identifiers. The shared relocation and the five wireless references
retain their original targets. See the
[original instruction evidence](ov006_dispatch_label_01_author_physical_proof.json),
[independent review](ov006_dispatch_label_01_peer_verdict.json), and
[application receipt](ov006_dispatch_label_01_root_apply_receipt.json).

The [wireless data and dispatcher ROM gate](ov013_wireless_data_01_dispatch_full_gate.json)
passed at `7da5c421`. The rebuilt ROM was byte-identical, with all three
changed source hashes and 411 linked data exports verified.

The OV008 Shop UI pass names 134 bindings across recipe selection, the
sell-item list, the sub-display preview, and the recipe-group list. Two
macro casts follow their renamed typedefs. The preview scratch buffer
still has a three-byte suffix whose use is unresolved. The independent
history check covered all 64 preceding maps. All 828 identifier edits
passed token, Clang AST, and native match checks. See the
[scope map](ov008_shop_ui_scope_01_map.tsv),
[independent review](ov008_shop_ui_scope_01_verdict.json), and
[application receipt](ov008_shop_ui_scope_01_root_apply_receipt.json).

The [Shop UI scope ROM gate](ov008_shop_ui_scope_01_full_gate.json)
passed at `1c7b72fa`. The rebuilt ROM was byte-identical, with all four
source hashes and 411 linked data exports verified.

The second OV013 wireless pass names 13 command, state, and data-sharing
functions. The linked overlay-6 dispatcher correction cleared the earlier
hold on the wireless command-buffer getter. The original hold is recorded
in the review. The public `WM_GetSharedDataAddress` validates membership
and calls the internal `WmGetSharedDataAddress` to compute the payload
address. Both names follow the SDK source. All 25 affected C files matched.
See the [reviewed names](ov013_wireless_functions_02_peer_reviewed.tsv),
[SDK spelling review](ov013_wireless_functions_02_peer_lint_disposition.json),
and [application receipt](ov013_wireless_functions_02_root_apply_receipt.json).

The [second wireless function ROM gate](ov013_wireless_functions_02_full_gate.json)
passed at `4a7dcec4`. The rebuilt ROM was byte-identical, with 25 source
hashes, 13 function extents, and 411 data exports verified.

The third OV013 wireless pass names five storage bases for the send
packet, the TGID counter, message toggling, and WM work. The existing
`0x51c` linked WM storage extent marks the start of a `0xf00`-byte work
area. Nine labels remain held, including six coindexed found-parent
views and three adjacent work-area subdivisions. All five affected C
files matched. See the [reviewed table](ov013_wireless_data_03_peer_reviewed.tsv),
[independent review](ov013_wireless_data_03_peer_verdict.json), and
[application receipt](ov013_wireless_data_03_root_apply_receipt.json).

The [third wireless data ROM gate](ov013_wireless_data_03_full_gate.json)
passed at `2b0e3c77`. The rebuilt ROM was byte-identical, with five source
hashes and 411 linked data exports verified.

The fourth OV013 wireless pass names 13 functions and seven data labels
for connection attempts, the parent and child handshake, key sharing,
and session state. The review refined the parent wait explanation and
retained two holds, including the shared-address overlay-7 calls. The
19 affected C files matched. See the [reviewed table](ov013_wireless_names_04_peer_reviewed.tsv),
[independent review](ov013_wireless_names_04_peer_verdict.json), and
[application receipt](ov013_wireless_names_04_root_apply_receipt.json).

The [fourth wireless naming ROM gate](ov013_wireless_names_04_full_gate.json)
passed at `6b953517`. The rebuilt ROM was byte-identical, with 19 source
hashes, 13 function extents, and 411 data exports verified.

The two mode-2 calls in the main ClanPub dispatcher now use
`ClanPub_HasValueInOtherEntries`. The same spelling is used for the
declaration. Both shared relocations still refer to overlays 7 and 13.
The qualification covers the inspected normal slot-7 route and records
the unresolved arbitrary-entry and loader-failure cases. See the
[original route evidence](ov007_dispatch_label_01_author_physical_route_proof.json),
[independent review](ov007_dispatch_label_01_peer_verdict.json), and
[application receipt](ov007_dispatch_label_01_root_apply_receipt.json).

The [ClanPub dispatcher ROM gate](ov007_dispatch_label_01_full_gate.json)
passed at `4989d69c`. The rebuilt ROM was byte-identical, with the changed
source hash and 411 linked data exports verified.

`WH_RequestChannelMeasurement` names the final anonymous OV013 function.
The wrapper forwards the existing callback and channel to
`WM_MeasureChannel` with three fixed arguments and returns its result.
The earlier hold stays recorded. Its resolution follows the separately
landed ClanPub dispatcher correction. See the
[reviewed alias](ov013_channel_measurement_01_peer_effective_accepted.tsv),
[independent review](ov013_channel_measurement_01_peer_verdict.json), and
[application receipt](ov013_channel_measurement_01_root_apply_receipt.json).

The [channel measurement ROM gate](ov013_channel_measurement_01_full_gate.json)
passed at `6e6c72d9`. The rebuilt ROM was byte-identical, with both source
hashes, the new function extent, and 411 linked data exports verified.

Eight OV005 Auction Sub data labels now describe transition presets and
resource names. The counter preset uses 16 bytes of its 22-byte linked
extent. The last six bytes and the following span remain unclassified.
See the [reviewed data](ov005_auction_sub_data_01_peer_reviewed.tsv) and
[independent review](ov005_auction_sub_data_01_peer_verdict.json).

Five main functions now identify transition-idle state, sub-background
heap release, message input setup, recipe-group table access, and kind-4
effect table relocation. Seven proposals remain held. The recipe-group
caller is registered assembly. Its adjacent C draft received the same
symbol spelling substitutions. See the
[reviewed functions](main_high_refs_01_peer_reviewed.tsv),
[independent review](main_high_refs_01_peer_verdict.json), and
[combined application receipt](auction_sub_and_main_global_01_apply_receipt.json).

The UiList pass names 46 additional bindings used for navigation, cursor
state, scroll offsets, and scrollbar hit geometry. The earlier 40
bindings are preserved. The review records where the thumb geometry is
narrowed before the signed addition. All 237 identifier edits passed
token, Clang AST, and native checks. See the
[scope map](main_uilist_navigation_scope_01_map.tsv),
[independent review](main_uilist_navigation_scope_01_verdict.json), and
[application receipt](main_uilist_navigation_scope_01_root_apply_receipt.json).

The [combined Auction Sub, main, and UiList ROM gate](auction_sub_main_and_uilist_01_full_gate.json)
passed at `a86c2fb8`. It verified 29 source hashes, five function extents,
and 424 linked data exports. The rebuilt ROM was byte-identical.

Sixteen more Auction Sub names describe sprite entry handling, choice
windows and help messages, type-counter operations, and scripted
outcomes. The reviews record the original `r0` return convention, the
width of a table member, and the conditional inventory requests. Six
proposals remain held. See the [choice and sprite review](ov005_auction_sub_functions_02_peer_reviewed.tsv)
and [counter and outcome review](ov005_auction_sub_functions_03_peer_reviewed.tsv).

The second main pass names six helpers for effect position refresh,
frame counting, blank-slot checks, line widths, transfer polling, and
item visuals. `Timing_GetFrameCounter` reads the existing canonical
frame counter. Its earlier coordination exclusion remains recorded.
The graphics-transfer review retains the unavailable-state behavior.
See the [reviewed functions](main_high_refs_02_peer_reviewed.tsv),
[prefix decision](main_high_refs_02_peer_frame_prefix_and_exclusion_resolution.json),
and [combined application receipt](auction_sub_and_main_global_02_apply_receipt.json).

The [second Auction Sub and main ROM gate](auction_sub_and_main_global_02_full_gate.json)
passed at `a219b343`. It verified 37 source hashes, 21 function extents,
and 424 linked data exports. The rebuilt ROM was byte-identical.

The next two Auction Sub packets name 24 functions and one 10-byte table
used for sprite lists, bidder handling, choice windows, tiles, and
display state. The tile reviews record the exact 32-entry `u16` stride.
See the [first review](ov005_auction_sub_functions_04_peer_reviewed.tsv)
and [second review](ov005_auction_sub_functions_05_peer_reviewed.tsv).

Six main helpers now identify the auction choice table, an effect
completion check, the graphics-transfer byte-budget query, message group
number lookup, the map initialization query, and the current MIDI ID
setter. Two raw script-state operations remain held. See the
[reviewed functions](main_high_refs_03_peer_reviewed.tsv) and
[combined application receipt](auction_sub_and_main_global_03_apply_receipt.json).

The [third Auction Sub and main ROM gate](auction_sub_and_main_global_03_full_gate.json)
passed at `2dbd810e`. It verified 45 source hashes, 30 function extents,
and 425 linked data exports. The rebuilt ROM was byte-identical.

The OV013 wireless FIFO pass names 39 bindings across four files for
callback dispatch, command preparation, and game-info packet staging.
Its driver type describes an access view over several linked storage
labels. The review records the consumed prefixes and unknown suffixes.
All 219 identifier edits passed token, Clang AST, and native checks.
See the [scope map](ov013_wireless_fifo_scope_01_map.tsv),
[independent review](ov013_wireless_fifo_scope_01_verdict.json), and
[application receipt](ov013_wireless_fifo_scope_01_root_apply_receipt.json).

The two numeric-window handlers now identify the charge amount and the
available balance. Each name includes its corresponding 16-byte
transition table. The verified choice path compares the two values,
deducts the charge, and commits the balance. Four earlier research holds
are preserved with separate resolutions. The shared 8-byte main owner
remains held because its upper word is unclassified. See the
[reviewed aliases](ov005_numeric_windows_01_peer_accepted.tsv),
[prior hold resolutions](ov005_numeric_windows_01_peer_old_hold_resolutions.json),
and [application receipt](ov005_numeric_windows_01_root_apply_receipt.json).

`AuctionSub_HasAnyProgressChoiceFlag` identifies the query over the six
saved bits written by progress-threshold events and read by the
flag-choice drawer. The existing caller discards the result. The older
research hold is preserved with a separate resolution. The per-area bit
query remains held. See the
[reviewed alias](ov005_progress_choice_flags_01_peer_accepted.tsv),
[hold resolution](ov005_progress_choice_flags_01_peer_append_only_resolution.json),
and [application receipt](ov005_progress_choice_flags_01_root_apply_receipt.json).

The [numeric-window, flag-query, and wireless ROM gate](auction_numeric_flag_wireless_01_full_gate.json)
records the byte-identical build at `230bf757`. It verifies nine source
hashes, three function extents, and 425 data exports. Scope map inventory
verified 10,619 bindings across 67 maps, including the 39 checked
[wireless bindings](ov013_wireless_fifo_scope_01_map.tsv).

`gWorldMapNodeDepthStorage` names the existing 152-byte storage used for
signed depth lookups after World Map sorts its runtime nodes. The final
two words and the logical record count remain unclassified. The eight
bytes beyond the linked storage are outside the named symbol. The review
also recorded 44 unresolved labels across World Map, Auction, Name Entry
and Wireless. [Depth storage review](ov003_depth_storage_01_verdict.json)
[Unresolved overlay labels](overlay_frontier_01_held.tsv)

Four Auction Sub files gained 41 scoped names covering the numeric
windows, their descriptor and rectangle views, the progress-flag query,
and the counter and flag list driver. The individual saved flag meanings
remain open. The review
verified all 158 identifier edits against the exact declaration map.
[Scoped names](ov005_numeric_counter_scope_01_map.tsv)
[Application receipt](ov005_numeric_counter_scope_01_root_apply.json)

The EventScript pass names four opcode handlers for inventory adjustment,
unit flags, animation waits and storing a filtered unit count. Seven
other handlers and queries remain open pending stronger field evidence.
[EventScript names](main_script_ops_01_accepted.tsv)
[Open EventScript labels](main_script_ops_01_held.tsv)

Three shared Auction accessors retrieve bidder records, progress counters
and assignment-count weights. `MenuGraphics_QueueSubBgTilemapUpdate`
queues the retained tilemap data at its current screen offset and
normalizes the `-1` sentinel to zero. The review traced the four sub-BG
screen transfer dispatch entries. [Shared names](main_auction_and_tilemap_01_accepted.tsv)
[Application receipt](main_script_and_auction_01_root_apply.json)

The ROM build at `a03963f3` matches the original byte for byte. The gate
verified 25 source hashes, eight function extents and 425 data exports.
The scoped inventory counted 10,660 primary bindings across 68 maps.
[Combined ROM verification](overlay_script_scope_01_full_gate.json)

Four Name Entry handlers gained 89 scoped names. The keyboard and text
slot handlers now identify their message inputs, UI element groups and
layout indices. The two passive layout handlers identify their rectangles
and transition storage. The scope check reproduced all 442 identifier
edits and matched all four functions. [Scope map](name_entry_windows_scope_01_map.tsv)
[Application receipt](name_entry_windows_scope_01_root_apply.json)

Fourteen effects and sprite helpers now describe resource release,
relocation, fog updates, direction banks and graphics transfer work. The
queue predicate covers both transfer queues and deferred source frees.
The BG3 clear hook goes through the matched transfer dispatcher.
[Effects aliases](main_effects_helpers_01_accepted.tsv)

Ten menu helpers now describe object rectangle and message operations,
color, completion holds, data lookup and palette updates. Four menu
labels remain open pending stronger evidence for their behavior.
[Menu aliases](main_menu_helpers_01_accepted.tsv)
[Open menu labels](main_menu_helpers_01_held.tsv)
[Combined application receipt](main_effects_and_menu_01_root_apply.json)

The ROM build at `f52416dc` matches the original byte for byte. The gate
verified 50 source hashes, 24 function extents and 425 data exports. The
scope inventory counted 10,749 primary bindings across 69 maps.
[Combined ROM verification](effects_menu_name_entry_01_full_gate.json)

Fourteen OV000 names cover vector arithmetic, fixed-point spline and
curve evaluation, matrix access and graphics command submission. The
review verified the matrix operand order, optional post-transform and
physical return value of the distance wrapper.
[Transform aliases](ov000_transform_helpers_01_accepted.tsv)

Six Shop and Item Menu data names describe category boundaries, icon
slots, a fallback buffer and the existing message and preview keys. The
final two bytes of the 12-byte main-choice storage remain unclassified.
The audio stream name identifies the saved four-byte loop-start offset
used by the decoded-sample copy. Five effects and RTC owners still have
unclassified bytes or uncertain storage roles.
[Data aliases](shop_and_audio_data_01_accepted.tsv)
[Open data labels](shop_and_audio_data_01_held.tsv)
[Combined application receipt](ov000_transform_and_data_01_root_apply.json)

Ten graphics, sprite and effects files gained 48 scoped names covering
transfer entries, deferred frees, direction banks and command bytes.
The scope check verified 179 identifier edits. The transfer review traced
API operands through the queue entry to the dispatcher.
[Scope map](graphics_and_effects_scope_01_map.tsv)
[Operand order evidence](graphics_and_effects_scope_01_argument_order.json)
[Application receipt](graphics_and_effects_scope_01_root_apply.json)

The ROM build at `db015df5` matches the original byte for byte. The gate
verified 53 source hashes, 14 function extents and 430 data exports. The
scope inventory counted 10,797 primary bindings across 70 maps.
[Combined ROM verification](transform_data_scope_01_full_gate.json)

Four OV007 widget handlers gained 71 scoped names. These cover message
inputs, layout rectangles, row selection, list payloads and pressed,
repeat and held input. The application verified 337 identifier edits,
and the review recorded eight associated tags separately.
[Scope map](clan_pub_widget_scope_01_map.tsv)
[Application receipt](clan_pub_widget_scope_01_root_apply.json)

Fourteen OV007 names cover widget construction, row drawing and
visibility, touch-to-pad input and the fullscreen message-request host.
The host name follows the child request through creation, status polling
and cleanup. The raw request program ID still has an open role.
[Widget aliases](ov007_widget_helpers_01_accepted.tsv)
[Host review](ov007_widget_message_host_01_verdict.json)
[Earlier program hold](ov007_widget_message_host_01_prior_hold.tsv)

Thirteen data names cover the scene camera vectors, resource-load
records, window transitions and inline graphic and scrollbar storage.
Three heap presets have verified component sizes and open mode roles.
[Data aliases](scene_and_ui_data_01_accepted.tsv)
[Open heap labels](scene_and_ui_data_01_held.tsv)
[Combined application receipt](ov007_widgets_and_scene_data_01_root_apply.json)

The ROM build at `01771f2b` matches the original byte for byte. The gate
verified 42 source hashes, 14 function extents and 446 data exports. The
scope inventory counted 10,868 primary bindings across 71 maps.
[Combined ROM verification](widget_and_scene_data_01_full_gate.json)

Eight OV007 widget files gained 49 scoped names covering constructors,
row drawing, attached row visibility, touch-to-pad input and the message
request host. Scope verification reproduced all 168 identifier edits.
[Scope map](clan_pub_widget_scope_02_map.tsv)
[Application receipt](clan_pub_widget_scope_02_root_apply.json)

Eleven OV007 function names cover widget construction, three list setup
paths, row drawing and Clan Pub entry operations. Four function labels
remain open. One of those is a call from main whose target can resolve
in either OV007 or OV011.
[Function aliases](ov007_frontier_functions_01_accepted.tsv)
[Open function labels](ov007_frontier_functions_01_held.tsv)

Nine OV007 data names describe widget transitions, text-choice message
storage and Clan Pub resource descriptors. The list transition prefix
occupies 14 bytes, and the final two bytes of the consumer's 16-byte copy
come from the neighboring symbol. The text-choice message prefix has a
20-byte extent and one selector path reads beyond it. Three data labels
remain open, including the existing mixed-context block at `0x02142970`.
[Data aliases](ov007_frontier_data_01_accepted.tsv)
[Open data labels](ov007_frontier_data_01_held.tsv)
[Combined application receipt](ov007_frontier_01_root_apply.json)

The ROM build at `229dc814` matches the original byte for byte. The gate
verified 38 source hashes, 11 function extents and 458 data exports. The
scope inventory counted 10,917 primary bindings across 72 maps.
[Combined ROM verification](clan_pub_frontier_01_full_gate.json)

## Clan Pub and list widgets

Ten OV007 function names cover string and element collection, list
refresh, indexed row drawing, entry initialization and text-panel
lifecycle. Six entry and state wrappers still have open selector or
ownership roles.
[Function names](clan_pub_lists_01_functions_accepted.tsv)
[Function review](clan_pub_lists_01_functions_verdict.json)
[Open function labels](clan_pub_lists_01_functions_held.tsv)

Eleven data names describe slot evaluation tables, resource descriptors
and keys, image element IDs, visibility storage and a text-panel
transition. Two data symbols have unclassified trailing bytes. A
third has a verified transition use and an open panel operation.
[Data names](clan_pub_lists_01_data_accepted.tsv)
[Data review](clan_pub_lists_01_data_verdict.json)
[Open data labels](clan_pub_lists_01_data_held.tsv)
[Symbol application receipt](clan_pub_lists_01_alias_apply.json)

Eight Clan Pub and widget sources gained 94 scoped names, including 43
fields. Independent reconstruction reproduced all 375 identifier edits
and accounted for 124 retained declarations. The scope edits preceded
the collector rename in the unit-preview list source, which matched
natively after both changes.
[Scope map](clan_pub_lists_01_scope_map.tsv)
[Scope review](clan_pub_lists_01_scope_verdict.json)
[Scope application receipt](clan_pub_lists_01_scope_apply.json)

The ROM build at `eb589e6f` matches the original byte for byte. The gate
verified 37 source hashes, 10 function extents and 472 data exports. The
scope inventory counted 11,011 primary bindings across 73 maps.
[Combined ROM verification](clan_pub_lists_01_full_gate.json)

## OV007 callbacks and visibility tables

Twelve function names cover shared content callbacks, entry-header and
preview drawing, list image presets, and slot evaluation. Six functions
still have open roles. Earlier holds for the shared content callbacks
are preserved alongside the reviewed resolutions.
[Function names](ov007_callbacks_01_functions_accepted.tsv)
[Open functions](ov007_callbacks_01_functions_held.tsv)
[Function history](ov007_callbacks_01_functions_history.json)

Ten data names describe complete visibility groups, image-style and
image-control tables, and the entry-header resource key. The reviewed
six-byte visibility group has additional biased references into
other linked symbols.
[Data names](ov007_callbacks_01_data_accepted.tsv)
[Open data labels](ov007_callbacks_01_data_held.tsv)
[Data history](ov007_callbacks_01_data_history.json)

The two boundary proposals cover 240+6 and 14+6 byte splits. An isolated
DSD preview preserved storage and 1,731 relocations across 296 objects.
Four names are candidates pending review of the split. The current
linked objects retain their original 246-byte and 20-byte extents.
[Boundary preview](ov007_callbacks_01_boundary_preview.json)
[Candidate names](ov007_callbacks_01_boundary_candidate_names.tsv)
[Boundary contract](ov007_callbacks_01_boundary_candidate_contract.json)

Nine OV007 sources gained 63 scoped names, including 17 fields.
Independent reconstruction reproduced all 278 edits and identified 100
retained declarations. The row-visibility callback passed native
matching after both the scoped edits and its data-symbol rename.
[Scope map](ov007_callbacks_01_scope_map.tsv)
[Scope review](ov007_callbacks_01_scope_verdict.json)
[Symbol application receipt](ov007_callbacks_01_alias_apply.json)

The ROM build at `a5ef7591` matches the original byte for byte. The gate
verified 36 source hashes, 12 function extents and 485 data exports. The
scope inventory counted 11,074 primary bindings across 74 maps.
[Combined ROM verification](ov007_callbacks_01_full_gate.json)

## OV007 widget helpers and data boundaries

Seventeen function names cover content host constructors, list selection
and drawing helpers, text suffix handling, and entry evaluation. Two
function roles remain open. The constructor evidence records the
unwritten carrier words and the original physical result register.
[Function names](ov007_boundary_widget_01_functions_accepted.tsv)
[Open functions](ov007_boundary_widget_01_functions_held.tsv)
[Function review](ov007_boundary_widget_01_functions_verdict.json)

The 246-byte visibility symbol now has a 240-byte panel preset table
and six failure result codes. The 20-byte text symbol now has seven
message IDs and six viewport element IDs. The anonymous split was linked
before applying any of the four aliases. It matched the original ROM,
and 296 DSD objects retained their storage and 1,731 relocations.
Existing biased references still target the same bytes.
[Data names](ov007_boundary_widget_01_boundary_accepted.tsv)
[Boundary installation](ov007_boundary_widget_01_boundary_install.json)
[Installed DSD verification](ov007_boundary_widget_01_boundary_installed_dsd.json)
[Intermediate linked ROM](ov007_boundary_widget_01_boundary_intermediate_rom.json)

Six sources gained 134 scoped names. Independent reconstruction checked
all 922 edits, 53 fields and the one private macro capture. The reviewed
map uses renderX and renderY for the coordinate destinations and records
the declared preview-entry prefix without assigning a capacity. The
three sources with scoped and global edits matched after both.
[Scope map](ov007_boundary_widget_01_scope_map.tsv)
[Scope review](ov007_boundary_widget_01_scope_verdict.json)
[Alias application receipt](ov007_boundary_widget_01_alias_apply.json)

The final ROM build at `0c461fa7` matches the original byte for byte.
The gate verified 44 source hashes, 17 function extents, and 487 tracked
data exports. The four named split segments retained their exact linked
bounds. The scope inventory counted 11,208 primary bindings in 75 maps.
[Combined ROM verification](ov007_boundary_widget_01_full_gate.json)
[Final split bounds](ov007_boundary_widget_01_split_gate.json)

## OV007 widget resources and cell overlays

Seventeen function names cover list refresh and selection helpers,
entry evaluation, message hosts, and the two cell-overlay families.
One constructor remains open because its callback role is unresolved.
The paired cell overlays use the same grid origin. One family also
applies the original periodic child Y offset.
[Function names](ov007_resources_01_functions_accepted.tsv)
[Open function](ov007_resources_01_functions_held.tsv)
[Function review](ov007_resources_01_functions_verdict.json)

Ten data names cover transitions, element IDs, resource descriptors and
entry-group presets. Evidence for the content panel now establishes
the complete 16-byte transition preset, with the earlier research
hold preserved. Eight data labels remain open. The 92-byte indexed
text BSS owner has 62 bytes of established buffer use.
[Data names](ov007_resources_01_data_accepted.tsv)
[Open data labels](ov007_resources_01_data_held.tsv)
[Data review](ov007_resources_01_data_verdict.json)

The 18-byte mixed indicator and list-visibility object has a proposed
12+6 byte split. An isolated DSD preview preserved allocated storage
and 1,731 relocations across 296 objects. The two proposed names
passed conditional semantic review. The current linked object still
occupies 18 bytes.
[Split preview](ov007_resources_01_boundary_preview.json)
[Candidate names](ov007_resources_01_boundary_candidate_names.tsv)
[Conditional review](ov007_resources_01_boundary_conditional_verdict.json)

Ten widget and entry sources gained 119 scoped names, with 52
field spans verified. Independent reconstruction reproduced all 526
edits. Three sources passed native matching after both their scoped
and global identifier changes.
[Scope map](ov007_resources_01_scope_map.tsv)
[Scope review](ov007_resources_01_scope_verdict.json)
[Application receipt](ov007_resources_01_alias_apply.json)

The ROM build at `06f3f1d8` matches the original byte for byte. The gate
verified 52 source hashes, 17 function extents, and 503 tracked data
exports. The scope inventory counted 11,327 primary bindings in 76 maps.
The source bridge pins both split consumers after the resource aliases.
[ROM verification](ov007_resources_01_full_gate.json)
[Split consumer source bridge](ov007_resources_01_boundary_source_bridge.json)

## OV007 unit preview indicators and cell callbacks

Twelve function names cover the cell-overlay callbacks and position
updates, indexed message requests, list refresh, and slot threshold
checks. Two earlier callback holds now have exact caller and periodic
offset evidence. Seven function labels remain open, including an
auxiliary cell callback and raw evaluation formulas.
[Function names](ov007_indicator_01_functions_accepted.tsv)
[Open functions](ov007_indicator_01_functions_held.tsv)
[Function review](ov007_indicator_01_functions_verdict.json)

The 18-byte mixed object now has six unit-preview indicator element IDs
in a 12-byte segment and a 6-byte list visibility preset. The latter
holds two element IDs and two route bytes. The anonymous split linked
before the aliases, preserving the original ROM, allocated storage and
1,731 relocations across 296 DSD objects. The existing biased reads
still resolve to the same bytes.
[Data names](ov007_indicator_01_boundary_accepted.tsv)
[Boundary installation](ov007_indicator_01_boundary_install.json)
[Installed DSD verification](ov007_indicator_01_boundary_installed_dsd.json)
[Intermediate ROM verification](ov007_indicator_01_boundary_intermediate_rom.json)

Eight OV007 sources gained 93 scoped names, including 30 fields.
Independent reconstruction reproduced all 601 edits and accounted for
195 retained declarations. The review narrowed one evidence note to
describe a gate bit. Four files matched after both edit groups.
[Scope map](ov007_indicator_01_scope_map.tsv)
[Scope review](ov007_indicator_01_scope_verdict.json)
[Alias application receipt](ov007_indicator_01_alias_apply.json)

The final ROM at `552acfb8` matches the original byte for byte.
The gate verified 34 source hashes, 12 function extents and 504 tracked
data exports, including both new data segments. The scope inventory
counted 11,420 primary bindings across 77 maps.
[ROM verification](ov007_indicator_01_full_gate.json)
[Final split bounds](ov007_indicator_01_split_gate.json)

## OV007 callback details and choice-window data

Fifteen function names cover cell-overlay construction and animation,
script-side entry selection results, indexed messages, and preview
setup. The result predicates preserve the original script protocol,
including null and raw-state behavior. Three function labels remain open.
[Function names](ov007_callback_detail_01_functions_accepted.tsv)
[Open functions](ov007_callback_detail_01_functions_held.tsv)
[Function review](ov007_callback_detail_01_functions_verdict.json)

Four data names cover content-view element IDs, choice-window message
IDs and callback flags, and the existing one-byte list-preset row count
base. The list consumers retain their original cross-label strides.
Fourteen data labels remain open.
[Data names](ov007_callback_detail_01_data_accepted.tsv)
[Open data labels](ov007_callback_detail_01_data_held.tsv)
[Data review](ov007_callback_detail_01_data_verdict.json)

A copied DSD preview tested the proposed 4+4 byte indexed-message
host BSS split. It preserved allocated storage and 1,731 relocations
across 296 objects. The pointer name has conditional approval for
the first four bytes. The second half's role remains open.
[Split preview](ov007_callback_detail_01_boundary_preview.json)
[Conditional review](ov007_callback_detail_01_boundary_conditional_verdict.json)

Ten callback sources gained 67 scoped names, including 23 fields.
Independent reconstruction reproduced all 338 edits and accounted for
124 retained declarations. Four files matched after both edit groups.
[Scope map](ov007_callback_detail_01_scope_map.tsv)
[Scope review](ov007_callback_detail_01_scope_verdict.json)
[Application receipt](ov007_callback_detail_01_alias_apply.json)

The final ROM at `ceff7b07` matches the original byte for byte.
The gate verified 42 source hashes, 15 function extents, and 522 tracked
data exports. The scope inventory counted 11,487 primary bindings across
78 maps. The source bridge pins the BSS consumer after the alias batch.
[ROM verification](ov007_callback_detail_01_full_gate.json)
[BSS consumer source bridge](ov007_callback_detail_01_boundary_source_bridge.json)

## OV007 indexed-message host and widget helpers

Sixteen function names cover list record updates, content panel
construction and refresh, entry group deficits, choice-window
callbacks, and inventory subtraction. The empty content-view callback
has the original void calling convention. Two record roles remain open.
[Function names](ov007_bss_host_01_functions_accepted.tsv)
[Open functions](ov007_bss_host_01_functions_held.tsv)
[Function review](ov007_bss_host_01_functions_verdict.json)

The eight-byte BSS symbol now has a four-byte indexed-message host
pointer and a four-byte anonymous tail. The installed split preserved
allocated storage and 1,731 relocations across 296 DSD objects. The
anonymous split linked and reproduced the original ROM before the
pointer alias was applied. The adjacent 20-byte owner and its earlier
hold are preserved.
[Pointer name](ov007_bss_host_01_boundary_accepted.tsv)
[Boundary installation](ov007_bss_host_01_boundary_install.json)
[Installed DSD verification](ov007_bss_host_01_boundary_installed_dsd.json)
[Intermediate ROM verification](ov007_bss_host_01_boundary_intermediate_rom.json)

Eight sources gained 64 scoped names, including 25 full fields.
Independent reconstruction reproduced all 390 edits and accounted for
97 retained declarations across nine reviewed sources. Two files matched
after both edit groups.
[Scope map](ov007_bss_host_01_scope_map.tsv)
[Scope review](ov007_bss_host_01_scope_verdict.json)
[Alias application receipt](ov007_bss_host_01_alias_apply.json)

The final ROM at `673a0e20` matches the original byte for byte.
The gate verified 40 source hashes, 16 function extents and 523 tracked
data exports, including the 4+4 byte split and its 20-byte neighbor.
The scope inventory counted 11,551 primary bindings across 79 maps.
[ROM verification](ov007_bss_host_01_full_gate.json)
[Final BSS bounds](ov007_bss_host_01_split_gate.json)

## OV007 widget flow and preset data

Seventeen function names cover list selection helpers, cell-overlay
updates, message forwarding, panel refresh and composite configuration.
The review verified the original register forwarding and the void
declarations used by hidden-result callers. Two function roles remain
open.
[Function names](ov007_widget_flow_01_functions_accepted.tsv)
[Open functions](ov007_widget_flow_01_functions_held.tsv)
[Function review](ov007_widget_flow_01_functions_verdict.json)

Twelve data names cover page and list preset bases, transition and
resource records, and the split grid-neighbor offset storage. The
one-byte bases retain their original cross-label indexing. Five data
roles remain open, including the mixed 20-byte BSS owner.
[Data names](ov007_widget_flow_01_data_accepted.tsv)
[Open data labels](ov007_widget_flow_01_data_held.tsv)
[Data review](ov007_widget_flow_01_data_verdict.json)

The first record-type byte in the three-byte preset symbol has a
conditional name. A copied DSD preview tested a 1+2 byte split and
preserved storage and 1,731 relocations across 296 objects. The
two-byte tail's role remains open.
[Candidate name](ov007_widget_flow_01_boundary_candidate_names.tsv)
[Split preview](ov007_widget_flow_01_boundary_preview.json)
[Conditional review](ov007_widget_flow_01_boundary_conditional_verdict.json)

Ten sources gained 100 scoped names, including 32 fields. Independent
reconstruction reproduced all 506 edits, verified both same-file macro
captures, and accounted for 111 retained declarations. The panel
text-and-number code passed native matching after both edit groups.
[Scope map](ov007_widget_flow_01_scope_map.tsv)
[Scope review](ov007_widget_flow_01_scope_verdict.json)
[Application receipt](ov007_widget_flow_01_alias_apply.json)

The final ROM at `dc2904a5` matches the original byte for byte.
The gate verified 51 source hashes, 17 function extents and 537 tracked
data exports. The scope inventory counted 11,651 primary bindings across
80 maps. The source bridge pins the three preset split consumers after
the alias batch.
[ROM verification](ov007_widget_flow_01_full_gate.json)
[Preset split consumer source bridge](ov007_widget_flow_01_boundary_source_bridge.json)

## OV007 initial preset record type

The first byte of the original three-byte preset owner is
`gMenuWidgetListPresetFirstRecordType`. Its two-byte tail remains anonymous,
and the adjacent text-variant count byte keeps its bounds. The original
stride-ten access and record-index bias are preserved.

The guarded insertion preserved the allocated bytes and 1,731 relocations.
The installed 296 objects matched the reviewed DSD fixture. The anonymous
stage matched the original ROM byte for byte and preserved all 538 tracked
exports with the reviewed bounds before the one-byte name was applied.
[Guard review](ov007_preset_record_type_01_guard_review.json)
[Boundary installation](ov007_preset_record_type_01_boundary_install.json)
[Installed DSD verification](ov007_preset_record_type_01_installed_dsd.json)
[Anonymous ROM verification](ov007_preset_record_type_01_intermediate_rom.json)
[Alias review](ov007_preset_record_type_01_alias_review.json)

The named build at `331700f5` matches the original ROM byte for byte.
The final gate verified the one changed source and 538 linked exports,
including the one-byte head, two-byte anonymous tail and one-byte successor.
[ROM verification](ov007_preset_record_type_01_full_gate.json)
[Final split bounds](ov007_preset_record_type_01_final_bounds.json)

## OV007 mixed ClanPub and menu data

Fourteen whole-owner names remain open after review of the original
loads, linked ranges and existing evidence. The 24-byte owner at
`0214226c` has a 16-byte entry-header transition prefix, six composite
mode bytes indexed by display variant, and a two-byte unclassified tail.
The six mode bytes are reached through the existing biased ClanPub base.

A copied DSD preview preserved allocated storage and all 1,731
relocations across 296 objects. The live owner remains 24 bytes.
Installation requires review and proof on the exact installation stage.
[Held names](ov007_clan_data_01_held.tsv)
[Independent review](ov007_clan_data_01_review.json)
[Conditional split](ov007_clan_data_01_boundary_lead.json)
[Copied DSD preview](ov007_clan_data_01_copied_boundary_dsd.json)

## OV007 ClanPub entry evaluation and state

Two names describe the helpers that build four entry-evaluation thresholds
and check the unit property against a keyed evaluation group. Seventeen
functions remain open, preserving the earlier evidence and unresolved
roles.
[Function names](ov007_clan_evaluation_01_functions_accepted.tsv)
[Held functions](ov007_clan_evaluation_01_functions_held.tsv)
[Function review](ov007_clan_evaluation_01_functions_verdict.json)

Nine sources gained 64 scoped bindings, including 22 whole fields.
Independent reconstruction matched all 355 identifier edits, including
eight associated tags. The review accounted for 145 retained declarations
and two additional sources with zero edits.
[Scope map](ov007_clan_evaluation_01_scope_map.tsv)
[Scope review](ov007_clan_evaluation_01_scope_verdict.json)
[Scope application](ov007_clan_evaluation_01_scope_apply.json)

## OV007 menu widget grid and preset helpers

Nine names cover object close flags and destruction, list preset-code
and payload reads, entry grid construction, scroll stepping, and
selection and scroll copying. The preset accessor keeps its unsigned
fallback and original indexing. Both record-type dispatch and message
prefix selection use the returned code.
[Function names](ov007_widget_grid_02_functions_accepted.tsv)
[Independent review](ov007_widget_grid_02_functions_verdict.json)
[Application receipt](ov007_widget_grid_02_functions_apply.json)

The combined ClanPub and widget build at `bd74064b` matches the original
ROM byte for byte. The final gate verified 31 source hashes, 11 function
extents and 538 tracked data exports. The scope inventory counted 11,715
primary bindings across 81 maps. The conditional ClanPub data split now
has current source and linked-bound witnesses.
[ROM verification](ov007_clan_grid_01_full_gate.json)
[ClanPub split source bridge](ov007_clan_data_01_boundary_source_bridge.json)
[ClanPub live linked bounds](ov007_clan_data_01_boundary_linked_bounds.json)

## OV007 ClanPub transition and mode data

The 24-byte owner at `0214226c` now has three bounds. The first 16
bytes name the two entry-header transition records. The six bytes at
`0214227c` name the display-variant to composite-mode lookup. The last
two bytes stay anonymous. The original biased reads through
`021421c8` and the resource-load descriptor bounds remain intact.

The installed anonymous config reproduced the original ROM byte for
byte and matched all 540 tracked exports. The alias review then
approved the two names at the exact installed bounds.
[Guard review](ov007_clan_boundary_02_guard_review.json)
[Installed DSD verification](ov007_clan_boundary_02_installed_dsd.json)
[Anonymous ROM verification](ov007_clan_boundary_02_anonymous_rom.json)
[Alias review](ov007_clan_boundary_02_alias_review.json)

The named build at `b543edfc` matches the original ROM byte for byte.
The final gate verified the affected source and all 540 tracked exports,
including the two named ranges, the two-byte anonymous tail, the
original biased base and the following resource-load descriptor.
[Named ROM verification](ov007_clan_boundary_02_full_gate.json)
[Final bounds](ov007_clan_boundary_02_final_bounds.json)

## OV007 widget callbacks, grid movement and scoped names

Twelve function names cover grid callbacks, input readiness, scroll and
selection movement, details messages and applying ClanPub evaluation
results. The scroll-indicator callback now has an operation-level name
from the checked constructor and four visibility updates. All six
earlier hold rows remain in the record. Three unrelated functions
remain held. The ABI evidence records the entry-grid callback return
type and the constructor's register forwarding.
[Function names](ov007_widget_grid_03_functions_accepted.tsv)
[Held functions](ov007_widget_grid_03_functions_held.tsv)
[Function review](ov007_widget_grid_03_functions_review.json)
[Scroll-indicator approval](ov007_widget_grid_03_scroll_indicator_approval.json)
[ABI evidence](ov007_widget_grid_03_functions_abi_precision.json)

Forty scoped bindings change 197 identifiers across nine files. The
independent review corrected two evidence descriptions and reproduced
all nine source images. The combined scope and function edits passed
native matching on the grid-scroll step.
[Scope map](ov007_widget_grid_03_scope_map.tsv)
[Scope review](ov007_widget_grid_03_scope_review.json)
[Application receipt](ov007_widget_grid_03_scope_apply.json)

The widget grid build at `d09738ea` matches the original ROM byte for
byte. The final gate verified 29 source hashes, 12 function extents and
540 tracked data exports. The inventory counted 11,755 primary bindings
across 82 maps.
[ROM verification](ov007_widget_grid_03_full_gate.json)
