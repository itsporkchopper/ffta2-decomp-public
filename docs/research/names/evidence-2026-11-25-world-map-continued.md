# World Map cursor, effects, routes and Auction operations

Eleven anonymous overlay 003 functions now have names backed by their callers,
the registered source and the original relocation sites. The three-choice menu
remains held because the roles of its options are unresolved.

The [reviewed table](ov003_recon_02_independent_b1_reviewed.tsv) records the
11 accepted rows and the hold. All 23 affected C functions passed the native
comparison. The [sidecar projection](ov003_recon_02_sidecar_phase_projection.json)
keeps the byte-identical file move separate from the later identifier substitution
performed by the ROM build.
The [full ROM gate](landing45_worldmap_gate.json) passed at `fcaecd80`, including a direct
byte comparison and the expected single sidecar edit.

## ov003_recon_02_evidence.md

# World Map second tranche

Author proposal only: 12 fixed targets, 11 accepted spellings and one held function, zero globals. No production, config, cache, compiler or native writes by the investigator. All original source types, layouts, arithmetic, macros and ABI quirks remain exact.

The metadata shortlist was frozen on clean main87f988c0. Root then supplied exact current matching briefs on NAMING a36dc0a5. The author captured49 complete current C models and original envelopes, then two separately briefed auction receivers: actual union51. All51 current source hashes remain exact at finalization. The final committed head is recorded in metadata; no gate status is inferred from HEAD.

## Complete operation contracts

- **WorldMap_ResetMarkerToCurrentArea**: Reads save byte 0x16, maps it through gWorldMapAreaPointIndices and copies the signed world-map point to marker +0x1c0 X/Y with a 12-bit shift; called after initialization and world-route travel. Source: `src/ov003/func_ov003_02137208.c`.

- **WorldMap_UpdateNodeStateEffect**: Updates one node effect from save byte node+0xe4 and flag node+0x58d, with gated sequence/countdown transitions, slot replacement/release and sound suppression outputs; unknown state meanings and call-driven countdown units remain raw. Source: `src/ov003/func_ov003_0213896c.c`.

- **WorldMap_UpdateAuctionState**: Transitions the auction state when nonzero save byte 0xc3 matches or stops matching the metadata-derived 20-step quotient; resets or resolves auction records and conditionally restores map UI after messages, without assigning a calendar unit or unknown flag policy. Source: `src/ov003/func_ov003_0213b58c.c`.

- **WorldMap_PrepareShipLineTravel**: Before the ship-line task, chooses point 10 when save area is 9 and point 9 otherwise, positions cursor and marker together, clears cursor +0x50, sets scroll X/Y and clamps scroll; it does not update the saved area. Source: `src/ov003/func_ov003_0213e6a0.c`.

- **func_ov003_02132fe8 (held)**: The three-choice window lifecycle, mode-8 transitions and third-choice return to a submenu are proved, but the actual menu-option/domain roles and two disabling predicates remain unestablished; do not invent a save/load or system-menu label. Source: `src/ov003/func_ov003_02132fe8.c`.

- **WorldMap_UpdateAreaEfxChoiceCache**: When metadata byte 0x40 changes, rolls a choice from the current area record using nonzero threshold and Rand_NextU32(0)%101 <= threshold; otherwise reuses metadata byte 0x42 even across area changes; LoadAreaMap maps 0..3 to effect types 0x15..0x18, with no weather/calendar claim. Source: `src/ov003/func_ov003_02134a30.c`.

- **WorldMap_UpdateNodeStateEffects**: Iterates the loaded node records, calls the single-node updater with each global node ID and shared per-pass sound gates, and sets existing state-effect scale and attribute values; preserves the caller-supplied update gate. Source: `src/ov003/func_ov003_02138e10.c`.

- **WorldMap_ResetNodeEntryPositions**: Restores all node-entry X/Y fields from their stored base positions and moves the cursor only when the supplied selected index is encountered; callers use it after area load and route arrivals. Source: `src/ov003/func_ov003_02139924.c`.

- **WorldMap_IsCursorCycleNodeKind**: Returns membership in kinds 5..11,14,17..20; UpdateAreaCursor applies it only during L/R cycling alongside a separate save-flag predicate, so this does not classify a gameplay category or promise complete node eligibility. Source: `src/ov003/func_ov003_0213bdb8.c`.

- **WorldMap_TestReciprocalAreaLink**: For zero-based endpoints plus one, tests a flagged outgoing node link to the second area and any return node link to the first; only the forward node is flag-tested, and no graph-search or symmetric-flag claim is made. Source: `src/ov003/func_ov003_0213c418.c`.

- **WorldMap_UpdateNodeInfoPanel**: On a changed nonnegative signed node selection, refreshes the label, segmented panel text and node texture; a negative selection destroys the label, hides the panel only if +0x8390 was set and resets the previous index; unchanged nonnegative selection skips rebuilding. Source: `src/ov003/func_ov003_0213cf94.c`.

- **WorldMap_PrepareLinkedAreaExit**: For a nonzero node-record link byte, sets the existing raw area flag, refreshes that area auction lineup and returns the link to RunAreaMap exit handling; a zero link returns zero without calls and the helper itself does not enter an area. Source: `src/ov003/func_ov003_0213d2b0.c`.

## Decisive models and original ABI

`WorldMap_Init` establishes the world-map points and cursor/marker slot pointers; `TravelWorldRoute` writes the saved area and resets its marker on completion. `Main` calls the ship-line preparer immediately before the ship-line task; that task uses the same cursor/marker pair and direction-dependent spline endpoints. No saved-area update is attributed to the preparer.

