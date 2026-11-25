# Sound player array and Auction input rectangles

`gNnsPlayers` names the 32-record sound player array. Its explicit 1,152-byte extent excludes four anonymous trailing bytes. Both member view names retain their original addresses as zero-sized global BSS objects. `gAuctionInputHitRects` names the separate 96-byte table of six input rectangles.

The [review correction](nns_player_owner_boundary_01_independent_erratum.json) governs the original field descriptions below. Current code proves that byte +32 is initialized to 0x7f. Bytes +33 through +35 remain unclassified.

## Linker correction

The first [ROM gate](landing44_overlap_gate_failure.json) rejected overlapping
positive symbol sizes in the BSS object. The [independent correction review](nns_player_owner_boundary_02_independent_report.md)
approved setting both member view sizes to zero at their exact existing
addresses. Each view still addresses a four-byte field in every 36-byte record.
The older size estimates below describe the historical export metadata.

The [first isolated link](landing44_bss0_output_directory_failure.json)
reached output generation and failed because the scratch tree lacked the
linker's `build/` output directory. With that directory present the
[isolated link](landing44_bss0_scratch_link_success.json) succeeded. Its
[export comparison](landing44_bss0_scratch_link_export.json) verified both
member addresses, the 1,152-byte owner, four-byte anonymous tail, the
96-byte Auction table and 676 other unchanged exports. The
[native receipt](landing44_bss0_native_application.json) records seven matches
against the corrected configuration.
The [full ROM gate](landing44_gate.json) passed at `36410f5a` with a direct
byte comparison, and its [linked export check](landing44_bss0_final_link_export.json) passed.

## nns_player_owner_boundary_01_evidence.md

# Two backed data-owner names

Frozen proposals: `data_02124224 → gNnsPlayers` is conditional on the exact explicit1152-byte BSS parent and anonymous4-byte end anchor; `data_ov004_0213dd8c → gAuctionInputHitRects` is ordinary alias only. The exact two five-column rows are in out.tsv and the precise metadata operation/expected object changes are in proposal_contract.json. All source and production state remain untouched by this author.

## Current scope and evidence

Root states current naming HEAD de8df96f is committed and in the five-BSS gate. Actual main symbols SHA99d849a71d259985aa6690792ff0baa6724945b105018ad3060184abd23d9ec8 equals the Root overlap preview input. The current canonical3041-row prefix is frozen; neither new owner has a canonical accepted or drop row. The two existing accepted field-view rows are preserved exactly. The earlier assessment/report and metadata-only observation remain historical inputs, not replaced by the final proposal. No ROM gate is claimed for these two new names.

All nine requested current Root briefs passed before body inspection. The additional HitRects_Add brief passed before its actual receiver was inspected. Ten complete current C files and original envelopes are frozen. Nine qualified original literal words establish six NNS owner-base references, two field-view-base references and one ov004 rectangle-table reference. Both module identities are explicit throughout. Seven C files actually change through14 identifier tokens; the two member setters and HitRects_Add remain unchanged support. affected_files.tsv lists exact original/projected hashes and edit totals. No source moves occur.

The exact complete roles, current sources, original bytes, full primary files and field/setter/caller limits are retained in assessment.json, hit_rect_receiver.json and report.md. All local primary references match their original durable manifests:11 dsd v0.12.1 files and12 SDK references. Whole current21 symbol/relocation sets are preserved. Record/list/heap types are not rebuilt or reinterpreted.

## NNS parent, retained views and tail

Current NNSi_SndPlayerInit uses32 elements of sizeof(E)=36, while the separate gNnsSequencePlayers uses16 elements of68 bytes. The NNS parent contains two12-byte lists, playable count at24, allocatable channel mask at28, volume byte32 and three record-owned padding bytes33..35. Full primary NNSSndPlayer and actual32×36 pointer progression establish the entire owner1152 bytes. Initialization sets the lists, count1, mask0 and volume127; it does not clear all1152 bytes or establish padding values. These record-owned bytes are distinct from the unknown4 bytes after the last record.

