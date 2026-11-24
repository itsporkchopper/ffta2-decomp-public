# Effect helpers, Auction and inventory naming evidence

Checkpoint24 applies23 reviewed main function names and206 genuinely new scoped bindings across42 productive owners(877 identifier edits). No global data or historical-drop resolution is included. Exact rename input is sound_extra_05_reviewed.tsv SHA256 abf3bc8fe778d7457b72229ba24f9557c5496b55358242e93544ed6ecc7ff2c0. All23 first-four tuples/actions/order remain unchanged;two dispatcher caller reasons are narrowed. Original reports below are preserved historical records. The [authoritative effect-function erratum](sound_extra_05_independent_erratum.md), with exact companion JSON, supersedes those original reason claims.

## Authoritative effect-function corrections

# Sound05 independent additive erratum

Use `sound_extra_05_reviewed.tsv` for application. All original author artifacts remain byte-identical and their complete 1,339-artifact inventory passes. The reviewed input preserves every one of the 23 kind/old/name/action tuples and row order; exactly two reason fields change.

The reasons for `func_02028b74` and `func_02028bbc` incorrectly grouped matrix dispatchers with “BuildMatrices/node-position callers.” Each matrix dispatcher has exactly one incoming ROM reference, from main `EfxTransform_BuildMatrices`: main ARM `0x020288e8`, word `0xeb0000a1`, targets main `0x02028b74`; main ARM `0x02028920`, word `0xeb0000a5`, targets main `0x02028bbc`. Full all-module relocation scanning, instruction decoding and complete caller bodies agree. Both calls pass a matrix output address; later caller operations clear translation and concatenate matrices. No node-position caller targets these matrix dispatchers.

The corrected phrase is “The sole incoming BuildMatrices caller.” This supersedes those two original TSV reasons and the matching reason fields in `sound_extra_05_candidates.json`. The original evidence document already correctly reports one incoming call per matrix dispatcher and needs no semantic rewrite. Its two position-dispatcher entries retain the independently verified matrix-building and node-position callers. Function names, actions, bodies, declarations, output forwarding and default behavior remain unchanged.

Original TSV SHA-256: `35ee18086651bf760c068a4a581681446e971715ec0f717566af0a53c964048b`.
Reviewed TSV SHA-256: `abf3bc8fe778d7457b72229ba24f9557c5496b55358242e93544ed6ecc7ff2c0`.
Exact old/new reasons, source-module-qualified ARM references and preservation hashes are in the accompanying JSON. `sound_extra_05_independent_reason_diff.patch` shows only the two reason changes.

## Effect helper functions original author report

Historical verbatim record; independent corrections are authoritative.

# Sound05 whole-function naming evidence

This batch proposes 23 function names and no globals. All23 are actual remaining anonymous registered owners derived from the prior27-owner EFX curve partition; the four already named exports are excluded. The output contains supported `fix` rows only. No prior canonical decision, including a drop, or accepted queued row owns any of these23 IDs or final names. No historical decision is silently resolved.

The source root is `/Users/jocole/misc-repos/ffta2-decomp-naming`, resolving to `/Users/jocole/misc-repos/ffta2-decomp-worktrees.noindex/naming`. Initial baseline is `923799fd729ce7296cc191a1d626724b4b39229b`. The exact23-owner partition was announced before extended work. Full bodies, incoming callers, all-module ROM references and sibling contracts establish each whole-function name; earlier scoped field names alone are not the approval basis.

## Preserved original and observed source stages

At initial acquisition, actual registry/ledger counts were2706/2515 and all23 current owner hashes equaled their raw pre92 hashes. That stage was measured, not inherited from an older label. `_initial_partition.json` and `_initial_freeze.json`,90 raw source/header files,198 raw namespace inputs, five separately acquired raw sibling models, full raw main/ov000 module images, and full27 raw/proposed92 composition copies remain unchanged.

The coordinator subsequently applied the exact27-owner92-binding/325-token patch. A separate stage01 observation proved all27 current files equal the preserved proposed bytes and all68 other models unchanged. The next explicit stage notice applied46 reviewed Game13/Auction33 aliases. The coordinator then committed the unchanged exact composition at NAMING `b7c8ec67523afb20645bea8557ce0f3568c8de2b`; a separate committed-stage observation rechecks the same95 actual files and namespace. The gate result is not inferred from this source observation. Stage02 freshly proves registry2752, canonical2561, exact old2515-row ledger bytes plus the exact46-row input, and exact removal of those46 registry lines recovering the initial registry bytes. Current config differences equal only the accepted46 identifier/file-stem substitutions. All95 current source/header models still equal the exact92 composition or unchanged originals; there are zero old46 symbol references in this set.

No original snapshot is rewritten. Stage-specific current copies and observations live under `_stages`; notices record the coordinator's exact supplied composition. The separate reviewed-input audit preserves the root-pinned Game13/Overlay33 reviewed TSVs, their source/count JSONs, and the exact combined `landing23_verified.tsv`. Current validation checks these reviewed tables as well as every other accepted output/verified/reviewed queue. It separately audits scoped maps as binding namespace, never as global decision rows: the latest observation sees24 durable maps and25 research maps including pending `auction_locals_02_map.tsv`. Proposed final names collide with none of their bindings. Any later stage must be explicitly composed and freshly checked, not relabeled as the old stage. This investigation does not consult or coordinate the separate scoped-review verdict.

## Complete incoming ROM graph

All21 module symbol/relocation configurations were scanned, with explicit target-module qualification. There are exactly36 incoming references to these23 functions, all from main:28 ARM calls and eight literal loads for tail targets. Every call target is decoded from its actual instruction; every literal word equals the target address. Each referring site is assigned to its complete owning function interval. No external-module or unclassified data callback reference is omitted.

| Group | Owners | Complete incoming relation |
|---|---:|---|
| Control-point pair | 2 | Three sites each: one in the three-point updater, two in the four-point updater. |
| Point dispatchers | 2 | Each called once by matrix building and once by node-position application. |
| Matrix dispatchers | 2 | Each called once by matrix building. |
| Endpoint adapters | 16 | Exactly one selecting dispatcher branch per function. |
| Attached-matrix evaluator | 1 | Eight matrix-adapter tail-literal references. |

`_rom_validation.json` retains every incoming record, raw relocation line, source owner, module, word and target. `_callers.json` retains current registered-source references/line numbers. The raw module images and per-owner byte slices preserve exact ROM evidence independently of changing local identifier names.

## Control-point construction: two complete contracts

`020283a0` becomes `EfxTransform_EvaluatePathControlPoint`. Its only callers construct the intermediate point(s) consumed by the actual three/four-point path logic. The complete body subtracts the two endpoint vectors, builds an oriented basis, evaluates a scalar to position the center along the endpoint difference, evaluates radius/angle channels, constructs the radial-plane offset, transforms it, and writes the output vector. Primary overlay000 subtraction, rounded scale, basis and matrix implementations are frozen as source and ROM evidence. This name does not assign a spline, orbit, gameplay or emitter category.

`020284b8` becomes `EfxTransform_EvaluatePathControlPointWithAngle`. The whole body performs the same construction but takes the angle from its sixth argument instead of evaluating the third scalar channel. The first routine has three actual channel calls; the second has two. All three incoming calls to each routine are in the path updaters, and the explicit-angle caller branches use the runtime angle values established by their initializers. Unknown selector flags remain unnamed.

Physical ABI is preserved: r0 curve block, r1 progress, r2 first endpoint, r3 second endpoint; the fifth output address is read from stack+0x70 after a112-byte frame, and the optional sixth angle from stack+0x74. The exact prologues, loads and16-byte output stores are asserted. Existing pointer-typed progress placeholders, integer angle truncation, void declarations and the fourth vector component's original behavior remain intact.

The paired ROM lookup has4096 signed16 pairs over the actual index read window. Cardinal pairs are (0,4096),(4096,0),(0,-4096),(-4096,0); every pair obeys quarter-turn symmetry, with maximum squared-norm error5043 from4096². This supports the bounded angle/radius operations. It does not prove ownership of the entire configured global or classify its interior aliases. No new global name is proposed.

## Four complete attachment dispatchers

`02028ae4/02028b2c` become `EfxTransform_EvaluateFirstAttachmentPosition` / `EvaluateSecondAttachmentPosition`. Current matrix building passes a16-byte vector destination, then uses the result for orientation; node-position application passes a vector destination and adds the result. The complete functions select one adapter through resource kind+0x9e while preserving the incoming output address in r1. Unknown kinds follow the original default path without any added output/status guarantee.

`02028b74/02028bbc` become `EfxTransform_EvaluateFirstAttachmentMatrix` / `EvaluateSecondAttachmentMatrix`. Their only caller passes a64-byte matrix destination, clears its translation and concatenates it with the runtime transform. All four direct adapter targets are verified per dispatcher. The operation is matrix attachment evaluation, not a delta update, player operation or resource release.

“First” and “Second” describe the ordered attachment query interfaces. They do not assert a child relationship or two independent resources. The single-attachment path intentionally maps both queries to the same descriptor/cache state.

## Sixteen full tail-adapter contracts

