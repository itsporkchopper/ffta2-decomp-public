# Auction bindings and item-selector/shop naming evidence

Twenty-first checkpoint: 50 function names and 119 scoped bindings across 28 Auction functions. Types, layouts, declarations, expressions, control flow and original ABI quirks remain unchanged. No historical drop is resolved; the original 2425 ledger rows are preserved byte-for-byte.

## Shared item-selector, shop, quantity, help and display operations

# Game extra 06: shared item menus, selectors, text and BG layout

50 function decisions, zero globals; all keep. Twenty concrete unresolved leads are retained separately. No production source/config/docs/tool edits, Git mutations or builds. Current discovery source authority is the naming worktree at checkpoint 15e92cf9 plus the exact EFX42/191 and Menu34/217 scoped patches. Final namespace authority is the parent's later stable notification: those two scopes followed by all 80 accepted Game05/Auction substitutions and file moves from `landing20_verified.tsv`. Parent subsequently confirmed committed naming HEAD `ba33c232` (source `92dbe330`, tools `e3f39219`, documentation `ba33c232`), with every source/config/registry/history byte unchanged from that stable notice. Final snapshots and checks use this committed naming checkpoint.

## Evidence and uncertainty checks

All selected matched C bodies were read, along with actual callers, registered callback/resource tables, inventory mutations, framework constructors, message/text helpers, current allocator definition and the original main ROM. Resource strings and callback identities are actual evidence, rather than meanings inferred from neighboring addresses. No SDK/API alias is assigned in this pass; hardware setup remains a game-level BG operation name.

The preferred range initially contains 138 entirely fresh candidates after excluding every canonical decision, including drops, the registry and every accepted queued output. The coherent accepted family is shared item-menu UI, its category/list/help/quantity panels, the item-selection widget children and generic modal/BG setup. The earlier top-level pub/clan coroutine, atlas/range-only classifiers and unnamed option getters remain leads.

Initially uncertain: whether buy/sell labels are actually established. Confirmed by the original `02108e84` transaction branch: mode zero computes `-buyPrice * quantity`, passes that delta to the funds display/update, and adds the positive quantity through the inventory mutation helper. Mode one computes positive sale-price credit and sends negative item quantity to that same helper. The inventory helper updates a matching item's signed count, clamps it to 0..99 and removes an empty record. Thus purchase/sale prices and list runners have operation-level proof; no game category or modifier condition is guessed.

Initially uncertain: whether mode two is an equipment-selection operation. Confirmed by its actual use of Unit_GetProperty(unit,0x25)[slot], the independently established five-item equipped array, per-item unit compatibility calls and the shared result/coroutine protocol. The compatibility selector/category values remain numeric. Module `ItemMenu` covers these actual shared buy/sell/equipment consumers and does not force Shop ownership onto the shared unit flow.

Initially uncertain: complete C ABI declarations. Refuted by three exact original ARM cases. The selector constructor preserves its pointer return despite a void owner declaration. Message opening forwards the just-created object ID into a no-argument extern declaration. The category predicate preserves the incoming item ID into its no-argument classifier declaration. These quirks are documented below and unchanged. No type or call repair is authorized by these names.

Confidence is high for the selected operations. All unresolved atlas entities, category labels, option meanings, saved item flags and complete global storage tails are excluded. A predicate may keep its original unusual behavior for invalid IDs; names do not normalize the code.

## Original and stable source preservation

`game_extra_06_discovery/` contains 593 immutable original source files and their manifest hashes. The first 138 fresh candidate files were captured before later namespace edits. The remaining directly relevant owners/callers/callees were captured from one in-memory source view to avoid mixing stages during graph capture. These originals already include the parent's two scoped patches where relevant; they are never translated in place.

The final validator rechecks both complete strict scoped packages: 42 EFX owners/191 bindings and 34 Menu owners/217 bindings, using each manifest's exact base/proposed hashes. It composes each proposal through the 80 authorized substitutions and filename moves and requires byte equality with its actual current source. Twenty Menu owners occur among the 593 discovery sources and equal the exact scoped proposed bytes; no EFX owner occurs there. For every discovery source, applying only the 80 authorized global substitutions/moves reproduces every current byte. Forty-seven dependencies change; no additional scoped, type, expression or behavior edits occur during this transition.

