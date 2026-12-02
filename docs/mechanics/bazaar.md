# Bazaar (ov008 shop) mechanics

The bazaar (shop choice 3, `Shop_RunRecipeSelectionMenu` 0x02134fe0) unlocks items for sale: a recipe is keyed by output item ID (0..0x19b) and names up to three loot IDs (0x1af..0x27a) that the player must select exactly.
Executing it sets the item's listing bit (it becomes buyable) and takes 1 of each selected loot; it adds no item and changes no gil. Groups (106) show when an event-state and flag gate pass, some recipe has an owned ingredient, and some recipe is still unlisted.
Buy price = base x (100 - adjustment record +0xa)/100, x0.8 when `ItemMenu_IsAuctionPriceAdjustmentActive` (player holds the current area, or its auction group has flag bit 0 or 1); sell x1.2 then (float, truncated). No SpCalc/BattleScript call appears; the exit runs `EventScript_StartQueuedModeScript(6)` (`ov008/ShopRecipeIngredientMenus.c:267`, from `Shop_RunRecipeSelectionMenu.c:496`).
Choice 2's callback would run `EventScript_StartQueuedModeScript(5)` (`main/Shop_ExitToQueuedSceneScript.c:13`), but `ShopRecipeGroupMenus.c:142-144` returns before that dispatch.

Paths are relative to `src/`. `BuildRecipeGroupList` is hand-written asm in the original (`tools/asm_functions.txt:125`). Its registered source is `ov008/Shop_BuildRecipeGroupList.s` (`config/usa/arm9/overlays/ov008/delinks.txt`). The citations below use the `.s`. Bit numbers below assume mwcc allocates bitfields from the low bit.

## Functions

