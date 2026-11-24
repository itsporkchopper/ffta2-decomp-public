# Runtime, map-cursor and curve naming evidence

Fourteenth checkpoint: 111 decisions, 110 verified symbol names, and 264 scoped bindings.
The sort-center X rename is deferred: two proved scalar bytes and four unclassified bytes.
Types, layout, declaration order, expressions and control flow are preserved.

## Primary runtime objects, SDK startup and whole globals

# SDK11: 56 established names

The frozen proposal file is `sdk_extra_11_out.tsv`: **56 accepted rows, 36 keep / 20 fix / 0 drop; 51 function entries and five globals**. SHA256: `a04c187ab71e683aa39d6149c5e9b90444e7007ec7a59d47bd9859586df5df19`. No accepted pair or verdict changed during final audit. Investigation wrote research artifacts only. Root subsequently applied these 56 pairs together with Script09's 54 accepted pairs; current path/config/caller audits therefore describe the stable applied namespace. Root owns source matching, selftests and the full-ROM gate.

## Primary provenance and identity method

`reference/manifest.json` (here and below, `reference` means `sdk_extra_11_reference`) records fetched primary-source URLs and SHA256 values. Per-name original identities, exact snapshots/definition lines, object member names, registered owners and actual caller snippets are recorded in `sdk_extra_11_primary_definitions.json`. All cached successful manifest entries were rehashed. Current owner/draft and caller hashes appear in `sdk_extra_11_path_audit.json` / `sdk_extra_11_callers.json`.