`game_extra_06_snapshots/` separately freezes 639 current sources/config/registry/history/header inputs. Every current snapshot hash and original discovery hash is checked again at completion. All 9,945 symbols across the actual module namespaces, including named/anonymous boundaries, are retained in the validation/ROM package. Each selected owner has its exact main ARM C extent, previous boundary, every contained symbol and next boundary. All 50 are complete registered C owners without an assembly source shadowing the selected C file. Overlay callers retain their qualified overlay namespace; a shared virtual address is never substituted for a main owner.

## Accepted operation families

The shared list coroutine creates linked category, item-list, help and quantity objects. Actual layout/resource strings around 0211e82c..0211e864 include `shop_menu`, `help` and `item_icons`; the resources are loaded through the real UI layout/resource pipeline. Shop overlay008 invokes the same selection widgets used by earlier pub/clan main UI. This establishes a reusable item-selection component while leaving unproved extended-item table entities unclassified.

Category handling builds eight tab pairs, shows only available categories, updates the selected category label and hit rectangles, and advances through available categories using pad or explicit touch-tab index. No category number is renamed to weapon/armor/loot or another guessed entity. Category rebuilding uses the actual available or owned item records and optional equipment compatibility, restores/clamps the selection/scroll and updates ItemInfo with the selected item.

The item-row draw callback consumes the selected item ID, copies its actual item icon/palette, sets the item-name message `id+0x2af8`, shows price/count values and applies the original unavailable-row styling. The list event handler installs that callback, allocates per-visible-row icon storage, routes pad/touch input, updates selected item state and releases the storage/texture on destruction.

The item help updater and formatter populate the actual message segments from `id+0x9858`, add item record type/attribute descriptions and assign the resulting strings into four help elements. They do not guess specific attribute, range, equipment or ability enum labels. The help event callback allocates/releases its original text buffer and manages the linked text panels. The formatter's mixed four/five-argument declaration views are retained.

The quantity selector callback displays the selected item icon and name, registers the actual touch rectangles, shows per-item price, quantity and their product, and sets readiness/destruction fields through UI lifecycle events. Its wrappers open the object, poll with the exact original delay counter, request closure, wait until destruction clears the owner pointer, return a touch region or update quantity. Polling names explicitly retain the existing counter side effect. No new null checks, bounds checks or numeric states are introduced.

Price and purchase/sale checks are justified by their actual transaction consumers. Purchase checks compare caller price to the saved funds value and owned count to 99. Sale checks use the actual sellability predicate and the passed quantity comparisons. The second compared count's gameplay subtype is not named. Sale price comes from the observed record price and modifier arithmetic; buy price comes from the observed table price and multiplier arithmetic. The saved-variable condition controlling 0.8/1.2 factors remains unnamed, without inventing a discount/perk label.

`0210a230` and `0210a298` allocate the same exact 0xa2c runtime owner, select the proven buy/sell mode, run the shared coroutine and free it. `0210a334` temporarily loads/releases shared UI resources around mode-two unit equipment selection. Its request helper records the actual unit and equipment slot and schedules that coroutine under the original shared-state guard. No synchronous completion guarantee or raw protocol enum is inferred.

The `ItemSelect` family uses a parent selector object with linked category/list/help children. Category selection updates the current tab and label; item flags are set/cleared by ID through the actual row table. List-content installation updates its item count, scroll and selected index and copies the original full sixteen-byte row descriptor despite the partial local declaration. List input respects its exact disable bit. Selected-item and first-visible-index getters consume the widget's actual indexing fields, including existing null/empty sentinels. The list-input setter also forwards the original enable value to UiObj_SetHitTestEnabled.

Selector item help uses the common item-description message offset and three successive text segments. Its parent refresh helper reads the actual selected child-list item into the sibling help panel. The parent event callback creates and destroys those exact children and their resource owner, and emits the actual result fields. The result consumer copies pending action/category/item, clears only the action byte and reports whether a result existed. Its guarded wrapper accepts only the real parent selector type and preserves all other UI-type results. No meanings are assigned to action values or item option masks.

The selector constructors pass original layout/row/parent/resource argument blocks to the actual UiObj_Create callbacks; stack offsets and lifetime are unchanged. The category/list event callbacks not selected in this output remain available as evidence, rather than being renamed without needing to force more rows into the group.

`MenuText_OpenMessageWindow` obtains the real message record, constructs the actual message-window object, optionally plays the caller sound and requests its opening. `MenuText_ShowModalMessage` disables the caller hit test, yields through task+0xc until actual message dismissal state five, destroys the window and reenables hit testing. It does not invent the unused second input's role or the numeric message-window option meanings.

