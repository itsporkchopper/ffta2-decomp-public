# SDK globals, EFX and item-renderer naming evidence

Fifteenth checkpoint: 81 verified names and 228 scoped renderer bindings.
The original EFX drop remains in the ledger; new evidence resolves it in a later row.
Types, layout, declaration order, expressions and control flow are preserved.

## Whole SDK locale and numeric objects

# SDK12: 21 complete MSL globals

`sdk_extra_12_out.tsv` contains **21 accepted data names, 0 keep / 21 fix / 0 drop**. They are descriptive project `gMsl...` aliases, with exact original compiled identities preserved below and in `sdk_extra_12_candidates.json`. Frozen TSV SHA256: `dc7704028e20d1581184249c0ed42b7cf14e9bc33057bb2db7017e9f8de6b9a7`. No function names were accepted from ambiguous stubs or wrapper shapes. No source, types, declarations, padding, expressions, config, tools or Git state were changed by this investigation.

## Primary artifacts and verification

The primary archive is the original CodeWarrior sp2 `MSL_C_NITRO_Ai_LE.a`, held at `sdk_extra_11_reference/cw_ds_2.0/sp2/msl/MSL_C/MSL_ARM/Lib/MSL_C_NITRO_Ai_LE.a`. It comes from the [metroskrew 0.1.3 support package](https://github.com/mid-kid/metroskrew/releases/download/0.1.3/metroskrew-wine.tar.xz), SHA256 `0bc5663dc647e7834dc61c37e872ef37a4dfbb7384828c6b2212bce35719fa32`. Exact package/member/hash provenance is retained in `sdk_extra_12_primary_package_audit.json`; the additional eleven sp2 headers were read directly from that same original payload and hashed. Nothing from the package was installed, compiled or executed. Nearby release numbers do not establish identity.

`sdk_extra_12_graph_audit.py` revalidates all original SDK11-selected primary code envelopes and their recursive targets against the actual ROM, writing a new SDK12 report without altering the frozen SDK11 audit. Result: **36 MSL code roots, 36 fast-v5 Mathlib complete envelopes, 132 complete object nodes and 464 relocations; zero differing nonrelocation bytes and zero unresolved/wrong relocation bindings**. Every accepted global is a complete compared primary object or an explicit contiguous union of complete primary objects, with every pointer relocation resolved. `sdk_extra_12_incoming_relocations.json` records 27 incoming edges for the proposed globals. This is artifact/target identity, not recognition by adjacency.

The actual registered C consumers were read: `__ieee754_acos`, `__ieee754_pow`, `atan`, both MSL floating-output formatters, `MslDecimal_ConvertPowerOfTwo`, `__str2dec`, `wctomb` and `wcstombs`. `sdk_extra_12_source_snapshot.json` records all nine registered paths and SHA256 values; `sdk_extra_12_callers.json` retains direct expression snippets. Locale subrecords and their strings are also established through the complete primary initializer graph and actual primary field models; this does not claim that unused locale features have direct game callsites.

Supplemental original Sun sources were fetched from [fdlibm e_pow.c](https://netlib.org/fdlibm/e_pow.c) and [fdlibm s_atan.c](https://netlib.org/fdlibm/s_atan.c). `sdk_extra_12_reference/manifest.json` records cached bytes/hashes. Six entire numeric arrays reproduce exactly the ROM double bits. These sources explain the constant roles; the original CodeWarrior object and matched ROM implementation independently establish the compiled artifact identity. Version differences outside those proven arrays are not imported.

## Locale objects and header models

The exact sp2 `locale_api.h` declarations and `ansi_prefix.ARM.h` are cached in SDK12's reference directory. The ARM prefix defines `_MSL_C_LOCALE_ONLY=1` and `_MSL_WIDE_CHAR=1`; the complete original objects and actual `wctomb` pointer dispatch independently confirm the compact model. Models use four-byte ARM pointers/integers and native padding, not host pointer widths. Offsets and ROM field targets are checked in `sdk_extra_12_semantic_audit.json`.

| Final name | Original compiled object | Whole extent and semantics |
|---|---|---|
| `gMslCurrentLocale` | `locale.o/_current_locale` | 12-byte `__locale`: time pointer at0, collation pointer at4, character-conversion pointer at8. All three pointer targets match. Actual `wctomb` uses the last pointer and its encode callback. |
| `gMslCLocaleCharacterConversions` | `locale.o/_loc_ctyp_C` | 8-byte `_loc_ctype_cmpt`: decode callback at0, encode callback at4. Targets are the independently established `__mbtowc_noconv` and `__wctomb_noconv`. Their actual signatures are decode `(wchar_t *, const char *, size_t)` and encode `(char *, wchar_t)`; wchar is16-bit here. |
| `gMslCLocaleCollation` | `locale.o/_loc_coll_C` | 16-byte `_loc_coll_cmpt`: signed integer fields at0/4, signed short accent field at8, native padding at10..11 and table pointer at12. Initial values are32,110,0 and the exact collation table address. The stored metadata value110 is preserved; it is **not** interpreted as the array length. |
| `gMslCLocaleTime` | `locale.o/_loc_tim_C` | 32-byte `_loc_time_cmpt`: eight pointers for AM/PM, date-time format, twelve-hour format, date format, time format, day names, month names and time zone. Every field-specific relocation and complete pointed-to string matches. |
| `gMslCLocaleCollationTable` | `locale.o/char_coll_tableC` | Exactly192 bytes, a96-element unsigned-short array. Every entry matches the original primary object; the owning collation record points at its start. Its proven array extent comes from `st_size` and all bytes, not the neighboring metadata integer. |
| `gMslCLocaleTwelveHourFormat` | `locale.o/@377` | Complete12-byte terminated `%I:%M:%S %p` string. Its role is independently fixed by `_loc_time_cmpt.Twelve_hr_format` at+8. Unlike neighboring longer locale strings, this entire primary object exactly fills its configured interval. |

The names cover these whole records/arrays/string only. A pointer-bearing locale record does not claim ownership of all objects reachable from it. There are no configured interior aliases in these accepted intervals; each dependency is separately identified and bounded.

## Mathematical constants and explicit interior ownership

| Final name | Original compiled object | Proven complete role |
|---|---|---|
| `gMslFloatNaN` | `float.o/__float_nan` | Four bytes `0x7fffffff`, a single-precision NaN. Both actual acos/pow cores read it as float and convert to double in their domain-error paths. |
| `gMslPowLog2HighParts` | `e_pow.o/dp_h[2]` | Two double high parts for logarithms of the reduction bases. Exact primary initializer and indexed compensated reduction agree. |
| `gMslPowReductionBases` | `e_pow.o/bp[2]` | Two double bases1 and1.5 used to form the reduced numerator/denominator. |
| `gMslPowLog2LowParts` | `e_pow.o/dp_l[2]` | Two corresponding low logarithm parts in the compensated result. |
| `gMslAtanLowParts` | `s_atan.o/atanlo[4]` | Four double low parts for the fixed arctangent anchors. Whole32-byte primary object equals its configured interval. |
| `gMslAtanHighPartsAndCoefficients` | `s_atan.o/atanhi[4]` followed by `aT[11]` | Exactly120 bytes:32 high-anchor bytes then88 polynomial-coefficient bytes. The name deliberately covers **both** arrays in this configured interval. No unrelated bytes or unknown tail remain. |

The atan member's complete primary `.rodata` section is152 bytes: low parts at offset0, high parts at32, polynomial coefficients at64. The final configured boundary splits it into32 and120 bytes. Primary `aT` is an **interior primary symbol at `0x021195f4`**, high-interval+32; it is not separately configured. The actual registered source keeps three cross-boundary views: low-base `[7]` reads the fourth high anchor, low-base `+8` double elements reaches `aT`, and high-base `-4` double elements reaches the low array. These uses are explicitly recorded in `sdk_extra_12_semantic_audit.json`. The accepted low name describes its established32-byte ownership; the adjacent name describes both complete arrays. No pointer arithmetic was rewritten and no claim was inferred from an interior pointer alone.

## Formatter strings and exact decimal anchors

The four terminated4-byte primary `printf.o` literals are named `gMslPrintfUppercaseInfinity` (`@2300`, `INF`), `gMslPrintfLowercaseInfinity` (`@2301`, `inf`), `gMslPrintfUppercaseNaN` (`@2304`, `NAN`) and `gMslPrintfLowercaseNaN` (`@2305`, `nan`). Both complete matched floating-format functions select those exact pointers in the corresponding sign-clear special-value and letter-case branches. Negative strings have larger configured intervals than their primary literal size and remain deferred. The names denote whole terminated strings, not guessed formats or language assets.

Five complete `ansi_fp.o` digit strings are identified by exact primary symbols, explicit `MslDecimal_ConvertPowerOfTwo` cases, the `__str2dec` exponent contract and exact rational checks:

| Final name | Original primary | Complete bytes | Case exponent / initial leading-digit decimal exponent |
|---|---|---:|---|
| `gMslDecimalTwoToNegative32Digits` | `@1219` |24| -32 / -10 |
| `gMslDecimalTwoToNegative4Digits` | `@1225` |4| -4 / -2 |
| `gMslDecimalTwoToNegative3Digits` | `@1226` |4| -3 / -1 |
| `gMslDecimalTwoTo7Digits` | `@1236` |4| 7 / 2 |
| `gMslDecimalTwoTo8Digits` | `@1237` |4| 8 / 2 |

Each complete NUL-terminated digit string is proven to represent `2^case_exponent` under the actual conversion contract; exponent numbers in these names describe mathematical values, not addresses or unidentified offsets. Neighboring digit strings with alignment tails are excluded. No decimal ABI changes are involved: existing ROM packed-register conventions and original declarations remain untouched.

## Complete bounds, exclusions and paths

`sdk_extra_12_candidates.json` retains each exact half-open interval, primary symbol extent/parts, original archive SHA, full initializer comparison, pointer fixups, all configured start/interior/end aliases and role evidence. `sdk_extra_12_config_snapshot.json` scans **all 9,945 configured named/anonymous symbols in 21 files**. Every accepted primary extent equals the next complete configured boundary; there are **zero unclassified trailing bytes and zero interior configured symbols**. The documented atan primary interior subobject is accounted for in full.

`sdk_extra_12_exclusion_audit.json` checks the current registry, canonical decisions and all 4,681 accepted research/queued rows, including concurrent Script10 if any accepted rows exist at the audit instant. There is no accepted overlap, registry collision or canonical prior decision for these 21 originals, and **no newly proved prior-drop resolution**. Script10's separately investigated EFX resolution is outside this selection. The actual rename tool reports **21 valid,0 refused**; source/object plans have no moves or casefold occupancy errors because all rows are data labels. Nine registered semantic-consumer source hashes remain unchanged across audits.

The bounded archive inventory inspected all 13 cached SDK/CodeWarrior archives, 561 object members, against the 15 remaining anonymous main owners below `0x0201d9d0`. It found 130 empty-body aliases for `func_02003348` and six same-shaped two-call wrapper candidates for a game function; neither class establishes identity. The uncalled INT_MAX-return stub has no complete matching named primary function. Later game startup/state functions were not renamed from their location. Concrete deferred leads and extent failures are retained in `sdk_extra_12_unresolved.tsv`. No quota was filled with guesses. Root performs source matching and the full-ROM gate.

## EFX resource, instance and asynchronous-release protocol

# Script10: EFX resources, instances and sequence runtime

60 supported identifiers:51 functions and nine globals, all descriptive `fix` rows in `script_extra_10_out.tsv`. One row explicitly resolves an earlier drop through stronger primary evidence; its prior history is preserved separately. Production was read-only: no source/config/registry/docs edits, Git mutations, compiler invocations or builds. Parent owns application, review and the original-ROM gate. Snapshots follow the parent's stable SDK11/Script09 accepted110 global names plus scoped math264 application; parent promised no further source changes before gate14.

## Primary identity and prior-drop history

The format/module identity is proved independently in both actual paths and bytes. File helpers construct `effect/common/c_all.efx`, common worldmap/auction/title bundles, `effect/event/e%03u.efx`, `effect/map_common/a%03u.efx`, `effect/magic/m%03u.efx` and localized title-loop `.efx` paths. The real parser compares original eight-byte strings `EFX0010\0`, `EFX0009\0` and `EFX0008\0` at0211bfa0/a8/b0, selecting versions10/9/8. Thus Efx describes an actual resource format and connected runtime, not a guessed visual/gameplay category.

`script_extra_10_prior_drop_resolution.md/.json` preserves the exact canonical old row for02027e44 from verified-2026-11-23.tsv:249, the proposed replacement and all three loader/group/instance/release chains. The old decision proved dispatch but lacked entity identity. The new evidence connects each class to actual parsed EFX resources and checks its teardown protocol. Proposed name is `Efx_RequestHandleRelease`, preserving the fact that some states defer unlink/recycle. Parent should append a separately reviewed supersession/resolution record and retain the old drop, not silently replace it. No other canonical drop is resolved.

## File requests and resource parser

The actual EFX asynchronous request model is eight16-byte records at021298dc. Each record has used+0,size+4,owned buffer+8,file handle+12. The functions' original strided aliases at021298e0/e4/e8 expose the last three fields. No global rename is proposed for this request core/aliases: those wider configured intervals and following unclassified bytes require separate whole-extent proof. Function naming does not turn those aliases into contiguous arrays or alter layout.

- 0204a004 `Efx_AcquireLoadRequest` scans eight records, sets the first zero used word to1 and returns its index; no free record returns-1. 0204a2a0 `Efx_IsLoadRequestFree` tests that same used word. This differs from whether an underlying file read completed.
- 02049d74 `EfxLoadRequest_Reset` acts on a supplied record pointer:clear used/file-handle words, free owned buffer when nonzero, clear buffer/size. It does not close the file handle before clearing it. 0204a254 `Efx_ResetLoadRequest` applies this operation to a selected index. 0204a26c `Efx_CancelLoadRequest` first closes a nonzero current handle, then resets/frees the record.
- 02049ff4 `Efx_GetLoadSize` and0204a244 `Efx_GetLoadBuffer` read +4/+8 through original16-byte-stride aliases. No bounds check is added.
- 02049dac `Efx_GetResourceFileSize` constructs the original selected EFX path, opens it, reads FileEntry_GetSize and closes it. Its common/event/map/magic/title switches and helper-supplied `%s` component remain unchanged.
- 0204a03c `Efx_StartLoadRequest` stores the supplied size, allocates a heap5 buffer, constructs supported event/map/magic/titleloop EFX paths, opens the file and starts reading into that buffer. The existing unsupported-kind paths leave the path buffer uninitialized; they are preserved, not repaired or assigned new enum meanings.
- 0204a204 `Efx_PollLoadRequest` calls FileEntry_IsDone and on nonzero completion closes/clears the handle, returning the original status. It leaves used/buffer/size intact for the parser and later reset. 0204a2bc `Efx_ReadCommonResource` instead opens the actual common/worldmap/auction/title bundle, reads the specified bytes blocking and closes it. Its unsupported-kind paths and unused parameter stay intact.

020304dc `Efx_ParseResource` performs actual version recognition, walks length/tag chunks from file+0x10, dispatches/copies/relocates them into the current resource group and restores parse version10 afterward. Its original conditional chunk grouping, allocation ownership flags,16-byte copy rounding and pointer/length arithmetic stay exact. No names are assigned to unknown chunk categories, flags or interval units. This is a generic parser name for the full behavior, not a claim of validation or purity.

## Resource-group and instance ownership

Actual resource groups are0x24c bytes, with type/key and next/previous links. 0202782c `Efx_FindResourceGroup` searches the selected type's list for the prototype resource ID. 020278d8 `Efx_CreateResourceGroup` copies the whole prototype, prepends it to the type list, clears its four owned parsed-block pointers and binds/initializes its resource subcontexts. It also selects the newly created group as the current resource context.

020275a0 `Efx_ReleaseResourceGroup` unlinks the group, binds its resource subcontexts and invokes their original release functions, calls020277c8 to remove every instance owned by that group, then frees the group. The descriptor/resource release details stay unchanged; no unproved resource subgroup names are assigned.

Actual runtime instances are0x22c bytes with a type,full32-bit handle identity,owner pointer and typed list links. 0202787c `Efx_FindInstance` uses both identity halfwords from the prototype key and the selected type list. 020279c0 `Efx_CreateInstance` copies the whole prototype, prepends its type list, selects current instance and initializes its original subcontexts. These functions preserve existing lack of type-bound checks.

020276fc `Efx_ReleaseInstance` finds/unlinks the exact pointer in its typed list, then calls02027768 `Efx_DestroyInstance`. That private destructor binds/releases the instance-owned contexts and frees the allocation; list unlink is the caller's responsibility. 020277c8 `Efx_ReleaseInstancesByResourceGroup` walks the group's type list, matches instance owner pointers and performs corresponding unlink/destroy for every match. Existing global current pointers can still reference the last selected/freed object; no new liveness or lifetime guarantee is implied.

02027a78 `Efx_CopyInstanceStateToContext` transfers the instance's actual state fields into global working context, with the original flag-controlled clearing and exact copy lengths. Specific unlabeled transform/channel meanings are not required for this generic context-copy name and remain unchanged.

## Typed handle dispatch and deferred release

02027b10 `Efx_StartHandleSequence` decodes the high handle nibble and dispatches to the corresponding three-class starter. All three leaf starters accept selectors1..10 only:

- 020250f4 `EfxPool_StartSequence` validates low-six-bit slot index against16, checks the complete generation/key against that slot, requires its instance pointer, then starts the requested sequence. It normalizes the underlying return to a boolean.
- 020218a4 `EfxCommon_StartSequence` finds the handle in its32-entry common table, selects the original allocation mode and returns the underlying sequence-start result, restoring the mode afterward.
- 020235d4 `EfxMap_StartSequence` finds the handle in its8-entry map-common table, preserves the original context/heap setup, starts the instance sequence and updates the original selector nibble. It returns boolean success.

These names follow concrete provenance: common loader02021af4 reads common EFX resources into type2 groups; type3 loader020238c0 always uses the actual map_common resource kind and02023938 parses it into a type3 group; class1 pool loader02025448/020254d4 loads selected EFX files into a type1 group. Class1 is called Pool because its actual16-slot structure is proved; no unsupported gameplay category is invented for it.

02027e44 `Efx_RequestHandleRelease` dispatches the same high-nibble handle classes to2532c/219fc/237f0. Original ARM at02027e44 preserves incoming r0 while decoding into r1, so each branch receives the original full handle. Forwarding entries2532c/237f0 preserve it into real implementations even when a C declaration/call omits parameters.

02024344 `EfxPool_RequestRelease` validates its exact pool handle and calls25764's current-state release protocol. Only a true permitted result unlinks/recycles the slot, clears the instance pointer and masks the generation bits. A valid handle may still return1 without immediate recycling. In particular pending state2 can advance to state4 when the asynchronous read is not yet completed; existing state branches remain exact.

020219fc `EfxCommon_ReleaseHandle` finds its handle, releases the instance and shifts the32-entry table left, clearing the final key. Original ARM confirms the intended left shift despite the draft's reused postincrement expression. 0202336c `EfxMap_RequestRelease` finds its8-entry map table handle, invokes239fc's current-state teardown and compacts the table only when that result permits it. These preserve asynchronous/state-dependent behavior; the dispatcher does not promise unconditional destruction or waiting.

020248f8 `EfxPool_StartSequenceThunk` is an actual12-byte literal-load/BX entry to020250f4. Original instructions preserve incoming handle/selector in r0/r1 and returned r0 despite the void/no-argument C draft. No prototype/type correction is proposed.

## Sequence contexts and tagged commands

Each instance's block at+0x40 contains sixteen sequence-context pointers plus the two original state words. Resource groups supply the connected128-entry sequence-descriptor table. The runtime record has0x78 bytes:first24 command pointers, descriptor pointer+0x60 and original counters/options. Commands are independently allocated16-byte records with descriptor pointer,serial/context and tag/options bytes. These roles follow the whole create/start/query/reset/release protocol, rather than guessing opcode names.

02038d80 `Efx_InitSequenceContexts` clears the16 context slots/two words without freeing prior pointers. 02038e5c `Efx_ClearSequenceContexts` releases every command in each allocated context, frees the context and clears its slot. 02038dd0 `Efx_AttachSequenceResource` requires an existing selected descriptor and creates/initializes its context in the first free one of16 slots. A full slot array retains its original no-allocation path.

02038eac `Efx_SelectSequenceResource` clears associated runtime state and old contexts, attaches the requested resource when available, uses the original fallback scan only for its particular selector case, then restarts all present contexts. The fallback/range and unrelated original cleanup calls are preserved.

02039574 `EfxSequence_Init` clears0x78 bytes, binds the descriptor, initializes all fields and retains the original flag-dependent signed difference at+0x70,clamped at zero. **The interval's units and intended meaning are unresolved**; no duration/end-frame field rename or algorithm claim is made. 0203965c `EfxSequence_ClearCommands` frees/clears24 child pointers, preserving its existing no-op cleanup calls. 020396a4 `EfxSequence_Restart` resets counters/options, clears prior child commands and invokes descriptor-triggered initial starts under the exact original conditions. Numeric flags/indices and their gameplay meanings stay opaque.

0203a21c `EfxCommand_Init` clears16 bytes and stores descriptor pointer,serial and context index. 02039dc8 `EfxSequence_StartCommand` selects an empty command slot, allocates/initializes it, sets its tag/two option bytes, invokes its actual startup routine and preserves serial/failure handling. Startup failure frees/clears that record and returns zero. The signed serial's wrap behavior and unchecked full24-slot fallthrough remain exact; no new full-capacity result guarantee is implied.

02039ce8 `EfxSequence_StartUntaggedCommand` follows the internal command-start path with tag0 and original normalization of its supplied context index. It retains serial advancement and original failure behavior. 02039eac `EfxSequence_IsTagActive` tests all24 allocated command records' tag bytes, then checks the same tag through the original associated linked-node query0202ff78. It does not check only a program counter, name a particle/drawable category or equate one tag with all effect completion.

02027b58 `Efx_StartInstanceSequence` binds its actual owner/instance contexts, applies original state-dependent descriptor attachment/reset when needed, reads selector->entry mapping from the sequence descriptor and starts the corresponding tagged command with the instance's option bytes. 02027cec `Efx_IsHandleSequenceActive` resolves the typed handle, binds those contexts and queries the requested tag in the actual sequence plus associated nodes. Missing instance/context returns zero. This pairing proves native start/wait/query effects without naming selector gameplay categories.

## Common instance factory and seven battle natives

02021668 `EfxCommon_CreateInstance` creates a type2 runtime instance bound to the existing type2 common resource group, assigns the generated high-nibble2 handle, copies/defaults the supplied byte payload, installs the original defaults and enters the32-entry common handle table. Its existing resource-availability loop, allocation modes,byte lengths and numeric flags stay unchanged. It does not implicitly load missing common files.

Each selected callback is verified in the actual115-entry gBattleScriptNativeTable, with the original pointer relocation and argument-format literal:

- 020d88a0 `BattleScriptNative_StartCurrentEffectSequence` decodes a selector and invokes Efx_StartHandleSequence on context+0x110. It returns2 without waiting and ignores the start return.
- 020d9348 RequestEffectRelease decodes a handle and dispatches its release request;020d980c RequestCurrentEffectRelease uses context+0x110 without decoded arguments. Neither adds a wait.
- 020da078 IsCurrentEffectSequenceActive decodes a selector and stores the actual current-handle tag query result in VM+0x208.
- 020da2f8 StartPooledEffectSequence decodes handle/selector, maps input1->1,2->2,anything else->3 and calls the real r0/r1-preserving EfxPool_StartSequenceThunk.
- 020da354 WaitEffectSequence uses the same exact selector mapping and repeatedly yields through the battle-script wait callback with argument1 while Efx_IsHandleSequenceActive is nonzero. Other tags can remain active; this waits for the selected tag only.
- 020d92c0 StartCommonEffect decodes four words, forms the original unit-property2 byte payload/default, calls EfxCommon_CreateInstance, stores its handle in VM+0x208 and starts the decoded selector on that handle. The payload byte meanings and numeric option/category meanings remain unassigned. It does not replace the script's context+0x110 handle here.

All abbreviated native names in this list retain BattleScriptNative_ in the TSV. Exact native IDs,original format strings,tag truncation and original ARM arguments are recorded by validation/disassembly; no type/prototype/format changes are proposed.

## Precisely bounded globals

All bounds must use every configured symbol, including already named symbols and all kinds. Proposed globals are restricted to fully bounded quantities/tables:

| Address | Proposed name | Proven width |
| --- | --- | --- |
| 021289d8 | gEfxCurrentResourceGroup |4-byte current resource-group pointer, next symbol021289dc. |
| 021289dc | gEfxCurrentInstance |4-byte current instance pointer, next symbol021289e0. |
| 021289e0 | gEfxResourceGroupsByType |Four-pointer16-byte head table, next symbol021289f0. |
| 021289f0 | gEfxInstancesByType |Four-pointer16-byte head table, next symbol02128a00. |
| 02128f30 | gEfxCurrentSequenceSlots |4-byte pointer to current instance's sequence slots, next symbol02128f34. |
| 0211bf9c | gEfxParseVersion |4-byte mutable parser version, initially10, next symbol0211bfa0. |
| 0211bfa0 | gEfxVersion10Magic |Complete8-byte EFX0010+NUL. |
| 0211bfa8 | gEfxVersion9Magic |Complete8-byte EFX0009+NUL. |
| 0211bfb0 | gEfxVersion8Magic |Complete8-byte EFX0008+NUL. |

Wider current-sequence/resource/command pointer intervals at02128f34/3c/44 remain anonymous despite a proved first pointer. The strided asynchronous request aliases/core and whole handle-pool structures likewise remain unproposed where trailing/aliased ownership is not complete. No unnamed tail is silently absorbed into a pointer label.

## Verification state

Original ARM disassembly is saved for all51 selected functions plus direct release/load/owner dependencies. `script_extra_10_prior_drop_resolution.json` preserves exact old history and stronger evidence. Final checks passed after the stable notice:60 valid/0 refused,268 frozen source/caller/dependency hashes unchanged,40 other accepted output queues/current registry disjoint,51 planned source moves and no casefold source/object collisions. All nine global extents were checked using every configured symbol in the owner config, named and anonymous. Canonical overlap is exactly the separately documented02027e44 prior-drop resolution; no other dropped old is accepted. `script_extra_10_validation.json` records those checks, native table entries/literals, immutable ARM9/output digests and full bounds; `script_extra_10_callers.json` and `script_extra_10_sources/` preserve exact references/source bytes. `script_extra_10_rom_validation.json` adds the three verified literal/BX forwarding entries and release call branches. Research does not mutate production.

Final TSV SHA256: `7b9e2931fb627da5a1f07de5fe397cf237ed9b7d01aa680001f17255985ca26d`. No source dependency changed after the stable snapshot.

## Post-snapshot render_locals_02 reconciliation

Parent applied228 scoped bindings across30 earlier Script08 owners. All30 current scoped sources match their manifest proposed hashes. Exactly0 Script10 frozen dependencies changed; each changed file was checked against base/proposed hashes and exact token-audit reconstruction, preserving original snapshots. The remaining268 frozen sources are byte-identical. No Script10 candidate owner overlaps the scoped patch, and the TSV/hash is unchanged. `script_extra_10_post_render_locals_02.json` records the applied-source hashes and full delta.

## Preserved prior-drop resolution proof

# Script10 prior-drop resolution: EFX release dispatcher

This is a separately reviewed proposed supersession. The old canonical decision is preserved as history, and this record does not edit the canonical ledger.

Exact prior row from `docs/research/names/verified-2026-11-23.tsv:249`:

```tsv
func	func_02027e44		drop	Dispatch releases one of three handle classes but entity remains unproven; trace02024344/020276fc and loader resource paths.
```

Proposed replacement decision: `func_02027e44 -> Efx_RequestHandleRelease`, `fix`.

The old evidence established only dispatch/release mechanics. Stronger primary evidence now establishes the entity: the actual file-path switch resolves effect/common, event, magic, map_common and titleloop `.efx` files; parser020304dc recognizes original ROM strings EFX0010, EFX0009 and EFX0008; all three tagged classes connect those bytes to resource groups, runtime instances and corresponding teardown paths.

## tag1 chain

- 02025448:actual EFX file size/path +async request
- 020254d4:create type1 group and parse loaded buffer with020304dc
- 020250f4:validate16-slot handle and start bound EFX instance sequence
- 02024344->02025764:state-dependent teardown; recycle only if release protocol returns1

## tag2 chain

- 02021af4:read effect/common/c_all.efx
- 020278d8:type2 resource group
- 020304dc:parse actual EFX header/chunks
- 02021668:create typed instance bound to type2 resource group
- 020219fc->020276fc->02027768:release instance and compact32-entry handle table

## tag3 chain

- 020238c0:load kind2 effect/map_common/a%03u.efx
- 02023938:create type3 group and parse loaded EFX buffer
- 02023424:create type3 instance bound to parsed group
- 0202336c->020239fc:state-dependent teardown and deferred8-entry table compaction

The actual dispatcher decodes the high nibble but preserves the original handle in r0 into2532c/219fc/237f0. The type1/type3 forwarding entries preserve that incoming handle into their real release implementations, even where the matched C draft omits a parameter. Original ARM is saved in `script_extra_10_disasm.txt`.

The proposed name says **RequestHandleRelease**: type1/type3 release logic depends on current asynchronous load/runtime state and does not always unlink/recycle immediately. Source25764 changes pending state2 to4 if completion is not yet available, and2336c compacts only when239fc permits. No unconditional destruction, wait, cancellation timing, gameplay category or selector meaning is implied.

Only this old dropped identifier is proposed for resolution in Script10. The parent should append a reviewed resolution/supersession record and retain the original drop history. Other canonical drops remain excluded.

## SDK leads

```tsv
func	func_02003348		drop	The empty body matches130 unrelated archive symbols; no independent primary caller binds its suspected FX initialization identity.
func	func_02018b5c		drop	Uncalled eight-byte INT_MAX return stub has no complete matching named primary function in the thirteen inspected archives.
func	func_0201d8a4		drop	Six primary wrappers share its generic two-call envelope but actual targets are game display setup functions; wrapper shape cannot establish an MSL label.
data	data_0211bad0		drop	Primary empty time-zone string occupies one byte of a four-byte configured interval; trailing ownership is not accepted.
data	data_0211bad4		drop	Primary time-format literal occupies three bytes of a four-byte interval; padding ownership is not independently established.
data	data_0211bad8		drop	Primary AM/PM string occupies six bytes of an eight-byte interval; only exact primary extents are accepted in this pass.
data	data_0211bbd8		drop	Primary date-format literal occupies nine bytes of a twelve-byte configured interval; unknown tail remains deferred.
data	data_0211bbfc		drop	Primary date-time format occupies fifteen bytes of a sixteen-byte configured interval; whole ownership is deferred.
data	data_0211bc0c		drop	Primary day-name string occupies eighty-five bytes of an eighty-eight-byte configured interval; whole ownership is deferred.
data	data_0211bc64		drop	Primary month-name string occupies134 bytes of136 configured bytes; tail ownership remains unaccepted.
data	data_0211bcec		drop	Primary hexadecimal-zero string occupies six bytes of eight configured bytes; no whole-interval name is proposed.
data	data_0211bcf4		drop	Primary uppercase negative-infinity literal occupies five bytes of eight configured bytes; tail ownership is deferred.
data	data_0211bcfc		drop	Primary lowercase negative-infinity literal occupies five bytes of eight configured bytes; tail ownership is deferred.
data	data_0211bd0c		drop	Primary uppercase negative-NaN literal occupies five bytes of eight configured bytes; tail ownership is deferred.
data	data_0211bd14		drop	Primary lowercase negative-NaN literal occupies five bytes of eight configured bytes; tail ownership is deferred.
data	data_0211bd30		drop	The minus64 decimal anchor occupies forty-six bytes of a forty-eight-byte interval; complete tail ownership is deferred.
data	data_0211bd60		drop	The minus53 decimal anchor occupies thirty-nine bytes of a forty-byte interval; complete tail ownership is deferred.
```

## Script leads

```tsv
symbol	evidence_gap_or_supported_followup	next_lead
func_0203a24c	Silent cleanup stub has no observable effect beyond null test.	Keep anonymous; do not infer intended command/resource cleanup.
func_02039ce4	Empty stub called by sequence cleanup; intended meaning unproved.	Do not name from neighboring calls or presumed purpose.
func_02039514	Descriptor selector-bound update is known but exact nibble/flag semantics remain unresolved.	Read all consumers before assigning count/end-selector meanings.
func_0202ff78	Tagged linked-node query is proved but concrete node/render category remains unclassified.	Use original node creation/update/draw model before naming particle/drawable family.
func_020d9d18	Checks tag range1..6 only; cannot call it universal effect-idle predicate because other selectors1..10 exist.	Establish actual script/tag category before assigning a meaningful subset name.
func_020d88ec	Starts EFX pool sequence while reordering opaque unit-property payload and changing option flags.	Resolve complete payload/context rules; do not name targets or participant categories prematurely.
func_02024b28	Selection/reordering helper changes payload/options and original flag; narrower whole operation still incomplete.	Trace all byte/flag consumers without guessing source/target/attack-category labels.
func_020d9dc8	Maps requested EFX selector through two opaque resource tables.	Resolve24750 and actual mapping row semantics before naming phase/category.
func_020da280	Creates fixed EFX resource variant with additional request/callback context; variant categories unproved.	Read24888/248a0/248b8/496cc protocol and resources, retaining hidden ABI.
func_02027a78.fields	Context copying is proved; individual copied transform/channel field meanings are not assigned.	Preserve exact conditional clears/transfers and only name whole context operation.
data_02128f34	Proved resource-table pointer occupies first4bytes of8-byte configured interval.	Require whole-interval ownership or separately reviewed bounded-symbol solution; no pointer-only global proposal.
data_02128f3c	Proved current sequence pointer occupies first4bytes of8-byte interval.	Leave unclassified tail anonymous; no whole-pointer label yet.
data_02128f44	Proved current command pointer occupies first4bytes of8-byte interval.	Require complete adjacent ownership proof.
data_021298dc	Eight16byte EFX load slots are proved, with strided field aliases and remaining interval bytes not fully owned.	Resolve full configured/alias/tail layout before whole-global proposal; functions are independently named.
func_020a0798	Canonical cursor mode setter still has opaque map-flag contract.	Retain existing drop; EFX prior-drop resolution does not affect it.
func_020d9760	Opaque actor flag mutation remains unnamed.	Read all real writers/consumers before assigning unit status.
func_02065d94	Five-linked-actor predicate has no proven gameplay category.	Use actual unit/resource definitions; avoid giant/selected/shadow labels.
```
