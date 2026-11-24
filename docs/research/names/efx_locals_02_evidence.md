# efx_locals_02 scoped naming review

Ready for independent review: 42 registered main C owners, 191 declaration bindings (62 parameters, 73 fields, 56 locals), 831 identifier-token edits, zero no-op owners. This is an identifier-only proposal. No production file, Git state, registration, configuration, or build output was changed. Clang was used only for syntax, AST and ARM record-layout inspection; no compiler matching or ROM build was run by this investigator.

The source root is `/Users/jocole/misc-repos/ffta2-decomp-naming`, resolving to `/Users/jocole/misc-repos/ffta2-decomp-worktrees.noindex/naming`. Application baseline is coordinator-confirmed checkpoint 19 `15e92cf9` (source commit `d2d3859b`). The initial freeze captured all 47 Sound03 function sources after the exact item scope and 89 global substitutions, before the checkpoint commit. All 47 hashes still match. The coordinator reported gate 19 PASS with original ROM SHA-1, no integration delta, and no further source changes. Every selected owner's exact base and proposed SHA-256 is in the manifest and base-hash TSV; immutable base and proposed copies are included.

Patch SHA-256: `a8a1974c13a8f24cf3f02c6c47ceb964f3f4f417487fc941b4346dc803e893f6`.

## Scope and exclusions

All 42 owners are complete registered `.c` text intervals in current `delinks.txt`; none is an unregistered or assembly-selected stale C draft. All 18 existing scoped maps were normalized through current `tools/renames.txt` before overlap testing, including `item_locals_01`. There is no overlap. The audit lists the actual map filenames and registered intervals. Game05's reserved main range `0x0210e000..0x021104a8` is disjoint. The Script investigator was informed that this proposal owns the 42 listed EFX/audio functions and no Game05 owner. Future namespace-only changes in dependency snapshots must be composed by the integrator.

Five Sound03 owners were considered but not included: `EfxAudio_InitArchiveCache`, `EfxAudio_ResetArchiveCache`, `EfxAudio_RequestArchiveReleaseAll`, `EfxAudio_IsArchiveReleaseFinished`, and `Efx_ClearSequencesAndRequestHandleRelease`. They have no additional productive proved binding, or contain unproved handle-slot relationships. This patch does not force a count.

The original Sound03 discovery evidence remains authoritative for resource paths, registered interval/ROM targets, and ABI behavior: `sound_extra_03_evidence.md`, `sound_extra_03_validation.json`, `sound_extra_03_rom_validation.json`, and `sound_extra_03_abi_disasm.txt`. Their hashes are frozen in this package's reference-hash file. Each selected current base is independently proved byte-for-byte equal to the corresponding original `sound_extra_03_sources/src/main/func_ADDRESS.c` snapshot after only current registry namespace substitutions. This verifies provenance through global application and independently excludes an unnoticed earlier scoped edit.

## Audio archive and sound-event bindings

The four archive records are 0x48 bytes each: byte reference count, 0x43-byte archive-path storage, and a game-player pointer word at +0x44. `referenceCount`, `archivePath`, `player`, `record`, `freeRecord` and `playerOut` describe these actual accesses. `ClearArchiveRecord` still clears exactly 72 bytes without unloading. The separate cache allocation's final four bytes remain unknown: the complete 0x120 record area does not justify naming the 0x124 allocation's tail.

`RetainArchive`'s `skipLoad` is proved by the branch that stores zero instead of starting `SndPlayer_LoadArchiveAuto`; its full-cache fallthrough and volatile state are unchanged. `ReleaseArchive` constructs its local `pathBuffer` from the exact 64-byte `sound/effect/` path template and appends `archiveName`; `forceRelease` is the actual branch overriding ordinary reference-count release. Byte underflow, output clearing and string-comparison details remain unchanged.

The game-player model comes from frozen current `SndPlayer_LoadArchiveAuto`, `LoadArchive`, `FinishArchiveLoad`, and `UnloadArchive` bodies. The game player is not a four-byte SDK sound handle: the SDK handle is at +0x94, the load-file entry is at +0xa0, and the player slot index is at +0xa4. Accordingly the worker's `H.fa0` becomes `loadFileEntry`, not a player number or sound handle. Its task `wait` callback and original worker completion/yield timing remain intact.