`Bg_ConfigureSubLayout` directly calls GXS_SetGraphicsMode and writes sub-display/BG control addresses 0x04001000 and 0x04001008+n*2. Its cases configure priority, character/screen controls and display flags. It is display/BG layout setup, not a heap operation; the case numbers remain opaque. `SaveMenu_RunScene` loads actual overlay slot nine, calls the already established SaveMenu_Main, unloads the overlay, requests its u16 returned scene and then yields forever through the caller task callback.

## Original ROM and incomplete ABI proof

`game_extra_06_disasm.txt` is direct original-ROM objdump of all 50 configured function extents. The original main image SHA256 is `35c0a8507eb0ec8fc8b0b91796fe5ace0f49fc6a743d8d355060ad0138434330`. All 574 configured branch/literal relocations inside those extents were freshly decoded against current numeric config and agree exactly. The final validator repeats that decode and all decisive ABI words; the evidence does not rely on a rebuilt binary or a compiler build.

- **0210ce04 hidden return:** 0210ce34 is BL main UiObj_Create (020b1cfc); 0210ce38 restores SP and 0210ce3c pops PC. Nothing overwrites r0 after the creator. Actual callers consume the returned UI pointer despite the owner's void C declaration. `ItemSelect_CreateWindow` reflects that original ABI without changing the declaration.
- **02106fdc implicit object ID:** 02107080 calls Obj_CreateMessageWindow; 02107084 saves its r0 object ID into r4 without changing r0; 02107088 calls actual Obj_RequestOpenById(id) despite the local no-argument extern/call. 0210708c restores r4 into return r0. Opening and returned-ID semantics are proved by both sides, not guessed from instruction placement.
- **02108450 implicit item ID:** 02108454 saves category r1 and 02108458 saves item ID r0 without changing r0; 0210845c calls the real classifier with that item ID still in r0 despite a no-argument prototype. The classifier remains an unresolved category-label lead; this pass names only the established item-list predicate.
- **0210ad1c extra caller operand:** its actual matched owner has four arguments, while 021077b0's declaration/call supplies a fifth literal 0x3e. These conflicting source views are preserved; no buffer/prototype/unused-operand repair is included.
- **0210b8fc partial descriptor:** the original 0x10-byte copy is preserved although the local M declaration exposes fewer fields. No trailing bytes are assigned an invented role or converted into a new structure.
- **Unused inputs:** purchase-check input one and message-window input two remain unused exactly as declared; the names do not invent an item-ID validation or flag meaning for them. Save overlay slot nine remains an absolute configured value, not an address dereference.

The actual allocator definition was independently reread: `Mem_AllocFromHeap(heapId,size,unusedParameter,fromFront)` ignores its third operand. It uses signed alignment +0x20 by default and -0x20 when the fourth operand is zero, then forwards that exact value to NNS_FndAllocFromExpHeapEx. Literal third operands four/five in UI constructors are not alignment and are not interpreted as allocation direction. All original operands remain exact; the function name proposals do not introduce an allocator claim.

## Supported layout for later scoped work

The dynamic item-list runtime allocation is exactly 0xa2c bytes. Actual consumers establish:

| Runtime offset | Proven role |
|---|---|
| +0 | Existing input/transaction phase; numeric states remain unchanged |
| +4 | Proven buy/sell/equipment list mode, values0/1/2; no C enums added |
| +8 | 256 u16 item IDs, ending +0x208 |
| +0x208 | Eight rows of 256 item flag bytes, ending +0xa08; flag meanings stay opaque |
| +0xa08 | Item count u8 |
| +0xa09 | Selected item index u8 |
| +0xa0c | Selected item pointer into the u16 ID array |
| +0xa10 | Selected category s32 |
| +0xa14 | Eight saved per-category selected indices |
| +0xa1c | Eight saved per-category first-visible indices |
| +0xa24 | Eight category-disabled bytes, ending the exact allocation |

The quantity object is allocated as 0x1c4 bytes. Its item ID at +0x1c2, signed quantity byte +0x1c1 and readiness byte +0x1c0 are independently consumed by rendering/open/close wrappers. Its hit rectangle storage begins at +0x7c. The shared control's +0x18 pointer is cleared by that object's actual destruction callback, and +0x1c is the observed poll-delay byte. No complete shared global owner name is assigned from these partial views.

