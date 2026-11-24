# Heap scoped naming pass02

Read-only identifier proposals against coordinator baseline f2c1f9bd, after game_extra03 global names were applied.30 owners reviewed,28 changed and2 explicit noops;149 declaration bindings renamed across499 identifier-token edits. Exact owner hashes are authoritative. Only build research artifacts/proposed copies were written. No production edits,git operations,compiler code generation or builds.

Coordinator verified and fast-forwarded the naming tree to c7084a11. Its only change is unregistered backup src/main/SpriteAnim_ReleaseLayer.c.key:two declarations and two calls change func_0203d9dc/0203da18 to SpriteAnim_FreeTextureRange/FreePaletteRange. No .c,.s,.h or config changed. That verified delta is outside these30 .c owners; frozen f2c1f9bd hashes remain valid and were checked again at c7084a11. Proposals/evidence were not regenerated for the unrelated backup delta.

## Exoskeleton scan and verification

Known from game_extra03 evidence: fiveword graphics/resource heap descriptors,20-byte region nodes,17-pool descriptor,resource backing arena and12-byte render scratch. Assumed generic draft typedefs carried the same field meanings across every local view. VERIFY refuted that assumption in several constructors: same E field binding is used for base,size and ID under different interior aliases,or for descriptor versus region record. These ambiguous fields were excluded; only directly established owners/bindings renamed. Actual constructors,head/tail allocation,free/coalescing,entry allocation/free and all selected wrappers were reread. Source hashes were captured and rechecked. No unresolved role is accepted.

Read docs/research naming evidence plus current Heap_ResetDescriptor,Heap_ResetFreeRegions,Heap_SumRegionSizes,Heap_FindFreeRegion,Heap_FindRegionByAddress,Heap_AllocHead,Heap_AllocTail,Heap_FreeAddress,Pool_AllocEntry/FreeEntry,Pool_AllocEntryThunk,DList_FreeAllToPool,0208632c and graphics/resource constructors. Current first locals_heap_map.tsv43 bindings are untouched. No sound_locals01/02-owned files or script_extra04 event/map/view/message/name-entry functions selected.

## Region allocator and bookkeeping pools

Whole heap descriptor is0x14bytes:{baseAddress,sizeBytes,freeRegions,allocatedRegions,heapId}. Actual region bookkeeping is0x14bytes:{previous link,next link,startAddress,sizeBytes,pool-used-bit}. Some existing draft typedefs expose only first16bytes; those exact truncated views remain truncated. No shared header,type,field order,integer/pointer representation,padding or bitfield is rewritten.

Heap_ResetDescriptor zeros base/size and returns both list chains to pool. ResetFreeRegions copies existing descriptor base/size into one newly allocated freeRegion. SumRegionSizes adds region+0xc byte counts; it is not largest block. FindFreeRegion returns first sufficiently large free node. FindRegionByAddress compares exact start address.

Head/tail allocation roles are verified together: allocatedRegion gets sizeBytes and startAddress from freeRegion,then enters allocatedRegions. Head advances free start;tail reserves free-end minus size. Exhausted free metadata is returned to entryPool. FreeAddress's localroles reverse the allocator variables: oldf is allocatedRegion and oldn is newly created freeRegion. Free/coalescing helper0208632c merges adjacent start+size ranges before old allocation metadata is returned. entryPool and poolIndex names follow Pool_AllocEntryThunk's actual arguments; no category interpretation is assigned to numeric indices.

Pool whole descriptor0x88bytes contains17buffer pointers then17counts at+0x44. Each entry is0x14bytes; Ent.used already meaningful and retained. Pool_AllocEntry marks exactly that bit,Pool_FreeEntry searches exact supplied pointer among every buffer/count and clears it. entryBuffers and entryCounts are file-owned field names,not new global ownership boundaries. Conventional i/j remain unchanged.

## Resource arena,descriptors and interior aliases

Resource arena at02132ea0 is8bytes:backing base and remainingBytes. AllocArenaTail rejects requests above remaining,decrements remainder and returns base+new remainder. Default constructor allocates0x29ee0 plus600 arena-owned metadata nodes;compact0x10a00 plus128. InitEntryPool clears all17indices except3,and allocates pool4 from arena with32-byte alignment. Array view index0x15 is count4 because count array begins17words later; indexed code remains unchanged. ClearEntryPool only clears pointer4/count4 and is an explicit scoped no-op. Backing arena is freed later by Shutdown. Unknown startup flag0211e8d0 remains anonymous.

