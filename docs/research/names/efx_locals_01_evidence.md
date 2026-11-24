# EFX scoped naming pass 01

Read-only proposal against exact coordinator baseline `c5d26769`, after Script10 names. Gate16 passed the original SHA-1; main/naming remain exactly `c5d26769` with no integration delta. Thirty active registered C owners change; **133 declaration bindings, 704 identifier-token edits, zero no-ops**. Only research artifacts and proposed copies were written. No production edits, Git mutations, compiler code generation or builds occurred; Clang syntax/AST/layout inspection was read-only.

## Evidence, identity and exclusions

Exoskeleton investigation verified actual file/parser identity, record ownership, class-specific release protocols and scope conflicts before proposing bindings. `script_extra_10_evidence.md`, `_validation.json`, `_rom_validation.json`, `_callers.json`, `_disasm.txt` and the exact `_sources` snapshots provide the discovery proof. `efx_locals_01_evidence_hashes.json` records these and the directly consulted load/release/sequence definitions. Every selected current base independently reproduces its hashed Script10 snapshot through registered global namespace substitutions only, without a scoped rewrite or guessed reconciliation.

All fifteen prior scoped maps were normalized through the current registry, with zero owner overlap. Every selected path has one complete registered C range; no assembly-selected stale draft is included. Script11 investigator confirmed its final60 rows/58 function owners remain unchanged, with no Script10 owner overlap. The supplemental check reads both the final output and full candidate list. New Script12 discovery reserves overlay003 WorldMap/overlay004 Auction helpers and adds no Script10 main owner conflict; later dependency snapshot changes can be composed from this exact map/audit.

The format identity is direct: real paths use effect/common, event, map_common, magic and titleloop EFX files, and the parser compares EFX0010/0009/0008 signatures. `efx_locals_01_rom_proof.json` independently rechecks24 original path/format strings, all nine accepted globals' pointer references, the three complete8-byte signatures, initial parser version10, three literal/BX forwarding entries and three release-dispatch branch targets. ARM9 SHA256 remains `35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330`. BSS initialized values or unknown storage extents are not invented. The semantic EFX names describe these actual resources and runtime objects, not gameplay categories.

## Asynchronous requests and shifted views

The actual request model is eight16-byte records at021298dc: used word+0,sizeBytes+4,owned buffer+8,fileEntry+0xc. Reset/Acquire/Start and parser/reset consumers establish every role. Reset preserves its null guard, clears used/fileEntry, frees buffer if present and clears buffer/size. It does not close an active file entry before clearing the word; no new close or safety branch is added.

The original +4/+8/+12 symbols021298e0/e4/e8 are **16-byte-stride interior aliases**, not contiguous arrays of size/buffer/handle words. GetLoadSize/GetLoadBuffer/PollLoadRequest name only the first field in each local shifted E view, leaving the remaining three words opaque and preserving every extern/type/stride. CancelLoadRequest uses the same E.a field through both base and +12 aliases; naming that field as used or fileEntry would mislabel one view, so **E.a/b/c/d all remain unchanged in that owner**. Only its proven requestIndex binding changes. The shared request core and aliases retain their anonymous global names and unclassified tails.

Acquire scans used words, sets the first zero to1 and returns its index, or-1 when full. Completion is a different property: Poll calls FileEntry_IsDone and on nonzero status closes/clears the handle only, leaving slot use/buffer/size for parser/reset. status is not renamed success or free. Cancel closes a present handle then invokes the original reset in the original order. No index guards or state transitions are changed.

GetResourceFileSize uses resourceKind/resourceId to build the actual path in its original256-byte path/pathSuffix buffers, then open/query/close. StartLoadRequest stores supplied sizeBytes, allocates the owned heap5 buffer, constructs supported paths, opens and queues the full read. ReadCommonResource performs the original blocking read into supplied buffer, preserving unused x. Unknown helper-supplied %s components and unsupported kind paths remain unchanged; those paths can leave path/fileEntry uninitialized, and naming introduces no repair or new enum meaning.

## Resource groups and parser

Actual group creation copies0x24c bytes, prepends the type list, selects the new current group, clears four parsed-block words at+0x23c/+0x240/+0x244/+0x248 and binds its resource subcontexts. Find uses prototype type and resourceId; null handling and missing type bounds checks remain. Release unlinks the group, binds/releases its original subcontexts, releases every matching owned instance and frees the group. The current resource pointer is not newly cleared, so no liveness guarantee is added.

The parser recognizes versions10/9/8 using the raw signature bytes, walks chunks from resourceData+0x10 to resourceEnd, dispatches/copies/relocates them and restores parser version10. chunk and chunkHeader are actual pointer roles; blockBytes is the allocated/borrowed block span or normalized output allocation size, and sourceSpanBytes is the original input span accumulated for the grouped600/610/620 path. The first group byte is proven type by group prototypes/list selection and parser consumers.