The selector parent has exact size0x454, resource owner +0x450 and category/list/help child pointers +0x3f8/+0x3fc/+0x400. Result action byte +0x85 is cleared by the consumer; category derives from the selected row and item from the actual child list. Header/row options and storage beginning +0x86 remain opaque. This evidence does not claim a complete selector data table's gameplay taxonomy.

## Validation and completion boundary

The final validator excludes the entire canonical decision history, including drops; the registry; and every accepted queued output, including the 47 Game05 and 33 Auction rows. All proposed names are valid unique C identifiers absent from actual current config, source and headers. Projected source, directory, sidecar and object paths are checked across the whole source tree with portable case folding. The owner/caller inventory and all named/anonymous symbol bounds retain module identity.

No globals are proposed: the shared control's trailing word, saved selection/overlay literal grouping, per-item restoration bitset meaning and unnamed setting bytes need further ownership proof. All twenty unresolved leads remain concrete investigations, not speculative names. Names are ready for independent semantic review only after the stable current-source composition checks; parent owns eventual application, matching checks and the full original-ROM SHA1 gate. No behavior, type, layout, macro, expression, declaration order or ABI change is made by this investigation.

Final supplemental checks also decode all 145 incoming references from their actual source-module original ROM images: 113 main, 1 ov006, 26 ov008, 1 ov010, 4 ov011. Image hashes and exact bases are retained; main-qualified target identity is required. Python 3.14.4 and Apple Python 3.9.6 both pass the complete final validator, with identical proof structures except their runtime records. Filesystem inventories are sorted so the comparison is reproducible.

After the stable source notice, parent completed the canonical history update. The current history snapshot was advanced only after verifying an exact 80-row append equal to landing20_verified.tsv; the prior metadata snapshot is archived as game_extra_06_history_before_append.tsv with both hashes and authority in game_extra_06_history_transition.json. All original source snapshots remain immutable. The discovery manifest retains its capture-stage pending flag; game_extra_06_validation.json and the final metadata describe completed stable validation.

## Per-symbol decisions