Resource heap descriptor base02132f3c,size interior alias02132f40,free-list alias02132f44,ID alias02132f4c all have20-byte stride. Default constructor's E models both descriptors and region nodes: E.f8 means descriptor free-list under gResourceHeaps but region start under local e; E.fc means allocated-list versus region size. Moreover E.f0 is base under gResourceHeaps but size under shifted gResourceHeapSizes. Therefore ALL E fields in DefaultLayout are retained,while local e becomes freeRegion. Its separate P only models arena,so P.f0/P.f4 become baseAddress/remainingBytes.

CompactLayout's P models both arena and first heap. P.f0 is base address in both and is renamed; P.f4 means remaining arena bytes versus total heap size and is deliberately retained. Compact E is used only for region metadata,so E.f8/fc become startAddress/sizeBytes there. Shutdown E pointer is a heap descriptor,so used fields f8/fc become freeRegions/allocatedRegions; ambiguous f0 base-versus-size alias remains f0. No type splitting or access rewrite is introduced to make fields easier to name.

ResourceHeap_ResetById computes descriptorOffset=heapId*20 and writes separate heap-ID alias. Alloc/AllocTail round sizeBytes to4,choose entry pool3 for heap4 or4 otherwise,and translate -1 failure0. Free passes exact address through same selected pool. Existing already meaningful global names and literal selectors are retained.

## Render scratch whole record

Anonymous extern record gRenderScratchBufferState is exactly12bytes:{backingBase,currentBuffer,capacityBytes}. Init zeroes12,sets capacity0x2000,allocates buffer and assigns both pointers. Getter checks requiredBytes against capacity and returns currentBuffer without advancing it. Shutdown frees backingBase then clears12. Geometry consumers020351ec/02035388/02035660 partition returned slices; no bump allocator,cursor advancement or extra state is inferred.

Anonymous-global field selection uses exact RecordDecl ID whose lexical source range is contained by one global VarDecl,and assigns an internal selector global:gRenderScratchBufferState or global:gResourceHeapArena. The C record remains anonymous and its external variable/type text is unchanged except selected member identifiers. Unique containing declaration and full member-reference identity are checked,preventing same-namef0/f4 fields in unrelated anonymous records from being conflated.

## Graphics heaps,macros and lexical scopes

GraphicsHeap_InitEntryPools constructor confirms17pointers/17counts and allocates0x14-byte records. Its G.p/G.sz become entryBuffers/entryCounts. Two source spelling tokens inside ALLOC_ALL reference G.p,expanded at three callsites. The generator records all six expanded MemberExpr targets,verifies they refer to the same G.p FieldDecl,and edits each of the two macro-definition spelling tokens once. All labels,token pasting,macro parameterL,conventionali and already clear mode remain unchanged. Lexical and full expanded-AST comparison both pass. No macro expansion text is patched directly.

GraphicsHeap_Init E.a is base under gHeaps,size under gGraphicsHeapSizes,ID under gGraphicsHeapIds,and size through explicit shifted casts of subBG descriptor base. E fields ALL remain anonymous to preserve truthful bindings. Auxiliary N only models whole auxiliary descriptors,so a/b become baseAddress/sizeBytes. R only models actual free-region metadata,so f8/fc become startAddress/sizeBytes. Each local freeRegion receives Pool_AllocEntryThunk result.

Three sibling lexical blocks each declare separate a and z arrays:heapSizes and baseOffsets describe actual assignments to subBG descriptor size/base. Two blocks declare separate n for the reserved32-byte blank tile and queued zero transfer:blankTileOffset. These are eight distinct declaration bindings,not three textual substitutions. Pre/post AST identity proves each block-local reference stays with its own declaration despite shared new spellings across sibling scopes. i/mode and array fieldv remain unchanged. No numeric mode is given an inferred scene/category name.

GraphicsHeap_Shutdown's E models only whole graphics/subBG descriptors in that file,so its fields can be named baseAddress,sizeBytes,freeRegions,allocatedRegions,heapId without shifted alias ambiguity. Its N models auxiliary descriptor list fields+8/+c,which become freeRegions/allocatedRegions; this is distinct from R region fields at the same offsets in constructor. Both owners are identified by declaration ID and model,never by offset alone. GraphicsHeap_FreeEntryPools has no worthwhile anonymous scoped binding beyond conventionali and is the second no-op.

## SubBG character heap units