| Name | Address | Role |
|---|---|---|
| Shop_RunMainChoiceMenu | 0x02133234 | Shop top menu; dispatches `gShopMainChoiceCallbacks[idx]` |
| Shop_CreateMainChoiceWindow | 0x0213306c | 3 or 5 choices, disabled choices (flags 0x4c/0x30) |
| ItemMenu_RunBuyList / ItemMenu_RunSellList | 0x0210a230 / 0x0210a298 | `ItemMenu_RunItemList` with menuMode 0 / 1 |
| Shop_RunSellItemList | 0x02136ec0 | Loot sell list (choice 4) |
| Shop_RunRecipeSelectionMenu | 0x02134fe0 | Bazaar task: group list, ingredient picking, execution |
| Shop_BuildRecipeGroupList | 0x0213429c | Builds visible group list and per-recipe states |
| Shop_CompareRecipeGroupsForDisplay | 0x02134284 | qsort key: group record byte +0x2b |
| Shop_HandleRecipeGroupListMessage | 0x02133c58 | Group select / back gating |
| Shop_DrawRecipeGroupRow / Shop_GetRecipeSlotIndicatorGroup | 0x02133898 / 0x02133634 | Per-row 5 indicator states |
| Shop_SortRecipeIngredientIds | 0x021349f8 | Sorts a recipe's 3 loot IDs ascending (group list qsort is ascending by +0x2b) |
| Shop_BuildRecipeIngredientChoices | 0x02134b10 | Owned loot matching the current slot's category code |
| Shop_UpdateRecipeIngredientSelectability | 0x02134cfc | Enables ingredients of state-1/2 recipes |
| Shop_SetPreviewRecipeGroup / Shop_SetPreviewIngredient | 0x02137b08 / 0x02137bdc | Slot codes; ingredient match and result |
| Shop_RequestSelectedIngredientDecrements | 0x02138114 | -1 of each selected ingredient |
| Shop_MarkSellConfirmationItems | 0x02136df0 | Marks loot used by unlisted recipes |
| Shop_CollectSellCategoryItems / Shop_IsItemInSellCategory | 0x02136c9c / 0x02136c00 | Loot sell list by ID bounds |
| ItemRecipe_GetData | 0x020cb648 | Table 26, idx 0..411, 8 bytes |
| Shop_GetRecipeGroupData | 0x020cb60c | Table 25, idx 0..105, 44 bytes |
| SystemData_GetShopItemEntry | 0x020cb400 | Table 17, items 412..430, 8 bytes |
| SystemData_GetExtendedItemRecord | 0x020cb444 | Table 18, loot 431..634, 8 bytes |
| ItemData_GetRecord | 0x020cb3bc | Item record (ids < 0x19c) |
| SystemData_GetAdjustmentRecord | 0x020cb2cc | Table 12, idx 0..0x7f, 20 bytes |
| ItemMenu_GetItemListingFlag / ItemMenu_SetItemListingFlag | 0x020f2058 / 0x020f2088 | Bit n (n clamped to 0x19b) of bit array at roster+0x25a8 |
| ItemMenu_InitializeItemListingFlags | 0x02106de4 | Initial listing bits from item data |
| ItemMenu_IsItemListed / ItemMenu_BuildItemList | 0x02108450 / 0x02108524 | Buy stock list |
| ItemMenu_GetItemCategory | 0x0210a3d0 | Category 0..6 (data), 7 (0x19c..0x1ae), 9 (else) |
| ItemMenu_RunItemList | 0x02108e84 | Buy/sell checks, quantity, commit |
| ItemMenu_CheckPurchase / ItemMenu_CheckSale / ItemMenu_CanSellItem | 0x02107140 / 0x02107174 / 0x02106e44 | Gates |
| ItemMenu_GetBuyPrice / ItemMenu_GetSellPrice | 0x0210ab28 / 0x02106eec | Prices |
| ItemMenu_IsAuctionPriceAdjustmentActive | 0x0210ac3c | `Auction_GetEffectiveAssignmentCode(byteVar 0x16) == 0x20` |
| Auction_GetEffectiveAssignmentCode | 0x020e8900 | 0x20 if group flag bits set, else byteVar(a+0xa9) |
| ItemMenu_SetEquipmentRowIndicatorFlag | 0x0210a534 | Bit (id&7) of byteVar (id>>3)+0x201, ids 1..0x19b |
| Inventory_AdjustQuantity | 0x020f1358 | Clamp 0..99, compact on empty |
| Inventory_FindEntry / Inventory_GetOwnedCount | 0x020f1494 / 0x020f151c | Entry lookup / owned count (byte +3) |
| Inventory_GetEntryArrayForItem / Inventory_CompactEmptyQuantityEntries | 0x020f1234 / 0x020f12a4 | Group arrays / compaction |
| SaveData_AdjustBoundedIntCounter | 0x020bd2fc | Gil at roster+0x25dc, clamp 0..99999999 |
| UiWindow_HandleNumericWindowMessage | 0x020e34a4 | Kind-0 numeric window steps write gil |
| EventScript_GetSavedEventState | 0x020d3a5c | `*SaveData_GetEventState()` (u16) |
| ItemMenu_RetainEquipmentItemState / ItemMenu_ReleaseEquipmentItemState | 0x0210a828 / 0x0210a8b8 | Equipment-change listing-bit save/restore |
| Shop_ExitToQueuedSceneScript | 0x0210a300 | Choice-2 callback |
| MenuWidget_GetEntryRequiredAmount | 0x020f4f40 | Other consumer of adjustment record + auction flag |

## State variables