| Original symbol | Proposed name | Observed behavior |
|---|---|---|
| func_020a1b3c | Bg_ConfigureSubLayout | Selects a sub-screen BG layout, calls GXS_SetGraphicsMode, and writes display/BG priority, character and screen control registers for cases zero through five. |
| func_02106fdc | MenuText_OpenMessageWindow | Copies the selected message record, constructs and requests opening of its message window, optionally playing the caller effect, and returns its object ID. |
| func_02107098 | MenuText_ShowModalMessage | Opens the message window, disables the caller UI hit test while yielding to dismissal state five, destroys the window, and restores caller hit testing. |
| func_02106e44 | ItemMenu_CanSellItem | Tests the item sale flag or nonzero extended-item sale value; actual sell-list validation consumes this predicate without reclassifying its numeric ranges. |
| func_02106eec | ItemMenu_GetSellPrice | Computes the displayed unit sale price from actual item record prices and multiplier; the sell branch credits that value and removes inventory quantity. |
| func_02107140 | ItemMenu_CheckPurchase | Rejects a price above the saved funds or an owned quantity at least ninety-nine; its result gates actual purchase confirmation. |
| func_02107174 | ItemMenu_CheckSale | Rejects unsellable or zero-quantity items and equal comparison quantities; its result gates actual sale confirmation. |
| func_021071ac | ItemMenu_HandleCategoryPanelEvent | Initializes eight category tab pairs and hit rectangles, refreshes enabled/selected category labels, and registers or hides the panel through UI events. |
| func_02107634 | ItemMenu_MoveCategorySelection | Moves among enabled item categories by directional key or explicit tab index, preserving the observed wrap and selection-sound behavior. |
| func_021077b0 | ItemMenu_UpdateItemHelp | Updates four item help text elements for the selected item through the shared item-help formatter when the panel redraw flag is set. |
| func_021078a0 | ItemMenu_HandleHelpPanelEvent | Allocates/releases the item-help text buffer, creates/hides its UI text panels, and refreshes selected item help through the actual panel event callback. |
| func_02107ac4 | ItemMenu_CreateHelpPanel | Creates the item-help UI object using the matched help-panel event handler and exact object size. |
| func_02107ae4 | ItemMenu_DrawItemRow | Draws an item name, icon, price and inventory counts for the current buy/sell/equipment list row and marks unavailable entries. |
| func_02107e68 | ItemMenu_HandleItemListEvent | Initializes the item list widget and per-visible-row icon storage, routes pad/touch list input, updates selected ItemInfo item, and frees its textures on destruction. |
| func_02108450 | ItemMenu_IsItemListed | Filters an item by the requested category and the observed availability/unlock predicates before the category-list builder includes its ID. |
| func_02108524 | ItemMenu_BuildItemList | Builds the category item-ID array from available or owned entries, applying unit equipment compatibility when requested and retaining the actual sorting conditions. |
| func_02108730 | ItemMenu_SetItemCategory | Selects the item category, rebuilds its list, restores or clamps scroll/selection, and refreshes the selected ItemInfo item and linked panels. |
| func_021088c4 | ItemMenu_DismissPanels | Waits for the existing text transition to finish, then hides or requests destruction of the caller item-menu panels and optionally plays the closing effect. |
| func_0210899c | ItemMenu_HandleQuantitySelectorEvent | Initializes the selected item icon and quantity hit regions, displays unit and total price, tracks open/closed events, and clears the selector owner pointer on destruction. |
| func_02108d50 | ItemMenu_OpenQuantitySelector | Resets the selector poll delay and creates the quantity selector for the caller item ID and icon row. |
| func_02108d98 | ItemMenu_PollQuantitySelectorOpen | Advances the original delay counter and reports the selector open flag after the first frame. |
| func_02108dd4 | ItemMenu_RequestQuantitySelectorClose | Resets the selector poll delay and requests destruction of the current quantity selector. |
| func_02108df4 | ItemMenu_PollQuantitySelectorClosed | Advances the original delay counter and reports when selector destruction has cleared its owner pointer. |
| func_02108e2c | ItemMenu_GetQuantityTouchRegion | Reads touch coordinates and returns the hit rectangle index in the quantity selector, or minus one when no touch position is available. |
| func_02108e6c | ItemMenu_SetQuantity | Writes the quantity selector value consumed by its quantity and total-price display when the selector exists. |
| func_02108e84 | ItemMenu_RunItemList | Runs the shared category/item/help/quantity UI coroutine with actual purchase, sale or unit-equipment selection behavior, preserving all raw state values. |
| func_0210a230 | ItemMenu_RunBuyList | Allocates the exact item-list runtime block, selects mode zero whose confirmed purchase branch debits price and adds item quantity, runs it, and releases the block. |
| func_0210a298 | ItemMenu_RunSellList | Allocates the item-list runtime block, selects mode one whose confirmed sale branch credits price and removes item quantity, runs it, and releases the block. |
| func_0210a334 | ItemMenu_RunEquipmentList | Loads shared list resources, selects mode two that uses the selected unit equipment slot and compatibility checks, runs the item list, and releases temporary resources. |
| func_0210a690 | ItemMenu_RequestEquipmentList | Records the selected unit and equipment slot, initializes the shared result/control values, and schedules the actual equipment-list coroutine under the original state guard. |
| func_0210ab28 | ItemMenu_GetBuyPrice | Computes the displayed item purchase price using the observed table and modifier arithmetic; actual purchase confirmation subtracts this price times quantity. |
| func_0210ad1c | ItemMenu_FormatItemHelp | Populates the item help text segments and type/attribute annotations from actual item records and message strings, using the caller text storage and elements. |
| func_0210b144 | ItemSelect_SetItemFlags | Searches the selector category rows for a matching item ID and sets or clears the caller mask in its per-item flag byte. |
| func_0210b1d8 | ItemSelect_SetCategorySelection | Stores the selected category index, updates its label, and changes the selected/unselected tab image visibility using the actual category mapping. |
| func_0210b5a8 | ItemSelect_CreateCategoryPanel | Creates the selector category-tab panel with the actual matched event handler and forwarded category-row/layout arguments. |
| func_0210b8fc | ItemSelect_SetListContents | Sets the item list count, clamps visible scroll/selected index, copies the exact sixteen-byte caller row descriptor, and updates the list widget selection. |
| func_0210b9c8 | ItemSelect_ProcessListInput | Forwards pressed/repeated/held pad and touch flags to the selector list widget unless its existing input-disable bit is set. |
| func_0210bca4 | ItemSelect_CreateListPanel | Creates the item selector list panel with the actual list-row descriptor, layout, parent and resource arguments. |
| func_0210bcec | ItemSelect_GetSelectedItem | Returns the selected item ID from the list widget index, preserving the null and empty-list sentinel results. |
| func_0210bd5c | ItemSelect_GetFirstVisibleIndex | Returns the first visible item-list index from the actual widget scroll/column fields, or zero for a missing object/widget. |
| func_0210bd98 | ItemSelect_SetListInputEnabled | Stores the inverted list-input-disable bit and forwards the original enable value to UiObj_SetHitTestEnabled on its list widget. |
| func_0210bdd0 | ItemSelect_SetItemHelp | Stores the selected item ID and assigns up to three actual item-description message segments to the selector help elements. |
| func_0210beac | ItemSelect_HandleHelpPanelEvent | Initializes the selector item-help layout and text, responds to display/hide events, and destroys the help panel when requested after the observed close event. |
| func_0210c00c | ItemSelect_CreateHelpPanel | Creates the selector item-help UI object with the caller item ID and layout through the actual help-panel event handler. |
| func_0210c2a0 | ItemSelect_UpdateSelectedItemHelp | Reads the selected item from the child list panel and updates the sibling item-help panel when both exist. |
| func_0210c2d0 | ItemSelect_HandleWindowEvent | Loads selector resources/category rows, creates linked category/list/help children, dispatches selection events and tears down those owned children/resources. |
| func_0210cb84 | ItemSelect_ConsumeResult | Copies the pending selector action, selected category and selected item into caller output when provided, clears the action byte, and reports whether a result existed. |
| func_0210cc4c | ItemSelect_TryConsumeResult | Checks the actual parent selector object type and forwards to the result-consuming helper, returning zero for null or other UI object types. |
| func_0210ce04 | ItemSelect_CreateWindow | Creates the parent item-selection UI object with forwarded layout/options and the actual selector-window event handler; original ROM returns the created pointer through r0. |
| func_0210cf24 | SaveMenu_RunScene | Loads the save-menu overlay, runs SaveMenu_Main, unloads it, requests the returned scene and yields forever through the caller task callback. |

