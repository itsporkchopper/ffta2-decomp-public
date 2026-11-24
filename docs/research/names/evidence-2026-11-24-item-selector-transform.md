# Item-selector bindings and effect-transform naming evidence

Twenty-second checkpoint: 40 symbols (39 functions and one complete four-byte BSS pointer), plus 429 scoped bindings across 74 functions (selector 261; transform 168). Types, layouts, declarations, expressions, control flow and original ABI quirks remain unchanged. All original 2475 ledger rows are retained exactly. One independently approved historical drop now has a new acceptance, with accepted-old identifiers still unique.

## Effect transform/resource ordinary group

# Sound04: EFX transform resources and runtime transforms

This proposal contains 39 rows: 38 registered main C functions and one complete four-byte BSS pointer. All functions are game code. Names describe operations established by actual constructors, resource parsing, curve and matrix consumers, and ROM bodies. No exact SDK-name claim or numeric-mode label is introduced.

Source root: `/Users/jocole/misc-repos/ffta2-decomp-naming`, resolving to `/Users/jocole/misc-repos/ffta2-decomp-worktrees.noindex/naming`. Initial baseline: coordinator-confirmed `ba33c232`, with gate 20 PASS and no source delta. The 131 original registered source/header snapshots are immutable. Final current-source validation follows the coordinator's stable checkpoint 21 namespace notice: `ba33c232` plus exact `auction_locals_01` (28 owners, 119 bindings), `landing21_verified.tsv` (50 Game06 function substitutions/moves), and its exact 50-row canonical append. All 131 current source/header files remain byte-identical to their originals. Committed checkpoint 21 HEAD is pending coordinator notice; exact source and namespace hashes identify this composition independently.

The separately held `func_020290b4` historical-drop resolution is not included in these 39 rows. Its exact original row, old ledger snapshot/hash, new primary proof and review status are preserved separately. The old drop is not overwritten or silently treated as an acceptance.

## Actual ownership and format chain

`Efx_CreateResourceGroup` allocates a 0x24c-byte group. It binds the transform-resource table state to group +0x220 and invokes `func_02028db8`, which allocates and clears 0x80 bytes: 32 pointer slots. `Efx_ParseResource` recognizes EFX0010/0009/0008 and processes actual resource command 0x700 through two paths. Ordinary command dispatch calls `func_02028f60` to allocate/copy a payload. Packed block handling allocates group +0x244, copies the block, and calls `func_02028fe8` to install each payload in place. Both paths relocate the same descriptor and table. The numeric format tag identifies this parser branch; it is not used as a speculative subsystem name.

The allocation helper `func_02028eac` replaces an explicit slot or scans free slots 1..31, writes a 16-bit resource index at descriptor +0x9c and raw kind byte +0x9e, then installs the pointer. The copied payload can overwrite those preliminary writes, exactly as in the original. Copy uses the original low-byte index behavior and exact copy length; bind uses its original index expression and signed-byte conversion. Neither proposes bounds, malformed-input, alignment or ownership fixes.

`func_02029174` reads that same table and descriptor kind. It allocates one of 0x148, 0x194, 0x198 or 0x19c runtime records. `func_02028638` clears only the 0xfc-byte common prefix and stores two caller selectors. The constructor binds the descriptor at runtime +0xe0, 16-bit key at +0xf4, signed context index at +0xf6, and list links at +0xe4/+0xe8; then it dispatches path initialization. The unused second argument, append-before-initialization behavior and failure return without a compensating unlink are retained.

`Efx_CreateInstance` binds `data_02128b60` to instance +0x38, where the head and tail words live, then initializes that list. Start/update/status/destructor consumers bind the same interior record. This distinguishes these matrix-bearing runtime transforms from the separate 0x13c EFX nodes, command resources, game audio players and SDK sound handles.

