# Save Menu slots and save-record operations

Twelve overlay 009 functions now have names supported by their registered
source and original call sites. Three related helpers remain unnamed.
The fatal read-error paths still stop in the error display loop.

All 15 affected functions matched. The slot-rewrite function retains
the existing `2.0/sp1p6` compiler override under
`SaveMenu_RewriteSlotWithFlags`. The [reviewed table](save_menu_recon_01_independent_sdk_reviewed.tsv)
and [native receipt](save_menu_recon_01_native_receipt.json) record the exact inputs
and applied results.
The [full ROM gate](save_menu_recon_01_gate.json) passed at `8b605801` and
a direct byte comparison succeeded.

## evidence.md

Read-only author proposal for12 ov009 Save Menu functions. This is a semantic naming packet, pending independent review and Root mechanical/integration checks. It authorizes no application itself and claims no new full ROM gate.

The initial15-owner metadata pack had no source bodies (--lines0). Root then certified all12 selected current briefs,11 requested support briefs and3 backend briefs. Three previously accepted Save Menu anchors are byte-exact to the retained ui_extra02 source copies. Actual complete union29=12selected+3accepted anchors+14support, covering all15 affected C files. No other bodies were read as new targets and no compiler/AST/native cohort was run by this author. The3 thinner ov009 helpers remain support-only, not named/dropped decisions.

All12 full original owner envelopes and299 unique selected incoming/outgoing physical reference words were checked against original module images. The completed29-model closure independently checks411 outgoing words and retains complete original disassemblies; these are distinct set metrics. All21 original-image digests remain exact. Existing extern prototypes, callback declarations, original structures/padding/partial views and bugs stay untouched. This packet contains no proposed C files or hypothetical AST proof; Root owns rename validation and native/integration checks after independent semantic approval.

The two directory-write wrappers0210d770/0210d828 are void in their C definitions but callers inspect physical r0. Actual original ARM calls0210d16c with BL and immediately POPs registers excluding r0, retaining its status. This is not a tail-B sequence. An initial postcapture metadata guard incorrectly expected tail-B and failed before output; the original helper remains captured, corrected BL+POP proof passed with no compiler or source variant.

Error receiver0210dd04 disables Pad and Touch, calls its message routine and loops through task callback forever. Consequently34168/341e0 nonzero-flag branches do not reach their later progress/summary writes. Nonfatal paths preserve the existing notification ordering and unchecked indexing. Neither error codes nor raw menu selectors are assigned enum/gameplay meanings.

3456c reads an existing stored payload into the second buffer, mutates buffer-relative bit14 and summary0x8000, re-encodes it and writes payload/directory; it is not a save of current live RAM. Source x<0 indexing paths, generation arithmetic and underdeclared callbacks remain unchanged.34a5c validates only the selected directory, with no fallback; out3 is checksum subcode3, other invalid cases can leave out0. It clears three flags but populates only two summary bodies. No universal initialization or valid-index promise is made.

34248 operates on two20-byte metadata arrays, replacing values at/above a u16 getter limit with2. The limit's broader domain and byte arrays' gameplay meanings remain opaque.32fc0 separately sanitizes its copied row text and terminates byte19 while preserving raw bit/visibility rules.349a4 requests message opening, waits for raw state2 and returns its handle; no unsupported meaning is given to its signed argument or state numbering.

All selected old names are absent from canonical decisions and registry aliases; no prior drop is reopened. The exact accepted three anchor rows and gSaveMenu row are retained in history/current_decisions.json with full current canonical/registry copies. The initial prior-row audit found no direct selected proposal/drop in32 unique historical TSV payloads or any selected-owner hit in44 durable binding maps. Complete discovery inventory appearances are observations, not accepted bindings. Proposed names are unique across current config/source/header tokens and casefold destination paths.

Early metadata-only sealer path guards and one-word reason narrowing (s16 placement argument→s16 argument) are preserved. No production, Git, cache, compiler, native or asm_ref writer was used. Source snapshots/binary ROM slices/read-only disassembler outputs are confined to this ignored folder.