Every adapter is exactly nine ARM words. It loads descriptor+0xe0, moves output r1 to r3, forwards runtime to r1, supplies the exact descriptor/cache offsets, and `bx ip` to its literal evaluator target. Position targets are the already named `Curve_EvaluateAttachedPosition`; matrix targets are0202ac50. The whole bodies, all incoming branches and all literal targets are checked. Integer output-address placeholders, void/status differences and tail/result forwarding stay unchanged.

The path qualifiers are established by complete sibling operations. Resource relocation, path initialization and runtime update independently select the same four algorithms from the same resource-kind byte. The attached path evaluates one attachment. The linear path evaluates two attachments plus scalar-weight subtraction/scale/add. The three/four-point paths evaluate two endpoints plus one/two control points and their original nonstandard piecewise arithmetic. These are observed structures, not labels inferred only from numeric selector values. No new interpolation formula or unknown subtype meaning is claimed.

| Path qualifier | First descriptor/cache | Second descriptor/cache | Four names under `EfxTransform_` |
|---|---|---|---|
| AttachedPath | +0xac/+0xfc | +0xac/+0xfc | `EvaluateAttachedPathFirstPosition`, `EvaluateAttachedPathSecondPosition`, `EvaluateAttachedPathFirstMatrix`, `EvaluateAttachedPathSecondMatrix` |
| LinearPath | +0xbc/+0xfc | +0x140/+0x148 | Corresponding `EvaluateLinearPathFirst/SecondPosition/Matrix` entry points. |
| ThreePointPath | +0xac/+0xfc | +0x130/+0x148 | Corresponding `EvaluateThreePointPathFirst/SecondPosition/Matrix` entry points. |
| FourPointPath | +0xac/+0xfc | +0x130/+0x148 | Corresponding `EvaluateFourPointPathFirst/SecondPosition/Matrix` entry points. |

Several bodies are byte-identical. Their different names are justified by their sole incoming path-qualified dispatcher routes, not by pretending the instructions or results differ. In particular the attached-path first/second queries use exactly the same offsets. No artificial address suffix or undocumented gameplay category is introduced.

## Attached-matrix implementation

`0202ac50` becomes `Curve_EvaluateAttachedMatrix`. All eight incoming references are the matrix adapters above. The complete function evaluates a vector curve and combines it with map/view/actor attachment information and a supplied matrix prefix. Actual branches copy matrices, initialize matrices, apply original orientation/reflection operations, adjust translation, or take the existing failure/partial-output paths. This establishes a general attached-matrix evaluator without naming its opaque selector cases.

The direct sibling `Curve_EvaluateAttachedPositionCore` uses the same attachment descriptor/state family and corresponding map/view/actor operations to produce a position. The matrix sibling's64-byte argument is a mutable matrix/cache prefix, not a claim to own a complete attachment record. Existing case8 can return1 without writing the output; other paths write translation only, and failures preserve the original conditional copies/zeroing. The name does not promise a fully written output for every selector.

Both source and ROM preserve the hidden16-byte vector-return ABI used inside the matrix evaluator: hidden return buffer in r0, descriptor in r1, whole curve progress in r2, with the incoming matrix-output address saved from r3. The original incomplete declarations and all unknown unit-property, orientation, cache, mixed-coordinate and0xffff/360 conversion behavior remain unchanged. No C source or signature repair accompanies a proposed export name.

## Bounds, namespace and exclusions

All candidates have actual complete registered main C intervals matching current symbol addresses/sizes and frozen ROM bytes. Bounds consider every named/anonymous symbol and every kind in the owning module; any interior symbol is recorded rather than mistaken for a new owner. All21 modules are included in symbol collision and incoming-reference checks.

Full canonical history, including drops, current registry, Game13/Overlay33 reviewed inputs, combined verified input and all other accepted output/verified/reviewed queues are checked. No old-ID/final-name overlap exists. Every current source/header identifier and every projected source/object path is casefold-audited together with all still-pending accepted mappings and these23 names. Native read-only `rename.py check` reports23 valid,0 refused. Globals are deliberately absent; existing table/cache tails, packed tracker words and complete global ownership remain unresolved leads.

The output is headerless five-column TSV: kind, old, final, fix, reason. Candidate/validation files retain exact current source signatures, hashes, stage classifications, incoming ROM references, all-module configurations and exclusion/portable namespace results. The proof relies on full source/ROM contracts and current callers rather than a previous member-name proposal.

## Reproduction and limitations

`_stage_verify.py`, `_rom_verify.py` and `_validate.py` are read-only Python3.9-compatible verification scripts. They write research artifacts only. The stage verifier preserves initial snapshots and separately verifies current composition; it refuses unexplained source/config/history changes. The ROM verifier uses frozen raw module images and records complete incoming edges/ABI/sibling relations. The namespace verifier audits current history and every accepted queue, and emits supported rows only. `_inventory.tsv` hashes the complete package, including `_final.json`, excluding only the inventory itself.

No production source/config/docs/records/tools edit, Git mutation, build or subagent occurred. Scoped-review verdict coordination is outside this task. Independent review and the coordinator's normal matching/ROM gate remain required before any application of these23 proposals.

## Exact proposed entry points

| Old export | Proposed name | Incoming ROM references |
|---|---|---:|
| func_020283a0 | EfxTransform_EvaluatePathControlPoint | 3 |
| func_020284b8 | EfxTransform_EvaluatePathControlPointWithAngle | 3 |
| func_02028ae4 | EfxTransform_EvaluateFirstAttachmentPosition | 2 |
| func_02028b2c | EfxTransform_EvaluateSecondAttachmentPosition | 2 |
| func_02028b74 | EfxTransform_EvaluateFirstAttachmentMatrix | 1 |
| func_02028bbc | EfxTransform_EvaluateSecondAttachmentMatrix | 1 |
| func_020294e4 | EfxTransform_EvaluateAttachedPathFirstPosition | 1 |
| func_02029508 | EfxTransform_EvaluateAttachedPathSecondPosition | 1 |
| func_0202952c | EfxTransform_EvaluateAttachedPathFirstMatrix | 1 |
| func_02029550 | EfxTransform_EvaluateAttachedPathSecondMatrix | 1 |
| func_02028d28 | EfxTransform_EvaluateLinearPathFirstPosition | 1 |
| func_02028d4c | EfxTransform_EvaluateLinearPathSecondPosition | 1 |
| func_02028d70 | EfxTransform_EvaluateLinearPathFirstMatrix | 1 |
| func_02028d94 | EfxTransform_EvaluateLinearPathSecondMatrix | 1 |
| func_02029838 | EfxTransform_EvaluateThreePointPathFirstPosition | 1 |
| func_0202985c | EfxTransform_EvaluateThreePointPathSecondPosition | 1 |
| func_02029880 | EfxTransform_EvaluateThreePointPathFirstMatrix | 1 |
| func_020298a4 | EfxTransform_EvaluateThreePointPathSecondMatrix | 1 |
| func_02029c68 | EfxTransform_EvaluateFourPointPathFirstPosition | 1 |
| func_02029c8c | EfxTransform_EvaluateFourPointPathSecondPosition | 1 |
| func_02029cb0 | EfxTransform_EvaluateFourPointPathFirstMatrix | 1 |
| func_02029cd4 | EfxTransform_EvaluateFourPointPathSecondMatrix | 1 |
| func_0202ac50 | Curve_EvaluateAttachedMatrix | 8 |

## Effect helper functions independent report

# Sound05 independent whole-function review

PASS for the exact `sound_extra_05_reviewed.tsv` input: all 23 names approved, 21 rows approved unchanged and two rows require only the caller-reason narrowing documented in the additive erratum. No name/action/order change, global proposal, historical-drop resolution or blocking issue exists. Original author files remain immutable.

The reviewed source composition is the coordinator-pinned `b7c8ec67523afb20645bea8557ce0f3568c8de2b` state. Fresh independent verification passed every one of 1,339 original artifact hashes, all 95 actual current source/header models (27 exact 92-binding/325-token proposals plus 68 unchanged originals), all 90 raw initial models and five added sibling models, all 27 raw/proposed scope copies, and 198 initial/current namespace snapshots. Registry 2,752 and canonical ledger 2,561 are reconstructed exactly from initial registry 2,706 / ledger 2,515 plus the approved 46-name composition; config changes are exact identifier substitutions and all other namespace inputs are unchanged. No original snapshot is relabeled as current. A separate additive compatibility observation covers the subsequent exact Auction27/145-binding/647-token patch: all 27 current proposed hashes pass, its path intersection with the 95 Sound models is empty, all 95 Sound and 198 namespace hashes are unchanged, and all 1,339 original artifact hashes still pass. The baseline proof files remain preserved. This compatibility observation also passes both runtimes with identical non-provenance results.

Whole-function approval comes from freshly inspected complete registered C bodies, complete incoming caller bodies, resource relocation/initialization/update siblings, original module ROM envelopes and actual operands, rather than the names previously assigned to local fields. All 23 owners have sole complete registered main C intervals and preserved complete ROM envelopes. All 21 module images/configurations and all 9,945 configured symbols participate in module-qualified bounds and reference checks. All 36 incoming references (28 calls, eight tail-target literals) and 138 outgoing relocations decode to their configured targets. Seven primary math-model bodies/ROM envelopes and three sibling selector couplings support the path and control-point names. The 16 full nine-word adapters preserve the output address from r1 into r3 and supply their exact descriptor/cache offsets before literal `BX ip` transfer. Four complete 18-word dispatchers route the observed ordered attachment queries while preserving output r1 and original default behavior.