`func_020286b0` evaluates three vector curves at descriptor +0/+0x34/+0x68. They feed runtime position +0x80, rotation +0x90 and scale +0xb0, proved by `func_02028874`: it builds rotation from +0x90, combines attachment orientation/position, copies the unscaled matrix at +0x40, applies the +0xb0 scale, and writes translation to +0x30/+0x70. Direct consumers `func_02030e0c`, `func_0202c0e8`, and `func_0202e9a8` pass these records to the actual `Mtx_SetCurrent` and `Mtx_TransformPoint` implementations. This closes the graphical-transform role using the producer and consumer together.

## Proposed resource and lifecycle names

The resource family uses `EfxTransformResource_`: `RelocateVectorCurves`, `Relocate`, `InitTable`, `ReleaseTable`, `ClearTable`, `Allocate`, `Copy`, and `Bind`. The exact three-vector relocation helper advances 0xac bytes; individual vector relocation advances 0x34 and relocates three scalar channels using the caller's base. The dispatcher selects by the actual +0x9e kind field without assigning names to unknown flags or to the complete kind contract.

`ReleaseTable` follows the original packed-block branch at group +0x244 or clears individual entries, then frees the pointer table. `ClearTable` visits all 32 entries, including slot zero, while automatic allocation starts at one. It retains the table allocation. The different loops are preserved, not normalized.

The runtime family uses `EfxTransform_`: `Init`, `InitPath`, `UpdateCurves`, `Update`, `BuildMatrices`, `InitList`, `ReleaseAll`, `ReleaseByKeyAndContext`, `Create`, `ResetList`, `UpdateAll`, and `ReplaceResourceReferences`. `ReleaseAll` is the destructor-side list free routine; `ResetList` is a separately implemented identical free loop called by sequence selection. These are separate registered functions, not aliases invented by this proposal. The small destructor forwarding thunk remains anonymous because no additional name was needed.

`ReleaseByKeyAndContext` compares the stored 16-bit key and signed context byte before unlink/free. The node release caller supplies its compound key and context index, so the name does not collapse the key to an eight-bit serial. `UpdateAll` first clears a visited bit for every record and then updates unvisited records in a second pass, saving each next link. It does not free a record simply because a path updater returns zero. `ReplaceResourceReferences` replaces only descriptor-pointer equality at +0xe0 after resource copy/replacement; it does not claim ownership of another record.

The accumulated progress uses add, sign-bit mask and arithmetic shift by twelve. Those operations establish the fixed-point representation used by the functions, but not seconds, frame rate, playback speed, a pause convention or any unnamed lifetime flags. Raw duration/start fields and selector semantics remain unknown.

## Path-specific operations established by the bodies

The four path implementations are named by actual point operations, not by arbitrary selector values:

| Operation | Relocator | Initializer | Updater | Actual proof |
|---|---|---|---|---|
| AttachedPath | 0202943c | 02029460 | 02029484 | One attached-position descriptor at +0xac supplies the matrix position. |
| LinearPath | 02028c04 | 02028c40 | 02028c70 | Two descriptors at +0xbc/+0x140; a scalar channel computes A + (B-A)*weight. |
| ThreePointPath | 02029574 | 020295bc | 02029610 | Two endpoints at +0xac/+0x130 and one generated control point at +0x1b4 feed the original piecewise path. |
| FourPointPath | 020298c8 | 0202991c | 02029990 | Two endpoints and two generated controls at +0x1b4/+0x234 feed the original piecewise path. |

The three- and four-point names do not claim a textbook Bezier or spline algorithm. Their length thresholds, stack-local point arrangement, fixed-point division, special control-angle selection and interpolation calls are retained exactly. The actual overlay000 subtraction and rounded fixed-point scaling implementations establish the linear two-point operation. The actual interpolation helper uses its own three-point weighting; no formula is replaced.

`EfxTransformResource_RelocateControlPointCurves` relocates the three scalar channels at +0/+0x10/+0x20 in the 0x80-byte control-point block consumed by the three/four-point path generators. The helper's untouched remainder and channel flags are not classified. The initializers optionally evaluate selected angle channels at zero, initialize the endpoint state record(s), and call their updater with zero. Optional angle bits retain their raw interpretation.