`PlaySoundEvent`'s descriptor has an archive name, a one-based sequence byte at +0x2a, and a game player pointer at +0x2c. The subtraction by one proves `sequenceNumber`; it does not establish a player index. The unused first parameter stays `a`. Descriptor delivery in r1 and loaded player forwarding in r0 are established by Sound03 ARM evidence. The written no-argument `SndPlayer_FinishArchiveLoad()` call remains no-argument; this is a hidden ABI forwarding omission, not an invitation to add a parameter. The `100-vol` arithmetic, unknown bitfields, fade duration zero and all call expressions remain byte-identical except selected names. No pan, track, channel or left/right meaning is introduced.

## Sequence and command resources

The model is the actual EFX 600/610/620 parser chain, `Efx_ParseResource`, `EfxPool_ImportLoadedResource`, command-start consumers and the selected constructors. A sequence-resource table contains count at +0 and 128 descriptor pointers at +4. The descriptor is 0x6c bytes and has 16 command-resource pointers at +0x2c. `count`, `descriptors`, `resourceIndex`, `commandIndex`, `commandResources`, `descriptor`, `source` and `sourceBytes` follow those exact lookups and copy/bind operations. Interior pointer aliases and unknown allocation tails are not promoted to complete global ownership.

`EfxSequenceResource_GetOrCreate(0)` scans free resource indices 1..127, whereas command creation with index zero scans slots 0..15. These asymmetric contracts and all absent negative-index checks remain unchanged. Copy and bind functions preserve borrowed/packed-resource flags, offset arithmetic, fixed header advances, casts, unknown relative-offset scratch and ownership tests. A helper called from a draft with fewer written arguments retains exactly those written arguments.

`selectorMap` names only the eleven actual bytes examined by `UpdateLastSelector`, at descriptor +0x0a. Its `lastSelector` reflects the selected value. This does not classify larger partial arrays in other views, and does not assign meanings to the unknown flags or the special old-value-15 side effect. The descriptor initializer does not newly initialize those bytes.

The command-resource constructor gives a 0x54-byte record with command-index byte +0, entry-count/capacity byte +3 and 16 entry pointers at +0x14. `commandIndex`, `entryCount`, `entries`, `entryIndex`, `entryType` and `sizeBytes` reflect constructor and allocator behavior; they do not introduce gameplay categories or an opcode enum. `auxDataBytes` in the copied header is exactly the byte count passed to `MI_CpuCopy8`; the auxiliary payload's purpose remains unknown. Zero capacity's normalization to 16, `E *[1]` placeholder array extent, replacing existing entries, stored-entry-index release, signed casts and original allocation/free order are preserved.

The current `GetOrCreate` calls `EfxCommandResource_Init()` without a written parameter, relying on allocation result r0. This omission remains untouched. The subsequent reset's explicit r1 index is unchanged. Full AST call-target, argument-count and callee-type comparisons are included so namespace/local work cannot silently repair or alter such ABI behavior.

## Runtime sequence and release serial

The actual runtime models have sixteen sequence slots, 0x78-byte sequence contexts with 24 command pointers, descriptor +0x60, accumulated value +0x68, serial counter +0x6e, and 16-byte commands whose descriptor, serial, context index and tag are at +0, +4, +0x0c and +0x0d. `commands`, `descriptor`, `serial`, `serialCounter` and `contextIndex` follow these constructors and consumers. Accumulation followed by a shift of twelve proves `positionFx12`, `positionWhole`, `previousPositionWhole` and `delta`; it does not prove seconds or a frame-rate convention. Mixed-unit and unknown interval fields remain raw.

`Efx_UpdateSequenceContexts`'s saved value at context +0x1f8 becomes `releaseSerial` because frozen `func_0203a008.c` copies the initialized command's +4 serial there. Both offsets were checked in actual ARM record layouts; `efx_locals_02_release_serial_model_layout.txt` retains the model dump. This is a serial used for release lookup, not a child pointer or a flag. The command initializer/start wrappers, untagged wrapper and instance-sequence starter are frozen as supporting models.