## Independent semantic and original-ROM review

# Game06 independent review: PASS

All 50 proposed function names are supported; zero globals, corrections, blocking findings or prior-drop resolutions. Reviewed the 3,322 lines of all 50 registered C owners, their direct call/reference contexts and relevant actual callback/callee models. The final package is reviewed at root-confirmed committed naming checkpoint `ba33c232`; root reported gate20's original-ROM SHA PASS. This review performed no production edits, Git operations or builds.

The accepted TSV SHA256 is `0b6f1175416427d290e536048da78327bfb9c4d03ed53a658286e514a42f4579`; final evidence `fea5e778038f81b833d3ed6342931dc078bc07ce2df8d8c6de9d6dbcb28c7edc`, validation `f4ba9e6e6288dc5f9de55740c94e27a8f0ab7815a75307b574602ac86ae349d8`, ROM package `e45b17246c541ac4cf00e43fd2ef6ef6f3605382020c7cd598daea9ad43acbcc`. Every artifact hash in the final author's frozen metadata was independently checked. Earlier historical versions were not rewritten.

## Operation and ownership findings

- Purchase/sale direction is established by both the common coroutine and its callees. `02109de8..02109dfc` saves positive signed-byte quantity and multiplies by negated buy price for mode0. `02109e50..02109e68` saves negative quantity and positive sale-price credit for mode1. The money delta reaches `020e63cc` at `02109e88`; after the actual completion wait, `02109ed4..02109eec` sign-extends the inventory delta and calls `020f1358`. That helper finds or creates the matching item record, adds to its signed count at+3, clamps to0..99 and removes empty entries. Money update follows `020e63cc -> 020e3938 -> 020e34a4` update event -> `020bd2fc`, which adds to and clamps saved funds at save+0x25dc. `02107854` constructs this panel with numeric subtype0; this is not an inferred subtype from position. `020e3424` reads the same funds field. The two list runners set the exact mode values0/1 in their0xa2c runtime block. Price helpers are therefore buy/sell operations even though equipment displays reuse the buy price.
- `ItemMenu` covers the actual buy, sell and unit equipment flows. Mode2 reads `Unit_GetProperty(unit,0x25)[slot]`, the existing ten-byte/five-u16 equipment storage, and real unit compatibility results. `ItemSelect` covers a reusable category/list/help parent used from both main UI and overlay008. No shared component is renamed exclusively as Shop or Pub. Resource and actual callback use support category/list/help/quantity roles without guessing category labels or atlas meanings.
- BG setup writes sub-display/BG control at04001000/04001008+2n and calls GXS_SetGraphicsMode. `Bg_ConfigureSubLayout` is the proper shared hardware operation; there is no allocator or heap interpretation. Multiple main/overlay callers select raw cases0..5.
- Modal text creates a message window ID, disables the caller's hit test while yielding to dismissal state5, destroys that ID and restores input. The saved scene wrapper loads absolute overlay slot9, invokes established SaveMenu_Main, unloads it and requests the returned u16 scene before its endless yield loop.
- Selector flags, policy bytes, comparison-count subtype, saved modifier condition, category IDs and result action values remain unclassified. The twenty concrete unresolved leads are retained. Sale predicates' permissive invalid/null-record behavior, unsigned/signed arithmetic, float truncation, u8 count behavior and empty-list index quirks are preserved. No global owner or complete trailing storage extent is proposed.