`Curve_RelocateAttachedPosition` relocates the vector-curve prefix and advances 0x84 in a descriptor whose actual evaluator reads attachment type/subtype at +0x3c/+0x3d. `Curve_InitAttachedPositionState` writes the supplied key at state +0x40, -1 to the word at +0x44, and clears cache-valid bit +0x48. The +0x44 sentinel's further role is not guessed. `Curve_EvaluateAttachedPositionCore` is the actual implementation behind the already named wrapper. It evaluates the curve and handles map, view, actor and cached attachment transforms. The wrapper relationship is proved in ROM, including its indirect tail jump.

## EFX chunk and command parsing

`Efx_ParseResourceChunk` is `func_02030adc`: it copies the actual header relocation-base word to the existing scratch global and dispatches class 0x100 to `Efx_ParseResourceCommand` (`func_02030b1c`). The latter handles actual clear/copy resource commands, metadata and fixed offsets. Its calls to transform copy/clear are tied to the same resource table/constructor chain above. Unknown command classes remain unclassified; no no-op format hook is given a guessed name. The resource magic and full registered parser sources are included as evidence, not copied into production source.

## Hidden ABI and original quirks

The ROM audit checks all 38 proposed function intervals against the exact original bytes. It also checks these concrete ABI facts:

- Each of the four path update prologues reaches `func_020286b0` without writing incoming r1. Their one-argument C declarations omit the delta, but physical r1 is consumed by the common updater. All four complete prologue word sequences and branch targets are recorded.
- `func_020298c8` calls `func_020285c4(self)` while preserving the incoming relocation base in r1. Saving r1 to r4 does not replace it. No missing source argument is added.
- Initializers declared void call their updater, then return by a pop without changing r0. The init dispatcher returns that same value. No signature or return-type repair accompanies these names.
- The named `Curve_EvaluateAttachedPosition` wrapper is exactly `ldr ip,[pc]; bx ip; <core address>`. It tail-jumps to 0x02029ef0, preserving physical r0-r3/lr and the core result despite the void source declaration. An initial ordinary-call assumption was refuted by the actual ROM and replaced with this exact-word proof.

Resource replacement/free order, fixed-point overflow behavior, common-prefix clears, unknown descriptor flags, retained static/borrowed payloads, signed comparisons, original failures, interval selectors and omitted arguments remain unchanged. The task produces global function/data-name proposals only; it does not edit types, layouts, fields, expressions or logic.

## Complete global and deliberately deferred aliases

`gEfxCurrentTransformList` names `data_02128b60`, the complete four-byte BSS pointer. Bounds use every current named and anonymous main-module symbol of every kind: next symbol is 0x02128b64, exactly four bytes later. The pointer is repeatedly assigned instance +0x38, and all list consumers dereference it as that instance's head/tail pair. The eight-byte pair is interior instance storage, not a claimed independent global allocation. Every main relocation literal targeting this global is verified against the ROM word; no BSS initial-value claim is made.

The transform resource-table state pointer at 0x02128b64 has an eight-byte configured interval but only the first pointer word established. It is not renamed. The node/resource-table state pointers at 0x02128b74 and 0x02128b84 have similar incomplete extents. The effect audio cache's 0x120 record area versus 0x124 interval remains deferred. Unknown neighboring words, packed tracker relationships, child ownership and cache tails are explicit leads, not new global names.

## Separate historical-drop resolution

The original ledger dropped `func_020290b4` because its compound-key lookup was clear but the graphical runtime domain and descriptor at +0xe0 were not proved. The separate package preserves the exact old line, line SHA-256, original complete ledger snapshot/hash and current accepted-ID collision result. The proposed name `EfxTransform_Find` is outside the 39-row output.

New evidence closes the stated gap: the real EFX 0x700 parser populates the resource table at group +0x220; its allocator writes resource index +0x9c; the runtime constructor installs that descriptor at record +0xe0; common curves and matrix building establish position/rotation/scale; direct lookup consumers load its matrices into `Mtx_SetCurrent` and transform points. The lookup's ROM body reads key +0xf4, follows next +0xe8, reads descriptor +0xe0, compares descriptor index +0x9c, and returns the runtime record. Command startup first looks up the key/resource pair and invokes the matching constructor if absent. Seven exact lookup instructions and six caller branch targets are asserted. This is new primary evidence, not a reinterpretation of the old drop reason.