Both control-point generators retain the actual fifth stack output argument and optional sixth angle, pointer-typed progress placeholders, angle truncation and original fourth-vector-component behavior. The matrix core's internal hidden vector-return buffer is 16 bytes, passed to `Curve_EvaluateVector` in physical r0 with descriptor r1/progress r2; it is distinct from the original 64-byte matrix-output address saved from incoming r3. Complete core branches include successful return without output writes, translation-only paths, input copying, and original conditional copy/zero failure behavior. Unknown selectors, units, tails, mixed types and opaque state are preserved. Names do not promise uniform full-output writes or assign a gameplay/math policy. The recomputed 4,096-pair trig read window supports the observed angular operations; it is not a whole-global ownership claim.

The entire canonical history including drops, registry, 85 frozen accepted queues and all current source/header identifier tokens were checked for old/name overlap. There are no additional accepted global-table candidates and no unapplied accepted queue pairs at this observation. Projected source/directory/sidecar/object paths pass casefold checks. Scoped maps are binding namespace, never global decision rows: 24 durable plus 24 stable research maps retain their recorded hashes. Pending AuctionLocals02 is an explicitly unfrozen observation; its observed owners resolve to ov004 and are disjoint from the selected main owners. A newly appearing InventoryLocals01 research map is also recorded only as an unfrozen observation, with known main owners disjoint from these 23. No future partial-file immutability is assumed. All 23 required captured briefs report registered matched score zero.

The independent audit does not import or execute the author's validator. Fresh runs using Python 3.14.4 and Python 3.9.6 produced identical proof structures after removing only dynamic interpreter metadata. Each proof records `sys.executable`, its resolved path and the observed full `sys.version`; no executable/version is inferred from another installation. The verification script, per-row semantic notes, dual-runtime proofs, exact reason diff and additive erratum are supplied for reproduction. This review ran no compiler, build, configure, dsd, Git mutation, production edit or subagent. The coordinator's matching and complete-ROM gate remain the separate application checks.

## Effect helper functions preserved follow-up leads

```tsv
field	func_0202ac50::attachment selectors/flags		drop	General matrix-evaluation role is proved,but opaque selector meanings,unit-property policies,reflection flags and mixed-coordinate units remain unclassified. Preserve exactpartial-output/status/failure contracts.
field	attachment dispatcher::unknown kind		drop	Only actual kind0..3 query routes and sibling algorithms are established;default no-output behavior remains unchanged.No broader enum/category or success guarantee is proposed.
field	AttachedPath::First/Second aliasing		drop	Two distinct query entrypoints intentionally use identical descriptor/cache offsets and often identical bytes;do not infer independent children,resources or different numeric results.
field	control-point generator::interpolation category		drop	Complete point construction and caller role are established,but no textbook spline/orbit/emitter subtype or physical time unit is inferred from these routines.
data	data_02114774		drop	Bounded paired-trig read window is proved;configuredinterior aliases/complete whole-global owner remain unresolved.No data name proposed.
data	data_02128b64/data_02128a3c		drop	Previously proved pointer/cache prefixes do not classify their remaining words/tails;this function-only batch makes no complete-global claim.
```

## Auction scoped bindings original author report

Historical verbatim record; independent corrections are authoritative.

# Auction scoped bindings 02

Read-only proposal at naming **b7c8ec67523afb20645bea8557ce0f3568c8de2b**: **27 productive registered ov004 C owners,145 new declaration bindings,647 identifier-token edits,0 no-ops**. Source root `/Users/jocole/misc-repos/ffta2-decomp-naming` resolves to the naming worktree. Only research artifacts,immutable base/reference copies and proposed copies were written. No production,Git,build,records,config or docs mutations occurred.

## Actual stage and authoritative evidence

The initial freeze measured current owner bytes and marker hashes at HEAD923799fd plus the exact Curve27/92-binding patch and46 global aliases. Observed registry count was2752,canonical ledger2561,and24 current durable scoped maps. These observations are in `_initial_freeze.json`;the stale HEAD alone was not used as a source identity. The coordinator then committed b7c8ec67 and confirmed the production owner bytes were unchanged. All27 owner hashes and every recorded marker/map hash were checked again. Root later reported gate23 original-ROM PASS for that baseline;this worker ran no build and makes no new gate claim for this proposal.

The semantic authority is the actual lowercase `overlay_extra_02_reviewed.tsv` SHA256 `89fd90acf52fb2a23fdb7542fbbe8cfb5ff3d5335939a69c4f00ee3f13b777c8`,independent erratum markdown `01b0c7ab8ad601d87e7da6669117aef1b845d038360a73fc669916df26e2db29`,erratum JSON `630dfa08d8e0ae9954a5961ca0d497f71ac64fd04dc29aa0378ef1b976275872` and report `ecbcc3f654107989ef5f776b1402677e3990f92c05f3aff3edd5a5733986259a`. The original incorrect prose is historical and is not semantic authority here. Original discovery source/ROM receipts are used only for immutable byte provenance,with current names reconstructed through the registry.

Filename precision:the already-frozen initial review-authority dictionary used `overlay_extra_02_REVIEWED.tsv` because the coordinator's message used uppercase emphasis. The actual on-disk filename is lowercase `overlay_extra_02_reviewed.tsv`,with that same89fd90... hash. The original initial manifest remains intact;no case-variant file was created. `_token_audit.json` and final metadata explicitly correct the spelling.

All27 named functions have fresh `match.py brief` logs and original module-qualified ov004 disassembly under this prefix,before their scoped proposal was generated. The full matching guide was consulted. Brief history/cached score information is context,not a new compilation or matching claim. Each source has exactly one complete registered ARM .text range with the original address/size,and no active assembly shadow.

## Partition and genuinely new bindings

The exact27-owner partition was sent to the coordinator before deeper naming work. Five of the32 reviewed functions are excluded:ResetBidderSlotSelections,SnapshotBidderSlotValues,HaveBidderSlotValuesChanged,DestroyListedUiObjects and QueueMainTilemaps. They offered no substantive additional binding beyond counter expansion or had no binding to change. No quota was filled from these owners.

All24 current durable maps under docs/research/names were read,including legacy locals_heap_map and efx_curve_locals_02. Function aliases were normalized through the complete current registry;there are zero selected-owner overlaps. Therefore no prior partial-owner binding needs supersession or refinement. All145 selected declaration identities are genuinely new. Existing meaningful bindings such as id,val,result,retry,last,cur,src,done,off and most simple loop counters remain unchanged. No already-landed scoped binding is recounted.

The proposal changes only selected own-function parameters,locals and proved fields. Global/function/external identifiers,helper types,labels,strings and macros are unchanged. All partial G/GG global views remain raw. Unknown flags,policy/category fields,whole-context layouts,units and tails remain excluded. Full owner and per-declaration inventories are `_inventory.tsv` and `_binding_inventory.tsv`;the exact five-column mapping/evidence is `_map.tsv`.

## Resource,order and tile bindings

WriteBidderSlotTilemap names only its concrete u16 tilemap local. InitializeMessageIds names the actual arithmetic baseMessageId while retaining its opaque predicate input. UpdateScriptAndBlinkSprites names the task context and loaded Auction-state pointer,but preserves the original underdeclared destructor/free pipeline. StartResourceRead names the path,handle/size outputs,file size,read buffer,allocation size and fourth-input direction selection. FileEntry_Open's physical r0 remains live through its store into the underdeclared GetSize call;zero size still leaves the size output untouched. Allocator third literal3 remains unused;the fourth input selects the fixed signed32-byte request. No error handling or signature is repaired.

InitializeBidderSlots names only its block-local indexedStateBase. That pointer is runtime base plus bidder index times0x118 before relative field accesses;it is not renamed as a complete bidder-record owner. Existing macro indices,EB/EP definitions,zero temporaries and flag fields remain exact. Selected macro spelling/expansion edits are zero.

WriteFourTileGlyph names tilemap,cells,offset,first tile and palette bits/index. Its base is exactly **0x300**,not decimal300. Signed arithmetic,unchecked values,shift12,u16 stores and decimal row stride32 remain exact.

Order-query inputs become bidderId;the tie query names the actual run-start result. The swap helper names the two ID/value fields and exact first/second operands,without changing padding or copying a full record. Builders name the order array,actual bidder ID,sortValue,priority comparison ID and last-active-slot tie operands. Existing id/val fields,base byte,used markers,indices,unused local,compaction and opaque policy remain untouched. Raw bidder **0x20** is not assigned a gameplay category. Conditional random calls and nonuniform tie behavior are preserved.

## Marked comparison-choice index

The new `markedChoiceIndex` is the stored result of func_02053d0c. The actual text parser's control8 argument1 stores the marked entry index at embedded+0xa7;the setup passes object+0x274,so this is object+0x31b,which the getter reads for the actual kinds0/1. This proves a stored marked comparison index. It does not establish an initial/default selection,yes/no,confirm/cancel or gameplay policy.

ShowChoiceMessageWithDescription names the choice and description window IDs,message records,descriptor,description IDs,touch outputs,pressed mask,current and previous live-choice observations,and marked comparison index. `previousChoiceIndex` tracks the stored previous live observation;it makes no assertion about the initially displayed description. Existing result/retry,id/val,configuration pointer and all raw flags remain unchanged. The opposite-index restriction,unchecked array indexing,raw state codes,retry loop and return Boolean are exact.