Unknown chunk-category names and flags stay unclassified. In particular f2/f3 bitfields and f23c/f240/f244/f248 storage fields remain exactly as written. **len alternates between byte count and integer-encoded end pointer; r6 alternates between saved count and pointer; r8 is length or zero fill; t is chunk code or record count. Those bindings stay unchanged.** Existing16-byte copy rounding, borrow/allocate decisions, group-length scans, zero fills, casts, pointer arithmetic and version restoration remain exact. No parser validation, chunk header struct or modern layout is imported.

## Instance ownership and context binding

Instances are actually0x22c bytes. Their type selects one of four typed lists; the complete handle at+4 is matched as two halfwords, so FindInstance's handleLow/handleHigh name the actual stored halves without classifying generation or payload bits. Create copies the whole prototype, prepends the type list, selects the instance and initializes its original contexts. Its f214 and other unknown state fields remain unchanged.

ReleaseInstance searches for exact instance pointer, unlinks it, then calls the private destructor. DestroyInstance binds instance-owned contexts and frees its allocation; it does not perform list unlink itself. ReleaseInstancesByResourceGroup walks the selected type list, compares the actual owner pointer at+0x1d0 and unlinks/destroys every match. Its B view is deliberately shared with the group argument and remains unchanged apart from the proven owner-field binding. All null guards, next-before-destroy ordering and current global pointer behavior are retained. These direct final-release leaves do not imply that a top-level handle release request always destroys immediately.

StartInstanceSequence binds the resource group and current instance/subcontexts, chooses or attaches a sequence resource using the original state1/2/7 branches, then reads selector->commandIndex->command descriptor and calls tagged command start. sequenceResourceIndex is the exact byte passed into the128-entry sequence descriptor table operations, not the outer resource-group/file ID. The descriptor's commandDescriptors field remains the original u32[1] partial view. **Its idx[0x22] field spans more than the proven selector-byte map and remains idx**; only the local pointer used for selector lookup becomes selectorMap. Unknown b1ed state, h1f2 flags and b21c/b21d options retain their original names and values. No selector bounds or missing-instance guard is added to this low-level entry.

IsHandleSequenceActive forms a prototype from the full handle and its high nibble, resolves the instance, requires its sequence context, binds owner/runtime contexts and queries the selector truncated to a byte. Missing instance/context still returns0. The query includes associated runtime nodes through the actual leaf; it is not renamed general completion or all-effect readiness.

## Handle classes, deferred release and compaction

StartHandleSequence dispatches high-nibble classes1/2/3 to the actual pool/common/map sequence starters and forwards the original full handle and selector. RequestHandleRelease similarly forwards the full handle to each class-specific release path. Original ARM02027e44 decodes into r1 while retaining incoming r0. The three raw literal/BX forwarding entries at020248f8/0202532c/020237f0 retain r0/r1 and returned r0; their instruction/literal words and actual branch targets were rechecked. Parameter types, zero/default handling, NULL forwarding and omitted written ABI arguments remain unchanged. No class gameplay enum is invented.

Class1 Pool_RequestRelease checks low-six-bit slotIndex<16 and full handle equality. The actual pool entry's handle and instance fields are proven by lookup/start/release consumers; high/middle bitfields remain unknown. Its find helper's local h/n bindings remain separate from the main handle/entry bindings. Only when TryReleaseEntry returns1 does it unlink/recycle, clear instance and apply mask0xf000003f. **A valid request can return1 without recycling or teardown completion.** Actual state2 with unfinished read can advance to state4 and return deferred. States and lock fields remain numeric; first/last/free already convey list roles and are not cosmetically expanded. The pool's partial global storage is not renamed.

Class2 Common_ReleaseHandle finds a handle, passes its instance to ReleaseInstance and compacts the32-entry table, clearing only the final key. The exact original expression `entries[i++] = entries[i]` remains unchanged except its proved field name; index i, increment order and statements are untouched. Original ARM02021a34..48 shows the intended left shift, but this proposal does not repair or normalize the C expression. Other entry words, counter/padding and null-forwarded instance behavior remain exact.

Class3 Map_RequestRelease finds an8-entry table handle and invokes the actual state-dependent TryReleaseEntry. Only a permitted result triggers the original postincrement compaction/final-key clear. A matched handle can still return1 while teardown is deferred. The original Slot payload fields, unused d and callback state logic remain unclassified. This is a request protocol, not an unconditional destroy or a wait operation.

## Sequence and command ownership

The instance block at+0x40 contains sixteen sequence pointers plus two original state words. ClearSequenceContexts releases every context's commands, frees the context and clears its slot; f40/f44 remain opaque. AttachSequenceResource looks up the requested descriptor in the actual128-entry resource table and allocates/inits a0x78-byte sequence context in the first empty one of16 slots. Missing descriptor/full slots keep their original no-allocation behavior, and no resourceIndex bounds check is added.

A0x78 sequence context begins with24 command pointers, has descriptor+0x60 and the original serial byte+0x6e. Commands occupy16 bytes, storing descriptor word+0,serial halfword+4,contextIndex signed byte+0xc and tag byte+0xd. EfxCommand_Init's actual stores and StartUntagged/Restart/tag-query consumers establish those roles. Negative context-index normalization and all partial record padding remain as written.