CreateHeap/AllocHeap/DisposeHeap act on the second list at player+12. AllocSeqPlayer compares first-list count against the indexed player's playable count and inserts the selected runtime sequence player. StopSeqByPlayerNo matches each of16 runtime sequence-player owners against the exact indexed parent. The two member setters use36-byte stride; playable count truncates its input to u16 then stores a whole32-bit word, while channel-mask setter stores raw32 bits. Original unchecked indices, partial extern layouts, types, signatures, callback operands and failure behavior remain exact. No broader valid-index/runtime-access guarantee is introduced.

Required metadata, before ordinary rename:

```text
data_02124224 kind:bss(size=0x480) addr:0x02124224
gNnsPlayerPlayableSequenceCountView kind:bss addr:0x0212423c
gNnsPlayerAllocatableChannelMaskView kind:bss addr:0x02124240
data_021246a4 kind:bss addr:0x021246a4
data_021246a8 kind:bss addr:0x021246a8
```

Only the parent kind is replaced and the anonymous a4 boundary is inserted. The two existing member rows and the a8 successor remain exact. Each view selects32 four-byte fields at stride36; all64 numeric spans are in the immutable metadata receipt and validated inside the parent. Last spans are[02124698,0212469c) and[0212469c,021246a0). All64 fields remain physically identical. External tail[021246a4,021246a8) stays unknown and anonymous. A simple end cut without explicit parent size would leave the parent clipped at24 bytes by the first interior alias.

Pinned dsd explicit BSS sizing permits parent/member overlap without a same-address duplicate. Root's installed preview independently emits parent24→1152, first member4 unchanged, second member1128→1124 and new anonymous tail4. Member ELF st_size is not the noncontiguous128-byte payload or stride. The expected4-byte reduction in the mask view's automatic st_size must be allowed explicitly rather than hidden by a false all-other-sizes-equal claim.

Root's complete isolated object delta covers6269 objects:6268 byteexact and only _dsd_gap@main_28.o changed in metadata. Its initialized sections remain byteexact and710 normalized relocations are unchanged;376 other BSS records and NOBITS geometry[8,3,0,71828,1] remain unchanged. Existing exact member lookup and tail address tests pass. These are Root previews, not semantic/application approval or author fixture runs.

The checked writer must guard the exact input-root/hash/old row, intended positive size1152, section/file bounds, both named interiors, one new raw end row, unknown4-byte tail and preserved successor. No alias deletion, same-address name, C type/sizeof change or new storage is authorized. Applicable ordinary rename matching and original-ROM gate remain Root's application work. Existing asmsrc nearest-lower fallback is not generalized bounded containment: retaining exact member names and the anonymous end anchor is essential. General fixed-size lookup improvements remain separate.

## Auction rectangle owner

Auction_RegisterInputHitRects copies Blk{u32 w[24]}=96 bytes, iterates six records at stride16 and passes each to HitRects_Add with separate flag4. The receiver copies exactly signed x0,y0,x1,y1 (16 bytes), stores the flag in a fifth destination word and preserves the original clamps/count behavior. No source-table fifth word, flag category, screen policy or other invented semantics is included.

The owner is[ov0040213dd8c,0213ddec), exactly96 bytes at current .rodata end. The next raw symbol0213de00 is in separate .data;20 intervening bytes are inter-section alignment space outside the table. Root independently confirms checkpoint42 linked ELF size96. The old116-byte research objection used the next symbol across that section boundary; the original table/row/hash remain preserved, with this stronger section/receiver/actual-object evidence as a separate resolution. No claim is made that the inter-section bytes have table ownership or known values.

Ordinary alias is sufficient. Do not insert a BSS boundary into initialized data, resize the source record, migrate sections or add an unnecessary typed-data representation. Preserve all initialized bytes/relocations and physical section geometry.

## History and exact limits

The full original research tables and six deduplicated direct row observations are retained in prior/ and the contract. They include older NNS1152/1156 and24-byte-prefix holds, SDK15 whole-owner hold and the Auction116-byte nearest-symbol hold. They were research holds rather than canonical owner drops. Current canonical member acceptances remain intact. The old incorrect16×72 interpretation is not revived; actual and corrected primary evidence is32×36 despite the coincident total. The early canonical query guard accidentally looked for accepted view names in the old-ID column; its exact failed helper/receipt remain preserved, and the corrected metadata-only session42222 exited0. No compiler/source variant resulted.