## Original ABI, not nominal C prototypes

Fresh independent decoding of original ARM proves the constructor `0210ce04` calls UiObj_Create at `0210ce34`, then only restores SP and pops PC: creator r0 survives despite the void C owner; main/ov008 callers consume that pointer. At `02107080..0210708c`, the message creator's r0 ID is saved to r4, passed untouched to the underdeclared Obj_RequestOpenById call and restored as the return. At `02108454/458`, category and item ID are saved to r4/r5 without modifying incoming r0, and `0210845c` calls the actual classifier with that item ID despite the no-argument prototype.

The formatter owner retains four parameters while callers supply the fifth literal0x3e. The list-content setter retains its0x10-byte copy despite the local eight-byte descriptor view. Purchase-check first input and message-creator second input remain unused. No type/prototype/call repair is authorized.

Actual `Mem_AllocFromHeap` and its original ARM were checked again: third operand is unused; fourth zero selects signed alignment-32, nonzero+32 passed to NNS_FndAllocFromExpHeapEx. Literal third operands4/5 are not alignment. `ResourceHeap_Alloc(4,0xa2c)` uses its separate actual implementation and preserves its rounding and failure conversion; no nominal cross-allocator assumption is introduced.

## Reproducible preservation and namespace proof

The independent audit imports no author validator/generator. It verifies every639 current snapshot byte against its immutable copy and recorded SHA. Every593 discovery source is reproduced solely by the authorized80 namespace substitutions and filename moves; exactly47 change. The discovery already includes20 exact Menu scoped proposals and no EFX owners. Both strict packages independently compose to current bytes: Menu34/217 and EFX42/191. The later Auction28 scoped manifest has zero overlap with the639 input paths; original discovery/snapshots remain untouched.

All50 owners match the actual complete registered main C extents, with no shadowing assembly file. Full9,945-symbol inventories retain module identity and named/anonymous previous/contained/next bounds. Every574 contained relocation is independently decoded from the original main ROM; every145 incoming reference is decoded in its actual source-module original image:113 main,1 ov006,26 ov008,1 ov010,4 ov011. SHA/base/size for each image is retained. Eleven outgoing references have explicit overlay8 identity, one overlay9; the `02109b60 -> 02138e8c` config target is explicitly `overlays(8,11)` and remains multi-module in the independent proof. Its numeric branch is verified, but this review does not promote that shared-address target to a uniquely identified overlay implementation.

All50 owners are present in root's completed78-target required-brief log as registered score0; batch943's lifetime/declaration-order note for the common coroutine was checked. No source changes or matching builds were made by this reviewer.

The current entire canonical history (including drops), registry and accepted queued outputs have no old/new overlap with this batch. Current replay includes82 research/history inputs: the author's81 plus newly present sound_extra_04_out.tsv, also disjoint. Proposed identifiers are valid and unique across all module symbols, current source/header tokens, and projected portable casefold source/directory/sidecar/object paths. The exact checked input paths and hashes are in the proofs; no unrelated duplicate exemption was added.

Fresh independent audits pass using pyenv Python3.14.4 and Apple Python3.9.6, with identical non-runtime proof structures. Executable and resolved paths/sys.version are dynamically recorded. Audit code and all semantic/proof hashes are listed in the verdict JSON. Root owns eventual application and the next full ROM gate.

## Unresolved research leads