- `gShop` (bss 0x02139b40). The next symbol is at 0x02139b54. Word 0 points to a 0x18c0-byte heap block while the bazaar runs (`ov008/Shop_RunRecipeSelectionMenu.c:169-170`, freed at `:497-498`). Word 1 (`gShop.p`) points to a 0x1d4-byte block while the loot sell list runs (`ov008/Shop_RunSellItemList.c:32-35,121-122`).
- Bazaar block, with offsets from `Shop_RunRecipeSelectionMenu.c:46-56` and `Shop_BuildRecipeGroupList.s`:
  - +0x000 u32 `state`: 1 enters ingredient pick (`ShopRecipeGroupMenus.c:573`), 0 returns to the group list.
  - +0x004 `InventoryEntry *loot[0xcc]`, which is `Inventory_FindEntry(0x1af+i)` (`.s:43-55`).
  - +0x334 `groups[106]`, 0x30 bytes each: {u16 groupId; u16 pad; u8 *groupRecord; s32 recipeState[10]} (`.s:168-175,212-213`).
  - +0x1714 u8 count, +0x1715 selected index, +0x1716 scroll row, +0x1717 back requested, +0x1718 u16 remembered group id.
  - +0x171a u16 `choices[0xcc]` (`ShopRecipeIngredientMenus.c:137,161`).
  - +0x18b2 u8 `flag18b2`, +0x18b3 choice count, +0x18b4 selected choice, +0x18b5 s8 selected slot, +0x18b6 u8 `slotCode[3]`.
  - +0x18ba u16 `pendingItemId`, +0x18bc u16 `previousRecipeGroupId`.
- Loot sell block (`Shop_RunSellItemList.c:11-23`): +0 mode, +4 u16 `arr[0xcc]`, +0x19c u8 (must be nonzero to sell, `:172`), +0x19d selected index, +0x19e category, +0x19f quantity, +0x1b0 u8 `categoryEmpty[8]`, +0x1b8 26-byte bitset indexed by `id-0x1af`.
- `gShopRecipePreviewSelection` (0x02139b60), from `src/ov008/ShopSubDisplayPreview.c:50-59, :188-194`: +0 u16 `selectedIngredientIds[3]`, +6 u16 recipeGroupId, +8 u16 matchedItemId, +0xa `gShopPreviewIngredientDisplayCodes` (0x02139b6a), +0xd `gShopPreviewIngredientMatchMasks[3]` (0x02139b6d), +0x11 slot count, +0x12 selected slot, +0x13 matched indicator group, +0x14 indicator mask.
- Data layouts the C reads:
  - Group record (44 bytes): +0 u16 min event state, +2 u16 flag id, then 10 x {u16 recipeItemId; u8 indicatorGroup 1..5; u8 ?}. The 4th byte is read only for slot 9 (+0x2b, the sort key). Sources: `.s:74-111`, `ShopRecipeGroupMenus.c:215-226`, `ShopRecipeGroupMenus.c:615-620`.
  - Recipe (8 bytes, indexed by output item ID): +0/+2/+4 u16 loot IDs, +6 u16 unread. Indexing: `Shop_MarkSellConfirmationItems.c:24-25` passes one `i` to both `ItemMenu_GetItemListingFlag` and `ItemRecipe_GetData`.
  - Loot record: +2 u16 sell price (`ItemMenu_GetSellPrice.c:25`), +4 u8 category code (`ShopRecipeIngredientMenus.c:148,160`).
  - Shop-item record: +0 buy, +2 sell, +6 u16 min event state (`ItemMenu_GetBuyPrice.c:27`, `ItemMenu_GetSellPrice.c:19`, `ItemMenu_IsItemListed.c:21`).
  - Item record: +0xe buy, +0x10 sell. Byte +0x24 bit4 = sellable (`ItemMenu_CanSellItem.c:3,15`), bit5 = one-shot stock (`ItemMenu_RunItemList.c:62-66`), bit6 = initially listed (`ItemMenu_InitializeItemListingFlags.c:3,12`).
  - Inventory entry: {u16 itemId; s8 equippedCount; s8 ownedCount} (SaveInventoryEntry, include/save_data.h). The loot group is 0xcc entries at array+0x6bc (`main/Inventory_GetEntryArrayForItem.c:9-11`).

## Decision logic