`LoadAreaMap` allocates0x30-byte node entries and initializes their base coordinates, effect kind, global node ID, countdown/state fields and effect pointers. `UpdateAreaCursor` reads their X/Y and kind and invokes the classifier only for L/R cycling, with a separate raw save-flag gate. `TravelAreaRoute` invokes the node-position reset at arrivals. The single-node updater preserves its five physical operands and shared sound gates; all threshold/state numbers and countdown units remain opaque. The cached choice is sharedmetadata42, not an independently keyed cache for each area.

`BuildAreaJumpList` and `FindRoute` consume the reciprocal-link test. Original ARM independently proves 8-byte area rows,24-byte node rows, link byte+3 and inclusive first/last bounds. Only the forward node calls the dropped0x4e0 flag getter; the return edge does not repeat that flag test. The getter remains support-only and anonymous.

`RunAreaMap` passes three C operands to the two-formal node-info updater. Original0213cfa0 saves incomingr1;0213d218 forwards it to the texture loader. The third caller operand is not a mode for this callee. `Main` also retains the getter-return-r0/zero-C-operand flag setter chain, and the void-declared save-flag getter retains its physical r0 result. No prototype is repaired. Complete words/windows and qualified original references are in contract_proofs and auction_contract_addendum.

The auction updater reads the same save-block state as the full auction lineup/reset routines. Its enable path resets record tables, while its disable path resolves records through the shared bidder list and save-byte-bank writer. Conditional map UI restoration and unknown period units/flag policies remain explicit. Two added receiver bodies close these effects without broadening the name.

## Source effects and chronology

The final11 aliases affect23 registered C files with57 identifier occurrences and no other text changes; the full lexical inverse is exact. All affected C files are within the51 matched models. Source moves total12:11 C owners plus the tracked c418.c.b sidecar. Rename.py moves that sidecar byte-exact; integrate.sh later substitutes its one definition identifier. The two phase hashes and full sidecar texts are preserved separately. No hypothetical/native compilation was run by the author.

Original746f early table,17e9 reason-corrected table and finalbeef spelling table remain distinct. Three reason precisions narrow conditional UI behavior and shared cache reuse. The old cached-choice spelling triggered names.py's hex-substring heuristic; only that name changed to the exact Efx/cache spelling. Official final lint passed11rows/0errors/0warnings. The initial static move-count guard expected11 and stopped before proof output; the corrected count12 includes the tracked sidecar. A prior static effect proof is preserved as an exact-hash reconstruction with honestly recorded original commit recovery, not mislabeled as a surviving snapshot.

History screening uses the preserved508-content union and a fresh exact current canonical/registry target check. Old medium suggestions are retained verbatim; canonical flag-bank drops and all noncanonical exclusions are unchanged. Five already-landed WorldMap/drop-history overlaps are separately recorded as an existing integration concern, not resolved or renamed by this tranche.

## ov003_recon_02_report.md

# World Map second tranche

11 supported names,1 held function,0globals. Final proposal:ov003_recon_02_out02.tsv.51 complete matched C models;21 original module images;888 physically checked qualified original words.23 C files/57 identifier changes,12moves including one tracked sidecar; separate integrate-phase sidecar change1token.

Final independent review and root application/ROM gate remain required. No author compiler, native, source, config or shared-cache writes. Full mechanics, retained ABI, old rows and phase chronology are in evidence and pinned companions.

## ov003_recon_02_unresolved.tsv

```tsv
func	func_ov003_02132fe8		drop	Three-choice window lifecycle and mode-8 transitions are established, but actual menu-option roles and disabling-predicate semantics remain unproved; retain current source/prototypes and leave anonymous.
```

## ov003_recon_02_independent_b1_report.md

# Independent World Map review

PASS for all11 exact pairs in final out02 table beef516f; preserve the12th held three-choice-menu row. Zero naming fixes or drops are required.

The review began with blind full-body contracts for the12 targets, then independently read all39 supporting bodies after certified current briefs. All51 current sources and original envelopes remain exact. Physical decoding confirms888 qualified reference records at887 unique physical sites; the distinction preserves one alternative overlay identity. Twenty-one module symbol tables and the complete238-artifact author enclosure pass hash/size checks.

The11 aliases affect23 C files and57 identifier tokens with exact lexical inverse and unchanged other bytes. Twelve paths move:11 registered C functions plus the tracked c418.c.b sidecar. Rename.py leaves the sidecar body unchanged; integrate.sh later substitutes its sole old definition token. Keep the two phases and their distinct hashes. No extra registered function or compiler proof is attributed to the sidecar.

The final names preserve opaque node states, effect values, calendar units, flag banks and menu choices. Shared metadata42 can survive area changes. Auction restoration and panel hiding remain conditional. All physical argument/return quirks and asymmetric reciprocal-link flags stay exact.

Early746f, reason-corrected17e9 and lint-safe beef tables remain distinct. Our first byte checker stopped after source checks at a move-order comparison; its exact helper and additive correction remain retained. A subsequent input guard preserved the earlier preseal lint precision observation rather than overwriting it. Final raw-byte completion passed with no compiler/native/DSD or author-validator execution. These are checker/metadata corrections, not source variants.

Durable records must retain all12 author-listed companions, complete author evidence/report/unresolved plus this report and the independent proofs. Old support-only drops are not reopened by these11 decisions. Application and the original-ROM gate remain Root responsibilities.