ShowChoiceMessage names only its window,record,descriptor,task and yield callback. Its local r first holds an index and later the Boolean comparison,so r is deliberately retained. No new binding anywhere contains default or initial. Parser/getter/setup producer sources remain unchanged.

## Raw quad,sprite and input bindings

DrawColoredQuad names actual X/Y coordinate and color arrays,quad input and depthRaw. The task's scalar fields name the corresponding four X,four Y and four color entries. Scalar u32/s32/u16 views and their layout are preserved. Coordinates are narrowed/packed exactly;no pixel or fixed-point unit is assigned. Its depth is **decimal300 =0x12c**,distinct from glyph base0x300.

The proved12-byte sprite view supplies currentAnimationId,requestedAnimationId and contextHandle at offsets0,2,8. Creation and request processing already consume these exact fields;reference-counted release and queue-empty retain their actual meanings. Mixed resource/context local rb and mixed position/completion local y are left raw. State bytes are generally retained;the updater alone names currentValue/previousValue because its exact compare-then-copy relationship proves those roles without assigning units or categories. Requested **0x19 =25** remains distinct from0 and4. Raw fifth-stack flagB and r3 flagA forwarding are untouched.

SelectBidderSlot names its actual selection and slot-value pointer;the unused declared arr[8] stays unchanged,with no eight-valid-slots claim. HandleBidderSlotInput names pressed/held/combined masks from Auction_Main,including touch synthesis. Exact priority and **0x100/0x400/0x800** masks remain unchanged;cur/lim policy meanings stay unknown. RegisterInputHitRects names only its96-byte local copy. The116-byte backing interval still has20 unclassified tail bytes;there is no global/type/extent change.

## Icon staging and other hidden ABI

LoadItemIconAndGetBankIndex names itemId,bankIndex,task and yield callback. ReleaseItemIcon calls its input priorBankIndex because it is solely a nonnegative gate;the release call still receives **literal slot0**. It is not interpreted as freeing that indexed bank.

LoadItemIconTileGraphics names the actual indexed input/configuration data,icon pixels,palette result and staging buffer. It preserves the **0x200 =512-byte allocation and final copy**,the **0x80 =128-byte conversion stride/span**,up to **five conversions =640 potential bytes**,and target offset **0x6000**. Palette increment **0x0d =13** is unchanged. The actual nested converter covers128 bytes through32 four-byte copies;no enlarged allocation,zero-fill,valid-count guarantee,reachability claim,capacity repair or diagnosis is introduced. Source control and types remain exact.

ScriptVm_Destroy frees the VM and returns its saved program in r0;the caller immediately passes that returned program to Mem_Free despite the underdeclared externs. This is preserved rather than modeled as a second free of the VM. FileEntry_GetSize's hidden handle input,raw sprite argument/return omissions,nonuniform ties and opaque settings fields likewise remain intact.

## Verification and limits

The generator resolves exact ARMv5TE Clang declaration IDs and every DeclRefExpr/MemberExpr reference. Complete reference multisets,declaration kinds/types/order and selected new names at transformed positions agree. Complete semantic AST shape—including calls,control nodes,operators,casts and literals—agrees. Global/function/helper-type and external references are untouched.

Independent lexical comparison includes every token,whitespace,comment,literal,operator and directive. Only647 selected complete identifier tokens change. Exact descending-offset reversal restores every original byte. Macro definitions remain unchanged;selected macro spelling/expansion edits are zero. The two EB/EP definitions are preserved without argument edits.

Complete ARM record-layout dumps agree for all27 base/proposed pairs,including bitfield offsets,nesting,sizeof and alignment. Strict independent reconstruction of every unified patch hunk agrees with every proposed hash. Patch dry-run passes27 exact current files without offset,fuzz or reject. All27 current owner hashes still equal their immutable measured bases.

The supplemental verifier checks all184 original reviewed owner references,85 qualified incoming function references and the sole data reference across the independently frozen21 module images. The selected-owner subset is recorded separately. All15 critical ABI words are rechecked;three additional actual parser/getter instructions prove the marked-choice relationship. Current primary source models,corrected review artifacts,layouts,initial markers and full provenance are frozen under this prefix. Neither shared load addresses nor the historical erroneous prose substitute for module-specific proof.

The complete generator,patch verifier and supplemental audit ran successfully with observed Apple Python3.9.6. In this environment both `python3` and `/usr/bin/python3` resolved to the same interpreter;these are two invocations,not two different observed runtime versions. The independent audit structures and patch/map/manifest bytes agree. Exact executable/resolved-path/version observations and command outputs are in `_runtime_proofs.json`;no environment-change mechanism is inferred.

Review inputs: `auction_locals_02.patch`, `_map.tsv`, `_plans.py`, `_manifest.json`, `_base_hashes.tsv`, `_inventory.tsv`, `_binding_inventory.tsv`, `_unresolved.tsv`, `_token_audit.json`, `_rom_proof.json`, `_invariants.json`, `_evidence_hashes.json`, `_runtime_proofs.json`, `_initial_freeze.json`, `_commit_confirmation.json`, `_briefs.txt`, `_disasm.txt`, immutable `_base`, `_reference_sources`, `_layouts` and `_proposed`. Root owns independent review,application and the next ROM gate.

## Auction scoped bindings independent report

# AuctionLocals02 independent scope review

PASS: approve the exact frozen patch for27 registered ov004 C owners,145 genuinely new bindings and647 identifier edits. Each binding has an individual approval,source scope,declaration ordinal,type,offset,reference count,semantic basis and retained limits in the proofs/verdict JSON. There are no fixes,drops,no-ops or blocking findings. This approval does not cover checkpoint24 aggregation.

Patch SHA256: `79502b3b3e0a8abffa50d328c4fad45621c2dd6df0941fedc4cab3edb1df188e`. Map SHA256: `a5209ffdc535f7ef8f08e531de429dd254a69778fea3bbf0997014704e2692fd`. Manifest SHA256: `50f895c60ea9d39dcbe45716117049cab62230383b001f67f27993d786c4c78d`. Final metadata SHA256: `0ac12c81d02127f2f477d8765f970ac2b1e928047e9fe1172a9f70c8234bb010`.

## Semantic decisions

I read every complete proposed body and all145 selected mappings,then checked receiving callers,current primary implementations and qualified original instructions. The authoritative reviewed OverlayExtra02 TSV and additive erratum drive these decisions;superseded numeric/default prose is historical only.

| Owner | Bindings | Concrete independent basis |
|---|---:|---|
| Auction_WriteBidderSlotTilemap | 1 | u16 tilemap from Auction state+60 is passed to both actual digit/block writers, including the blank-row reads. |
| Auction_InitializeMessageIds | 1 | u16 baseMessageId is the actual0xabe9/abf0 arithmetic origin for fixed message-ID stores. |
| Auction_UpdateScriptAndBlinkSprites | 2 | Postcallback registration in02136d70 passes the task context; state is gAuction[2]. VM+5c destructor returns saved program into the immediate Mem_Free. |
| Auction_StartResourceRead | 7 | Formatter,Open,GetSize,StartRead and actual caller output variables establish path/handle/size/buffer roles. Fourth allocator operand is the actual fromFront sign selector; third literal3 is unused. |
| Auction_InitializeBidderSlots | 1 | Block pointer equals runtime base plus i*0x118, before offsets128+j; indexedStateBase accurately describes this shifted view. |
| Auction_WriteFourTileGlyph | 6 | Actual 2x2 tile stores use x+y*32,first tile0x300+tile*4 and paletteIndex<<12. |
| Auction_FindBidderOrderIndex | 1 | Input compared with signed bidder-ID byte in actual8-byte order records. |
| Auction_FindBidderOrderTieStart | 3 | Input compares same bidder ID; retained last/cur comparisons advance the run-start result only at a value boundary. |
| Auction_SwapBidderOrderEntries | 8 | Signed-byte bidder ID and word value are swapped at the two explicit operands; temporary identities follow actual assignments. |
| Auction_BuildBidderOrderWithRandomTies | 6 | Actual bidder ID plus base-byte/used-slot count feed order values; priority input is tested first on ties,then raw20,then conditional random bit. |
| Auction_BuildBidderOrderWithSlotTies | 8 | Same bidder/order data; last-active-slot queries on first and second operands decide equal-value swaps. |
| Auction_ShowChoiceMessageWithDescription | 14 | Actual message/description windows,16-byte Msg_CopyRecord buffer,descriptor,touch outputs,pressed mask,state and choice observations establish each local. Parser control8 argument1 stores marked index at object274+a7=31b read by the getter. |
| Auction_ShowChoiceMessage | 5 | Msg_CopyRecord,Obj_CreateMessageWindow,open/wait/close and task callback establish window/record/descriptor/task/yield names. |
| Auction_DrawColoredQuad | 5 | Original ports04000500/04000480/0400048c begin four vertices with mode1,write color,and packed X/Y; independent pinned libnds implementation confirms port roles. |
| Auction_DrawColoredQuadTask | 15 | Contiguous four X,four Y,four u16 color fields are initialized and passed to the actual quad draw loop with decimal300. |
| Auction_CreateBidderSpriteContexts | 8 | Each12-byte state contains animation halfwords0/2 and context handle8; creation stores actual returned context,then queues current animation and waits for queues to empty. |
| Auction_LoadItemIconAndGetBankIndex | 4 | Actual item ID feeds ItemIcon_GetBankIndex and the asynchronous slot0 loader; task callback yields while polling. |
| Auction_ReleaseItemIcon | 1 | Receiving callers pass the prior bank-index result solely as a nonnegative gate; actual release operand is literal slot0. |
| Auction_ResetBidderSpriteStates | 4 | Actual12-byte sprite states reset current/requested animation halfwords and context handle,alongside opaque bytes. |
| Auction_WaitAndReleaseBidderSpriteContexts | 9 | Counts live context handles,scans handle fields at offset8/stride12 for queue-empty,then reference-releases those actual handles and zeros them. |
| Auction_ProcessBidderAnimationRequestsTask | 6 | Context handle and requested/current animation halfwords drive compare→copy→queue,with caller task-yield each loop. |
| Auction_UpdateBidderAnimationRequests | 4 | requestedAnimationId drives downstream queue; currentValue/previousValue have exact compare-then-copy temporal relationship. |
| Auction_ConfigureBidderAnimationRequest | 5 | Actual bidder index selects a12-byte sprite state and integer animation request written to offset2. |
| Auction_SelectBidderSlot | 5 | Input slot index reads pointer table at114 and updates selection at68; pointed live slot-value byte selects ordinary vs sentinel4 path. |
| Auction_HandleBidderSlotInput | 5 | Actual Auction_Main reads Pad_GetPressed and Pad_GetHeld,adds touch-synthesized bits,and forwards those masks; combined mask drives priority branches. |
| Auction_RegisterInputHitRects | 1 | 96-byte local copy supplies six16-byte records to actual HitRects_Add and registration. |
| Auction_LoadItemIconTileGraphics | 10 | Indexed five-entry config yields actual item-record indices; ItemIcon_StartTextureRead returns palette index,converter consumes icon pixels into staging,and final512-byte copy targets+6000. |