Independent semantic review must approve the resolution before acceptance. History must append that decision; the old drop remains intact. There is no currently accepted or queued accepted row for that old ID or final name.

## Artifact and namespace checks

The headerless output is five columns: kind, old, final, `fix`, reason. The main 39 rows are distinct and exclude all current registry mappings, every canonical history decision, and all accepted/queued prior outputs. The historical resolution is separately held and projected only for collision testing. All 78 prior output/verified tables were audited after checkpoint 21 namespace application, including pending Game06. No Game06 menu/shop owner at 0x02106000..0x0210d000 or Auction owner is selected.

The freshly repeated namespace audit covers every module's symbol config, current source/header identifiers, all source paths and projected object paths, plus every still-pending accepted queued mapping. Symbols and paths are casefolded for portability. Object and global bounds use the owning module rather than an address-only union across overlays. Each frozen C/assembly model is checked against its own module's complete registration. The fourteen overlay000 math models are actual registered sources, not stale alternate C drafts. Their ROM disassembly uses overlay000's own binary and `.text` origin.

Files under this prefix include the output/candidates, initial freeze metadata, 131 original source/header snapshots, caller index, owner and model disassemblies, ROM validation, namespace validation, scan/verification record, unresolved leads, and separately held historical resolution. `_validate.py` and `_rom_verify.py` repeat the read-only proof. `_historical_resolution.py` verifies the old decision and new closure without writing any ledger. The preparation script intentionally refuses to replace an existing initial freeze. `_namespace_verify.py` freshly proves all 131 original/current source bytes, zero Game06 symbol references, zero Auction owner overlap, and the actual 28-owner Auction proposed-plus-namespace composition. It proves the current registry differs by exactly the 50 accepted lines: removing those lines reproduces the initial registry SHA-256. The current canonical ledger is byte-for-byte the preserved 2425-row ledger plus the exact 50-row input, now 2475 rows. Current module symbol/registration/relocation configs, registry and ledger are frozen separately under `_current_namespace`; no original source or old ledger snapshot is overwritten.

No production source, config, tool, Git or build mutation was performed. The coordinator owns name application, independent semantic/mechanical review and the ROM matching gate.

## Independent ordinary semantic/ROM review

# Sound04 ordinary batch: independent PASS

Accept all39 ordinary decisions:38 main functions and one complete four-byte BSS pointer. No corrections or blockers. The separately held `func_020290b4 -> EfxTransform_Find` decision has its own report/verdict and is not silently included here.

Reviewed all38 matched owner bodies, their actual call/reference contexts, constructor/parser/lifecycle models and relevant original ARM. Root's latest authority is committed main/naming `ec33fe60` (source `604bb4ad`), with gate21 original-ROM SHA PASS. The frozen Sound04 source composition is unchanged. This reviewer performed no production edits, Git operations or builds.

The accepted ordinary TSV is SHA256 `fa416f69f076311ffe9db45557d7d08ea5f73ebc12fce769ba3bb4e46d3107cb`, evidence `c1d452fff7e6c86f080f08a7265a8abd2cf598d4eb71701a072ae4d8016684f1`, validation `4ee62e2a414a1dc356825f45e476122e75b4bd09571b779a36b5f2488b6789c3`. Every listed author artifact hash was independently checked. Historical originals were preserved.

The constructor/resource/consumer chain establishes graphical runtime transforms. `Efx_CreateResourceGroup` binds table state to group+0x220; the table initializer allocates and clears32 pointers. Actual EFX0x700 parsing reaches copied and packed/bound resource paths. Resource allocation writes index+0x9c/kind+0x9e; runtime construction installs descriptor+0xe0, key+0xf4, signed context+0xf6 and linked-list fields+0xe4/+0xe8. Position/rotation/scale vector curves feed real matrix construction, including unscaled copy+0x40, scale, and translations+0x30/+0x70. Actual overlay000 Mtx consumers use those matrices. These are game operations, with no exact SDK identity claim.

