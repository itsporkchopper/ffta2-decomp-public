# Item Info stat tilemap pointers

`gItemInfoStatTilemapPointers` names 21 pointers occupying 84 bytes inside `gItemInfoState`. The following 12 parent bytes fall outside that view. Tools still infer a 96 byte interval from adjacent symbol addresses.

## Author evidence

# Existing Item Info stat-tilemap member view

Proposed, not approved: `data_02132674 -> gItemInfoStatTilemapPointers`. This is one existing main BSS label and a complete 21-entry member view inside the already accepted `gItemInfoState`; it is not a new owner, alias, size, source type or runtime bounds check. The exact five-column row is frozen separately. UnitLocals09 inputs are unchanged.

The measured source stage is gated `b4828a4a48fce1262732b4d65faea0ef94016fbd`, shared37 baseline SHA `9aa865954a50c6810146cae87a437fe1aa9bc1ea43f6a83d02db89e8c1c6c526`. Root supplied three successful fresh briefs before complete current body inspection; their logs are pinned in the contract. No compiler, native command, production/config/docs/Git/cache change was performed here.

## Complete parent and member contract

The parent covers `[02132634,021326d4)`, 160 bytes. The existing member label is parent+0x40. The view covers exactly `[02132674,021326c8)`: 21 four-byte pointer slots, 84 bytes. `ItemInfo_LoadViewGraphics.c:150` stores each `ResourceHeap_Alloc(4,0x68)` result; its loop at line161 uses `i < 0x15`. It copies 13 rows of eight bytes into each buffer. Source entry0 comes from current sub-BG2 screen memory; the remaining20 come from loaded tilemap requests. Thus the pointers refer to copied tilemap strips, not decoded unknown resource records.

`ItemInfo_ReleaseViewGraphics.c:44` reads the same slots, frees nonzero entries and writes zero; its line51 loop also uses21. `ItemInfo_UploadStatTilemap.c:11` flushes the selected0x68-byte buffer and line15 uploads13 eight-byte rows to sub-BG2. That function's input index is unchecked. Its unsized `extern u8 *...[]` and the other two files' unsized `extern u32 ...[]` stay exactly as written; no uniform prototype/type repair or new index guarantee is proposed.

The following12 parent bytes are excluded from the view: cached text values at parent+0x94/+0x96, detail OAM cursor+0x98 and shared-graphics load ownership+0x9c. The +0x96 value also enters a completion predicate; the existing mixed usage remains unclassified beyond its observed contracts. These bytes are not pointer elements, padding or an added owner.

All21 current symbol tables contain9945 symbols. In the parent span the only starts are parent634, existing member674 and next owner6d4. No c8 boundary is configured. All source/header/assembly token references to the old member name are confined to the three complete files above, including stale representations. All module-qualified configured relocation targets into `[674,6d4)` are exactly three main loads to674, at e934,ea24,10500. There is no recorded direct target into the excluded12 bytes. Original main words at all three literals equal674; original compare words at e8d8/e9f4 retain21. The contract pins the original main image and seven critical words. No BSS initial-value claim is made.

## Exact historical obligation and precedent

The contract retains the exact final future-lead paragraph from `docs/research/names/evidence-2026-11-24-efx-item-info.md:307`, its whole-file SHA, and frozen Game04 proof SHA `f93436229d140e381c983140c37b10f29273ad6926e008cce1c8d8c338c5a010`. Its original blocker was naming all96 bytes as a homogeneous pointer array. This proposal instead states the full84-byte member extent and explicitly accounts for the12 remaining parent bytes. The prior20-pointer wording correction remains historical: actual producer and teardown each use21. There is no prior canonical decision for this symbol and no formal canonical-drop exception is being asserted.

The accepted `gItemInfoDetailTextHandles` row2345 provides a relevant but not identical precedent: it names a complete40-byte interior view with retained four-byte interior aliases; its next raw symbol is only4 bytes away. The candidate is the reverse mismatch: its complete view is84 bytes but the next raw start is96 bytes away. In both cases the automatic symbol slice is not the researched member extent. The precedent alone does not establish or encode candidate bounds; the current producer/release/consumer and explicit tail exclusion do.

A current exclusion screen found no exact old/new decision row in9,225 research TSV path observations/417 unique contents, and no match in the entire canonical ledger or registry. The proposed identifier is absent from all configured symbols and all C/header/assembly words. The frozen contract contains every observed TSV path/hash so later self-copy observations can be distinguished from prior decisions.

## What current consumers and tools see

Current C consumers see the same unsized externs and base address, with all expressions/ABI/unchecked behavior intact. All three recorded literal targets remain exactly674. `rename.py` changes the identifier only; it neither expresses84 bytes nor creates a separate storage allocation.

The metadata remains `kind:bss` without a fixed size. The nearest next start still gives an automatic96-byte interval; pinned dsd can consequently export a96-byte ELF symbol size. `match.py:96` loads an unbounded BSS symbol with `Sym.size == 0`. `asmsrc.symbol_expr` at119 treats BSS predecessors as unbounded: an artificial/future target in `[c8,d4)` could be rendered as the new pointer-view name+0x54..0x5f, outside the researched view. There is no such configured target today. This proposal must never be described as fixing that tool behavior or making every consumer infer21 elements. A review policy requiring encoded symbol size to equal semantic view size would therefore require the separate bound/split work below before accepting this alias.

## Separate true-short-object forward path