The markedChoiceIndex is the stored text-parser control8 argument1 index at object+31b. previousChoiceIndex is only the preceding live observation. Neither names an initial/default selection or answer policy. Task/yield/descriptor/window/record names follow the actual callback,creation and polling chains. Auction_Main proves the pressed/held masks and touch synthesis. No unknown flag,category,unit,tail or already-meaningful binding is renamed.

Allocator operand3 is unused;operand4 selects signed32 front/back allocation. FileEntry_Open leaves its physical r0 handle live through STR into GetSize. ScriptVm_Destroy saves/returns the program in r0 after freeing the VM,and the next Mem_Free consumes that program. ReleaseItemIcon gates on the prior bank result but still releases literal slot0. Biased/nonuniform ties,raw bidder20,animation19(decimal25),glyph300(hex),input100(hex),depth300(decimal),r3/fifth sprite flags,and all missing guards/prototype omissions are preserved.

The original icon pipeline still allocates/copies512 bytes and permits five128-byte conversions,for a potential640-byte span. The independent nested converter enumeration yields exactly32 four-byte writes across0..128. No allocation/initialization/capacity/valid-count repair or new bounds claim is proposed. The hit-rectangle local copies96 bytes from a116-byte backing interval,leaving20 bytes unclassified.

## Independent binding and byte proof

Fresh ARMv5TE Clang parses independently resolve every declaration and every DeclRefExpr/MemberExpr target by stable ordinal. All1,123 reference occurrences,141 complete call nodes,full semantic ASTs/control/literals/casts/canonical types,declaration order and all unselected names agree. Every changed spelling token resolves to its same exact declaration;no capture or member-target change exists. All647 edits are selected complete identifier tokens. Descending-offset reversal restores every original byte.

All27 complete ARM record-layout dumps preserve offsets,bitfield ranges,nesting,sizeof and alignment. Full AST declaration/type identity separately preserves field identities and order. There are27 macro expansion reference edges;none of the selected edits occurs in a macro definition,expansion spelling or argument. All directives/macros remain byte-exact. Independent strict unified-diff application against immutable baseline owner bytes reproduces all27 proposed copies and hashes. No author generator or validator was imported or executed.

The complete7,711-path production baseline equals commitb7c8ec67523afb20645bea8557ce0f3568c8de2b;registry2,752 and ledger2,561 match frozen markers. All24 durable maps are checked after registry alias normalization:zero selected-owner overlap,so no previous binding is refined or recounted. Pending Sound23 and Inventory15 owner sets are disjoint. All145 identities and27-owner inventories match independent AST results. Every frozen artifact,evidence model,reference copy,current owner and initial marker hash is verified. The historical uppercase REVIEWED label is preserved and explicitly corrected to the actual lowercase file;physical directory enumeration confirms no case-variant file.

## Original ROM and provenance

Fresh parsing covers all9,945 symbols and all21 image identities with bases derived from original extraction metadata,including exceptional ov000 and ov017. All184 outgoing references from the32 approved owners,160 from the selected27,all85 qualified incoming function references and the one data reference decode to the exact original targets. Fresh disassembly of all32 complete original intervals reproduces every instruction receipt in the selected27 author dump. All18 decisive ABI/parser/getter words are checked directly;complete registered C bounds and portable current owner paths agree.