Path labels reflect observed operations. Attached path evaluates one descriptor; linear path evaluates two endpoints and computes endpoint plus scaled difference through the actual subtract, rounded fixed multiply and add implementations. Three-/four-point paths construct respectively one/two additional controls and retain the original piecewise interpolation, thresholds, stack arrangement and arithmetic. No textbook Bezier/spline identity is asserted. Raw selectors, timing units, policy flags and failure behavior remain unknown. Table copy can overwrite preliminary header writes; bind installs existing payload storage. Existing free/replacement order and the append-before-init-failure behavior remain intact.

Fresh original ARM checks independently establish:

- All four path updater prologues leave incoming physicalr1 unchanged before calling `020286b0`, whose `020286c0` instruction consumes that delta. The one-argument local declarations remain incomplete; no parameter repair is part of naming.
- Four-point resource relocation saves incomingr1 tor4 without changingr1, then calls the common relocator at `020298d4`; its locally omitted base argument still forwards physically.
- All four void initializers call their updater and immediately return without overwritingr0; all four dispatcher branches return that same value. The audit asserts each call and return, not only the attached case.
- `Curve_EvaluateAttachedPosition` at `02029ee4` is exactly `e59fc000 e12fff1c 02029ef0`: literal LDRip/BXip tail jump, preservingr0-r3/lr and the core result despite its void source declaration.

`gEfxCurrentTransformList` names exactly `[0x02128b60,0x02128b64)`. The full main named+anonymous all-kind symbol inventory has one owner in that interval, no same-address/interior alias, and its next symbol is `data_02128b64`. This is a four-byte BSS pointer, with no ROM initial-value claim. Actual instance constructor/start/update/status/destructor writers bind it to instance+0x38, whose two words are list head/tail. Those eight interior instance bytes are not represented as a separate whole global. All16 configured literal references to the global are freshly verified from original main ROM. The adjacent resource-table-state interval is eight bytes with only its first word proved; it remains anonymous.

The independent verifier imports no author generator/validator. It rechecks all131 immutable source/header snapshots against current files; all are unchanged, with zero Game06 references or Auction owner overlap. All130 registered supporting sources have exact module-specific text registration and ROM envelope hashes:116 main,14 overlay000. Every65 frozen current config/registry/history input equals current bytes. The original2425-row ledger plus the exact50 Game06 rows equals the current2475-row ledger byte-for-byte. Removing exactly those50 registry lines recovers the original registry SHA. All28 Auction scoped base/proposed hashes compose exactly to current sources through the authorized namespace, without altering the Sound04 originals.

All9,945 configured symbols and current namespace paths were checked with module identity. Shared proof includes271 outgoing ordinary-owner references plus one historical-lookup literal, and91 incoming ordinary targets plus15 historical lookup calls, all106 from actual main original ROM. Every target resolves in its configured module; overlay000 uses original binary base0x01ffad20 and its own registered models. There is no address-only cross-module substitution. Full casefold symbol/source/header and source/directory/sidecar/object path audits pass. Current entire canonical history, registry and83 research/history inputs contain no ordinary overlap. The sole historical-drop exception is exact and isolated to the held lookup; it does not weaken unrelated exclusions.

Both fresh independent executions pass on dynamically recorded pyenv Python3.14.4 and Apple Python3.9.6. Proof structures are identical except executable/version provenance. Shared proofs, per-symbol semantics, audit code and report hashes are recorded in the ordinary verdict. Root owns subsequent application, MATCH checks and the next ROM gate.

## Historical lookup resolution

`func_020290b4` is separately approved as `EfxTransform_Find`. Its original drop remains at ledger row433; one new acceptance is appended. See `prior-drop-resolution-020290b4.md` and its JSON for exact old/new rows, evidence and independent approval. The ordinary group remains39 rows; the lookup is the separately reviewed fortieth acceptance.