```tsv
data_02132410	Shared item-menu control is established, including list runtime pointer, unit/slot, quantity selector and display values.	Do not name the complete owner until all main symbol aliases, enclosing bounds and the final unused word/tail are accounted for.
data_02132440	All0x19c bytes are cleared together; per-item low6bits count nested uses and high bits restore two saved item flags.	Trace every retain/release caller and the saved flags before assigning whole-owner reservation/cache meaning.
data_0211e82c	Overlay index8, saved category sentinel9 and selected-row state are addressed through conflicting scalar/struct views.	Determine whether the first overlay literal and following selection fields are one owner before global naming.
func_0210a3d0	Item-menu display categories are selected from item flags, type IDs and two numeric extended-item ranges.	Map all eight UI category labels/resource images to actual record fields; no weapon/armor/loot enum labels guessed.
func_0210a4d8 / func_0210a534	Read/write a saved per-item bit; row UI and acquisition flow observe it.	Trace all writers and initial-save data before naming it new/seen/unlocked or shop stock.
func_0210ac3c	Saved byte variable16 is mapped through020e8900 and compared with0x20; affects purchase/sale multipliers.	Establish the underlying saved variable and mapped entity independently; do not call the condition a named discount/perk.
func_021084e8	Sort comparator uses the second u16 of ItemData record, falling back to IDs for invalid records.	Trace second-u16 definitions and data-generation/order consumers before an exact comparator key name.
func_0210ac5c	Extended-item comparator sorts by a record byte descending then IDs.	Establish table18 record field semantics; no quality/rarity label from position or arithmetic.
func_02108378 / func_02108430	A linked item-menu text panel shows message0x23c3 and hides it through UI lifecycle events.	Decode that message/layout role before naming the otherwise ambiguous panel purpose.
func_02106954 / func_0210699c	Enumerate entries passing saved flags from a65-record system table.	Resolve systemtable35 entities and read/write consumers; no menu-category/class labels from count65.
func_02106a60	Enumerates72 saved flags starting0x654 into byte IDs.	Resolve actual saved-flag names/entities through event data and consumers before naming the list.
func_021064cc / func_02106518	Read/write two bounded byte selections for mode codes2/5 under the earlier main UI owner.	Determine owner domain and each selection entity from02105460/02105a00 and overlay007 consumers.
func_02106558	Main UI coroutine loads overlay007,pub_clan layouts and transitions through saved/previous scene states.	Establish exact top-level menu role from registered scene/task table and concrete overlay007 routes before naming the whole flow.
func_0210cc30 / func_0210cd10	Read two UI lifecycle flags; null returns signed one.	Trace actual shared show/hide completion producer to distinguish open/closed/hidden request or completion semantics.
func_0210ce48 / func_0210ce64	Set/clear caller-selected bits in selector options storage.	Identify each used option through full callers and row-filter behavior; no generic offset/flag-number names.
data_021325e4 and func_0210ce84..0210cf7c	Several byte settings plus a byte recurrence b=b*5+1 are established mechanically.	Trace option readers,resource/scene setup and intended random use before entity/group ownership or RNG naming.
func_0210cf9c	Locks backup,identifies exact backup type0x1001 and returns size minus0x40 after checks.	Check full lock-ID lifecycle and SDK type constants before a save storage probe name; keep no guessed backup chip/size labels.
ItemSelect row flags	Caller masks drive text/color and input availability; only actual set/clear operation is accepted.	Keep mask values1/2 and option bits numeric until independent gameplay meanings are established.
Allocator operands	Mem_AllocFromHeap third operand is unused; fourth selects +0x20 versus-0x20 in NNS_FndAllocFromExpHeapEx.	Preserve every call operand; do not interpret literal4/5 third arguments as alignment or allocate-front flag.
ItemMenu quantity/result modes	Buy/sell/equipment behavior is proved by actual mutations; numerous internal state/result codes remain unclassified.	Keep raw numeric values and signedness; no enum labels assigned beyond operation-level names.
```

## Scoped Auction bindings

See `auction_locals_01_map.tsv` and `auction_locals_01_evidence.md`: 119 declaration bindings, 527 identifier-token edits. Independent reference/type/order/layout/macro/provenance checks pass. All 28 owner checks print MATCH, and all 78 required pre-edit briefs are captured. The flags, biased selection, allocator contracts and hidden r0/r1 behavior remain intact. One outgoing Game06 target is still qualified as overlays 8/11 rather than given a unique identity. Final selftests, exact tree/durable review and the original-ROM gate are required before landing.