```
BuildRecipeGroupList                        // Shop_BuildRecipeGroupList.s
  lim = EventScript_GetSavedEventState()                            // :38-39
  for g in 0..105:                                                  // :68-321
    r = Shop_GetRecipeGroupData(g); skip if r==0
    skip if r.minState!=0 && r.minState > lim (unsigned)            // :74-79
    skip if r.flag!=0 && !SaveData_GetFlag(r.flag)                  // :81-86
    add g if any slot j has recipe q with some q.ing[k]!=0 && loot[q.ing[k]].owned>0  // :113-181
    for j: state[j] = 0 (no recipe) | 1 | 2 if every nonzero ing owned>0 // :197-254
           state[j] = 3 if ItemMenu_GetItemListingFlag(recipeItem[j])  // :256-262
    if no state in {1,2}: drop g unless g==previousRecipeGroupId     // :274-308
    else if g==previousRecipeGroupId: previousRecipeGroupId = 0      // :309-316
  MATH_QSort(groups, count, 0x30, by record byte +0x2b)             // :322-353
  restore cursor to remembered group id, else 0                     // :363-409
```
The 5 row indicators (`ShopRecipeGroupMenus.c:371-394`) start at 1. A state-1 slot turns its group to 2 when the group is at 0 or 1. A state-2 slot sets 3. A state-3 slot sets 0 only when the group is at 1.

```
RunRecipeSelectionMenu (gate)                 // Shop_RunRecipeSelectionMenu.c
  if !flag(0x30) && !flag18b2 && no group has a state-2 recipe: flag18b2=1  // :176-200
  select group (0x8001): if id==previousRecipeGroupId -> refuse, else state=1 // ShopRecipeGroupMenus.c:563-575
  back (0x8002): allowed only if flag(0x30) || flag18b2              // ShopRecipeGroupMenus.c:576-583
```

```
Ingredient choices                            // ShopRecipeIngredientMenus.c:133-169
  t = Sort(ItemRecipe_GetData(groupRecord.slot[0].recipeItemId))    // slot 0 only (:134)
  slotCode[n++] = ExtRecord(t[k]).code for nonzero t[k]             // :141-148
  choices = owned loot (owned!=0) with code == slotCode[selectedSlot], sorted // :151-163
  selectable = ing[0..2] of every recipe with state 1 or 2; others off // ShopRecipeIngredientMenus.c:210-243
  item selector category filter bits = codes 1..8 present in slotCode // Shop_RunRecipeSelectionMenu.c:240-253
```
`Shop_SortRecipeIngredientIds` (`ShopRecipeIngredientMenus.c:75-118`) returns the IDs ascending. When `i[2]==0` it orders two and sets `o[2]=0`. When two of three nonzero IDs are equal, no branch writes the output.

```
SetPreviewIngredient(slot = selectedSlot, id)     // ShopSubDisplayPreview.c:470-571
  selected[slot] = id                                               // :514
  for each group slot j with recipe and !ListingFlag(recipeItem[j]):  // :533-570
    s = Sort(ItemRecipe_GetData(recipeItem[j]))
    if all k: s[k]==0 || s[k]==selected[k] -> full match:           // :543-550,558-565
        matchedItemId = pendingItemId(gShop+0x18ba) = recipeItem[j]
        // the loop does not stop, so the last full match wins
    else if any selected nonzero && every nonzero selected[k]==s[k]: partial indicator // :551-557
  result text: groupId+0x5dc0 | 0x4662 if owned(matched)==0 | matched+0x2af8 // :571-578
```
`Shop_RunRecipeSelectionMenu.c:363-387`: while `pendingItemId!=0`, prompt 0xc35d once. Prompt again on any frame with an ingredient pick (event kind 1). The picked ID always equals one of the `selected[]` IDs, because `ShopSubDisplayPreview.c:505` stores it and `ShopSubDisplayPreview.c:258-261` reads that array. When `pendingItemId` returns to 0, the prompt re-arms (`:363-365`).

