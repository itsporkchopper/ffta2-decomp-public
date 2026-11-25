# Name Entry helper and control functions

Twenty-one independently reviewed names identify focus, layout, input and
window helper operations. The review preserves the original raw selectors,
the distinct input gates, and both hidden operand chains. The prior deferred
owners remain recorded in the exact metadata.

---

# Name Entry follow-on helpers

Twenty-one conservative whole-function candidates,zero globals andzero function-level holds among the selected21. The original25 deferred rows remain immutable metadata observations; twelve of those were later read only as certified receivers/callers and are not new naming decisions. Raw selector/flag/table and lifetime domains remain explicit leads in unresolved.json.

The complete set is58 registered C models:21selected +31priorNameEntry models -10overlap +12fresh receivers +1exact prior CharaMake receiver +3fresh incoming callers. The current21 and12 receipts were rechecked before body analysis. The prior31 exact source composition is measured through the applied24 aliases,not inferred from old function names. All37 configured incoming sites have a complete source caller in this set. Original all21 image hashes,58 complete owner envelopes and296 distinct outgoing ARM/literal words are pinned. Overlay-qualified targets and ambiguous destinations are retained.

## Functional contracts

- **NameEntry_PollChildDestruction** (func_ov012_02134124): ReturnsNULL forNULL; returns the same child while raw completion bit3 is clear, otherwise calls UiObj_Destroy and returnsNULL. Main stores the returned pointer during sequential child teardown; no Boolean return or all-child completion guarantee.
- **NameEntry_RequestWindowDestruction** (func_ov012_02134164): Destroys immediately when raw completion bit3 is set; otherwise requests the existing close flags when needed and sets deferred-destroy bit4. NULL is a no-op; exact flag ordering and deferred path stay unchanged.
- **NameEntry_SetKeyboardFocus** (func_ov012_021346e8): A -1 in either coordinate clears the three stored focus values; other valid signed row/column indices set both and their linear index and invoke the existing list-position helper. Preserves lower/upper guards and does not promise scroll/input completion.
- **NameEntry_GetKeyboardGridDimensions** (func_ov012_02134d18): Copies raw byte+87 and+88 into optional u32 output pointers, as consumed as row/column counts by the actual grid input/focus paths; adds no dimension validation or signedness repair.
- **NameEntry_GetKeyboardMessageId** (func_ov012_02134d34): Bounds-checks signed row/column against the two grid count bytes, then returns row*columnCount+column plus the message base selected by two raw layout indices; invalid coordinates return0xffff. Raw table indices/u16 wrapping remain.
- **NameEntry_SetLayoutSelectorFocus** (func_ov012_02134fb8): Stores a signed focus index below3 and refreshes the three-choice layout selector visuals. Negative values are preserved rather than restricted to-1; current selected layout byte is not changed.
- **NameEntry_SetActionFocus** (func_ov012_02135514): Stores a signed focus index below2 and refreshes the two-action visuals. Original negative values and missing lower/NULL guards remain; action execution remains controlled by parent handlers.
- **NameEntry_SetActionInputBlocked** (func_ov012_0213552c): Assigns the low bit of the supplied value to the action input gate and refreshes action visuals; the complete action input handler returns when that bit is set. NULL guards only the store, not the following refresh.
- **NameEntry_SetActionAlternateVisual** (func_ov012_02135554): Sets or clears indexed bit1<<i based on nonzero input and refreshes action images; the renderer uses that bit only to choose the alternate element-ID pair. This is not an action-input disable operation; unbounded shift and NULL behavior remain.
- **NameEntry_SetTextSlotFocus** (func_ov012_02135af8): For a signed index below capacity, stores remembered focus and updates the byte cursor only when nonnegative. No lower bound is added; focus-1 remains the input-handler sentinel.
- **NameEntry_GetTextSlotCount** (func_ov012_02135c98): Returns byte+85 used as the slot loop/display count. This is not entered-character length; initialization can set it to9 even when slots contain the raw blank marker.
- **NameEntry_GetTextCursorIndex** (func_ov012_02135ca0): Returns byte+87 used by text write/delete/navigation as the current slot cursor; no validity or remembered-focus guarantee.
- **NameEntry_HasNonBlankSlot** (func_ov012_02135ca8): Scans the first byte of each indexed two-byte slot and returns1 when it differs from raw blank marker1, otherwise0. The exact classifier is equality-to1; zero or other values count as nonblank, with no text validation.
- **NameEntry_SetInputBlocked** (func_ov012_0213624c): Writes the supplied low bit into the four nonnull interactive child gates, using the action refresh setter for that child. All four actual handlers return when gated; this doesnot disable global hardware polling or infer wider flag policy.
- **NameEntry_SetKeyboardVariant** (func_ov012_021362d0): On a changed raw secondary selector, forwards it to the keyboard variant updater through physical r1 despite the one-operand C declaration, refreshes existing child state/action visuals, plays sound1 and stores the byte. No language/case meaning or new bounds guarantee.
- **NameEntry_SetKeyboardLayout** (func_ov012_0213633c): On changed raw primary selector, updates the keyboard and three-choice selector children, invalidates existing list state and stores the byte; applies the existing table limit to the secondary selector and may reset it. No alphabet/language interpretation.
- **NameEntry_BeginCommitMessage** (func_ov012_021363e0): Builds the existing message config for raw mode0/1, creates and starts the pending message object, stores its pointer, clears the signed result, gates child input and enters raw state3. Preserves zero-C-operand physical-r0 opener and commit-before-message ordering.
- **NameEntry_RefreshActionAvailability** (func_ov012_021364c0): Sets parent delete/commit gate bits from the actual slot-count/nonblank predicates and forwards their inverse to the two action visual flags. Doesnot validate persistent text or alter callback policy.
- **NameEntry_HandleLayoutSelectionRequest** (func_ov012_0213669c): For exact command0x10000005 and a requested value unequal to stored primary selector, forwards its low byte to the layout setter; all other requests are ignored. Comparison-before-truncation remains unchanged.
- **NameEntry_SetInputFocus** (func_ov012_021366c0): Routes one packed or scalar focus value to selected group0..3 and -1 to the others, then stores the raw group byte. Unsupported groups still clear every child focus and are stored without validation; mixed prototypes remain.
- **NameEntry_NavigateInputFocus** (func_ov012_02136760): Routes a cross-group focus request through existing grid dimensions, static boundary tables and cached positions, applies the result and plays sound8 on its accepted path. Preserves raw direction/group values, truncation, unchecked tables and partially undefined unsupported branches.