- `func_ov009_02132fc0` → `SaveMenu_UpdateSlotRow`: UiList item callback installed by0213350c updates visibility, numbers and sanitized20-byte text from indexed40-byte slot summary; preserves raw0x400000/h20 branches, early display gate and duplicate hide call.
- `func_ov009_0213350c` → `SaveMenu_HandleWindowMessage`: Callback installed by02133684 handles message1 layout/list construction and row callback,5 hit registration,4 unregistration/text-panel hide and8 descendant update; raw selector-dependent header choice and missing NULL guard stay exact.
- `func_ov009_02133684` → `SaveMenu_Initialize`: SaveMenu_Main setup allocates two0x3408 buffers plus0x264 context, starts4 tasks, loads UI/audio, creates the menu window and yields through load waits before returning the existing backup/lock-result predicate.
- `func_ov009_021339fc` → `SaveMenu_Shutdown`: SaveMenu_Main teardown fades/unloads audio, releases backup lock, requests/waits for UI destruction, kills4 tasks and releases graphics/resources/buffers/context; raw mode branch and uncleared freed globals remain.
- `func_ov009_02133bcc` → `SaveMenu_SelectSlot`: Load/write callers use its pad/touch selection result: keyboard wraps two slots, touch follows original hit rules, mode1 accepts without populated flag and cancel returns-1; preserves input/sound/yield ordering and no extra index validation.
- `func_ov009_02133ddc` → `SaveMenu_HandleWriteError`: Write/rewrite failure path closes the supplied message object, clears context+0x2c then invokes0210dd04 with0x90a7; that receiver disables pad/touch and yields forever, so this path has no guaranteed return.
- `func_ov009_02134168` → `SaveMenu_CloseAndHandleSlotReadError`: Load failure wrapper closes its message first; nonzero flag invokes nonreturning0210dd04 before later writes, while flag0 clears+0x2c, displays0xcb83 using slot+1 and clears that summary flag.
- `func_ov009_021341e0` → `SaveMenu_HandleSlotReadError`: Read/validation error handler has the same conditional nonreturning fatal message versus flag0 progress reset, slot+1 text/report and summary invalidation as02134168, without closing the supplied object; unused argument stays unused.
- `func_ov009_02134248` → `SaveMenu_SanitizeMetadataByteArrays`: After a successful load, replaces bytes >=020845d8 u16 limit with2 in the two20-byte metadata ranges+0x18 and+0x2c; preserves unused main-block getter and adds no terminator or interpretation of the limit.
- `func_ov009_0213456c` → `SaveMenu_RewriteSlotWithFlags`: Selects and reads a slot, sets buffer-relative bit14 and summary0x8000, re-encodes0x3408 payload and writes replacement payload/alternating directory before refreshing summary; raw flag meanings, unchecked x indexing, error loops and physical-r0 returns remain.
- `func_ov009_021349a4` → `SaveMenu_OpenMessageWindow`: Copies the requested u16 message record, constructs/requests opening its window, yields until raw object state2 and returns its handle without destroying it; s16 argument and original flags remain.
- `func_ov009_02134a5c` → `SaveMenu_LoadSlotSummaries`: Reads two directory blocks, chooses/validates one, maps logical slots0/1 to physical records and copies36-byte summaries into40-byte display entries, then initializes selection/display gate; raw output0/3/4 and partial third-entry clearing remain.

## proposal_report.md

12 high-confidence proposals,0 new globals,0 held among the chosen12. Three metadata-deferred helpers remain support-only. Exact table and original source/ROM proof hashes are in final_metadata.json; independent semantic verdict and Root operational checks remain pending.