```
Execute (confirmed)                           // Shop_RunRecipeSelectionMenu.c:388-476
  SaveData_SetFlag(0x45,1)                                          // :391
  ItemMenu_SetItemListingFlag(pending,1)        // adds to buy stock (:400)
  ItemMenu_SetEquipmentRowIndicatorFlag(pending,1)                  // :401
  Shop_RequestSelectedIngredientDecrements()    // AdjustQuantity(sel[k],-1) for nonzero sel (:402)
  if pending==0xe5 || pending==0xe3: SaveData_SetFlag(0x2b,1)      // :403-405
  flag18b2=1; state=0; previousRecipeGroupId=current group; pending=0 // :472-475
  // these lines hold no Inventory_AdjustQuantity(pending,+n) and no gil call
Inventory_AdjustQuantity(id,d)                // main/Inventory_AdjustQuantity.c:7-52
  find id in group array, else first empty slot if d>0; owned=clamp(owned+d,0,99)
  return overflow; if owned<=0 CompactEmptyQuantityEntries (shift down)  // :50, Inventory_CompactEmptyQuantityEntries.c:17-40
```

```
Buy stock list (menuMode 0)                   // ItemMenu_BuildItemList.c:53-62
  for id in 0..0x1ae: if ItemMenu_IsItemListed(id, cat)
IsItemListed                                  // ItemMenu_IsItemListed.c:5-25
  require cat == ItemMenu_GetItemCategory(id)
  cat 7: exclude 0x19f, 0x1a0, 0x1ab..0x1ae; listed iff shop.minState==0 || state>=minState
  else: ItemMenu_GetItemListingFlag(id)
Callers of ItemMenu_SetItemListingFlag in src/ (no other roster+0x25a8 access found):
  init from item +0x24 bit6 (ItemMenu_InitializeItemListingFlags.c:9-12, Setup_InitializeRuntimeDefaults.c:19)
  bazaar execute -> 1 (Shop_RunRecipeSelectionMenu.c:400)
  buy of a bit5 item -> 0 (ItemMenu_RunItemList.c:611)
  ItemMenu_RetainEquipmentItemState: bit5 item -> 0 and remember (ItemMenuEquipmentRuntime.c:146-148)
  ItemMenu_ReleaseEquipmentItemState: count reaches 0 -> restore 1 (ItemMenuEquipmentRuntime.c:159-163)
  (Retain/Release callers: ov011 PartyMenu_RetainReplacementEquipmentItem.c:9 / PartyMenu_ReleaseChangedEquipmentItem.c:29)
```

