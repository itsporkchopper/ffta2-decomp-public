# Sound scoped naming pass01

Read-only proposals against the current naming worktree, after the sixth symbol group and render scoped pass. Apply `sound_locals_01.patch` before `sound_extra_01_out.tsv` global/function renames. Production files were not edited; only artifacts under build/ were written.

Exoskeleton SCAN: the sound60 investigation established the game/SDK ownership split, IMA decoder units, worker behavior and pause/drain protocols. Assumption requiring verification: these old-ID files and their anonymous bindings still match the current snapshot. VERIFY: all25 source files were parsed fresh; exact base hashes were captured, definitions/callees reread, and current SDK FSi_OpenFileDirectCommand confirms FSFile offsets. No unresolved role was accepted. Source hashes were checked again after generation.

263 scoped binding renames across25 reviewed functions;21 changed,4 noops;658 individual identifier-token edits. Types, padding arrays, bitfield widths, declaration order, literals, comments, whitespace, operators, casts, expressions, control flow and external/global identifiers remain identical.

## Binding and token proof

The generator parses each original file with Clang for armv5te-none-eabi, selects declaration IDs by function/record/variable namespace, then changes only that declaration and the DeclRefExpr/MemberExpr references to its exact ID. It does not use file-wide textual substitution. FieldS.p and localp in02041e88 therefore become archiveData and archiveBuffer independently. Fieldsn/active/etc and locals in other functions remain distinct despite repeated generic spellings. All unselected references are included in the before/after reference graph check too.

Both original and proposal parse successfully. Adjusted source positions identify the same declarations before/after; complete declaration/reference multisets match, including member bindings. Declaration kinds/types and source order match. Clang spelling locations are used for references, so edits do not target macro expansion offsets blindly. These25 files have no local macro definitions or undefinitions, and none of the selected identifiers is a macro expansion. Included types.h macros TRUE/FALSE/NULL are unchanged and do not participate in a selected binding. Every changed token is a complete identifier; a separate lexical comparison checks every nonidentifier token including comments, whitespace, strings and numeric constants. Reversing exactly the658 edits reconstructs each base byte-for-byte.

`sound_locals_01_verify.py` independently reconstructs all21 changed files from unified patch hunks and compares proposal SHA-256 values. Patch dry-run passed for all21 without offsets/rejects. All25 base and proposal SHA-256 values are in `sound_locals_01_base_hashes.tsv`; the4 noops have identical hashes. No compiler code generation or ROM build was run.

## Game player records and SDK handles

Eleven game records, each0xc4 bytes, are initialized by02041e88. They are distinct from the SDK sequence players numbered0..31 and from the4-byte sequence handle at game-record+0x94. The first0x94 bytes are an SDAT archive view copied by020425c8; its unknown draft array/padding is retained as pad0. No new shared struct/header/type is introduced.

Supported fields: archiveData+0x98, archiveCapacity+0x9c, loadFileEntry+0xa0, game slotIndex+0xa4, volumeFx12+0xa8, appliedVolumeFx12+0xac, fadeStepsRemaining+0xb0, fadeStartVolumeFx12+0xb4, fadeTargetVolumeFx12+0xb8, fadeStepCount+0xbc. Volume is SDK0..127 multiplied4096; interpolation advances per02041fa4 call, hence step names avoid asserting a different clock. Signed4-bit reservedSlotCount counts contiguous game records consumed by the payload; active and ownsArchiveData are the proven separate allocation/lifetime flags. f6 and all unknown/padding fields are retained.

020422c4 differentiates game slotIndex from defaultSequencePlayer and rotating playerCursor. Its original omitted second parameter remains omitted: ROM evidence shows incomingr1 reaches SDK sequence metadata lookup, but this pass changes no signature.020423a0 localr remains generic because it changes role from reply argument0 to command tag.020425c8 source lookup still resets source volume; the rename introduces no claim of a pure clone.

020425a8 fadeStepCount is supported through SDK0201b894->0201d590 interpolation target0;0201b63c advances that interpolation and stops sequence state2 after completion. No pan/pitch/track meaning is assigned from setter shape.

## IMA decoder and streaming