The additional original support package is [metroskrew 0.1.3](https://github.com/mid-kid/metroskrew/releases/download/0.1.3/metroskrew-wine.tar.xz), an archived CodeWarrior support distribution; size 8,590,432, SHA256 `0bc5663dc647e7834dc61c37e872ef37a4dfbb7384828c6b2212bce35719fa32`. It was downloaded and read as data; no compiler/package was installed, executed or built. `sdk_extra_11_primary_package_audit.json` verifies **187 selected archive/header members** both against the original tar payload and their saved local SHA256 values. Exact package member paths are retained. The package contains sp1p2 and sp2 support, not a sp1p5 support directory. A nearby release number was never used as identity proof.

The 36 selected MSL C functions use `cw_ds_2.0/sp2/msl/MSL_C/MSL_ARM/Lib/MSL_C_NITRO_Ai_LE.a`. Their entire symbol envelopes, including literal pools, match the original ROM after relocation resolution. Every relocation target is checked against an independently matched/currently named function entry or a recursively compared complete primary target object/section. The mutually consistent sp2 choice matters: sp1p2's `longlong2str` is different and was rejected. Runtime uses the package's sp2 `NITRO_Runtime_Ai_LE.a`. Mathlib uses sp1p2 `FP_fastI_v5t_LE.a`, whose actual envelopes match; the inspected fast-v4, fixed-v4/v5 and SDK-provided full-v4 variants are not interchangeable.

`sdk_extra_11_msl_audit.py` rerun after application reports **36 selected roots + 36 full fast-v5 Mathlib envelopes, 132 complete object nodes, 464 relocations, zero nonrelocation byte differences, zero unresolved/wrong relocation bindings**. Its JSON preserves all roots, target nodes, addresses and checks. `sdk_extra_11_msl_matches.json` is only the raw search inventory; its many identical small thunk candidates were not accepted without target identity. The original NitroSDK repository's only four `.a` leads were inventoried; the full-v4, CHT and E3S archives did not justify additional labels. NitroSystem's inspected tree supplied no archives.

## MSL C function identities and ABI

The following original names are retained exactly: `__mbtowc_noconv`, `__wctomb_noconv`, `wctomb`, `wcstombs`, `memchr`, `rand`, `strchr`, `__ieee754_acos`, `__ieee754_atan2`, `__ieee754_fmod`, `__ieee754_pow`, `atan`, `ceil`, `floor`, `frexp`, `ldexp`, `__num2dec`, `__msl_generic_count_bits64`, `__signbitd`, `scalbn`, `acos`, `atan2`, `fmod`, `pow`. Their public/private declarations are in the extracted primary `mbstring.h`, `cstring`, `cstdlib`, `cmath`, `fdlibm.h`, `math_api.h` and `ansi_fp.h`; exact object/member/signature provenance is recorded in the per-name definitions file. Compiler-recognized labels are intentional original identities, not descriptive approximations.

Private generic names receive project-specific descriptive aliases:

| Original compiled primary | Final name | Proven role |
|---|---|---|
| `parse_format` | `MslPrintf_ParseFormat` | Parse flags, width, precision, length and conversion into a 16-byte format record. |
| `long2str` | `MslPrintf_FormatLong` | Format a signed/unsigned 32-bit integer backward into a buffer. |
| `longlong2str` | `MslPrintf_FormatLongLong` | Same operation for 64 bits using quotient/remainder helpers. |
| `double2hex` | `MslPrintf_FormatHexFloat` | Hexadecimal floating output including special values and exponent. |
| `float2str` | `MslPrintf_FormatDecimalFloat` | e/f/g formatting, decimal precision, rounding and special values. |
| `__pformatter` | `MslPrintf_FormatOutput` | Callback formatter; four incoming words are writer, cookie, format and va-list. |
| `__StringWrite` | `MslPrintf_WriteString` | Bounded copying callback; update output position and return success even when copying truncates. |
| `__must_round` | `MslDecimal_GetRoundingDirection` | Compare discarded numeric digits with half; ties use retained-digit parity. |
| `__rounddec` | `MslDecimal_RoundToDigits` | Truncate and conditionally increment numeric decimal digits. |
| `__ull2dec` | `MslDecimal_ConvertUnsigned64` | Repeated quotient/remainder by ten into numeric digits and exponent. |
| `__two_exp` | `MslDecimal_ConvertPowerOfTwo` | Exact decimal anchors, recursive halving/squaring and significand multiplication. |
| `__num2dec_internal` | `MslDecimal_ConvertDoubleDigits` | Convert signed double into numeric decimal digits, including zero, infinity and NaN. |

Actual matched C bodies and their callers were read in addition to object comparison. The format structure's flag bytes are at 0..5, width at 8, precision at 12; by-value passing consumes several ARM words. The writer receives `(cookie, bytes, length)`. Logical formatted output length can exceed copied bytes; the naming does not imply the callback stores the entire logical output. `rand` uses `state*0x41c64e6d+0x3039` and returns bits 16..30. Default multibyte conversion uses 16-bit `wchar_t` and the low-byte/no-conversion locale callbacks. `__signbitd` returns the high-word sign mask `0x80000000`, not a normalized Boolean.

**Actual ROM decimal ABI:** `__num2dec` at `0x02017918` reads `decform` through **r0**, receives the double in **r1/r2**, and saves the output pointer from **r3** (`mov r4,r3` at `0x0201791c`). After reading `f->digits` at +2 it moves the output pointer into r0 and calls the internal conversion without moving r1/r2. This is the actual legacy packed-register convention, not an assumed generic eight-byte AAPCS alignment rule. The primary declaration is `void __num2dec(const decform *, double, decimal *)`; the ROM establishes its concrete register realization. No signature/type edits are proposed.

`atan2`, `fmod` and `pow` are 12-byte literal-load/tail-branch wrappers preserving **all r0-r3** into their exact two-double core targets. A convenient one-double C draft does not describe that complete pass-through ABI; the named target, primary header and original machine instructions do. `acos` takes one double. All registered C/assembly choices remain authoritative and are recorded individually.

Primary `decimal` has sign at 0, unused byte at 1, signed exponent at 2, significand length at 4 and 32 digit bytes starting at 5 (38 bytes with ARM alignment). Some existing local draft views reserve larger digit arrays; this investigation relies on actual accessed fields and does not claim every draft's sizeof matches the primary type. `__must_round` / `__rounddec` operate on numeric 0..9 digits, distinct from the already named ASCII-rounding helper. `__num2dec` pads, adjusts the exponent and then emits ASCII; the internal conversion also handles signed zero, `'I'` infinity and `'N'` NaN. Existing padding, declarations, expressions and views were preserved.

## Mathlib and Runtime entries

Five additional exact names are established by complete named fast-v5 envelopes:

| Original symbol | Final primary name | Evidence and concrete ABI |
|---|---|---|
| `func_02018038` | `_dfltu` | `_d_itod.o`, whole 60 bytes; unsigned 32-bit input to double result pair. No direct B/BL caller was found; complete named nonempty implementation establishes the unused entry. |
| `func_020183d8` | `_dsqrt` | `_d_sqrt.o`, whole 412 bytes plus correct errno target; actual acos/pow callers. |
| `func_020197cc` | `_fsqrt` | `_f_sqrt.o`, whole 228 bytes plus errno target; `ScriptBuiltin_GetSquareRoot` passes/returns raw single-precision bits in r0. |
| `func_02019b34` | `_ll_mod` | `_ll_div.o`, whole 448-byte shared signed quotient/remainder envelope. Entry selects remainder; already named `_ll_sdiv` is +0x10. No direct caller required to distinguish the named entries. |
| `func_02019f50` | `_u32_div_not_0_f` | Primary named interior entry at `_u32_div_f+8`, after zero-denominator check; entire 484-byte owner matches and `_ll_udiv` calls this entry. Returns quotient in r0 and remainder in r1. |

`_u32_div_not_0_f` is a configured **label inside registered `src/main/_u32_div_f.s`**, not a separate source owner/file; the path audit explicitly resolves that owner. Its two-register quotient/remainder convention does not mean a mathematical 64-bit quotient.

`__call_static_initializers` (`func_0201a68c`) matches all **44 bytes** of sp2 Runtime member **`staticinitialize`**, including the single `__sinit__` relocation at +40 resolving to `0x0211b970`. Actual `Entry.s` calls it. It iterates nonnull constructor pointers; the current table's first pointer is zero. No whole-table global name or ownership of the following interval is claimed. Details: `sdk_extra_11_static_init_audit.json`.

## NitroSDK FS and formatter

[FS primary command definitions](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/fs/src/fs_command_default.c#L200) explicitly provide one-`FSFile *` handlers `FSi_FindPathCommand` and `FSi_GetPathCommand` (latter line270). The primary default callback table indices 4 and 5 agree with actual `gFsDefaultCommandHandlers` at `0x021193bc`; raw ROM words resolve to `0x0200b388` / `0x0200b56c`, and `FSi_TranslateCommand` dispatches that table.

FindPath matches slash/backslash traversal, dot/parent handling, 127-byte component bound, case-insensitive compare and file-versus-directory result slots. GetPath matches discovering parents, caching total length and directory ID, reverse name construction, `archive:/` prefix and null-output length query. The actual FSFile model has size72 under the eight-byte infinite-thread queue, arguments at +0x30 and GetPath cached length/ID at +0x38/+0x3a. `FSDirEntry` is148 bytes: 12-byte ID union, four-byte is-directory, four-byte name length, 128-byte name. Those positions and actual callers were compared, not inferred from neighboring code.

`StdFormat_FormatVaList` is a deliberate descriptive alias for exact upstream **`STD_TVSNPrintf`**, whose complete implementation is [primary std_sprintf.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/std/src/std_sprintf.c). All four arguments `(destination, limit, format, va_list)`, tiny integer/string formatter, Shift-JIS byte heuristic, width/precision, h/hh/l/ll/n behavior, final NUL and would-write length match. The exact SDK spelling already occurred as a source word/comment and would fail the rename tool's lexical collision check; the accepted alias shares the existing StdFormat helper namespace. Actual `OS_VSPrintf`/`OS_VSNPrintf` preserve the incoming formatter arguments despite a sparse wrapper draft. The original compiler override is retained.

## Startup identities, including independently identified empty hooks

Primary [NitroSDK ARM9 crt0.c](https://github.com/ljtpetersen/ntrtwl-NitroSDK/blob/main/libraries/init/src/crt0.c) was compared with registered `.s`, not unregistered C drafts. The main `_start` sequence agrees with original `Entry.s`: CP15 setup; IRQ/system stacks; DTCM/palette/OAM clearing; backward decompression and autoload; BSS/cache maintenance; IRQ vector setup; then explicit `_fp_init`, `NitroStartUp`, `__call_static_initializers` calls. The ROM uses the primary `SP1P3_BUG_FOR_CONDITIONAL_ASM_INSTRUCTIONS` expanded-branch form. Primary lines127..129 bind those three calls in order to the actual Entry callsites; identification is from the complete caller and its explicitly named calls, not proximity to boot.

* `MIi_UncompressBackward` (`0x02000970`): exact internal spelling and one bottom-pointer parameter at primary line263. The entire registered body matches non-TEG ARM9 backward header decoding, flags, literal/backreference stores, length/offset calculation and 32-byte cache drain/invalidate/clean behavior.
* `Crt_LoadAutoloadSections` (`0x02000a1c`): descriptive alias for primary private `do_autoload`, line338. Match the fixed module-parameter table at `0x02000ba0`, three-word descriptor entries `(destination, copy size, BSS size)`, source advance, copying/zeroing, cache maintenance and `AutoloadCallback` tail call. Callback receives the preserved module-table pointer.
* `Crt_InitArm9Memory` (`0x02000ab0`): descriptive alias for primary private `init_cp15`, line426. Every CP15 selector and hardware-derived literal matches. Clear mask `0x000f9005`; enable mask `0x0005707d`; region words `04000033,0200002d,027e0021,08000035,027e001b,0100002f,ffff001d,027ff017`; permission words `05100011,15111011`; I/D cache bits `0x42`, write-buffer mask `0x2`. ITCM c9 encoding `0x20` describes a **32MB address window**, not physical ITCM size; DTCM is base `027e0000|0xa` (16KB). Primary ARM architecture/memory-map headers establish these constants.
* `NitroStartUp` (`0x02000b98`): primary line537 explicitly defines `SDK_WEAK_SYMBOL void NitroStartUp(void) {}`. Exact primary `_start` call binding independently identifies this empty four-byte hook.
* `_fp_init` (`0x0201a688`): exact named primary Mathlib `ieee_status.o` .text section6 is four bytes `1eff2fe1` (`bx lr`), plus the independently matching primary `_start` caller. The primary symbol's zero `st_size` does not erase the complete four-byte containing section proof.
* `OSi_ReferSymbol` (`0x02000b9c`): primary line571 defines `void OSi_ReferSymbol(void *symbol)` with unused argument. `sdk_misc.h:181..186` declares it and defines `SDK_REFER_SYMBOL` / middleware-use macros. Primary `sdk_card_backup.c` declares `SDK_DEFINE_MIDDLEWARE(cardi_backup_assert,"NINTENDO","BACKUP")` and uses the corresponding macro in three CARD paths. Actual registered `CARDi_RequestStreamCommandCore`, `CARDi_RequestStreamCommand` and `CARD_IdentifyBackup` call this helper with `0x02000bc4`, whose exact bytes are **`[SDK+NINTENDO:BACKUP]`**. This metadata-pointer/caller proof establishes the one-pointer ABI independently of an empty body or a void(void) draft. Newer primary CARD subsector features absent from the ROM were not imported.

The other empty initialization lead (`func_02003348`, possible FX_Init) remains unresolved: a game boot call and empty body alone do not establish its original identity.

## Whole globals: complete configured boundaries and primary models

`sdk_extra_11_globals.json` scans **all 9,945 symbols from all 21 config symbol files**, retaining named neighbors, function/data/label entries, equal-address aliases and module provenance. No anonymous-only filter is used. Each proposed extent ends exactly at the next configured address, has no interior configured label and leaves no unclassified tail. `sdk_extra_11_global_objects.json` independently extracts each named primary object's exact extent; initialized objects match every byte. The two BSS identities use exact primary object/model plus actual consumer semantics, not fabricated initial bytes.

| Final name | Exact half-open interval | Primary ownership and consumer proof |
|---|---|---|
| `gMslErrno` | `[0x02121990,0x02121994)` =4 | Primary `errno.o/errno` is a four-byte int BSS object. Full matched pow and both sqrt helpers bind every errno relocation here and store the primary error values. |
| `gMslRandState` | `[0x0211bd2c,0x0211bd30)` =4 | Primary `rand.o/random_next` is a four-byte unsigned-long object initialized to1; whole initializer and LCG load/update match. |
| `gMslCharacterClasses` | `[0x02119474,0x02119574)` =256 | Primary `ctype.o/__ctype_mapC` is **128 unsigned shorts**, not256 bytes interpreted as256 entries. All256 initializer bytes match; actual parser consumers guard character<128 and use the primary class bits. |
| `gMslSignedZeros` | `[0x02119574,0x02119584)` =16 | Primary `e_fmod.o/Zero[2]` contains +0 and -0 doubles; every byte matches and fmod indexes by x's sign. |
| `gMslDestructorChain` | `[0x02121994,0x02121998)` =4 | Runtime member **`staticinitialize`** defines the four-byte `__global_destructor_chain` BSS pointer. Primary `sdk_mw_dtor.h` defines its three-word next/destructor/object nodes; complete actual `FS_EndOverlay` head reads, unlinks and destructor calls agree with `sdk_fs_overlay.c`. The name covers the pointer, not pointed-to nodes. |

The cartridge thread stack has a **boundary alias** at errno's address: actual `CTRDGi_InitTaskThread` passes `0x02121990` as stack top with size0x400, describing preceding `[0x02121590,0x02121990)`. This is one-past stack end, not evidence that errno owns a0x400-byte record or overlaps stack payload. Existing array-typed declarations at that use remain untouched. All five `gMsl...` names are project descriptive global aliases; original upstream object names are preserved above and in the machine-readable records.

## Collision, queue, registration and final audits

`sdk_extra_11_exclusion_audit.json` rechecked 4,625 accepted research rows, the current registry and canonical historical decisions. No conflicting accepted overlap exists; matching rows in root's own `landing14_verified.tsv` are explicitly recorded as equivalent consolidation, not new proposals. All56 registry pairs agree exactly. None is a newly resolved canonical prior-drop decision. Current source/object casefold namespaces have no collision involving selected owners; same-owner draft C plus assembly is permitted. All51 function entries resolve to exactly one registered owner, including the interior divide label. No numeric-placeholder or guessed table-ownership names were added.

The stable applied snapshot records owner/caller hashes after the already authorized global substitutions. Independent review14 separately reconstructed the frozen pre-application dependencies; its original snapshots remain untouched. `sdk_extra_11_unresolved.tsv` preserves concrete unaccepted leads. No full build, matching registration, source/config/tool/doc edit or Git mutation was performed by this investigator.

## Texture/palette heaps, filtered lists and MapCursor

# Script09: graphics heaps, unit lists and map cursor

54 supported identifiers: 50 functions and four globals, plus one explicit `drop` row in `script_extra_09_out.tsv`. Production was read-only: no source/config/registry/docs edits, Git mutations, compiler invocations or builds. Parent owns application, semantic review and the original-ROM gate. Snapshots follow the parent's stable SDK10/Script08 final97 global names plus scoped SDK196 bindings; parent promised no further source edits before gate13.

## Audit and scope

`script_extra_09_scan.md` records initial assumptions. Acceptance follows actual operations, callers, models and original instructions rather than address proximity. Generic filter/mode/quadrant names do not invent unit-flag categories, and no terrain slope field is renamed. The canonical dropped mode setter 020a0798 stays excluded; this pass does not supersede any prior drop.

`script_extra_09_validation.json` records the output/ARM9 SHA256, 55 reviewed symbol addresses, 392 frozen source/caller/dependency hashes, 50 source moves, 39 other accepted output queues, complete global quantity/table/state evidence, original native formats, the two actual QSort callback literal references and all 115 battle-native ID/pointer records. All 115 callback words agree with configured relocations and function symbols; the five selected callbacks each have exactly one real table entry. All references are under `script_extra_09_callers.json`; exact original source bytes are under `script_extra_09_sources/`. Original ARM for every selected function is in `script_extra_09_disasm.txt`.

No old/final identifier overlaps current registry or any accepted queue, and none appears as a dropped canonical old symbol. Full projected source/object paths have no casefold collision. A name collision found during preparation with the existing explicit-height Map_ProjectTilePosition was resolved by naming the distinct height-sampling helper Map_ProjectTileSurfacePosition; only the final name appears in the output. The initial preflight reported `55 valid, 0 refused`; review14 subsequently dropped the X-center proposal for its unproved tail. The pending math_locals_01 patch reserves earlier Script07 owners; there is no Script09 candidate owner overlap.

## Texture and palette heaps

Actual GraphicsHeap_Init allocates two separate 0x14-byte descriptors in shared state at 0212f048, initializes texture heap base=0x2e000,size=0x12000 and palette heap base=0,size=0x800 in its relevant modes, and installs their free-region lists. GraphicsHeap_Shutdown returns both lists and descriptor allocations. The roles are independently established by SpriteFrame_InitRuntime/FreeRuntime and the original drop-item/item-icon loaders: the first descriptor supplies the texture address, the second the palette address, and release uses their corresponding free operations. They are byte offsets/sizes from real texture/palette uploads, not guessed categories from numeric heap IDs.

Accepted first-fit operations are 020a23b8 `TextureHeap_Alloc` and 020a25e8 `PaletteHeap_Alloc`. They call the already established Heap_FindFreeRegion, which returns the first free region with requestedSize<=regionSize; create a separate allocated-region record in the shared pool; take its address from the free region's prefix; advance/reduce the free region; and unlink/free that record if exhausted. Both return -1 when no free region fits. The palette form additionally calls the existing tracking notification 02087ce0 with the allocated offset; its broader notification-state meaning remains anonymous.

02086484 `Heap_FindExactFreeRegion` instead returns the first free-list node whose stored size equals the request. This is exact equality, not best-fit, alignment or an interval-overlap guess. 020a2458 `TextureHeap_AllocExactFit` and 020a2690 `PaletteHeap_AllocExactFit` use this exact-size predicate while preserving the same pool/list/allocation mechanics. 0203da34 `TextureHeap_AllocPreferExactFit` and 0203da58 `PaletteHeap_AllocPreferExactFit` try the exact-size function first, then the ordinary allocator only when the first result is -1. No speculative performance intent is assigned.

020a24f8 `TextureHeap_Free` and 020a2738 `PaletteHeap_Free` call the actual Heap_FindRegionByAddress, whose comparison is **address==startAddress**, not address containment in an inferred interval. On a missing allocation they return zero. Otherwise they create a free-region record with the allocation's exact start/size, return it through 0208632c, remove/release the allocated record and return one.

0208632c `Heap_InsertFreeRegion` implements that return path. It first seeks a region satisfying newStart==existingStart+existingSize. If found, it extends the existing size, returns the incoming bookkeeping node to the pool, and optionally merges the immediately following equality-adjacent region. Otherwise it seeks existingStart==newStart+newSize and extends that neighbor backward; absent either equality it appends the incoming node. All original unsigned addition/wrapping, search order, node choice and pool side effects remain unchanged. No arbitrary interval classification is inferred and no coalescing rewrite is proposed.

020a2398 `TextureHeap_ResetDescriptor` and 020a25c8 `PaletteHeap_ResetDescriptor` call Heap_ResetDescriptor on the corresponding descriptor. That helper zeroes base/size and returns both region lists to the shared pool; these names do not claim to recreate a usable configured heap. By contrast 020a256c `TextureHeap_FreeAll` and 020a27ac `PaletteHeap_FreeAll` return both lists but preserve descriptor base/size and install one full-region free node. Neither operation frees the descriptor allocation or clears VRAM contents.

020a2804 `PaletteHeap_GetMappedAddress` computes inputOffset + paletteDescriptorBase + 0x06894000. Its real palette upload/update and transfer-query callers use exactly this mapped address. The generic name avoids assigning an unverified hardware-bank/mode interpretation beyond the literal mapping.

The shared state base 0212f048 remains anonymous: source also uses its third word as an unrelated scratch upper bound, so naming the entire object as only two texture/palette heap pointers would be incomplete.

## File range read

0201ff84 `FileEntry_StartReadRange` writes destination, file offset and byte count at file-entry +0x10/+0x14/+0x18, sets state=2 and enqueues the entry. Its relationship to the named FileEntry_StartRead is exact: that function performs the same writes/state/enqueue but uses offset zero. Actual selected-icon and UnitCg/world-map resource callers provide an offset and length for a subread; ItemIcon_StartTextureRead supplies iconIndex*128 and count128. The function neither waits nor returns a loaded data buffer. No parameter types/layouts/state constants are changed.

## Filtered battle unit lists

020d75b0 `BattleScript_CollectFilteredUnits` traverses the actual active actor list at battle+0xc358, equivalently UnitActorManager+0x25a0, obtains each actor's unit key and applies the original bitmask-controlled tests. These include unit property8 bits 0x20/1 and existing Unit_TestFlagSafe predicates1/2 plus Unit_TestFlag predicate0xe, controlled by corresponding mask bits. Their gameplay categories remain unassigned. For each accepted unit it optionally fills out[count], then increments count. A null output pointer performs the exact same filtering/count without storage.

Actual native 0x767 / 020d98e4 `BattleScriptNative_CreateFilteredUnitList` decodes one mask, calls the collector with null output, writes that count to VM+0x208 and to the context halfword at +0x114, allocates/clears count*4 bytes at context+0x124, then fills the list with the same mask. It preserves existing behavior for repeated invocation and zero-sized allocation. Original ARM explicitly passes null/mask in r0/r1, stores the returned count, passes the computed allocation size in r0 into Mem_AllocHeap5, and reuses it as the clear size; no-argument or pointer-shaped C drafts are not treated as ABI authority.

Native 0x768 / 020d994c `BattleScriptNative_DestroyUnitList` frees/clears context+0x124 when nonzero. It does not reset the stored count. Native 0x76a / 020d9b5c `BattleScriptNative_GetUnitFromList` decodes an index and writes the list entry or zero when index>=storedCount to VM+0x208. The missing negative-index guard remains unchanged; the name does not promise a validated collection interface.

020d76f0 `BattleScript_GetUnitListMeanProjectedPosition` calls UnitActor_GetRenderPositionByUnit for each stored key, adds the signed halfword projected X/Y and divides each sum by the supplied count using signed integer division. Outputs are the integer mean, not a bounding-box center, and are not relative to the current map view. There is no empty-count guard. Native 0x76b / 020d9ba0 `BattleScriptNative_MoveCameraToUnitList` averages that stored list, subtracts viewport-center offsets 0x80/0x78, then selects the already established three/four-point camera move initializer for selector0/1. Other selector values retain their original no-move path.

## Unit ordering around the mean

The original 020d9a68 mode0 producer computes the same unit-list mean, stores X/Y truncated to two shared halfwords, then passes 020d77c0 as the actual MATH_QSort comparator. Both callback words and their configured literal relocations were verified. That producer's other mode replaces the list from an unclassified external query, so the producer itself remains anonymous.

`gBattleScriptSortCenterY` at 0213163c names its exactly bounded two-byte quantity. The X halfword at0213163e has the same proved scalar role, but review14 established a configured6-byte interval ending at named gUiWindows with4 remaining bytes unclassified. Its row is now `drop` with blank final name. The original producer writes halfwords and020d7770 reads them as signed halfwords; that evidence does not establish ownership of the X symbol's whole interval. Revisit only with stronger whole-interval evidence or a separately reviewed bounded-symbol solution.

020d7770 `BattleScript_GetUnitSortQuadrant` computes dx=pointX-centerX and dy=pointY-centerY. Exact return regions are 0 for dy<=0,dx<=0; 1 for dy<=0,dx>0; 2 for dy>0,dx>0; 3 for dy>0,dx<=0. Boundary choices are preserved. 020d77c0 `BattleScript_CompareUnitsAroundCenter` obtains both actors' projected positions, compares those quadrants first, then for quadrants0/1 compares X and Y ascending; for quadrants2/3 compares X and Y descending. This is the original piecewise lexicographic ordering, not a claimed polar-angle, distance or standard clockwise sort.

020d9974 `BattleScript_CompareUnitPresence` is a second real QSort callback used by 020d99a8. It returns zero for equal values and for any two different nonzero unit keys; zero versus nonzero is positive and nonzero versus zero is negative. It partitions empty keys last without otherwise numerically sorting unit identifiers. The caller's subsequent truncation includes its original first-zero off-by-one behavior; that unclassified caller is not renamed here.

## Map cursor ownership and globals

The actual renderer 020a0a68 looks up the complete key `com_swordcursor` at 0211cf20 and draws a textured sword pointer. The associated input path reads pad directions/touch positions, updates selected map tiles, plays the existing move sound and scrolls the map view. This complete draw/input/position model establishes MapCursor ownership independently of unknown numeric mode meanings.

`gSwordCursorTextureName` is the full 16-byte NUL-terminated key up to the next configured symbol. `gMapCursorBobOffsets` at 0211a904 is the complete 24-byte signed table; original values are [0,0,0,0,0,0,1,1,2,2,3,3,4,4,4,5,5,6,6,6,3,0,0,0]. The draw index is frameCounter>>1, and the update cycles frameCounter through0..41; thus only entries0..20 are consumed by that path. The whole table, including its three final zeros, receives one name.

`gMapCursorCoreState` at 0212f014 names only the observed 28-byte core initialized by an exact 0x1c-byte clear: mode+0, bob counter+1, pan speed+2, suspended+3, enabled+4, wrap option+5, tile coordinates+6/+8, view bounds+0x0a..0x10, map tile bounds+0x12..0x15 and callback+0x18. Every global reference was audited. The label claims only those 28 initialized/referenced core bytes. The next configured symbol is 32 bytes later; the four-byte gap beyond the observed initialized core is explicitly unclassified, not claimed to contain another named cursor field or silently named padding. Existing extern arrays/local typed views and all storage remain unchanged.

## Cursor initialization, update and rendering

0209fbb0 `MapCursor_Init` clears the state, sets pan speed8, enabled1, wrap0 and callback0, calls the existing anonymous mode setter with mode0 and calls the suspension setter with1. Original ARM at 0209fbd4 loads r0=0 before stores and preserves that value into the mode setter at 0209fbe0 despite the no-argument C declaration. It then explicitly loads1 for suspension. The mode setter remains anonymous because its additional map-flag contract was canonically unresolved.

0209fbf0 `MapCursor_Disable` clears enabled+4. Both draw and input update test that same byte, so this disables both rather than merely hiding a texture. 020a065c `MapCursor_DisableGlobal` forwards the actual global state; 020a0648 `MapCursor_DrawGlobal` similarly forwards to the selected draw helper.

0209fbfc `MapCursor_InitForMap` obtains current map tile/view bounds, derives the stored pan limits and scans the original tile range to choose its first selectable tile. All original coordinate ordering/unsigned traversal is retained. 020a07cc `MapCursor_InitForCurrentMap` applies that operation to global state. 020a0534 `MapCursor_UpdateTask` uses the task's separate progress field at+8 to initialize global cursor, wait for Map_IsLoaded, initialize its bounds and then invoke the cursor update. It is an incremental task callback; it does not create its own task or block internally.

0209fcd8 `MapCursor_Update` reads held/repeated/pressed pad state and touch flags; returns for disabled/suspended/uninitialized-map/mode0; dispatches manual view panning for mode3; otherwise applies the original mode4/mode5 exceptions, tile navigation and mode1 autoscroll; then advances the bob counter with the exact41 threshold. These numeric behaviors are documented without inventing mode enum names.

020a05a0 `MapCursor_Draw` checks enabled, suspension and mode0/3, projects the selected tile, subtracts bobOffset+0x28 from screen Y and passes the point to the texture drawer. 020a0a68 `MapCursor_DrawTexture` resolves the actual sword texture rectangle/palette and writes the original geometry packet: opaque alpha31, white color, horizontal centering by width/2 and fixed translation Z=0x7b94c. All its literal hardware operations/flags are retained; no SDK alias is proposed.

## Cursor movement, callbacks and position APIs

0209fda8 `MapCursor_PanView` applies held directional pad bits and stored speed to current Map_GetViewPosition, clamps against the initialized signed view bounds and calls Map_SetViewPosition only when changed. 0209fe7c `MapCursor_ScrollViewIntoRange` projects the tile and keeps it inside fixed horizontal margins0x30..0xd0 and vertical margins0x38..0x88 relative to view. It moves by dx/8,dy/8 with signed minimum step when a nonzero delta truncates to zero. No invented easing/timing units are assigned.

0209ffd4 `MapCursor_IsTileSelectable` truncates input tile coordinates to bytes, checks existing tile validity and rejects the original tile flags4/8. Those flags' terrain/gameplay categories stay anonymous. 020a0024 `MapCursor_HandleTileInput` maps directional pad bits through the existing orientation option, interprets valid touch positions relative to the projected cursor, scans selectable tiles, optionally performs edge wrap scans and invokes the callback gate, plays sound6 for changed position and synchronizes map-control cursor coordinates. No search/control-flow/type fix is proposed.

020a07e0 `MapCursor_SetWrapEnabled` stores the exact byte controlling wrap scans for newly pressed directions. 020a07f0 `MapCursor_SetMoveCallback` stores the callback invoked by those new directional moves when wrap handling is enabled; a zero result rejects the move. This is not claimed to be called on every movement or only after an edge wrap actually occurs.

020a0670 `MapCursor_SetSuspended` normalizes its input into suspension byte+3. That byte blocks draw/input. For a nonzero byte it also calls existing 020904b4 with zero; the additional map flag is preserved and remains unnamed. 020a0788 `MapCursor_GetMode` returns the global mode byte; it neither assigns every mode's semantic label nor reaccepts the canonically dropped setter.

020a06a0 `MapCursor_GetTilePosition` returns optional tile X/Y through first/third outputs and obtains the middle value from the existing tile-height query02090250. That query supplies the height byte consumed by Map_TileToWorldPosition through02090384/02092234; slope/extra-surface flags remain unresolved. Output order, signed tile-byte reads and nullable outputs stay exact. 020a06e4 `MapCursor_SetTilePosition` writes byte X/Y and synchronizes the map-control tile. Native0x766 /020d98a8 `BattleScriptNative_SetMapCursorTilePosition` decodes two values, truncates both to bytes and calls that proven setter.

020904ec `Map_SetCursorTile` writes map-control bytes+7/+8. Both live cursor input and global cursor setter use it. 0209050c `Map_GetCursorTile` returns exactly that pair only when Map_IsTileDataReady succeeds; real battle selection callers use this same selected tile. The setter returns1 without the getter's readiness guard.

020a0708 `MapCursor_GetScreenPosition` projects the global selected tile and subtracts current map-view X/Y into optional outputs. By contrast 0208a5f0 `Map_ProjectTileSurfacePosition` takes caller tile X/Y, obtains world coordinates through the existing map-height sampler, calls scalar Map_ProjectWorldPosition and adds the existing depth adjustment only when the depth output is nonnull. This is distinct from named Map_ProjectTilePosition, which takes an explicit tile height. Original ARM preserves incoming tileX in r3 into the sampler, forwards world X/Y/Z into scalar projection and retains the optional-depth branch. No terrain cell encoding, interval or extra flag meaning is assigned.

## Excluded work

`script_extra_09_unresolved.tsv` records unsupported leads. In particular the canonically dropped 020a0798 setter, its additional map flag, native mode toggle020d986c, unit statuses/group category, terrain formats, mixed shared globals and the unit-list replacement mode remain unresolved. The pass retains54 supported names and one reviewed extent drop.

## Post-snapshot math_locals_01 reconciliation

Parent applied 264 scoped bindings across30 earlier Script07 owners after the initial freeze. Exactly five frozen dependencies changed: the three/four-point battle camera wrappers, their two curve initializers and CameraCurve_Update. None is a Script09 candidate owner. For every changed dependency the frozen SHA256 equals the scoped manifest base SHA256, current SHA256 equals its proposed SHA256, and applying the recorded identifier-token edits to the frozen bytes reproduces current source exactly. Every one of the30 scoped current owner hashes also equals the proposed manifest hash. The other387 frozen sources remain byte-identical. `script_extra_09_post_math_locals_01.json` preserves this reconciliation. Original snapshots and output TSV/hash are unchanged; the cursor name still claims only the28-byte core and leaves its trailing four-byte gap unclassified.

## Review14 extent correction

Only the0213163e X-center row changed: its final name is blank and decision is drop, while the proved2-byte scalar and4 unclassified bytes are retained as a follow-up. All54 other rows are byte-for-byte unchanged. `script_extra_09_review14_revision.json` preserves the exact old/new row and both TSV digests. No production files or original snapshots changed.

## Complete-symbol bounds recheck

Review14 corrected its initial anonymous-only X-center interval calculation: named gUiWindows at02131644 is the actual next symbol, so0213163e spans6 bytes, with2 proved scalar bytes and4 unclassified. The conservative drop remains. All accepted Script09 globals were rechecked against every main configured symbol, named and anonymous: Y center2/2bytes; cursor core28/32bytes with4 explicitly unclassified; bob table24/24bytes; sword texture key16/16bytes. `script_extra_09_global_bounds_recheck.json` records exact successors and method. The X proposal remains blank/drop, and no production or original snapshot was edited.

## SDK leads

```tsv
func	func_02003348		drop	Empty initialization body and game boot position do not independently establish original FX_Init identity; unlike the accepted hooks no complete primary caller binds the name.
data	data_0211b9b0		drop	Configured interval combines a pointer with unrelated test arrays; an interior reference does not establish ownership of the whole interval.
data	data_02119420		drop	The 84-byte interval holds three descriptors; pointer-consumer recognition alone does not prove one owned primary record or array extent.
data	data_0212199c		drop	Primary root-heap list model covers twelve bytes but the configured interval is thirty-six; remaining ownership is unproved.
data	data_02124224		drop	Primary sound-player array accounts for 1152 bytes while configured interval is1156; unresolved trailing ownership prevents whole-array naming.
data	data_021189e8		drop	The 1792-byte configured table interval combines roles; an interior table match does not establish whole ownership.
func	func_02018b5c		drop	No complete matching primary implementation and signature established for this remaining runtime entry; inspected nonmatching Mathlib variants cannot transfer their labels.
```

## Script leads

```tsv
symbol	evidence_gap_or_supported_followup	next_lead
func_020a0798	Canonical dropped setter remains excluded; cursor ownership/mode byte are now proved but additional map-flag contract is not.	Trace020904b4 and all bit2 map-control consumers before superseding the canonical drop.
func_020d986c	Toggles cursor mode4/0 then clears a map flag; overall contract still incomplete.	Resolve actual mode/map flag behavior with complete map render/input consumers.
func_020904b4	Map-control bit2 purpose remains uncertain despite cursor callers.	Read complete bit consumer and state-transition model.
func_020d9a68	Mode0 sort/center is proved, but mode1 replaces unit list from unclassified query.	Resolve020d99a8/020bb9e0 query source and retain original first-zero truncation quirk.
func_020d99a8	Filters external query by opaque unit property and includes the first zero in returned count.	Establish actual query category before naming the whole helper; comparator alone is accepted.
func_02087ce0	Records unmatched palette offset after testing a tracked array; overall pending-state purpose remains unknown.	Audit palette-transfer lifecycle without calling it dirty/upload/invalidation merely from one write.
data_0212f048	Mixed record has two graphics heap pointers and scratch allocator upper bound.	Do not name whole object as only texture/palette descriptors; establish complete third-word ownership first.
func_020a19f0	Linear scratch helper returns unchanged current pointer on exhausted request; intended failure contract remains ambiguous.	Find all original callers and backing storage protocol before choosing allocator API name.
func_020d9760	Opaque actor flag0x40 mutation.	Trace real producer/consumer meanings rather than naming unit status.
func_020d97c0	Another opaque actor mode wrapper.	Resolve0205967c and actual flags before accepting.
func_020d8990	Context bit4 predicate remains unnamed.	Trace all context writers and script consumers.
func_020d89ac	Neighboring context bit5 predicate remains unnamed.	Audit independently of bit4.
func_020d90a4	Projects decoded coordinates but discards results.	Need real observable script contract, not intended query speculation.
func_020d7a9c	Waits on battle field whose subsystem is not established.	Trace allocation/update/destructor and actual script callers.
func_020d8570	Task increments shared counter but complete timer/event ownership is unproved.	Audit020d7318/data_02131634 lifecycle.
func_02065d94	Predicate for five linked actor instances has no proved gameplay category.	Use actual unit/resource definitions; do not guess giant/selected/shadow.
func_02092234	Sampler's overall tile-world role is established but specific surface/slope fields remain unresolved.	Keep terrain flags anonymous while naming only proven high-level projection pipelines.
func_0205934c	Group animation-rate flag setter changes a different primary flag than linked instances.	Resolve complete update-loop behavior and preserve discrepancy before assigning a rate-mode name.
func_02059428	Paired animation-rate flag wrapper has conditional group semantics.	Do not label an animation speed or suppress mode without proving all primary/linked effects.
data_0213163e	Review14 drop:two-byte X-center scalar proved but configured6-byte interval ending at named gUiWindows leaves4bytes unclassified.	Require whole-interval ownership evidence or separately reviewed bounded-symbol solution; keep final name blank.
```