## Preserved discovery leads

This original research table is retained verbatim. Any lookup held pending approval at discovery is superseded by the explicit resolution above; other unproved roles remain leads.

```tsv
data	data_02128b64		drop	Configured main extent8; current resource-group+220 table pointer proves first4 only. Next word at+4 is unclassified; do not name whole state interval.
data	data_02128b74		drop	Resource-group+228 points to128-slot resource table; configured interval8 has unproved second word. Subtype render/resource roles require additional direct consumers.
data	data_02128b84		drop	Resource-group+224 points to128-slot node descriptors; configured interval8 has unproved second word. Do not claim a complete global from pointer prefix.
func	func_02029384		drop	Transforms are proved, but stored low key byte is retained when equal to argument low byte or current-instance+1fc; precise protection/key contract is still opaque.
func	func_02022ca0		drop	Auxiliary tile-key list creation and playback allocation are clear; distinct rendered service/resource role versus the second auxiliary list is not established. Trace actual list render consumers before naming category.
func	func_02022f40		drop	Second keyed auxiliary list allocates18-byte records and prevents duplicate byte keys; actual consumer/resource role remains separate from first tile-key list and needs proof.
data	data_02128a3c		drop	Existing EFX audio cache proof covers4*0x48=0x120 bytes; all-symbol interval0x124 leaves4 unknown bytes. Preserve this lead for bounded-object work.
```

## Scoped selector and transform bindings

See `item_selector_locals_01_map.tsv` / `_evidence.md` and `transform_locals_01_map.tsv` / `_evidence.md`. The exact patches add261 and168 declarations through1114 and838 identifier edits. Independent AST/reference/type/order/layout/macro/provenance checks pass. All39 selector and35 transform owner checks print MATCH; all78 pre-edit briefs are captured. Original hidden r1/tail/void behavior, unknown selectors/policy/math and existing array extents remain intact. Final selftests, exact tree/durable audit and the original-ROM gate are required before landing.

## Preserved selector follow-up leads

The original eight-row discovery table is retained verbatim; later primary research may resolve individual leads.

```tsv
ItemMenu_CheckSale.b / ItemMenu_DrawItemRow.r7	Both consume inventory entry byte2 via020f1534;the subtype is still unknown.	Trace byte2 increment/decrement writers020f154c/020f15c4 and their unit/equipment callers before naming reserved/equipped/available counts.
ItemMenu_GetBuyPrice modifier / ItemMenu_GetSellPrice condition	Actual price math is proved;underlying pricing record and0x20 comparison condition are not classified.	Follow020cb2cc data definitions and saved variable16 through020e8900;do not invent discount/perk/race labels.
ItemMenu_RunItemList and large event controllers	Current macro/state/flag-heavy bodies remain frozen reference models and have no scoped edits here.	Prepare a separate owner-by-owner map retaining macro spelling/expansion and reused-local lifetimes.
ItemMenu_FormatItemHelp.h and element permutation locals	h changes role from element-array address to message segment;other element roles depend on record properties.	Trace each lifetime and receiving UI element before assigning a single semantic name;no C split/rewrite allowed.
Message metadata / window options	Msg_GetString third outputs and several forwarded window inputs have no established complete role.	Trace actual constructor/render metadata consumers;do not name them length,encoding,targetBG or sound policy from one call.
ItemSelect masks and image/UI bits	The set/clear operation and input-disable/refresh roles are proved;other bit meanings are not.	Keep remaining flags/masks and numeric values opaque until all readers/writers establish their actual policy.
Partial descriptor/storage views	The eight-byte exposed descriptor is copied as16bytes;the mixed u16[0x500] itemStorage view remains exact.	Do not repair types or name copied tails;future names must respect the actual complete byte view and ABI.
Global control/storage owners	Only accessed scoped fields are named;whole control tails and atlas/category entities remain unresolved Game06 leads.	Retain all20 Game06 unresolved investigations and complete whole-owner bounds before any global proposal.
```