Actual NitroFNT resources strm/bgm*.bin start RIFF and IMA-space at+8 (inventory in sound_extra_01_resources.tsv). Decoder uses16signed IMA index deltas and89steps scaled256. predictorFx8 and stepFx8 therefore carry eight fractional bits; signed output divides by256 after rounding. stepIndex is clamped0..88; predictor storage in the copying P8 view remains its originalu32 representation. No cast/type/layout changed.

02020154 firstPcmOut/secondPcmOut and firstDecoderState/secondDecoderState mean argument/call order only, not left/right.020201e8 wires these to output+0x2c80/state02127780, then output+0x2480/state02127778. In02020288 firstRingOut and firstDecodedBlock pair ring+0x480/+0xc80 with temporary+0x2480; secondRingOut/secondDecodedBlock pair ring+0x1480/+0x1c80 with temporary+0x2c80. These ring-local first/second names do not imply the same ordering as decoder-call arguments. Pan and channel-side identities remain unproposed.

02020288 bufferHalf selects the ring half. writtenSamples counts how many samples have been copied into that half. remainingBytes comes from the compressed payload count. Multi-role k/j/t/m/u remain unchanged. P8 predictorFx8/stepIndex are complete two-word state snapshots, not guessed separate sound channels. Hdr.markerCount follows actual count*8 reads and EOF seek calculation; unknown mode/union-like header fields and padding remain unchanged. Rd.fileStartOffset+0x24 and filePosition+0x2c are confirmed by current FSi_OpenFileDirectCommand and the earlier SDK primary-header evidence, and their subtraction produces the saved relative seek offset.

Worker02020760 refills when the alarm half changes, then services pause state1 and updates volume fade. Pause protocol0=running,1=pending,2=acknowledged after timer stop is established by02020f90/02020fac/02021018/02021034 and higher-level request/poll/resume wrappers. Drain is separate:02020b00 stores3, refill emits silence/decrements until1, and02020ae4 tests1 before callers stop/close the file. These raw global IDs remain unchanged until the sound60 global pass.

## Reviewed functions

| Function | Scoped bindings | Identifier edits | Status |
|---|---:|---:|---|
| `func_02041e88` | 6 | 38 | changed |
| `func_02041fa4` | 17 | 56 | changed |
| `func_02042058` | 5 | 13 | changed |
| `func_02042080` | 19 | 65 | changed |
| `func_020421f4` | 17 | 22 | changed |
| `func_0204222c` | 19 | 26 | changed |
| `func_02042268` | 15 | 28 | changed |
| `func_020422c4` | 18 | 33 | changed |
| `func_02042350` | 16 | 23 | changed |
| `func_020423a0` | 16 | 42 | changed |
| `func_020424ec` | 16 | 22 | changed |
| `func_02042588` | 15 | 23 | changed |
| `func_020425a8` | 16 | 25 | changed |
| `func_020425c8` | 18 | 34 | changed |
| `func_02042630` | 15 | 16 | changed |
| `func_02020080` | 12 | 68 | changed |
| `func_02020154` | 6 | 17 | changed |
| `func_020201c0` | 0 | 0 | reviewed_noop |
| `func_020201e8` | 3 | 12 | changed |
| `func_02020288` | 12 | 88 | changed |
| `func_02020760` | 1 | 4 | changed |
| `func_020207b4` | 0 | 0 | reviewed_noop |
| `func_02020b00` | 0 | 0 | reviewed_noop |
| `func_02020f90` | 0 | 0 | reviewed_noop |
| `func_02020fac` | 1 | 3 | changed |

The reviewed noops are020201c0 (only global decoder-state stores),020207b4 (only global ring-index toggle),02020b00 (only drain-request global store),02020f90 (only pause-request global transition). Their full original/proposed files and hashes are retained. No dummy scoped names or no-op patch hunks were invented.

Exact per-binding semantic evidence is in sound_locals_01_map.tsv; proposed sources and reproducible generator/verifier scripts are alongside it.

## Completion check

All source-state and semantic assumptions resolved. No accepted-risk naming guesses. Binding identities and every nonidentifier token verified; hashes and patch application independently verified. Unknown field layouts, padding, original signatures and unsupported pan/left-right identities retained.

Patch SHA-256: `88e1ae6f619168c0e005a94f96a6c2f7c6310a5981f221a2241db37c1231422a`.