Unknown four-byte NNS tail, unrelated64 bytes in the five prior BSS tails, mixed UI counter/pool ownership and padded-string leads remain unresolved. Boundaries cannot supply missing semantic ownership. No enum, units, unknown policy, flags, lifetime, resource type or padding values are invented.

Only ignored research copies and metadata were written. There was no new Clang/AST/native/compiler/build/DSD fixture/Git/cache/source/config/docs/records command by this author. The14-token simultaneous ordinary rename is verified in memory with complete file lexical inverse and identical nonidentifier bytes, preserving every type/prototype/expression/call/control/macro/string byte apart from the two approved global identifiers. Final independent approval is still required before production adoption.

## nns_player_owner_boundary_01_report.md

# NNS player owner and remaining structural leads

The NNS owner role is established. Current initializer uses32 records with36-byte stride; complete heap/sequence consumers and the two retained setters agree with the pinned primary NNSSndPlayer definition. These are player records, distinct from16×68-byte gNnsSequencePlayers. The initializer writes two lists, count, mask and volume; it does not clear the whole1152-byte allocation or its record padding.

The guarded representation is:

```text
data_02124224 kind:bss(size=0x480) addr:0x02124224
gNnsPlayerPlayableSequenceCountView kind:bss addr:0x0212423c
gNnsPlayerAllocatableChannelMaskView kind:bss addr:0x02124240
data_021246a4 kind:bss addr:0x021246a4
data_021246a8 kind:bss addr:0x021246a8
```

The two view rows remain exact. Each selects32 noncontiguous4-byte fields at stride36, wholly inside parent[02124224,021246a4). Their final spans are02124698..0212469c and0212469c..021246a0. The record-owned final volume/padding lies inside the parent through021246a4; the four bytes[021246a4,021246a8) remain unknown and anonymous. No same-address alias or C type change is required. An end cut alone fails: the first member at+24 would still clip the automatic parent size to24.

The pinned v0.12.1 dsd parser supports explicit BSS size and SymbolKind::size returns it without clipping to a later interior symbol. The delinker emits overlapping symbol metadata while reserving the whole file BSS section once. Root's isolated installed preview confirms parent24→1152, count-view4→4, mask-view1128→1124 and raw tail4, with376 other BSS records and NOBITS geometry unchanged. Exact named member lookups, last-member expression and every tested tail address are preserved. This is Root representation proof, not an author fixture or application approval.

A separately approved name such as gNnsPlayers can therefore name a complete backed owner. The checked metadata writer must replace only the exact old kind row, insert only the raw end anchor and preserve both member symbols. Ordinary rename follows that reviewed edit. Expected ELF size deltas must explicitly include the mask-view reduction4; do not promise every other st_size unchanged. The source declarations, list fields, original unchecked indices, setter truncation, prototypes and all ABI remain unchanged. Applicable matching/selftests and original-ROM gate remain Root's application checks.

Current tools/match.py parses bss(size=0x480) into Sym.size. tools/asmsrc.py still selects the nearest lower non-label for inexact addresses without enforcing data/BSS size. This local route works because exact member names retain priority and the anonymous end anchor protects the unknown tail. It does not fix generalized bounded containment or turn member-view ELF sizes into their128-byte noncontiguous payloads. Never use kind:label for the protective tail or delete the accepted member views to make the base appear larger.

The other useful lead is Auction input hit rectangles at ov0040213dd8c. Actual RegisterInputHitRects copies all24 words, submits six16-byte records and registers the collection. Newly briefed HitRects_Add consumes exactly signed x0/y0/x1/y1 (16 bytes), then stores its separate flag argument as a fifth destination word. The literal4 is not part of the source table. The neutral gAuctionInputHitRects role is supported without guessing the flag category or modifying clamps.

The table ends0213ddec, exactly at current .rodata end. The next symbol0213de00 is in a separate .data section. The old116-byte nearest-symbol objection crossed20 bytes of inter-section alignment space. Root independently confirms actual checkpoint42 linked ELF st_size96; existing cached objects also showed96, but those cached observations are not attributed to the current stage. An ordinary approved name is the simplest path, with no added boundary or typed-data kind necessary. Preserve the separate20-byte alignment space and all section geometry; do not call it table payload or infer its values.