The inherited historical pret g3.h URL returnedHTTP404 during this review. I retained that receipt unchanged and independently pinned the live [BlocksDS/libnds graphics implementation](https://raw.githubusercontent.com/blocksds/libnds/bc63f622b8d71225da7413b2c50bd57d2f95a990/include/nds/arm9/videoGL.h) and its [register definitions](https://raw.githubusercontent.com/blocksds/libnds/bc63f622b8d71225da7413b2c50bd57d2f95a990/include/nds/arm9/video.h). They establish mode1 quads and the exact color/packed-vertex ports used by the actual instructions. This is an additive provenance refresh;it changes no proposed binding or source and assigns no coordinate units. Headers and SHA256 receipts are preserved under `auction_locals_02_independent_support/`.

Both independent audits pass under invoked `python3` and `/usr/bin/python3`;complete results are identical after removing dynamic provenance. Both invocations actually resolve to Apple Python3.9.6 here. Actual executable/realpath/version/UTC,Clang flags/version/hash,objdump hash and independent script hashes are recorded. Root pre-edit27-brief log is checked.

No production,Git,build,config or documentation mutation was made by this reviewer. No matching/full-ROM claim is made for this unapplied proposal;root owns application,owner MATCH checks and the gate. All13 retained/unresolved rows remain unchanged.

## Auction scoped bindings preserved follow-up leads

```tsv
function_symbol	scope	identifier	status	reason
Auction_DestroyListedUiObjects	owner	(all)	excluded	No substantive new binding beyond cosmetic counter expansion or no local/parameter binding.
Auction_HaveBidderSlotValuesChanged	owner	(all)	excluded	No substantive new binding beyond cosmetic counter expansion or no local/parameter binding.
Auction_QueueMainTilemaps	owner	(all)	excluded	No substantive new binding beyond cosmetic counter expansion or no local/parameter binding.
Auction_ResetBidderSlotSelections	owner	(all)	excluded	No substantive new binding beyond cosmetic counter expansion or no local/parameter binding.
Auction_SnapshotBidderSlotValues	owner	(all)	excluded	No substantive new binding beyond cosmetic counter expansion or no local/parameter binding.
Auction_ShowChoiceMessageWithDescription	fields	C.* / Q.f4	retained	Raw descriptor/configuration flags and policy meanings unproved;marked comparison index is not an initial/default policy.
Auction_ShowChoiceMessage	local	r	retained	Mixed live choice index then Boolean result;no phase-only rename.
Auction_BuildBidderOrderWithRandomTies	fields	E.n12 / used / option0x9f0	retained	Sort input byte and nonzero markers do not establish units/categories;policy and bidder0x20 subtype unclassified.
Auction_CreateBidderSpriteContexts	locals	ra / rb / y / incomingi	retained	Resource/property/context reuse,mixed position/completion and overwritten incoming argument remain exact.
Auction_ConfigureBidderAnimationRequest	locals/fields	x / y / companionbytes	retained	No unproved timer,game-value or mode label.
Auction_SelectBidderSlot	field	D.arr[8]	retained	Partial declared view remains8 entries;no eight-valid-slot claim or type/layout correction.
Auction_RegisterInputHitRects	global	data_ov004_0213dd8c	retained	96 bytes used inside116-byte interval;20 trailing bytes still unknown.
Auction_LoadItemIconTileGraphics	control/bounds	five128-byte conversions /512-byte staging	retained	Original potential640-byte span and512-byte allocation/copy preserved without valid-count or reachability claim.
```

## Inventory scoped bindings original author report

Historical verbatim record; independent corrections are authoritative.

# InventoryLocals01 — bounded bindings in 15 current owners

Ready for independent review: 15 productive registered main C owners, 61 genuinely new declaration bindings, 230 identifier tokens, zero no-op owners and zero refinements/recounts. Counts are 22 parameters, 20 locals, 12 fields and 7 private helper typedefs. There are no export/global proposals. Exact patch SHA256: `b99b28a8391f7b59ecf3399fc33e7740ee405be6c63ef9abcec8608637e7c685`.

Source root: `/Users/jocole/misc-repos/ffta2-decomp-naming`. Parent-confirmed exact HEAD: `b7c8ec67523afb20645bea8557ce0f3568c8de2b`. Physical observations at initial freeze are 2,752 registry mappings, 2,561 canonical history rows and 24 durable scoped maps. The root captured all 15 compiler-backed pre-edit briefs: every owner is registered, score0, diff:match. The original-ROM gate for checkpoint23 subsequently passed, according to the coordinator; this author ran neither compiler matching nor a production build. The matching guide and current bodies/models were read; original disassembly is preserved for each owner.

The coordinator subsequently applied exactly AuctionLocals02's 27-owner/145-binding patch while HEAD remained b7c8ec67. Its actual owner intersection with all 91 frozen models is empty. Every selected/model/namespace hash remains identical to the initial bytes, so no source composition is required here. `_current_stage.json` records the exact approved patch/manifest hashes and verifies all 27 applied Auction proposed hashes. No later global aliases are part of this package.

## Preannounced partition and earlier-binding exclusions

The exact partition and 61 original declaration identities were announced and frozen before generating the patch or proposed sources. `inventory_locals_01_initial_partition.json` preserves paths, current-source hashes, declaration ordinals, kinds, scopes, source offsets and underlying types. All initial bytes remain unchanged.

Thirteen owners are the independently approved Game13 functions: Inventory_AdjustQuantity, Inventory_FindEntry, Inventory_GetOwnedCount, Inventory_GetEquippedCount, Inventory_RegisterUnitEquipment, Inventory_DecrementEquippedCount, Unit_ClearEquipmentSlot, Unit_SetEquipmentSlot, JobLabel_CopyTexture, JobLabel_GetAtlasIndex, ItemInfo_UploadJobLabel, ItemInfo_GetAbilityIconIndex and ItemSelect_SetItemSelectable. The only expansion is ItemMenu_CheckSale and ItemMenu_DrawItemRow, limited to exactly three previously unmapped declarations: CheckSale.b, DrawItemRow.r7 and DrawItemRow.O.f1e8.

All 24 durable maps are read with their actual schemas and normalized through the current registry. They contain 24 prior binding decisions in those two partially named owners. Each decision is resolved to its actual current AST declaration identity/type; all 24 identities are explicitly excluded from this new selection. The proposed AST retains their names, declaration ordinals and types. The three new identities are disjoint; there is no recount of already meaningful names or an earlier rename merely being refined. All other selected owners have no prior scoped rows. Existing id spellings, short loop indices and other useful names are retained.

The separately frozen visible SoundExtra05 and AuctionLocals02 partitions/maps are normalized and disjoint. Sound's 23 main EFX functions and Auction's 27 ov004 owners do not share any selected owner. The final package preserves 91 source/header models, including 90 active registered function envelopes, and 199 original namespace/history/queue inputs, plus the later supplemental parallel-scope proof.

## Inventory layout and quantity roles

Four existing private E typedefs become `InventoryEntry`; their record layout remains exactly four bytes/alignment2: existing u16 id at0, signed equippedCount at2 and signed ownedCount at3. The existing id field is retained. These field roles come from actual counter writers and consumers, rather than the public function names:

- RegisterUnitEquipment iterates the five u16 unit equipment slots at+0x44. With valid equipment ID and nonzero registerEquipment, it adds one owned copy and increments equipped byte2, capped99. Main unit creation and the ov011 template-copy path both pass1.
- SetEquipmentSlot writes the caller-selected slot and increments byte2 only when updateEquippedCount is nonzero. Its ordinary party/preset/rebuild callers pass1; the temporary preview caller passes0. It still has no added slot/null/entry guards or implicit old-slot removal.
- DecrementEquippedCount decrements positive byte2 for a valid equipment ID. ClearEquipmentSlot conditionally invokes it under the original count flag and the original unknown unit-bit tests. ov01102140d90 independently reconciles marked preview slots by decrementing the old equipment count and incrementing the new one.
- Owned byte3 is adjusted by signed delta in Inventory_AdjustQuantity and is read for purchase/sale quantities. Sale availability is owned minus equipped in both the menu and ov007 consumer; the sale filter requires owned>equipped.

The delta, selected-entry/cursor, group entry count and updated quantity receive operation-specific names. `entryCount` is the selected group's fixed array count, including empty entries, not a live-owned-item count. The mixed AdjustQuantity.r stays unchanged because it carries search success before becoming the unmet signed quantity remainder. All signedness, 0..99 clamp arithmetic, ID truncation/clamping, branches and return behavior remain exact.

The authoritative Game13 independent erratum is preserved as a frozen input. In particular, AdjustQuantity merely invokes its existing compactor for nonpositive owned count. At original ARM020f12e4/e8, the compactor returns immediately if its scan found zero positive owned counts. This scope neither repairs that behavior nor promises every empty record is removed.

## Hidden getter ABI and partial equipment view

Both getter definitions still declare `(void)`, and their `Inventory_FindEntry()` extern/call remains unprototyped/noarg exactly as before. Only the raw signed byte pointer local becomes `entryBytes`. Actual original ARM pushes r3/lr, calls entry lookup without changing incoming item-ID r0, then loads signed byte+3 or+2 with LDRSB. These exact words are checked in `_rom_proof.json`; no hidden input, prototype or signed return is repaired.

Unit_SetEquipmentSlot's existing It typedef becomes `InventoryEquippedCountView`. It intentionally remains a three-byte/alignment1 partial view: two opaque leading bytes and signed equippedCount at2. It is not expanded to the known four-byte entry and gets no new owned field. `unit`, `slotIndex`, `entry` and the counted-update input follow actual source uses and counted/preview callers.

Unit_ClearEquipmentSlot names the unit/slot parameters and the five-element `originalEquipment` snapshot. Its private inline chk helper gets `unit` and `flagMask`, established by its actual Unit_GetProperty(...,8)&mask operation. The caller's bits1/4/0x20 are not classified. Its flag parameter later becomes a loop index; r changes from dependency bits to changed-slot bits; a/b encode unclassified eligibility tests. Those bindings remain unchanged, along with all expressions, empty/failure paths and dependent-field writes.

## Job-label texture and bounded resource views

Game13's original resource extraction, tile/sprite rendering provenance and independent erratum are preserved. The original menu atlas contains job-name labels. The terminated ROM permutation selects 56 entries; eight other atlas cells and resource tails remain unclassified. JobLabel_GetAtlasIndex's input becomes `jobLabelId`; no job-class/race enum or complete global owner is introduced, and invalid wide inputs still default to index0 without a new narrowing cast.

JobLabel_CopyTexture names its integer destination address, label ID, atlas index and source/destination cursors. Loop indices and the existing base local are retained. The nested copies still transfer exactly2*8*8*4=0x200 bytes with their original source/destination increments and arithmetic. The source/destination interpretation follows actual MI_CpuCopy8 assembly (r0 input reads, r1 output writes), not its misleading old extern parameter labels; that extern remains untouched.

ItemInfo_UploadJobLabel names its input label-slot index and label ID, allocated `labelTexture`, selected `atlasIndex` and `atlasLabel` pointer. The reused local sel remains unchanged: it begins as a slot selector and is overwritten by a byte offset. The four original0x80-byte quadrant copies and0x200-byte transfer remain exact. Invalid selector still returns after the original allocation; there is no leak repair or slot-enum invention.

Two helper typedefs explicitly remain partial views. `ItemInfoGraphicsView` exposes sharedGraphicsData at+0xc; actual ItemInfo_PollSharedGraphicsLoad transfers the completed shared character allocation there. `SpriteResourceView` exposes textureOffset at+0x1c; actual sprite-load/upload code initializes that allocation offset, calls GXS_LoadOBJ with it and retains it. The second view's u8* offset placeholder is deliberately not retyped to the producer's s32. The old12/28-byte pads, exposed sizes16/32, alignment, globals and all unexposed storage are unchanged. No whole-owner/global name is proposed.

The ability helper only renames its input to `abilityId`. Its ranges and0/1/2/3 results remain numeric. Original resource sprites visually read A/R/P; this scope introduces no expanded Action/Reaction/Passive or other category labels.

## Selectability and the three new partial-owner bindings

ItemSelect_SetItemSelectable names `selectorWindow`, `categoryTable` and `selectable`, retaining the already useful id parameter. Actual window construction/handler and flag setter prove object type0x13 and the category table at+0x374. For a matching listed item in a valid selector window, the original comparison is selectable==0: ANY nonzero input, including a negative value, clears mask1. Original ARM0210cdb0/b4/b8 compares r2 with0 and sets output r3 only on equality. Mask1's ordinary confirmation rejection and text dimming are established; independent mask2 and the global bypass remain unknown and unchanged.

CheckSale.b and DrawItemRow.r7 become `equippedQuantity`; both consume the original equipped byte2 accessor in their actual call chain. DrawItemRow.O.f1e8 becomes `equippedQuantityElement`: the row callback passes that quantity to UiNumber_SetValue for this pointer, and ItemMenu_HandleItemListEvent binds the exact member to UI element7. Every already named quantity, item, price, widget, selected-index and combined-storage binding stays untouched. The original u16 itemStorage[0x500] view, all bitfields, raw display modes, numeric control IDs and flag policies are preserved.

## Strict identity, type, macro, layout and primary proof

All 230 differences are selected whole identifier tokens. Complete lexical comparison includes whitespace, comments, strings, numbers, punctuation, preprocessing and pragmas; exact reversal recovers every original byte. Unified-diff reconstruction verifies every context/removal line, hunk count/order and proposed hash. No logic, type, declaration order, cast, width, array bound, macro or ABI expression changes.

Clang targets armv5te-none-eabi. Full pre/post declaration identity and order, canonical underlying types, all 474 DeclRefExpr/MemberExpr occurrences, all58 call target/arity/callee/result types and full AST control/operator/type shape agree. Private typedef names are normalized by their actual declaration identities: all21 typedef tokens resolve to a unique unshadowed ordinary-namespace typedef, with no value/member/label collision, and the alias-ID/type graph is unchanged. These are7 new bindings, not21. All15 actual ARM record-layout pairs agree, including every field/bitfield, size and alignment. There are no macro reference edits or macro definitions changed; this scope has zero expanded macro references.

The primary verifier checks all9,945 named and anonymous module symbols, exact15 ARM registration bounds and all90 registered supporting function envelopes. It verifies83 incoming and60 outgoing relocations directly against the original source module's bytes, retaining overlay namespaces. Original main-image SHA256 is35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330. Complete owner disassemblies, module hashes, concrete ABI/erratum words, resource copies and bounded-view layout roles are retained.

All checks pass under Python3.14.4 and system Python3.9.6; their complete mechanical results are identical. The generator also replays under3.9 against immutable proposed copies. Actual executable paths, binary hashes, versions, commands and script hashes are recorded in the validation/provenance files. Read-only Clang syntax/AST/layout inspection was explicitly authorized; no production source/config/docs/records/Git/build/runtime state was changed. Root owns independent review, exact application, post-edit MATCH checks and the original-ROM gate.

## Inventory scoped bindings independent report

# InventoryLocals01 independent review

**APPROVE all 61 new declaration bindings in 15 registered C owners.** Original patch and map are accepted unchanged; no fix, drop, recount, replacement patch or expanded scope is requested.

Source stage independently observed: NAMING `b7c8ec67523afb20645bea8557ce0f3568c8de2b` plus the exact Auction27/145 patch `79502b3b3e0a8abffa50d328c4fad45621c2dd6df0941fedc4cab3edb1df188e`. All27 Auction proposed hashes match current bytes; they intersect none of Inventory's91 models. Registry2752/history2561 and the199 frozen namespace inputs remain exact. Sound23 reviewed aliases remain unapplied. No production, Git, config, docs, records or full-build mutation was performed.

Accepted patch: `b99b28a8391f7b59ecf3399fc33e7740ee405be6c63ef9abcec8608637e7c685`. Accepted map: `cbaf4097532aad3441010b6e3099d8b1c81eeffb331947b131e7fcb6f79de41e`.

## Independently observed mechanical proof

All377 author inventory artifacts are hashed, with separately pinned final metadata and inventory self-reference. The inventory membership is complete. All91 current/frozen source/header models and199 namespace inputs match. The integrator's immutable15 pre-edit briefs each report registered/score0/diff:match; this reviewer did not rerun compiler matching or a ROM build.

Fresh ARMv5TE Clang parsing proves61 uniquely selected declarations (22 parameters,20 locals,12 fields,7 private typedefs),230 whole-identifier edits,474 complete DeclRef/Member edges,58 calls,21 uniquely bound typedef tokens and15 unchanged ARM layout pairs. The independent comparator retains all AST keys other than source locations/nondeterministic IDs and normalizes only proved renamed bindings/typedef spellings. Thus canonical types, actual declaration/reference identities, call target/arity/result types, literals/operators, expressions/control nodes and declaration order are unchanged. Every edited identifier is covered by a declaration/reference/member identity or the unique unshadowed typedef binding. All source/header ordinary-namespace declarations were considered for typedef capture. All macro definitions match and complete token dumps contain zero expanded macro references.

Independent unified-diff regeneration equals the original patch exactly. Strict patch dry-run uses fuzz0 and reports no offsets/reversal. Full lexical comparison includes every whitespace/comment/literal/number/punctuator byte, and reverse application recovers the immutable originals exactly. All24 prior durable maps and all50 current durable/build map artifacts are read through the actual namespace. The only old owner intersections are the24 earlier CheckSale/DrawItemRow decisions, resolved individually by stable AST identity and retained unchanged. None is counted among the61; new CheckSale.b, DrawItemRow.r7 and O.f1e8 are disjoint identities. The approved Sound23 and Auction27 owner partitions are disjoint.

All21 modules and9945 named/anonymous symbols are parsed. All90 supporting function envelopes and selected15 .text registrations are checked against exact active source registrations, not stale drafts. Registered source/object paths are casefold-unique. Original main and all five involved overlay images match their hashes. The complete relocation set is independently enumerated from module configs and decoded from source-module ROM words:83 incoming (82 ARM calls+1 literal) and60 outgoing (56 ARM calls+4 literals). Fresh original disassembly matches each frozen owner/helper output. Additional resource-path parser sources are independently hashed and bounded in the proofs.

## Semantic findings and limits

Equipped byte2 is established by counted unit registration/set/removal, independent ov011 reconciliation, the signed getter and menu consumption; owned byte3 by signed delta/clamp, getter and owned-minus-equipped sale availability. Four InventoryEntry views remain complete size4/alignment2 records. The SetEquipmentSlot view deliberately remains partial size3/alignment1. Five equipment slots, counted1 versus preview0, and the old0..99 arithmetic/return behavior are preserved. entryCount denotes fixed capacity including empty entries. Mixed AdjustQuantity.r, ClearEquipmentSlot.flag/r and UploadJobLabel.sel retain their old names/roles. No unit flag classifications are added.

Actual getter ARM preserves incoming item-ID r0 across the existing noarg lookup and uses signed LDRSB+3/+2. Both `(void)` definitions and unprototyped/noarg extern calls remain exact. The compactor still early-returns when its positive-count scan is zero. Selectability remains `input==0` for setting mask1; ANY nonzero clears it. No assumed positive-only policy is introduced.

Original pc.idx path hashing/collision parsing independently recovers sysdata/nc index and pak offsets; original six-byte packed directory decoding recovers all seven cited entries and proves their bytes against pc.bin. The original atlas header is256x256/4bpp with a32768-byte payload; the terminated ROM lookup has56 selected IDs, with8 unselected cells unclassified. The job-label atlas and A/R/P sprite previews were visually inspected. Cursor direction follows actual MI copy r0 reads/r1 writes, preserving misleading old extern labels and the original interleave algorithm. No textbook texture formula replaces it. ItemInfoGraphicsView and SpriteResourceView remain size16/32 partial views. Producer/load/upload chains establish sharedGraphicsData+c and textureOffset+1c; the latter's old u8* offset placeholder is retained. Invalid UploadJobLabel selector still returns after allocation. No global tail or allocation ownership is invented.

The three newly named bindings in old partial owners are independently established by equipped getter/call arguments and the +1e8 pointer's event binding to UI number element7. Every previously meaningful name and the original combined itemStorage view remain unchanged.

## Per-declaration decisions

Each row below is an independently approved declaration, not a token count. The JSON verdict/proofs include original offsets/kinds/types, concrete semantic reasons, primary support paths and actual reference-use counts for every row.

| Owner | Scope | Rename | Decision |
|---|---|---|---|
| Inventory_AdjustQuantity | typedef:E | E → InventoryEntry | approve |
| Inventory_AdjustQuantity | field:E.b2 | b2 → equippedCount | approve |
| Inventory_AdjustQuantity | field:E.b3 | b3 → ownedCount | approve |
| Inventory_AdjustQuantity | parameter:Inventory_AdjustQuantity | a → itemId | approve |
| Inventory_AdjustQuantity | parameter:Inventory_AdjustQuantity | d → quantityDelta | approve |
| Inventory_AdjustQuantity | local:Inventory_AdjustQuantity:line9 | n → entryCount | approve |
| Inventory_AdjustQuantity | local:Inventory_AdjustQuantity:line10 | p → groupEntries | approve |
| Inventory_AdjustQuantity | local:Inventory_AdjustQuantity:line11 | q → entry | approve |
| Inventory_AdjustQuantity | local:Inventory_AdjustQuantity:line14 | v → updatedQuantity | approve |
| Inventory_FindEntry | typedef:E | E → InventoryEntry | approve |
| Inventory_FindEntry | field:E.b2 | b2 → equippedCount | approve |
| Inventory_FindEntry | field:E.b3 | b3 → ownedCount | approve |
| Inventory_FindEntry | parameter:Inventory_FindEntry | a → itemId | approve |
| Inventory_FindEntry | local:Inventory_FindEntry:line7 | n → entryCount | approve |
| Inventory_FindEntry | local:Inventory_FindEntry:line8 | p → entry | approve |
| Inventory_RegisterUnitEquipment | typedef:E | E → InventoryEntry | approve |
| Inventory_RegisterUnitEquipment | field:E.b2 | b2 → equippedCount | approve |
| Inventory_RegisterUnitEquipment | field:E.b3 | b3 → ownedCount | approve |
| Inventory_RegisterUnitEquipment | parameter:Inventory_RegisterUnitEquipment | a → unit | approve |
| Inventory_RegisterUnitEquipment | parameter:Inventory_RegisterUnitEquipment | b → registerEquipment | approve |
| Inventory_RegisterUnitEquipment | local:Inventory_RegisterUnitEquipment:line15 | p → entry | approve |
| Inventory_DecrementEquippedCount | typedef:E | E → InventoryEntry | approve |
| Inventory_DecrementEquippedCount | field:E.b2 | b2 → equippedCount | approve |
| Inventory_DecrementEquippedCount | field:E.b3 | b3 → ownedCount | approve |
| Inventory_DecrementEquippedCount | parameter:Inventory_DecrementEquippedCount | a → itemId | approve |
| Inventory_DecrementEquippedCount | local:Inventory_DecrementEquippedCount:line6 | p → entry | approve |
| Unit_ClearEquipmentSlot | parameter:Unit_ClearEquipmentSlot | o → unit | approve |
| Unit_ClearEquipmentSlot | parameter:Unit_ClearEquipmentSlot | idx → slotIndex | approve |
| Unit_ClearEquipmentSlot | parameter:chk | o → unit | approve |
| Unit_ClearEquipmentSlot | parameter:chk | m → flagMask | approve |
| Unit_ClearEquipmentSlot | local:Unit_ClearEquipmentSlot:line15 | buf → originalEquipment | approve |
| Unit_SetEquipmentSlot | parameter:Unit_SetEquipmentSlot | o → unit | approve |
| Unit_SetEquipmentSlot | parameter:Unit_SetEquipmentSlot | idx → slotIndex | approve |
| Unit_SetEquipmentSlot | parameter:Unit_SetEquipmentSlot | flag → updateEquippedCount | approve |
| Unit_SetEquipmentSlot | local:Unit_SetEquipmentSlot:line6 | p → entry | approve |
| Unit_SetEquipmentSlot | typedef:It | It → InventoryEquippedCountView | approve |
| Unit_SetEquipmentSlot | field:It.n | n → equippedCount | approve |
| JobLabel_CopyTexture | parameter:JobLabel_CopyTexture | dst0 → destinationTextureAddress | approve |
| JobLabel_CopyTexture | parameter:JobLabel_CopyTexture | sel → jobLabelId | approve |
| JobLabel_CopyTexture | local:JobLabel_CopyTexture:line8 | p → destinationCursor | approve |
| JobLabel_CopyTexture | local:JobLabel_CopyTexture:line9 | q → sourceCursor | approve |
| JobLabel_CopyTexture | local:JobLabel_CopyTexture:line12 | x → atlasIndex | approve |
| JobLabel_GetAtlasIndex | parameter:JobLabel_GetAtlasIndex | v → jobLabelId | approve |
| ItemInfo_UploadJobLabel | parameter:ItemInfo_UploadJobLabel | sel0 → labelSlotIndex | approve |
| ItemInfo_UploadJobLabel | parameter:ItemInfo_UploadJobLabel | v → jobLabelId | approve |
| ItemInfo_UploadJobLabel | local:ItemInfo_UploadJobLabel:line16 | buf → labelTexture | approve |
| ItemInfo_UploadJobLabel | local:ItemInfo_UploadJobLabel:line17 | t → atlasIndex | approve |
| ItemInfo_UploadJobLabel | local:ItemInfo_UploadJobLabel:line18 | g → atlasLabel | approve |
| ItemInfo_UploadJobLabel | typedef:G1 | G1 → ItemInfoGraphicsView | approve |
| ItemInfo_UploadJobLabel | field:G1.fc | fc → sharedGraphicsData | approve |
| ItemInfo_UploadJobLabel | typedef:G2 | G2 → SpriteResourceView | approve |
| ItemInfo_UploadJobLabel | field:G2.f1c | f1c → textureOffset | approve |
| ItemInfo_GetAbilityIconIndex | parameter:ItemInfo_GetAbilityIconIndex | a → abilityId | approve |
| ItemSelect_SetItemSelectable | parameter:ItemSelect_SetItemSelectable | o → selectorWindow | approve |
| ItemSelect_SetItemSelectable | parameter:ItemSelect_SetItemSelectable | c → selectable | approve |
| ItemSelect_SetItemSelectable | local:ItemSelect_SetItemSelectable:line7 | p → categoryTable | approve |
| ItemMenu_CheckSale | parameter:ItemMenu_CheckSale | b → equippedQuantity | approve |
| Inventory_GetOwnedCount | local:Inventory_GetOwnedCount:line5 | p → entryBytes | approve |
| Inventory_GetEquippedCount | local:Inventory_GetEquippedCount:line5 | p → entryBytes | approve |
| ItemMenu_DrawItemRow | local:ItemMenu_DrawItemRow:line62 | r7 → equippedQuantity | approve |
| ItemMenu_DrawItemRow | field:O.f1e8 | f1e8 → equippedQuantityElement | approve |

## Reproducibility

`inventory_locals_01_independent_review.py` performs the independent reconstruction and checks without importing or executing author validators/generators. The separate finalizer only adds the reviewer-authored semantic decisions. Actual executable paths, versions and binary hashes are captured in the proof; Python3.9 parses all four author scripts without executing them. Independent replay under actual system Python3.9.6 and explicit Homebrew Python3.14.6 produced identical mechanical results after excluding recorded executable provenance. This reviewer does not reuse the author’s historical3.14.4 version label. This review does not substitute for root's post-application compiler MATCH checks and original-ROM integration gate.

## Inventory scoped bindings preserved follow-up leads

```tsv
Inventory_AdjustQuantity.r	The variable first carries entry-search success, then a signed unhandled quantity remainder.	Keep the single original binding; no split or single-phase name that would misdescribe its earlier uses.
Unit_ClearEquipmentSlot.flag/r/a/b	flag changes from incoming counted-update control to a slot-loop index;r changes from dependency bits to changed-slot bits;eligibility locals use unclassified unit flags.	Keep those bindings and all raw flags1/4/0x20; future naming needs a truthful whole-lifetime role without expression or declaration changes.
ItemInfo_UploadJobLabel.sel	The local begins as the selected label slot and is overwritten with a byte offset0x2b00/0x2f00/0x3200.	Keep the reused local and original invalid-selector return after allocation; do not force an enum, unit or repair.
Inventory grouping and compactor	Group capacities412/19/204 and owned byte3 are proved; group subtype labels are not. Compactor returns immediately when positive-owned-count total is zero.	Preserve original stale/empty-entry behavior and group boundaries; no unconditional removal claim or category names.
Private partial views and global tails	The equipped-only view is3 bytes; graphics and sprite views expose only bytes+0xc and+0x1c. Item storage still spans its original u16[0x500] view.	Keep every pad,unexposed byte,array extent and pointer placeholder; no whole-owner global names or tail classification.
Job atlas and ability classes	The terminated permutation selects56 of64 label cells; A/R/P sprites support only the neutral icon index role.	Leave the other8 cells,expanded class names,numeric policies and resource tails unclassified.
ItemSelect window policies	ANY nonzero selectable input clears mask1;global bypass and independent mask2 remain separate.	Do not name unknown window policy,selected-marker graphic or positive-only boolean; retain exact comparison and ordinary confirmation behavior.
```

## Refreshed primary geometry provenance

The independent reviewer preserved the historical HTTP404 receipt and pinned the current primary implementation. This changes no name or source and infers no coordinate unit. Exact metadata from the frozen independent verdict follows.

```json
{
  "historical_author_link": "https://raw.githubusercontent.com/pret/pokeheartgold/master/lib/include/nitro/gx/g3.h",
  "fresh_fetch_result": "HTTP404;historical receipt preserved unchanged",
  "independent_primary_receipt": {
    "primary_project": "BlocksDS/libnds actual ARM9 graphics implementation",
    "revision": "bc63f622b8d71225da7413b2c50bd57d2f95a990",
    "url": "https://raw.githubusercontent.com/blocksds/libnds/bc63f622b8d71225da7413b2c50bd57d2f95a990/include/nds/arm9/videoGL.h",
    "sha256": "ce6ed29494b46cac1aa5069aab72c36df7b425073c591d81f5e7e9d4c1422e73",
    "retrieved_utc": "2026-11-24T12:54:43.934380+00:00"
  },
  "independent_video_h_url": "https://raw.githubusercontent.com/blocksds/libnds/bc63f622b8d71225da7413b2c50bd57d2f95a990/include/nds/arm9/video.h",
  "independent_video_h_sha256": "167452cf5d28dc79e0ef91e2e20214f170e649e318f78ba0afd7018a96b57c03",
  "effect": "Additive provenance refresh only;no binding or source correction required;no coordinate units inferred."
}
```

## Scoped copies and root validation

The four map/evidence files for AuctionLocals02 and InventoryLocals01 are byte-exact author copies. All24 prior binding identities in the two partial Inventory owners remain preserved;zero bindings are refined or recounted. All42 owner checks print MATCH,and all65 exact pre-edit briefs pass. Global application reports23 valid,zero refused,29 files rewritten and23 source moves. Ledger preserves its exact2561-row raw prefix plus23 reviewed rows;2497 accepted-old/new identities remain unique,87 historical drops and83 unresolved IDs are unchanged. Selftests pass in both observed Python3.9 runs(session3929 exited0). Final whole-tree/history/durable review and the original-ROM gate remain required before landing.