The strongest simplest route for this candidate is the existing, fully proved member-view rename with the limits above. No new same-address alias or changed parent is needed. It does not automatically license unrelated short objects without a proved complete parent.

The EFX archive cache at02128a3c still has a0x124 automatic interval while four0x48 records occupy0x120, leaving02128b5c..5f unclassified. The pointers at02128f34/f3c/f44 each still have8-byte automatic intervals with only the first4 understood. They remain held. A type/name ending in View/Buffer would not resolve their missing whole-owner proof.

For such true short objects, a separately reviewed checked distinct-address split is the smallest alternative to generalized explicit-bound support: validate the existing main symbol, exact proved end, all-kind neighbors/interiors, containing physical BSS/file segment, and all relocation/source references; add an anonymous boundary at the proved end, leaving the tail anonymous and every original address/reservation unchanged. Examples are b5c for the cache, and f38/f40/f48 for those pointer words. A c8 split could likewise encode this view's end if required. No current rename command performs that operation, so an integrator-owned checked writer/fixture and independent metadata/relocation/object proof are required; no manual config adoption is proposed here. Only after an isolated unchanged-storage/relocation fixture and the original-ROM gate should real boundaries be adopted.

The larger existing `bounded_data_support_01` plan offers fixed BSS `size=0x54` (and a separately justified complete-parent bound) instead, but current helpers have not implemented its known-size, containing-range/physical-cut, cross-module ambiguity and symbols-token-preserving rewrite contracts. All required independent addenda/tests remain applicable. A new duplicate name at the same address is unnecessary and unsafe as a shortcut: pinned dsd has ambiguity/refusal/first-symbol paths, while project lookup has no deterministic same-address alias contract.

## Validation limits

This is a frozen evidence-backed proposal, not independent approval or an applied name. It used current complete bodies after Root briefs, metadata, original literal words and prior full owner proof. No new hypothetical AST/compiler pass was needed for this read-only evidence task; actual rename/native/full-tree/original-ROM integration remains Root's work if independently approved. The separate bounds-tool issue remains open.

## Independent decision and additive cursor-width precision

# Item Info stat-tilemap member view: independent GO

Approve exactly `data_02132674 -> gItemInfoStatTilemapPointers` from the frozen one-row TSV. This names an existing interior member base within the already proved 160-byte `gItemInfoState`; it does not name a separate allocation or describe the automatic 96-byte interval as an array.

The complete loader stores 21 allocation results, each a 0x68-byte tilemap strip assembled from 13 eight-byte rows. Teardown iterates the same 21 pointer slots, frees nonzero buffers and clears those slots. Upload flushes and uploads a selected strip using its unchanged unchecked index. Therefore the complete pointer view is `[0x02132674,0x021326c8)`, 84 bytes. Current sources are byte-exact with the frozen baseline and proposed capture. All 21 current symbol tables equal that baseline plus the six unrelated, independently approved UI6 function aliases; all 9,945 configured symbol records retain their bounds. The three main relocations at 0x0210e934, 0x0210ea24 and 0x02110500 target exactly 0x02132674. Independent extraction from the original SHA-1-matching ROM confirms all three literals, the indexed access words and both original comparisons against 21.

The following 12 parent bytes `[0x021326c8,0x021326d4)` are excluded. Two u16 cached text values occupy parent+0x94/+0x96; the latter also feeds the original mixed completion predicate. The complete current sprite consumer proves an **s8** OAM cursor at parent+0x98, with the next three bytes unclassified. A u32 shared-graphics ownership flag occupies +0x9c. The frozen author contract's four-byte cursor range must be read as an exclusion range, not as proof of a four-byte cursor. This additive precision changes neither the proposed name nor its fifth-column reason.

The exact preserved Game04 future-lead paragraph already permits a complete 21-entry member view if those 12 remaining owner bytes are accounted for. Its prior full proof independently records the same 84-byte view and 160-byte parent. The accepted 40-byte detail-text-handle member view is corroborating precedent, not a substitute for current ownership proof. The old lead is closed only for this existing bounded member-view name. There is no canonical drop resolution or previous canonical decision for this symbol.

The existing `kind:bss` row has no encoded size. Its nearest configured successor remains 0x021326d4, so diagnostics/ELF metadata can still report 96 bytes. Unsized C extern declarations and all other aliases stay unchanged; the rename does not enforce 21 elements or repair `asmsrc` predecessor-plus-offset behavior. There are currently no configured relocation targets in the excluded tail. This GO grants no general permission to name an incompletely understood standalone interval, add a boundary, change a type or infer new allocation ownership.

Independent Apple Python 3.9.6 check exited 0, verifying the seven-file frozen inventory, baseline archives, all three current/captured sources, the exact UI6 metadata/registry/canonical overlay, all symbol tables, all relocation tables, original ROM words and historical lead/parent/precedent bytes. No compiler, native check, build, Git or production mutation was performed. Root retains responsibility for actual rename application and integration checks.

## Accepted name

```tsv
data	data_02132674	gItemInfoStatTilemapPointers	fix	Exact existing member view within gItemInfoState:21 tilemap-buffer pointers occupy[02132674,021326c8);following12 parent bytes are excluded. Producer/release loops use21 entries;upload consumes a selected pointer with its original unchecked index. Preserve unsized declarations,all aliases and automatic96-byte metadata interval;no separate allocation or bound-check claim.
```
