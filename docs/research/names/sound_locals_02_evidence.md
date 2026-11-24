# Sound scoped naming pass02

Read-only scoped identifier proposals against the current naming tree; coordinator-provided baseline ee613002. Exact per-file base SHA-256 values, rather than an assumed branch label, are authoritative. Apply sound_locals_02.patch before sound_extra_02_out.tsv global/function renames. No production edits, git operations, source creation outside build/, compiler code generation or builds.

28 functions reviewed:27 changed and1 no-op.153 declaration bindings renamed;589 individual identifier-token occurrences changed. Each count is explicit in manifest and audit, separate from the token count.

## Evidence discipline and scope

Exoskeleton SCAN: sound_extra02 established game file-load queue, integer-range pools,heap6 policy and battle resource callback registrations. Assumed current sources still represent those models and task creation arguments retain their roles. VERIFY: reread all28 target files, actual Task_Create implementation, ScriptVm_CalcContextSize, queue task/callback chains, caller context initialization and SpriteAnim pool/layer consumers. Current hashes captured before proposals and checked again after generation and verification. Task_Create third parameter controls allocated task stack size;fourth sets the task identifier used for sorted scheduling,so queue priority names follow actual model. No unverified layout or callback assumption accepted.

Excluded all reserved game_extra03 ranges:020860xx,020a0c84,02113fd4..021146xx,0208efxx,0201ed..0201f5,020a3b..020a3d,020882..020883 and0204bd..0204be. Largest-allocation helper0201f1bc and sound task wrapper0201f1d8 are deliberately absent. Checked every existing scoped-map file for target-function overlap; none. SDK05 functions are outside selected game-code set.

## Actual models and preserved representations

File-load task view: object+8 stores request pointer,object+0xc is yield callback. FileEntry integer handle is kept separate from the running task object. File_OpenForRead candidate02049018 opens a path after free-slot wait and writes sizeOut.02049090 allocates/read-waits/closes and returns buffer through caller allocator. Allu32-pointer representations and extern declarations retain their original types.

Queue header12bytes has head+0,requests+4,requestCountu16+8,completedu16+a. Caller0206f4f4 owns anonymous stack storage12+0x140bytes:8request records of0x28bytes. Request fields path+0x10,data+0x14,fileSize+0x18,task+0x1c,onLoaded+0x20,userData+0x24. The list prefix is retained as padding/unknown fields; no invented linkage layout is added. ReadTask02049120 stores returned data,invokes onLoaded with request and actual task,then clears request.task. Its fileSize field remains an originalu8[4],not rewritten tou32. Enqueue02049168 does not reset completed requests; path0 is the free-entry criterion. Wait020491e4 does not free caller-owned storage.

Record Q has a forward typedef and later struct definition. The AST binder follows RecordDecl.previousDecl to the typedef alias,then selects each FieldDecl by its declaration ID. It never treats all tokens namedq/f10/f14 as a shared textual binding. In02049108 same-spelled proposed members requests/requestCount and parameters requests/requestCount occupy separate C namespaces,with all member and variable references validated separately.

RangePool metadata uses0x10-byte header:start/end,count,listhead. Inline0x18-byte entry has next/prev0/4,unclassified words8/c,rangeStart+0x10,size+0x14. Create's extraEntryBytes is specifically(count-1)*0x18; original final0x28 addend includes header plus first entry. AllocFromEnd returns integer range start or-1,not CPU payload pointer. freeEntry,allocation,allocationStart,gapEnd,tailAllocation track actual descending-gap roles. Unknown N.f8/fc remain unchanged. FindFreeEntry's unusual count!=0 loop condition is untouched; conventionali remainsi. No metadata type,cast,allocation size or control flow changes.

Heap6 wrappers020426f0/02042700/02042724/02042798 retain the original complete unused S sound-player typedef and gSndPlayers extern. That copied type is not evidence these memory helpers own sound player fields,so none are renamed here. sizeBytes comes from actual backend byte count; allocation is heap6 result with heap5tail fallback.020426f0 is the explicit no-op,with no scoped declarations worth renaming. Its proposed/source hashes are identical and it has no artificial patch hunk.

PackedResource node0x8bytes has keyu16+0,entryIndexu16+2,greaterChildIndexu16+4,lesserChildIndexu16+6. Comparator node.key<search key follows oldl,so greater/lesser labels are actual traversal semantics rather than customary l/r assumptions.0xffff is missing child. Getter's H view shares firsttwo halfwords and selects16-byte entry. FieldN.p and localp are independently bound:entryIndex versus node. Unused sound-player typedef,padding and unknown16-byte record representation stay unchanged.

## Battle resource bindings

Actual queued path registrations in0206f4f4 establish exact callback resources:atprocess.sbn,NaUnitAnimTable.bin,NaSplash.bin,NaShadow.bin andNaXLShadow.bin. These literal paths were decoded from ARM9 in sound_extra02 evidence. Queue userData+0x24 is the allocated0xc950-byte battle context; narrowed callback views use battleContext for that field. This does not define a new shared global context type or alter its layout.

AtProcess callback0206f2c4 preserves programData in heap6 and allocates ScriptVm using ScriptVm_CalcContextSize's exact(globalWordCount+stackWordCapacity)*4+0x2dc byte count. Existing wrong-looking void-pointer size representation remains verbatim; vmSizeBytes names its value without repairing a signature. Request fileSize+0x18 drives MI_CpuCopy8 before transient data is freed/cleared.