StartCommand names the sequence, descriptor and tag, while unknown option parameters c/d and f0e/f0f fields stay unchanged. It allocates the first empty command slot, initializes serial/context, installs tag/options and starts the command. Startup failure preserves release/free/clear and serial advancement. Signed serial wrapping and the unchecked full24-slot fallthrough remain exact, with no capacity or nonzero-ID guarantee added. Command serial is kept distinct from outer handle identity and selector/tag.

IsTagActive tests all24 command tag bytes and then calls the original associated-node tag query with the supplied tag. A null array still returns0. It is neither a program-counter test nor a blanket effect-completion predicate. Sequence_Init/Restart and context transfer were read as model evidence but not scoped here; their unknown signed interval at+0x70, flags, channel/transform data and payload categories remain untouched.

## Validation and artifacts

`efx_locals_01.patch`, `_map.tsv`, `_base_hashes.tsv`, `_manifest.json`, `_token_audit.json`, `_evidence.md` and `_proposed/src/main/*.c` are complete review inputs. `_plans.py` records semantic reasons per binding. The final count is133 declaration bindings, separately from704 token edits; the unproved large idx-field rename was excluded during semantic review.

`_generate.py` uses ARMv5TE Clang declaration IDs and actual DeclRefExpr/MemberExpr targets. Complete before/after reference graphs, declaration kinds/types/order and exact renamed target positions match after identifier-offset transformation. Unchanged references, anonymous records, block locals, helper shadowing and bitfield types are included. Same-spelled command field c and unknown option parameter c are distinct bindings; only the field becomes commands. There are no selected macro expansions or macro definitions in these owners.

`_extra_verify.py` compares actual complete ARM record layouts across all30 pairs: field offsets,bitfield offsets,nested depth,sizeof and alignment match. Exact field types/order plus unchanged bounds/packing/bitfield-width tokens independently preserve partial and shifted views. No structs/unions or extern arrays are repaired to a desired layout.

The independent lexer preserves all other bytes/tokens including whitespace,comments,strings,operators,types,pragmas,bounds and control flow. Exact identifier reversal reproduces all original base bytes. `_verify.py` independently parses/reconstructs every patch hunk, validates30 immutable base/proposed SHA256 pairs and performs patch --dry-run without offsets/rejects. `_extra_verify.py` rechecks prior scopes, Script11 reservations, registrations, source snapshot provenance, actual layouts and raw ROM proof. All pass; no build is used as a substitute for binding identity.

No no-op files are added because every selected owner has supported unnamed bindings. Other class starters, current-state copy, sequence init/restart, simple request wrappers and battle natives were read as evidence but omitted to stay within thirty owners. Gameplay categories, selectors/options/flags, parser/request/sequence tails and wider anonymous globals remain unclassified. No deferred cleanup, table mutation, hidden argument or failure path is changed.

## Owner inventory

| Owner | Declaration bindings | Identifier tokens |
| --- | ---: | ---: |
| `EfxLoadRequest_Reset` | 5 | 18 |
| `Efx_GetResourceFileSize` | 6 | 37 |
| `Efx_GetLoadSize` | 2 | 4 |
| `Efx_AcquireLoadRequest` | 1 | 3 |
| `Efx_StartLoadRequest` | 11 | 48 |
| `Efx_PollLoadRequest` | 3 | 11 |
| `Efx_GetLoadBuffer` | 2 | 4 |
| `Efx_CancelLoadRequest` | 1 | 4 |
| `Efx_ReadCommonResource` | 5 | 18 |
| `Efx_FindResourceGroup` | 3 | 15 |
| `Efx_CreateResourceGroup` | 4 | 32 |
| `Efx_ReleaseResourceGroup` | 1 | 18 |
| `Efx_ParseResource` | 9 | 126 |
| `Efx_FindInstance` | 5 | 23 |
| `Efx_CreateInstance` | 4 | 27 |
| `Efx_ReleaseInstance` | 4 | 25 |
| `Efx_DestroyInstance` | 1 | 7 |
| `Efx_ReleaseInstancesByResourceGroup` | 5 | 27 |
| `Efx_StartInstanceSequence` | 12 | 57 |
| `Efx_IsHandleSequenceActive` | 9 | 37 |
| `Efx_StartHandleSequence` | 2 | 9 |
| `Efx_RequestHandleRelease` | 1 | 5 |
| `EfxPool_RequestRelease` | 6 | 31 |
| `EfxCommon_ReleaseHandle` | 5 | 18 |
| `EfxMap_RequestRelease` | 3 | 12 |
| `Efx_ClearSequenceContexts` | 1 | 5 |
| `Efx_AttachSequenceResource` | 4 | 12 |
| `EfxSequence_StartCommand` | 7 | 43 |
| `EfxSequence_IsTagActive` | 4 | 11 |
| `EfxCommand_Init` | 7 | 17 |

Patch SHA256: `215ef375773bb27bcd4c26df655c56b4acdfde495f688b0ad14fa0a22f8eee29`.