Other leads remain held. The mixed12-byte02130f4c slice has counters and an object-pool pointer without a proved coherent whole owner; metadata cannot supply that meaning. Padded strings require their own NUL/payload/section/reference closure. The64 unknown bytes in the five prior BSS tails remain anonymous and gain no meaning from these two findings.

All nine requested current Root briefs passed before body inspection; a tenth HitRects_Add receiver was read after its own successful brief. Immutable copies, original envelopes, complete local primary sources with verified original manifests, all21 symbol/relocation inputs, nine qualified original pointer words and the Root overlap preview are in nns_player_owner_boundary_01_assessment.json and hit_rect_receiver.json. No compiler, Clang, native, dsd fixture, Git or production mutation was run by this author. The assessment is an investigation result, not a frozen rename/application approval.

One metadata helper stopped after its source/ROM reads because it searched accepted member names in the canonical old-ID column. The preserved guard receipt corrects that query to use the canonical final-name column; no source or proposal variant existed. Exact original canonical rows use data_0212423c/40, and neither candidate owner has a prior canonical decision. The corrected metadata-only helper exited0 in session42222. The earlier metadata-only observation is kept separately, not relabelled as final source-body analysis.

## nns_player_owner_boundary_01_independent_report.md

GO for the exact reviewed two-row table, with the explicit NNS metadata operation required before its alias. The two name pairs remain unchanged from frozen3826dbbd. One reason-only correction avoids claiming semantic padding. Mandatory independent erratum also narrows unproved current-volume and trailing-record-byte wording in the frozen contract.

NNS parent gNnsPlayers is32 existing36-byte player-control records (1152 bytes), distinct from16 runtime sequence players. Set parent kind:bss(size=0x480), retain exact existing playable-count and channel-mask member rows/addresses and all64 strided spans, then insert raw data_021246a4 for the unknown4-byte tail. Member ELF st_size4/1124 does not describe their stride or semantic payload. No array/record type,prototype,index guard,initializer behavior or allocation changes.

Auction gAuctionInputHitRects is an ordinary alias for six complete16-byte signed endpoint records,96 bytes ending at ov004.rodata end0213ddec. HitRects_Add receives flags4 separately and clamps destination. Exclude the20 bytes before.data starts0213de00; no new Auction boundary or extent change.

Independent early checks verified ten current brief/log/source models,21 original images,nine qualified original references and numeric matches,installed gap28 exact parent/mask/tail metadata delta with all other symbols/initialized bytes/NOBITS geometry and710 normalized relocations unchanged,and actual landing ELF96-byte Auction export. Root full6269-object comparison remains pinned without replay. Final checks verified157 author artifacts,14 core pins,all21 current symbol tables,seven exact source projections/fourteen token edits,3041-row canonical prefix and both existing view acceptances,six prior direct research rows and all captured historical path hashes. Writer89ba1d70 is bounded to explicit naming root/fixedHEAD/clean tree/exact tables and source pins with atomic replacement.

No canonical historical-drop resolution is proposed. Root owns the exact metadata application,aliases,export/lookup/native/selftests and final original-ROM gate. No compiler/native/DSD or graph replay and no production/Git/cache writes occurred.

Author post-freeze semantic companions57d2dc4e andeadfed85 were independently hash-verified; both agree with the mandatory independent reason/contract precision and preserve the original157-artifact boundary.

## Accepted names

```tsv
data	data_02124224	gNnsPlayers	fix	Whole32 NNS sound-player records with stride36 (1152 bytes), distinct from16 NNS sequence-player records. Conditional on exact bss(size=0x480) parent plus anonymous data_021246a4 tail; retain both named stride36 member views and their64 field spans. Four trailing bytes stay unclassified; initializer does not clear all record bytes.
data	data_ov004_0213dd8c	gAuctionInputHitRects	fix	Whole six16-byte signed x0/y0/x1/y1 input rectangles copied as96 bytes and registered with separate flag argument4. Exact owner ends at ov004 .rodata boundary0213ddec; following20 bytes before .data are outside the table. Ordinary alias only, no boundary/type/source changes.
```