## Bounded interpretations

Keyboard layout/variant are operational names for the two existing keyboard-table selectors; no alphabet,language,case or gameplay value is assigned. The row/column dimensions have direct producers in34924 and consumers in the grid input/focus code. Focus setters retain sentinel/negative behavior and no validation is added.

The action visual-mask setter only selects an alternate element-ID pair in35420. It doesnot suppress35588 input. The separate action input gate does suppress that handler,while the aggregate setter forwards lowbit gates to keyboard,selector,actions andtext slots. No Boolean normalization or global hardware disable is inferred. Parent action availability follows the actual slot-count and first-byte blank-marker tests. Marker1 is directly established by the complete classifier and existing blank initialization/deletion; arbitraryzero bytes still count as nonblank.

The pending commit operation creates a0xe4 UiObj,starts the existing message transition,stores it,clears the signed result,gates children andenters3. It doesnot commit conditionally on the later response: the already-named TryCommitText writes metadata before this function. Prototype omissions are preserved. Original362d0 forwards physicalr1 into346a4 despite the one-C-operand declaration; original363e0 preserves constructorr0 acrossSTR into the zero-C-operand message opener. No types,expressions,control,arrays or ABI are repaired.

## Source,namespace and chronology

The exact21 table is byte-identical to early44180f02. Static simultaneous substitution affects32 complete C containers and92 identifier tokens with exact inverse and unchanged all other bytes;21 registered C paths move and no sidecar is involved. All affected containers are within the58 full models. Current canonical/registry target rows are absent,all21 module tables are pinned,and future names/paths pass exact and casefold collision checks.

The metadata-only first planning guard expected old24 names while they were still projected. Root then completed both reviewed cohorts: its applied24/native receipt is preserved with the old helper and explicit additive stage correction. No metadata target/body was silently relabelled as formerly landed. The initial55 semantic/ROM capture stays immutable. During final closure,its live namespace guard stopped before adding the last3 callers because Root appliedTitle14. The separate583d stage proof composes the exact14 accepted aliases over the frozen inputs: onlyOV010 symbols/delinks change,61 other namespace files are byte-exact,and all58 model sources are disjoint/unchanged. CurrentTitle14 namespace inputs are used only in final current collision checks.