Animation table callback0206f360 binds decoded animation table into cache at context start. Splash callback0206f388 receives actual textureAddress and paletteAddress outputs from02057b94,which allocates header[1]/header[3] times16 bytes;02057bc8 queues texture/palette uploads and waits completion. Runtime is created at actor-manager+0x269c. Shadow/XL callbacks allocate and upload texture via shared helpers and create distinct runtimes+0x26a4/+0x26a8. Unclassified dependency pointerw and w[2] usage are deliberately retained. No unsupported channel/pan,visual side or unknown dependency-owner labels added.

Context creation0206f4f4 allocates0xc950bytes,uses cache+0,animation manager+0x3dec,actor manager+0x9db8,queues resources,and publishes pointer at gBattleControl+0 after prerequisite/load waits. G.f0 becomes battleContext and G.f4 flags;G.f8/fc stay unclassified. Anonymous stack storage becomes loadQueueStorage but members st/buf and their exact extents stay unchanged. Control flags are named generically,without inventing meanings beyond bit tests.

## Adjacent arithmetic

Rect union0204269c caller020ee69c constructs{xmin,xmax,ymin,ymax};020ee6c8 merges those bounds. result,firstRect,secondRect are proved arguments; reused component temporariesu/t remain unchanged. Integer vector interpolation02042e4c usesweight/256 exactly; only weight becomes weightFx8. start/end vector coordinate units are not inferred. Fourfloat vector transform02042e9c receives matrix/vector,result; short aliasesv0..v3 remain because values may be spline weights rather than geometric positions.

## Mechanical proof

Generator uses Clang armv5te-none-eabi syntax-only ASTs for original and proposed text. It selects ParamVarDecl/VarDecl/FieldDecl IDs within their owning function/record and changes only declarations plus DeclRefExpr/MemberExpr nodes referencing those exact IDs. Full before/after reference graphs include unchanged bindings; normalized declaration positions,kinds,types and order are equal. Proposed declarations are checked at their adjusted offsets with the expected new names. This catches name capture,shadowing and incorrect member scope. Record redeclaration chains are resolved before selecting Q fields.

Every selected location is an original source token,with explicit assertions rejecting selected macro expansion/spelling locations. None of these28 files defines or undefines a local macro,and no selected token is macro-expanded; included types.h macros remain untouched. Separate lexical token comparison verifies all tokens including whitespace,comments,strings,numbers,operators and punctuation. Only complete selected identifier tokens may differ. Reversing exactly589 edits restores every source byte. Types,layout,padding,bitfield widths,declaration order,casts,pragmas,prototype omissions and logic remain identical.

Verifier independently parses unified patch hunks,reconstructs all27 changed proposals from immutable bases,checks exact base/proposed SHA-256 values for all28 files,and runs patch --dry-run with no offsets/rejects. It also checks the no-op's identical hash. No source file was written by generation or verification.

## Reviewed files

| Function | Bindings | Identifier edits | Status |
|---|---:|---:|---|
| `func_02048fec` | 2 | 4 | changed |
| `func_02049018` | 4 | 13 | changed |
| `func_0204905c` | 3 | 6 | changed |
| `func_02049090` | 6 | 21 | changed |
| `func_02049108` | 7 | 17 | changed |
| `func_02049120` | 8 | 25 | changed |
| `func_02049168` | 15 | 41 | changed |
| `func_020491e4` | 9 | 25 | changed |
| `func_0204926c` | 3 | 9 | changed |
| `func_020492ac` | 8 | 26 | changed |
| `func_02049300` | 12 | 97 | changed |
| `func_02049404` | 5 | 14 | changed |
| `func_0204942c` | 5 | 14 | changed |
| `func_020426f0` | 0 | 0 | reviewed_noop |
| `func_02042700` | 1 | 3 | changed |
| `func_02042724` | 2 | 6 | changed |
| `func_02042798` | 1 | 5 | changed |
| `func_02042800` | 6 | 24 | changed |
| `func_0204284c` | 4 | 7 | changed |
| `func_0206f2c4` | 8 | 29 | changed |
| `func_0206f360` | 3 | 11 | changed |
| `func_0206f388` | 8 | 29 | changed |
| `func_0206f3f4` | 8 | 29 | changed |
| `func_0206f474` | 8 | 29 | changed |
| `func_0206f4f4` | 7 | 44 | changed |
| `func_0204269c` | 3 | 15 | changed |
| `func_02042e4c` | 4 | 19 | changed |
| `func_02042e9c` | 3 | 27 | changed |

Per-binding evidence is in sound_locals_02_map.tsv. Exact proposed copies,manifest,generator and independent verifier are alongside required artifacts.

## Completion check

All model and snapshot assumptions verified; no unresolved naming guess accepted.28 immutable base/proposal hash pairs,27 patch reconstructions/dry-runs,153 declaration bindings and589 identifier edits checked. One no-op retained. All reserved-range and prior scoped-map overlap checks passed.

Patch SHA-256: `f409e19d601ca35a4ce3ee8f429a1ae05374ecbe364fb38f721fc98c6df5e5f3`.