The four block-local `s` declarations in `EfxSequence_Update` separately become `descriptor` by declaration identity. The unrelated inner `k` shadowing an outer loop index is unchanged. AST reference identity is checked for the entire function, not merely renamed occurrences. Return-bit behavior, selector flags, target byte, raw callback arguments, shift-count comment and unknown +0x70/+0x74 intervals are preserved. `Efx_UpdateSequenceContexts`'s mixed `g` pointer temporary remains unchanged. Its GP/GG macro definitions are identical, and the original `hasWork` result for a context finishing during this update remains intact.

The release helpers' command +4 `serial` and `commands` array are distinct from sequence tags. First-match versus all-nonmatching iteration, NULL behavior and downstream node comparisons retain their original form.

## Node list and neutral payload names

Actual allocation size is 0x13c. Construction, append/unlink, release and the current-instance +0x88 context prove `node`, `nextNode`, `previousNode`, `context`, `head`, and `tail`. Existing stale signed/pointer views are retained. The 32 reference records initialized by the context reset have a first-word `key`; their packed second word stays opaque. The context's +0 counter/pointer placeholder is unchanged. There is no claim that every context byte or pointer alias is owned by this view.

Node +0x10 is `compoundKey`, because its full-word creator and low-byte serial comparisons differ. The unknown discriminator bytes and `Find`'s parameters `b`/`c` are not renamed. +0xf4 is named only `payload`, a pointer cleaned up and freed by release; no emitter, particle, pool-word or child relationship is asserted. Constructor `func_0202dd74` and creator `func_0202fac0` prove +0x10b `contextIndex` and +0x10a `tag`; the tag is copied from command +0x0d and is not a command serial. The paired reference-tracker implementations are frozen without semantic relabeling of their ambiguous packed fields.

Node-update `delta` follows its actual arithmetic; the shift by twelve does not establish a real-time unit. Release-by-serial compares the node key's low byte against the original signed argument with no added truncation or context filter. The separate four-handle cleanup owner is excluded rather than guessing resource ownership.

## Reproduction and validation

All outputs have prefix `efx_locals_02` in this directory. The patch is generated exclusively from AST-selected declaration IDs and their `DeclRefExpr`/`MemberExpr` targets, including each shadowed declaration separately. `_map.tsv` counts declaration bindings; `_token_audit.json` counts actual token edits independently. `_plans.py` gives the exact selection and per-owner evidence; `_generate.py` emits the patch, manifest, immutable base/proposed copies and `_ast_proof.json`.

The ARM target is `armv5te-none-eabi`. For every owner the base and proposed C parse successfully. The stored full declaration kinds, offsets and canonical types preserve order and types after offset translation. Full reference graphs are identical, including untouched declarations and external references. Full call expressions preserve callee references, argument counts, result types and callee types. `_ast_proof.json` serializes these checks rather than retaining only PASS booleans.

An independent lexical pass includes whitespace, comments, strings, character literals, numbers and punctuation. Every differing token is exactly a selected complete identifier; all other tokens are equal. Reversing the selected edits reconstructs every original byte. This preserves padding, field order, bitfield widths, declarations, literals, macro definitions, expressions and control flow. There are zero selected references inside macro expansions; GP/GG definitions are unchanged.

`_extra_verify.py` independently runs complete ARM record-layout inspection for all 42 base/proposed pairs. Field and bitfield offsets, nesting, sizeof and alignment match. The serialized layout signatures are in `_token_audit.json`; AST type/order proof and exact lexical preservation cover the corresponding field types and layout declarations.

`_verify.py` reconstructs each unified-diff hunk from the immutable base copies using its own parser and compares the reconstructed bytes to each proposed copy and hash. It separately runs `patch --dry-run -p1` against the unchanged production base: all 42 files pass without offset or reject. It verifies all current base, frozen base and proposed hashes. `_extra_verify.py` verifies all 47 initial source hashes, all 18 prior scoped exclusions, current registration intervals, namespace-only Sound03 provenance, 18 frozen current C model copies and four frozen discovery proof hashes.

To repeat artifact verification from the naming worktree:

```
PYTHONDONTWRITEBYTECODE=1 python3 build/research/names/naming-pass1/efx_locals_02_verify.py
PYTHONDONTWRITEBYTECODE=1 python3 build/research/names/naming-pass1/efx_locals_02_extra_verify.py
```

No production patch application or build is part of either verification script. The integrator owns independent semantic/ROM review and the final matching gate after application.