```
Prices
  BuyPrice(id)                                // ItemMenu_GetBuyPrice.c:6-32
    adj = AdjustmentRecord(roster[0x25e8]); s = adj? (100-adj[0xa])/100 : 1.0
    s *= AuctionActive ? 0.8 : 1.0
    1..0x19b: (u32)(item.+0xe * s); 0x19c..0x1ae: (u32)(shop.+0 * s); else 0
  SellPrice(id)                               // ItemMenu_GetSellPrice.c:5-28
    s = AuctionActive ? 1.2 : 1.0
    1..0x19b item.+0x10; 0x19c..0x1ae shop.+2; 0x1af..0x27a loot.+2; else 0 (each *s, truncated)
  AuctionActive                               // ItemMenu_IsAuctionPriceAdjustmentActive.c:27, Auction_GetEffectiveAssignmentCode.c:6-13
    a = byteVar(0x16); g = Auction_GetAssignmentGroupIndex(a)   // asm 0x020e8900: r0 = a, then r0 = g
    code = 0x20 if savedState[0x6c+g] & 1 || savedState[0x6c+g] & 2, else byteVar(a + 0xa9)
    AuctionActive = (code == 0x20)   // Auction_GetAssignmentGroupIndex.c:2-19 (0 when no match), Auction_GetAssignmentGroupFlagMaskOne.c / ..MaskTwo.c:3-8
  other consumer: MenuWidget_GetEntryRequiredAmount.c:22-35 (adj[9] percent, x0.5 when active, min 1)
  BuyPrice also feeds ov011 equipment-change cost: PartyMenu_RetainReplacementEquipmentItem.c:10, PartyMenu_ReleaseChangedEquipmentItem.c:31
Buy (ItemMenu_RunItemList.c)
  check: price > gil(roster+0x25dc) -> msg 0xc358; owned >= 99 -> msg 0xc35f  // ItemMenu_CheckPurchase.c:7-8, ItemMenu_RunItemList.c:392-409
  max qty: grow while (q+1)*price <= gil, stop at q+owned==99; bit5 -> 1    // :646-661
  commit: animate -price*q; AdjustQuantity(id,+q); bit5 -> listing 0; row flag 0 // :609-633
  gil write: numeric window kind 0 step -> SaveData_AdjustBoundedIntCounter // UiWindowResourceLoadRuntime.c:245-254
Sell equipment (mode 1): CanSellItem, owned==0, equipped==owned gates; +sell*q, -q // ItemMenu_CheckSale.c:7-10, ItemMenu_RunItemList.c:616-625
Loot sell (Shop_RunSellItemList.c)
  lists owned loot in [bounds[c], bounds[c+1]) of gShopSellCategoryItemBounds  // Shop_IsItemInSellCategory.c:16-26
  marks ingredients of every recipe item 0..0x19b with listing bit 0    // Shop_MarkSellConfirmationItems.c:17-33
  marked loot -> confirm 0xc367; commit +sell*q, AdjustQuantity(id,-q)  // :180-198, :261-275
Main menu                                     // Shop_CreateMainChoiceWindow.c:26-48, ShopRecipeGroupMenus.c:127-156
  callbacks 0 RunBuyList, 1 RunSellList, 2 ExitToQueuedSceneScript (idx 2 returns 1 first),
            3 RunRecipeSelectionMenu, 4 RunSellItemList  (ov008 relocs.txt:878-882)
  choices 3,4 exist only if flag(0x4c)==1; if 0x4c==1 && !0x30: choices 0,1,2,4 disabled, cancel refused
```

## Open questions

- Meaning of flags 0x30, 0x45, 0x4c and 0x2b, and of items 0xe3 and 0xe5. Settle by tracing the event-script writers of these flags.
- What the adjustment-record index at roster+0x25e8 selects (writer: `SaveData_SetCounterAdjustmentRecordId`, called from `UiWindow_HandleSavedCounterAdjustmentMessage`). Settle by reading that handler and its message sources.
- What the bit set by `ItemMenu_SetEquipmentRowIndicatorFlag` means. Settle at the callers of `ItemMenu_GetEquipmentRowIndicatorFlag` (`main/ItemMenu_DrawItemRow.c`, `main/ItemMenuEquipmentRuntime.c:150-151`).
- `Inventory_GetEntryArrayForItem.c:7` has a bare `return` for ids < 0x19c; the ROM asm at 0x020f1234 leaves r0 = `Inventory_GetEntryArray()` (array+0, 0x19c entries) on that path (settled; see loot.md).
- Recipe +6 u16, group-slot 4th bytes for slots 0..8, and whether `MATH_QSort` ties are stable: unknown. Settle with a table dump and the SDK qsort source.
- Whether loot category codes (ext +4, 1..8) correspond to `gShopSellCategoryItemBounds`. Settle by dumping table 18 and that data.
- Whether any recipe has duplicate ingredient IDs, which leave the `Shop_SortRecipeIngredientIds` output unwritten. Settle with a table 26 dump.
- Whether the default numeric window adjusted at `ItemMenu_RunItemList.c:622` and `Shop_RunSellItemList.c:264` is kind 0 (gil). `main/MenuWidget_EnsureDefaultNumericWindow.c:9-16` creates it with 2 or 4, and how those values map to `+0x84` kind is not traced. Settle by reading `UiWindow_GetOrCreateNumericWindowWithDefaults`.