- `func_ov009_02132fc0` → `SaveMenu_UpdateSlotRow`: UiList item callback installed by0213350c updates visibility, numbers and sanitized20-byte text from indexed40-byte slot summary; preserves raw0x400000/h20 branches, early display gate and duplicate hide call.
- `func_ov009_0213350c` → `SaveMenu_HandleWindowMessage`: Callback installed by02133684 handles message1 layout/list construction and row callback,5 hit registration,4 unregistration/text-panel hide and8 descendant update; raw selector-dependent header choice and missing NULL guard stay exact.
- `func_ov009_02133684` → `SaveMenu_Initialize`: SaveMenu_Main setup allocates two0x3408 buffers plus0x264 context, starts4 tasks, loads UI/audio, creates the menu window and yields through load waits before returning the existing backup/lock-result predicate.
- `func_ov009_021339fc` → `SaveMenu_Shutdown`: SaveMenu_Main teardown fades/unloads audio, releases backup lock, requests/waits for UI destruction, kills4 tasks and releases graphics/resources/buffers/context; raw mode branch and uncleared freed globals remain.
- `func_ov009_02133bcc` → `SaveMenu_SelectSlot`: Load/write callers use its pad/touch selection result: keyboard wraps two slots, touch follows original hit rules, mode1 accepts without populated flag and cancel returns-1; preserves input/sound/yield ordering and no extra index validation.
- `func_ov009_02133ddc` → `SaveMenu_HandleWriteError`: Write/rewrite failure path closes the supplied message object, clears context+0x2c then invokes0210dd04 with0x90a7; that receiver disables pad/touch and yields forever, so this path has no guaranteed return.
- `func_ov009_02134168` → `SaveMenu_CloseAndHandleSlotReadError`: Load failure wrapper closes its message first; nonzero flag invokes nonreturning0210dd04 before later writes, while flag0 clears+0x2c, displays0xcb83 using slot+1 and clears that summary flag.
- `func_ov009_021341e0` → `SaveMenu_HandleSlotReadError`: Read/validation error handler has the same conditional nonreturning fatal message versus flag0 progress reset, slot+1 text/report and summary invalidation as02134168, without closing the supplied object; unused argument stays unused.
- `func_ov009_02134248` → `SaveMenu_SanitizeMetadataByteArrays`: After a successful load, replaces bytes >=020845d8 u16 limit with2 in the two20-byte metadata ranges+0x18 and+0x2c; preserves unused main-block getter and adds no terminator or interpretation of the limit.
- `func_ov009_0213456c` → `SaveMenu_RewriteSlotWithFlags`: Selects and reads a slot, sets buffer-relative bit14 and summary0x8000, re-encodes0x3408 payload and writes replacement payload/alternating directory before refreshing summary; raw flag meanings, unchecked x indexing, error loops and physical-r0 returns remain.
- `func_ov009_021349a4` → `SaveMenu_OpenMessageWindow`: Copies the requested u16 message record, constructs/requests opening its window, yields until raw object state2 and returns its handle without destroying it; s16 argument and original flags remain.
- `func_ov009_02134a5c` → `SaveMenu_LoadSlotSummaries`: Reads two directory blocks, chooses/validates one, maps logical slots0/1 to physical records and copies36-byte summaries into40-byte display entries, then initializes selection/display gate; raw output0/3/4 and partial third-entry clearing remain.

## Independent review

All12 exact proposed names are approved;0fix/0drop and0new globals. The blind12-owner contracts were frozen as58edc73e before reading the author table. Initial blind29 and author29 are different sets: independent32 is blind29 plus three accepted current-byte-identical callers; the author29 is fully contained. No compiler, AST, native, asm_ref, Git mutation or production write occurred.

All160 author inventory entries and core pins were rehashed. Independent original-ROM checks cover32 complete envelopes,21 images,299 distinct selected incoming/outgoing words and419 all32 outgoing words; the author's411 belongs to its29-model set. Ambiguous main-to-overlay references remain alternatives rather than certified callback callers. Actual symbol substitution affects15 ov009 C files/54 identifiers and12 source moves; inverse and all nonidentifier text are exact. No extra callbacks, data aliases or fields are renamed.

The error receiver disables pad/touch and loops indefinitely. Nonzero flag branches in34168/341e0 do not reach later clears. They differ by closing the message first versus retaining the unused secondformal. These routines clear cached row presence, not physical save files.

The rewrite consumes existing storedpayload, changes bit14 atbuffer+0x269c and summary0x8000, formats0x3408 thenwrites record at0x1b8+record*0x3408 andalternate directorycopy of0xdc atcopy*0xdc. It doesnot save current RAM or promise atomicity/recovery. The void-C d770/d828 helpers call the writer with BL thenPOP excludingr0; their physical results remain consumed unchanged. Directoryselection iscounter-only withties selecting1, andonlychosen copy isvalidated; no fallback or uniform error enum is inferred.

Review reasons clarify OS lock-ID release, raw metadata limit and precisebitmap address without changing any name. Keep the0x3400/0x3408/0x1b8/0xdc sizes,partial third-row flag clear, original unchecked expressions, callback types andraw modes/flags. The3456c compiler override must retain2.0/sp1p6 under itsnew name.

The broader historical pool is508 unique contents: an advanced live canonical representative was replaced only by an existing exact old snapshot. Current canonical/registry and old raw payloads havezero direct selected target decisions; no prior drop isresolved. A metadata schema guard stopped before proof output because complete_models is a count, not rowlist; corrected typed schema passed without compiler/source replay. Original author files and all peer blind/core receipts remain immutable.
