# SDK scoped naming pass03

Read-only proposals against exact baseline9ddf5747 after SDK09 names were applied. Coordinator confirms gate12 passed original SHA-1 and main/naming remain exactly9ddf5747 with no integration delta.30 registered C owners reviewed/changed,0noops;196 declaration bindings renamed across700 identifier-token edits. Only build/research artifacts/proposed copies written. No production edits,git operations,compiler code generation or builds.

## Primary sources,evidence discipline and exclusions

Exoskeleton SCAN: SDK09 established SDK identity,primary layouts and release behavior,but draft field names such as group/next may still misstate roles. Assumptions to verify:common-heap option bits are group ID;private frame allocators take common heap handle;sound archive load result temporaries represent one type;wave table holds offsets throughout. VERIFY refuted all four. Low8common attribute bits are options,private allocators take frame-specific header,sequence r is mixed status/address,and first wave table becomes resident-address storage. Accepted names follow actual model/body/caller;ambiguous cases are retained or neutral. No primary C implementation/types are imported.

Read local primary implementation/header snapshots under sdk_extra_09_reference.16 relevant files were rehashed against manifest.json;exact URLs/hashes are preserved in sdk_locals_03_primary_refs.json. This freezes primary evidence rather than relying on current external branch contents. Principal sources:

- [Foundation list model](https://github.com/ntrtwl/NitroSystem/blob/main/include/nnsys/fnd/list.h) and [implementation](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/list.c).
- [Common heap model](https://github.com/ntrtwl/NitroSystem/blob/main/include/nnsys/fnd/heapcommon.h),[private option/release helpers](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/heapcommoni.h),and heapcommon.c snapshot.
- [Expansion model](https://github.com/ntrtwl/NitroSystem/blob/main/include/nnsys/fnd/expheap.h) and [implementation](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/expheap.c).
- [Frame model](https://github.com/ntrtwl/NitroSystem/blob/main/include/nnsys/fnd/frameheap.h) and [implementation](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/fnd/src/frameheap.c).
- [Sound heap implementation](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/heap.c),[archive metadata](https://github.com/ntrtwl/NitroSystem/blob/main/include/nnsys/snd/sndarc.h),[load/disposal implementation](https://github.com/ntrtwl/NitroSystem/blob/main/libraries/snd/src/sndarc_loader.c),and saved NitroSDK bank.h wave model.

All selected matched bodies and direct allocator/loader/disposal consumers were read. Registered delinks audit confirms one active .c per owner,no .s-selected stale draft.11 prior scoped maps normalized through registry have zero owner overlaps. SDK10 investigator supplied34 reserved digest/FND/stream/wave/player addresses;none overlap. Script08 investigator confirms its render,battle-native,icon-loader and projection owners are outside SDK set. Live candidate files were checked too. Those investigators add globals only;no scoped source edits are assumed.

## Foundation list and common heap

NNSFndList is12bytes:head/tail pointers,countu16,embedded-link offsetu16. NNSFndLink is prev/next. Existing fields/obj names already clear are retained. list/link/target/previousObject/linkOffset follow primary prepend/insert contracts,including null target append and head target prepend. No list layout or empty-case behavior altered.

Common heap header is36bytes:signature0,link4,childList12,heapStart24,heapEnd28,attribute32. FindDeepestContainingHeap reads half-open usable interval heapStart<=addr<heapEnd,recurses childList and returns deepest match. heapStart here is NOT blindly renamed whole-block base,which is a distinct SDK macro behavior.

NNSi_FndInitHeapHead names signature,heapStart/heapEnd,childList and attribute. The low8bitfield formerly group becomes options because SetOptForHeap writes precisely attribute low8 and private allocators read option0clear. This is distinct from expansion-header groupID at a different location. Unclassified rest24bits remain unchanged. Static setopt helper n/opt remain separate bindings while its Node.attribute member follows the correct declaration. All root globals retain current names.

Primary NNS_FINALROM removes debug fills/assert paths,explaining missing operations in matched ROM bodies. This patch neither inserts those primary statements nor changes release options. Named primary fields do not imply replacing the observed revision with a modern SDK layout.

## Expansion heaps

Primary common36+expansion20+block16+minimumdata4 explains creator minimum0x4c. Block model is signatureu16,attributeu16,blockSizeu32,prev/next. Create aligns start/end4 and forwards options;Alloc rounds size4,normalizes0to1,chooses head/tail by signed alignment. All types and original private function calls remain unchanged for SDK10's later namespace pass.

Free names memBlock,blockHeader=payload-16,region;used list is at common+0x2c,free list at+0x24. Original draft u32return remains despite primary void API;no meaningful success/result name inferred. Largest allocation scans aligned payload capacities with minimum padding tie-break. maxSize,minPadding,freeBlock,alignmentMask,blockStart/alignedStart/blockEnd and availableSize describe exact arithmetic;it is not total free bytes.

## Frame header versus common header

Frame-specific12-byte header follows common36:headAllocator,tailAllocator,pState. Private AllocateHead/Tail receive frameHeapHead pointer,so h[-1] reads common attribute. Public APIs and FreeTail receive common heap/heapHead. No accidental handle unification or pointer-type repair is introduced.

Head allocation rounds current head upward;newHead includes requested bytes. consumedBytes includes alignment padding and is the full span conditionally zeroed. Tail rounds oldTail-size downward;newTail is returned block/cursor and consumedBytes covers complete tail span. Option0clear and original crossing tests remain exact.

Saved state is16bytes:{tagName,headAllocator,tailAllocator,pPrevState}. FreeTail's draft next becomes previousState,matching primary state-chain semantics. h[11]is top state,h[7]heapEnd,h[10]frame tail. It resets every saved tail then current tail. Public FreeToFrmHeap's mode bits1/2 are processed independently;no else/enum or debug fills inserted. CreateFrmHeapEx preserves exact48byte common+frame minimum and original option placeholder width.

## Sound heap and hidden ABI

Primary sound wrapper16bytes has frame handle and12-byte sectionList. Section20bytes contains blockList12 andlink8. Block header32bytes containslink8,size,callback,data1,data2,padding8;payload follows at32 with32alignment. Original draft S has u8sectionList[1],C exposes only prefix before padding,and callback may be u32rather than pointer. These truncated representations remain EXACTLY unchanged. No sizeof normalization,extra fields or modern typedef replacement.

Create reserves wrapper16 then creates frame heap. Clear walks sections and blocks backward,invokes callback(payload,sizeBytes,data1,data2),removes section metadata,frees both frame directions,synchronizes only if a callback ran,and creates fresh section. calledCallback does not falsely claim an individual block CPU-free. Alloc stores requested size rather than rounded size and appends to latest section. Generic callback data1/data2 remain generic;archive-specific meaning is assigned only in specific disposal callbacks.

CreateSection local section is allocation result. Actual ROM preserves it inr0 for the written-no-argument InitSection call;SDK09 ABI disassembly and primary NewSection->InitHeapSection prove that forwarding. This patch retains the original call/prototype omission and every argument/return type. No hidden ABI is repaired during scoped naming.

## Archive metadata,load flags and file ownership

NNSSndArcSeqInfo prefix is fileIdu32 then NNSSndSeqParam.bankNou16;seqdata.h confirms bankNo is first parameter field. BankInfo hasfileId plusfourwaveArcNo. WaveArcInfo packs24bitfileId/8bitflags,exactly matching current Wbitfields. These specific model names do not conflate file IDs with sequence,bank or wave-archive numbers. Original truncated Xprefix and mutable/word pointer placeholders remain unchanged.

Loader parameters are number,loadFlag,soundheap,setAddress,output. Numeric enum/error returns and all flags remain literal-identical. Sequence localr first holds bank load status then file address,so it deliberately stays r. Bank's bankData,waveArcInfo,waveArcData,waveSlot and loadWaveFlag follow primary bank/4slot assignments and single-wave call. loadWaveFlag retains actual maskvalue4 rather than pretending normalized bool. Existing rc remains meaningful. SDK10 single-wave helper remains outside scope.

Generic LoadFile allocates fileSize+32reserved bytes through soundheap,requires complete read of fileSize and stores that byte range in cache. Private sequence/bank/wave-file helpers first reuse existing FATresident address,otherwise allocate with distinct matching disposal callbacks. setAddress controls ownerArchive callback data and optional FAT installation. buffer names do not claim cache reuse became newly allocated/current-heap ownership. No failure cleanup or return flow is changed.

Wave archive primary bank.h places waveCount at0x38 and waveOffset at0x3c,header60bytes. Table loader allocates header+two4*counttables+32reservedbytes,duplicates file offsets into second table and clears first table for resident pointers. Fieldbody therefore becomes neutral waveTable rather than asserting offsets forever. Original B.body[1]placeholder remains[1].

Scratch read uses data_02124d70+4,aliased as data_02124d74 header;only its observed+0x38 field becomes waveCount. No global rename,size claim,current-archive-pointer ownership or trailing-region unification is introduced. OffsetTableBytes/tableBytes/bytesRead/ownerArchive follow exact allocation/read/copy math.

## Disposal consistency

Specific loader installs prove archive disposal callback args mem,sizeBytes,ownerArchive,fileId. Generic heap callbacks still use data1/data2. ClearDisposedFileAddress returns immediately for ownerArchive0;otherwise disables IRQs,selects owner archive,clears FATonly if resident address still equals disposedmem,then restores previousArchive and irqState. This preserves a newer replacement FATentry.

Sequence callback invalidates half-open[mem,mem+size);bank/wave callbacks additionally destroy corresponding cross-links. These callbacks do not imply individually freeing payload through Mem_Free;frame/sound heap owns storage release. Exact zero/null guards,restoration order and four-word ABI stay unchanged.

## Binding,layout and exact patch proof

Generator uses ARMClang armv5te-none-eabi syntax-only AST. Exact ParmVarDecl/VarDecl/FieldDecl IDs select declarations and only their DeclRefExpr/MemberExpr references. Complete before/after reference multisets include unchanged targets;transformed declaration positions,kinds,types/source order match. New names are checked at adjusted declaration offsets. Main heapHead versus helper n,member options versus parameter options,private generic data words,and repeated per-file S/C/W models remain independent bindings. Anonymous scratch-record field uses its uniquely containing global VarDecl/RecordDecl,not same-text replacement.

Independent lexical scan permits only complete selected identifier-token changes. Types,pointer/word placeholders,member order,padding,bitfield widths,bounds,casts,pragmas,operators,literals,whitespace and control flow remain identical. No selected macro spellings and no local macro definitions in these30 owners. Reversing700 edits restores each source byte;196 counts distinct declaration bindings,not token occurrences.

NNSi_FndInitHeapHead.c originally lacks final newline. Proposed file retains that exact EOF. Standard unified patch records explicit No newline at end of file marker;independent parser handles it and reconstructs exact bytes rather than silently adding whitespace.

Verifier independently parses/reconstructs30 changed proposals from immutable bases,checks30 exact base/proposed SHA-256 pairs and patch --dry-run without offsets/rejects.16 primary reference snapshots also pass provenance hashes. No source file is written by generation or verification.0noops in this selection.

## Reviewed owners

| Owner | Bindings | Identifier edits |
|---|---:|---:|
| `NNS_FndPrependListObject` | 2 | 13 |
| `NNS_FndInsertListObject` | 5 | 26 |
| `FndHeap_FindDeepestContainingHeap` | 6 | 23 |
| `NNSi_FndInitHeapHead` | 11 | 30 |
| `NNS_FndCreateExpHeapEx` | 4 | 15 |
| `NNS_FndAllocFromExpHeapEx` | 3 | 14 |
| `NNS_FndFreeToExpHeap` | 4 | 11 |
| `NNS_FndGetAllocatableSizeForExpHeapEx` | 16 | 54 |
| `FrmHeap_AllocateHead` | 8 | 26 |
| `FrmHeap_AllocateTail` | 7 | 23 |
| `FrmHeap_FreeTail` | 6 | 16 |
| `NNS_FndAllocFromFrmHeapEx` | 3 | 14 |
| `NNS_FndFreeToFrmHeap` | 2 | 6 |
| `NNS_FndCreateFrmHeapEx` | 4 | 15 |
| `NNS_SndHeapCreate` | 6 | 26 |
| `NNS_SndHeapClear` | 10 | 43 |
| `NNS_SndHeapAlloc` | 13 | 35 |
| `NnsSoundHeap_CreateSection` | 4 | 10 |
| `NNSi_SndArcLoadSeq` | 8 | 24 |
| `NNSi_SndArcLoadBank` | 15 | 64 |
| `NNSi_SndArcLoadWaveArc` | 9 | 31 |
| `NNSi_SndArcLoadFile` | 7 | 24 |
| `NnsSndArc_LoadSequenceFile` | 5 | 20 |
| `NnsSndArc_LoadBankFile` | 5 | 20 |
| `NnsSndArc_LoadWaveArchiveFile` | 5 | 20 |
| `NnsSndArc_LoadWaveArchiveTable` | 11 | 51 |
| `NnsSndArc_ClearDisposedFileAddress` | 5 | 14 |
| `NnsSndArc_DisposeSequenceFile` | 4 | 10 |
| `NnsSndArc_DisposeBankFile` | 4 | 11 |
| `NnsSndArc_DisposeWaveArchiveFile` | 4 | 11 |

Per-binding primary/model evidence is in map;proposed copies,manifest,primary_refs,generator and independent verifier accompany required patch/base_hashes/evidence/token_audit.

## Completion check

All accepted ownership,layout-revision,unit and snapshot assumptions verified. Ambiguous sequence result/address and wave-table dualrole remain explicit. No prior/SDK10/Script08 owner overlaps;30unique registered C owners,30immutable hash pairs/reconstructions/dry-runs,196bindings and700identifier edits checked. Hidden ABI,release differences and original EOF preserved. Exact9ddf5747 gate12 compatibility reported by coordinator.

Patch SHA-256: `7121466701db54b02020531c9da6b793346590f4c2f2d0033f9a31c1fbbd8e75`.