SubBgChar_AllocTiles/FreeTiles/GetAddress each use whole four-element subBG descriptor array without shifted aliases in their own files. Fields are baseOffset,sizeBytes,freeRegions,allocatedRegions,heapId. AllocTiles converts tileCount<<5 into bytes,returns(byteOffset-baseOffset)/32. FreeTiles converts tileIndex back to baseOffset+(index<<5). GetAddress adds exact G2S_GetBG0..3CharPtr to heap baseOffset+byteOffset and returns CPU address. Names do not impose texture,screen,scene or flag meanings. No unit conversion or arithmetic is changed.

## Binding and mechanical proof

Clang armv5te-none-eabi syntax-only ASTs select exact ParmVarDecl/VarDecl/FieldDecl IDs by owning function/record/global anonymous record. Every edited declaration and DeclRefExpr/MemberExpr is associated with its target ID; all unchanged references also participate in pre/post graph comparison. Proposed declaration names are checked at transformed source positions. Reference graphs,declaration kinds/types/source order match. This covers member namespaces,local shadowing,sibling scopes,global anonymous records and macro spelling/expansion references.

A separate full lexical comparison permits differences only in complete selected identifier tokens. Every other token including whitespace,comments,literals,casts,operators,pragmas and preprocessor token-pasting is identical. Reversing499 edits restores each original byte. Types,padding,bitfields,array extents,logic,control flow and declaration order remain unchanged.149 counts distinct declaration bindings,not expanded AST occurrences or token edits.

Independent verifier parses unified patch hunks,reconstructs28 changed proposals from immutable bases,checks all30 base/proposed SHA-256 pairs and confirms the2 noops have identical hashes. patch --dry-run passes with no offsets/rejects. Graphics macro assertions check one ALLOC_ALL definition,two selected spelling-token edits and six expanded member references; other29files have no macro definitions/selected macro edits.

## Reviewed owners

| Owner | Bindings | Identifier edits | Status |
|---|---:|---:|---|
| `Heap_ResetDescriptor` | 1 | 5 | changed |
| `Heap_ResetFreeRegions` | 5 | 17 | changed |
| `Heap_SumRegionSizes` | 2 | 7 | changed |
| `Heap_FindFreeRegion` | 8 | 17 | changed |
| `Heap_FindRegionByAddress` | 4 | 11 | changed |
| `Heap_AllocHead` | 12 | 50 | changed |
| `Heap_AllocTail` | 12 | 47 | changed |
| `Heap_FreeAddress` | 12 | 37 | changed |
| `Pool_AllocEntry` | 5 | 14 | changed |
| `Pool_FreeEntry` | 5 | 16 | changed |
| `ResourceHeap_AllocArenaTail` | 2 | 7 | changed |
| `ResourceHeap_InitEntryPool` | 1 | 3 | changed |
| `ResourceHeap_ClearEntryPool` | 0 | 0 | reviewed_noop |
| `ResourceHeap_InitDefaultLayout` | 5 | 19 | changed |
| `ResourceHeap_InitCompactLayout` | 4 | 13 | changed |
| `ResourceHeap_Shutdown` | 5 | 12 | changed |
| `ResourceHeap_ResetById` | 2 | 6 | changed |
| `ResourceHeap_Alloc` | 3 | 17 | changed |
| `ResourceHeap_AllocTail` | 3 | 17 | changed |
| `ResourceHeap_Free` | 2 | 7 | changed |
| `RenderScratch_Init` | 4 | 10 | changed |
| `RenderScratch_Shutdown` | 3 | 5 | changed |
| `RenderScratch_GetBuffer` | 4 | 7 | changed |
| `GraphicsHeap_InitEntryPools` | 2 | 12 | changed |
| `GraphicsHeap_FreeEntryPools` | 0 | 0 | reviewed_noop |
| `GraphicsHeap_Init` | 13 | 78 | changed |
| `GraphicsHeap_Shutdown` | 7 | 15 | changed |
| `SubBgChar_AllocTiles` | 8 | 13 | changed |
| `SubBgChar_FreeTiles` | 7 | 11 | changed |
| `SubBgChar_GetAddress` | 8 | 26 | changed |

The map contains149 per-binding records with model evidence. Proposed copies,manifest,generator and independent verifier are alongside requested artifacts.

## Completion check

All ownership/units/snapshot assumptions resolved. Ambiguous descriptor and shifted-alias fields were explicitly retained. No unsupported category/flag labels,no existing meaningful heap43 bindings redone,and no sound/script owner overlap.30 immutable owner hashes,28 patch reconstructions/dry-runs,149 binding identities and499 identifier edits verified.2 noops included.

Patch SHA-256: `96631245c5bba23076e6e2b4ed89916b31528d4fdd869fa3b827c1c3d2865a36`.