Two inline receipt-schema inspections used the other known schema and stopped before their respective new body output; actual source_sha256/brief versus sha256/log keys were then verified. No proposed/compiled variant arose. Only two read-only original-ARM disassembly windows were executed;provenance.json pins that executable and the actualPython3.9 runtime. No compiler,Clang/native,shared-cache,Git,configuration,documentation or production write was performed. Root’s completed9dec gate notice applies to the settled24 baseline;Title14 is a separately applied/native-matched stage and no new full gate is inferred here. Independent final semantic approval and Root application/gate are pending for these21 names.

---

21 supported author candidates,0selected function holds,0globals;old25metadata deferrals unchanged. Complete58/296unique outgoing words/37incomingcaller sites. Static32C/92identifier edits/21moves exact inverse,all affected containers captured. Final table equals early44180f02. Separate Title14 stage proof preserves initial55 namespace and current nonoverlapping changes. No compiler/native/proposed C variants. Independent approval pending.

---

PASS: approve exact21 function aliases in reviewed.tsv,unchanged from early44180f02. No name/reason correction,drop,global alias,field/type/layout/ABI repair or canonical exception. Root retains application/native/full-ROM verification.

All21complete owner bodies and decisive keyboard/layout/action/text/parent/message receivers support their whole-operation names. Current certified58source/envelope closure is exact:21selected+31prior−10overlap+12freshreceivers+1exact prior list receiver+3fresh incomingcallers. The prior31sources independently compose the accepted24aliases. All21original images,58envelopes,296outgoing physical words and37selected incoming sites match. All37incoming sourcecallers and32affected C files belong to that58-model closure;the physical union is296sites,not296+37distinctsites.

Focus operations preserve -1 sentinels,othernegativevalues,upper-only guards,packed/scalar argument differences and unsupported/uninitialized navigation branches. Keyboard layout/variant denote operational table selectors only;no alphabet/language/case policy. Request compares full input before byte truncation. The slot-count getter is not entered-character length. Blank classification is precisely firstbyte==1;zero counts nonblank. Neither input blocking nor action availability validates persistent text.

Alternate action bits choose a different element-ID pair;they do not block action input. The independent action gate lowbit is checked by the complete action handler. Aggregate blocking writes the lowbit into all4nonnull interactive children while retaining global hardwarepolling and early polling order. Parent delete/commit bits and inverse visualmask operations retain signedbit behavior and original partial structures.

BeginCommitMessage follows existing metadata commit,not conditional acceptance/rollback. It constructs and stores the pending object,then passes physicalr0 to the zero-C-operand opener,clears signedresult,gateschildren and enters rawstate3. Variant updater keeps incoming physicalr1 across its one-C-operand declaration. Complete original ARM windows and independent decisive word checks confirm both omissions. No prototype/type/callback/NULL/shift/division repair is introduced. Destruction poll returns child-orNULL,notBoolean/allchildren completion;deferred and immediate paths remain exact.

Independent simultaneous identifier projection is exact forward/inverse for32C/92tokens/21moves and matches author hashes. Allnonidentifier bytes and existing declaration/layout/control/prototype/macro behavior remain unchanged. Current9958symbol namespace and canonical/registry target absence are bound to frozen metadata;no historical drop is reopened. Original46deferred and25remaining-deferred tables remain exact,including support-only bodies that gain no alias here.

All203author inventory hashes/sizes and enclosing/dependency pins pass. Initial55capture and its stage are preserved. Root’s disjointTitle14 application is composed exactly over the2changedOV010configinputs;theother61namespaceinputs remain exact and all58models are unaffected. Author’s failed pre-caller namespace guard is retained. Independent initial55checker also stopped at the first affectedC outside55 (session97574exit1,beforeproofoutput);the adapted58metadata checker passed87955exit0,withoutcompiler/native/graphsourcevariant. This closes evidence coverage,not a code change.

No compiler,Clang,native,cache,asm_ref,Git,production,configuration or docs writer was used by this reviewer. All writes are ignored review evidence.
