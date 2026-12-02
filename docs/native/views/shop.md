# Shop view: per-sub-state inventory

What a native one-screen view needs to redraw the shop from RAM reads and
drive it with injected DS input. Every row cites src (or a symbols.txt
line). Addresses: main symbols from `config/usa/arm9/symbols.txt`,
ov008 symbols from `config/usa/arm9/overlays/ov008/symbols.txt` (valid only
while ov008 is loaded: `Shop_RunOverlayTask.c:29`, unloaded `:52`). Keys are
REG_KEYINPUT bits (`Pad.c:40`): A 0x1, B 0x2, Right 0x10, Left 0x20, Up
0x40, Down 0x80, R 0x100, L 0x200. Touch flags (`TouchHitRectRuntime.c:98-140`):
1 down, 4 new press, 8 repeat, 2 release; `Touch_GetFlags` returns 0 while
any key is held (`TouchHitRectRuntime.c:45`).

## RAM anchors

| name | address / path | type | evidence |
|---|---|---|---|
| CTRL | `gItemMenuControlStateStorage` 0x02132410 (symbols.txt:8324) | struct, 0x2c | |
| CTRL+0 | permission/detail toggle (`equipmentPermissionViewShown`) | s32 | RunItemList.c:31, :488-498 |
| CTRL+4 | shop_menu layout resource | u32 | HandleCategoryPanelEvent.c:12, :55 |
| CTRL+8 | LIST = list-state pointer, 0 outside Buy/Sell | ptr | RunBuyList.c:11-16, RunSellList.c:11-16 |
| CTRL+0x14 | `equipmentListInputEnabled` (saved/zeroed around the limited-stock modal) | s32 | RunItemList.c:39, :441-444 |
| CTRL+0x18 | QTY = quantity-selector UiObj, 0 when none | ptr | OpenQuantitySelector.c:16, HandleQuantitySelectorEvent.c:142 |
| LIST+0 | `interactionState`: 1 list, 3 qty opening, 2 qty editing, 4 qty closing | s32 | RunItemList.c:195, :448, :550, :598, :631, :556 |
| LIST+4 | `menuMode`: 0 Buy, 1 Sell, 2 equipment list (not a shop sub-state) | s32 | RunBuyList.c:13, RunSellList.c:13, RunEquipmentList.c:16 |
| LIST+8 | `itemIds[0x100]` of the current category | u16[] | RunItemList.c:19, SetItemCategory.c:30 |
| LIST+0x208 | per-category row flags `[8][0x100]` (bit0 = disabled, mode 2 only) | u8 | RunItemList.c:20, :248-253 |
| LIST+0xa08 / +0xa09 / +0xa0c | `itemCount` (u8) / `selectedIndex` (u8) / `selectedItem` = &itemIds[selectedIndex] (u16*) | | RunItemList.c:21-24, SetItemCategory.c:30, :53, HandleItemListEvent.c:176-177 |
| LIST+0xa10 | `categoryIndex` 0-7 | s32 | RunItemList.c:25, SetItemCategory.c:29 |
| LIST+0xa14 / +0xa1c | `savedSelection[8]` / `savedScroll[8]` (first visible index) per category | u8[] | RunItemList.c:26-27, HandleItemListEvent.c:156-163 |
| LIST+0xa24 | `categoryDisabled[8]` (1 = tab hidden) | u8[] | RunItemList.c:28, :201-206 |
| QTY+0 | handler = `ItemMenu_HandleQuantitySelectorEvent` 0x0210899c (symbols.txt:5974) | fn ptr | ui_object.h:59, OpenQuantitySelector.c:16 |
| QTY+0x1c/+0x1e | panel x, y | s16 | ui_object.h:67-68 |
| QTY+0x7c | HitRectSet (3 rects) | | HandleQuantitySelectorEvent.c:8, :59-106 |
| QTY+0x1c0 / +0x1c1 / +0x1c2 | `selectorState` (u8: 1 open, 2 closing) / quantity (s8, mirror of list panel +0x8c) / item id (u16) | | HandleQuantitySelectorEvent.c:9-11, :51, :115, :139; SetQuantity.c:2-8; RunItemList.c:708 |
| GIL | `gMainSaveBlock` 0x0212b0a0 (symbols.txt:7941) + 0x265c = 0x0212d6fc | u32 | save_data.h:191, SaveDataBlocks.c:3-7 |
| INV | `gMainSaveBlock` + 0x1c3c: {u16 id, s8 equipped, s8 owned}; runs 0x19c @+0, 0x13 @+0x670, 0xcc @+0x6bc, linear search by id | | save_data.h:103-107, Inventory_FindEntry.c:5-23, Inventory_GetEntryArrayForItem.c:3-12 |
| tables | table n pointer = word at 0x02131458 + 8n (`gSystemDataTables`, symbols.txt:8176); 0 while loading | | SystemDataTableLoads.c:5-8, :85-91 |
| UI roots | `gUiObjectRegistry` 0x02130fc8 (symbols.txt:8148): 28 root UiObj pointers; a parentless object is added when attached | | UiObjectRegistryData.c:3-9, UiObj_AttachChild.c:23-24 |
| text panels | `gUiWindows` 0x02131644 (symbols.txt:8187) +0x14 -> ctx; ctx+0x8c: 6 panel ptrs; panel+0x7c id (s32), +0x82 message id (u16), +0x8c HitRectSet (flag 1), in use when bit 17 of +0x88 is 0 | | UiTextPanel_FindById.c:3-33, UiTextPanel_Show.c:2, UiTextPanel_IsInUse.c:3-12, UiTextPanel_PollTouchState.c:28 |
| Obj windows | `gObjManager` 0x021299e8 (symbols.txt:7929) +4 -> list; list+0 head; window +4 next, +8 id, +0xc kind (2 = list), +0x1a4 status; list window +0x68e selectedChoice | | obj_window.h:94-116, :272, :420-437; Obj_FindById.c:4-13 |
| lobby msg window id | `gShopMainMessageWindowId` 0x02139b00 (ov008 symbols.txt:79) | s32 | ShopRecipeGroupMenus.c:46 |

HitRectSet (`TouchHitRectRuntime.c:4-18`): 16 x {s32 x0, y0, x1, y1, flags}
then s16 count (+0x140), u8 enabled (+0x142); a point hits when
x0<=x<=x1 and y0<=y<=y1 (`:199-201`), first match wins.

The category, list and help panels and the list widget are task locals of
`ItemMenu_RunItemList` (`RunItemList.c:152-154`, `:184-187`). They are
reachable only by scanning UI roots for handler (+0) =
`ItemMenu_HandleCategoryPanelEvent` 0x021071ac, `ItemMenu_HandleItemListEvent`
0x02107e68, `ItemMenu_HandleHelpPanelEvent` 0x021078a0 (symbols.txt:5959,
5966, 5963). They become registered roots because each is created without a
parent (`RunItemList.c:184-187`) and shown with `UiObj_ShowTree` ->
`UiObj_SetVisible` -> `UiObj_AttachChild(0, obj)` (`UiObj_ShowTree.c:28`,
`UiObj_SetVisible.c:26`, `UiObj_AttachChild.c:23-24`); not checked at run
time. Category hit rects: panel +0xd4 (HitRectSet, flag 4). List hit rects:
list panel +0x90 (`HandleItemListEvent.c:99`). List widget = list panel +0x88 (`HandleItemListEvent.c:15`, `:93-94`):
UiList +0x9e columnCount, +0xa0 itemCount, +0xa2 cursorColumn, +0xa4 cursorRow,
+0xa6 scrollRow, +0xa8 scrollColumn, +0xaa hasScrollableRows, +0xc4 bit 4
hit test enabled (ui_list.h:96-127). First visible index =
columnCount*scrollRow + scrollColumn + cursorColumn (`DrawItemRow.c:71`).

## 1. Sub-states

`ShopRecipeGroupMenus.c` is cited as SRGM, `ItemMenu_RunItemList.c` as RIL,
`ov008/ItemMenuAbilityPreviewRuntime.c` as APR.

| sub-state | RAM condition | evidence |
|---|---|---|
| Lobby choice (rows 0-2, plus rows 3-4 when save flag 0x4c = 1) | ov008 loaded, CTRL+8 == 0, an Obj list window (kind 2) is open, `gShopMainMessageWindowId` != -1 shows the help line; choice = window +0x68e. Window status 7 = chosen, 9 = cancelled, 5 = closed (the window id itself is a task local) | SRGM:72-177, Shop_CreateMainChoiceWindow.c:32-48 |
| Lobby greeting / farewell message | `gShopMainMessageWindowId` window open with no list window (0xc351 on entry when flag 0x4c = 1; 0xc352 after B) | SRGM:94-120, :150-157, :178-206 |
| Buy list | CTRL+8 != 0, LIST+4 == 0, LIST+0 == 1, QTY == 0 | RunBuyList.c:11-14, RIL:195, :368 |
| Sell list | same with LIST+4 == 1 | RunSellList.c:13 |
| Quantity editor | LIST+0 in {3, 2, 4} and QTY != 0; editable only at 2 | RIL:448-459, :548-560 |
| Purchase / sale confirm | none: A in the editor commits at once (no Yes/No window) | RIL:597-628 |
| Error: not enough gil (0xc358) / can't carry more (0xc35f) | LIST+0 == 1, LIST+4 == 0, a kind-0 Obj message window is open, list hit test off (UiList +0xc4 bit 4 = 0); which one = `ItemMenu_CheckPurchase` result 1 / 2 for the selected item | RIL:392-406, CheckPurchase.c:5-10 |
| Error: not sellable (0xc35a) / equipped (0xc359) | as above with LIST+4 == 1; `ItemMenu_CheckSale` 1 / 2 | RIL:407-424, CheckSale.c:5-11 |
| Limited-stock notice (0xc361), before the editor opens | LIST+4 == 0 (RIL:434), LIST+0 == 1, message window open, check result 0, selected item record +0x24 bit 5 (`flag05`) set; CTRL+0x14 forced to 0 during it | RIL:438-446 |
| Item Info sheet, item page (sub engine) | `gItemInfoState` 0x02132634: +0x20 == 1, +0x28 == 0, +0x8 == 2, +0x3c == 1, +0x2c == 0; CTRL+0 == 0 | ItemInfo_RunItemViewTask.c:13-31, ItemInfoDetailView.c:415, MenuTransition.c:111-117 |
| Item Info, unit-type permission page | `gItemInfoState` +0x20 == 1, +0x28 == 1, +0x3c == 1; CTRL+0 == 1 | ItemInfoEquipmentPermissionView.c:167, :227-245; RIL:494-497 |
| Item Info page swap in progress | `gMenuGraphicsControl` 0x02131cf0 +8 != 0 | MenuTransition.c:4-8, :208-217 |
| Ability preview (R) | list panels hidden; `gItemMenuAbilityPreviewContext` (ov008 0x02139d10) != 0, ctx+0xc (task) != 0, ctx+0x10 (panel) != 0, panel+0x1d2 in {3, 5}, panel+0x80 != 0 | APR:108-135, :384, :568-594, :685-693; RIL:503-546 |
| Ability help popup | open per `HelpWindow_IsReady` (HelpWindowRuntime.c:114-121); preview panel +0x1d4 = last help message id, not reset on close | APR:470-496 |
| Sell Loot (browse / no-interest 0xc35a / bazaar warning 0xc367 / editor) | `gShop`+4 != 0; details under section 2, Sell Loot | Shop_RunSellItemList.c:118, :353 |
| Bazaar (recipe menu) | `gShop`+0 != 0 (heap 0x18c0); contents not inventoried | Shop_RunRecipeSelectionMenu.c:169, :497-498 |
| Fitting Room | leaves the overlay (`EventScript_StartQueuedModeScript(5)`); not a shop view | Shop_ExitToQueuedSceneScript.c:8-16, SRGM:142-143 |

Screens: the list panel is drawn by engine A in its 3D layer (onescreen-spike.md:13-15);
Item Info uses the sub engine (`Bg_ConfigureSubLayout`, MenuTransition.c:107,
:115). The quantity editor and preview register touch rects, so they share
the touch screen; their engine was not checked.

## 2. Elements

### Lobby

| element | drawn by | data | native |
|---|---|---|---|
| choice rows 0-4 (labels) | Shop_CreateMainChoiceWindow.c:33-40 | messages 0x5e2b+i (group 24, 107+i); rows 3-4 only when flag 0x4c = 1 | message table |
| disabled rows 0, 1, 2, 4 | :43-48 | flags 0x4c = 1 and 0x30 = 0 | flag i = bit i&7 of byte `gMainSaveBlock`+0x2694+i/8 (SaveData_GetFlag.c:4-8, BitArray_Test.c:3-12, save_data.h:203) |
| cursor | Obj list window | window +0x68e | plain read |
| help line + shopkeeper face | SRGM:87, :164-172 | `gShopMainChoiceMessageStorage[choice]` = 0xc353+choice (group 50, 3+choice) | message table |

### Buy / Sell list (one list for both; LIST+4 picks)

| element | drawn by | data | native |
|---|---|---|---|
| category tabs (8 layout elements, selected / other variants, packed right-to-left) | HandleCategoryPanelEvent.c:101-130 | LIST+0xa24 hidden flags, LIST+0xa10 selected | plain read |
| category name | :118 | message 0x4656+cat (group 18, 6+cat), eight names | message table |
| L/R arrows (elements 8, 9) | :150-156 | shown when >1 tab enabled | count LIST+0xa24 zeros |
| column headers | no code writes them (checked HandleCategoryPanelEvent, HandleItemListEvent, DrawItemRow, HandleHelpPanelEvent) | layout `shop_menu` layout 3 static content | not established; DSL format undocumented |
| row: item name (dimmed when unaffordable / unsellable) | DrawItemRow.c:85-109 | id = LIST+8[i]; message id+0x2af8 (group 11, index id); dim = CheckPurchase != 0 (buy) / CheckSale != 0 (sell) | message table + getters below |
| row: price | :88-96, :114 | `ItemMenu_GetBuyPrice` / `ItemMenu_GetSellPrice` | getter, write-free (below) |
| row: equipped / held | :86-87, :115-116 | INV entry +2 / +3 (held includes equipped: sell max = held - equipped, RIL:657) | plain read |
| row: icon | :117-123 | section 4 | ROM |
| row: limited-stock mark (element 0x16) | :124-132 | item record +0x24 bit 5 | table read |
| row: equipment row indicator (element 0x2d, not in Sell; meaning not established) | :133-137 | byte var 0x201 + id/8, bit id&7 (`ItemMenu_GetEquipmentRowIndicatorFlag.c:5-16`), cleared on purchase (RIL:627) | `gMainSaveBlock`+0x2794 byte vars (save_data.h:204) |
| selected-row highlight | :80-84 | row == UiList selected index | UiList fields |
| scrollbar | UiList render | UiList +0xaa, +0xac/+0xad colours, +0xae x offset | ui_list.h:102-105 |
| gil plate | ItemMenu_HandleHelpPanelEvent.c:60, ShowHelpNumericWindow.c:8-17 | numeric window, source mode 0 = gil (UiWindowResourceLoadRuntime.c:171, :270); during a sale/purchase the window moves GIL itself step by step (:252-254) | GIL |
| description box: 3 lines | FormatItemHelp.c:53-66 | message id+0x9858 (group 39, index id), split at segment ends; with a bonus effect the lines rotate (:48-52) and line 3 = message bonus+0x46c4 (:85-88) | message table |
| description box: type line | :67-84, :93-100 | message type+0x4662 (record +0), + two-handed suffix 0x4661 / one-handed suffix 0x4660 for weapons, + separator 0x465f + element+0x46bc when record +4 != 0; shop consumables (0x19c-0x1ae) 0x4686 | message table; weapon = record type 1..25 (ItemData_IsWeapon.c:4-35) |
| item-info button | HandleItemListMessageHost.c:13 | text panel 0x49, message 0x23c3 (group 9, 155) | text panel table |
| cancel button | ItemMenu_HandleHelpPanelEvent.c:66 | text panel 0x4a, message 0x23de (group 9, 182) | text panel table |

Getters, all checked write-free (no stores outside locals, no allocation,
sound or I/O): `ItemMenu_GetBuyPrice` (GetBuyPrice.c:6-32; scale =
(100 - adjustment record[save +0x2668] +0xa)/100, x0.8 when
`ItemMenu_IsAuctionPriceAdjustmentActive`), `ItemMenu_GetSellPrice`
(GetSellPrice.c:5-28; x1.2 under the same test), `ItemMenu_CheckPurchase`
(.c:5-10), `ItemMenu_CheckSale` -> `ItemMenu_CanSellItem` (.c:3-23),
`Inventory_GetOwnedCount` / `GetEquippedCount` -> `Inventory_FindEntry`,
`ItemData_GetRecord`, `SystemData_GetShopItemEntry` /
`GetExtendedItemRecord` / `GetAdjustmentRecord` -> `SystemData_GetTable`
(SystemDataTableLoads.c:85-91), `Auction_GetEffectiveAssignmentCode` ->
`Auction_GetAssignmentGroupIndex` / `GroupData` / `FlagMaskOne` / `Two`,
`SaveData_GetByteVariable`. The soft-float helpers they call (`_fflt`,
`_fdiv`, `_fmul`, `_ffixu`; `match.py asm`) are handwritten .s with no store
instruction and no I/O address (`grep -c str` = 0). While the adjustment
table (12) is not loaded the buy scale falls back to 1.0 (GetBuyPrice.c:9-10);
the list loads it on entry (RIL:177-183).

### Quantity editor (layout 0x19, QTY object)

| element | drawn by | data | native |
|---|---|---|---|
| item name | HandleQuantitySelectorEvent.c:54 | message QTY+0x1c2 + 0x2af8 | message table |
| icon | :55-58 | palette from `ItemIcon_CopyTextureAndGetPaletteIndex(0, id)`; texels = list row strip, rect index = visible row | section 4 |
| unit price / quantity / total | :117-133 | buy or sell price (LIST+4), QTY+0x1c1, product | getters + plain read |
| max quantity (not drawn, limits input) | RIL:640-661 | buy: largest n with n+held <= 99 and n*price <= GIL, 1 if limited stock; sell: held - equipped | recompute |

### Item Info sheet (sub engine)

`gItemInfoState` +4 = item id (ItemInfo_SetItem.c:11). No unit: rows are
built with unit 0 (ItemInfo_DrawItemStats.c:88), so no current AP, no bars,
no mastered marks, no comparison in the shop.

| element | drawn by | data | native |
|---|---|---|---|
| item name | ItemInfoItemName.c:27 | message id+0x2af8 | message table |
| item icon | ItemInfoItemName.c:28 -> ItemInfoIconOffsets.c:48-91 | section 4 | ROM |
| Move, Jump, Evasion, Speed | ItemInfo_DrawItemStats.c:55-66 | record +0x19, +0x1a, +0x18, +0x17 (u8), drawn if nonzero | table read |
| Attack / Defense | :67-80 | +0x13 / +0x14; item 0x3f adds byte var 5, item 0x152 adds byte var 6; drawn if > 0 | table + save read |
| Magick, Resistance | :81-86 | +0x15, +0x16 | table read |
| stat labels, frame | not drawn by code; nc.pak tilemaps 0x27 (BG0), 0x29 (BG2) | ItemInfoDetailView.c:324-325 | ROM (labels in those maps not checked) |
| ability rows (<= 3): name | :88-112 | `ItemAbility_BuildLearningRows(0, id, 3, rows)`; message abilityId+0xbb8 (group 3) | call with own 36-byte buffer: write-free with unit 0 (agent read every callee; see gaps) |
| ability-type icon | :101 | `ItemInfo_GetAbilityIconIndex`: 1..0x335 -> 1, 0x336..0x352 -> 2, 0x353..0x37a -> 3 (ItemInfoAbilityDetailContent.c:254-260) | pure |
| job label | :97-98 | row +9 jobLabelId; skipped when row +7 = 1 (unk_12 0x45-0x51) | atlas, section 4 |
| AP needed | :99 | row +0xa learnLimit x10, max 999 (AbilityProgress_GetDisplayValue.c:3-11) | arithmetic |

Permission page: no text; per job label, cells coloured from save flags,
roster templates and unit-type tables (ItemInfoEquipmentPermissionView.c:62-234,
reads only).

### Ability preview (R)

Built once into a heap buffer at panel+0x80 (APR:384-407), so a native view
reads it: +0x000 icon texels, +0x080 icon palette, +0x088+i*0x208 job-label
texels, +0x6a0 {u32 name ptr, u16 item id}, +0x6ac+i*12 rows {u32 ability
name ptr, u16 ability id, u32 bits: 0-7 learnLimit, 18 show-AP}. Unit 0 (APR:391):
AP shown = learnLimit x10, bar width always 0. Ability list = UiList at panel+0x7c.
Text panel 0x48 = 0x233b (help button label) (APR:419-420). Help popup message =
abilityId+0x7918 (group 31).

### Sell Loot (lobby choice 4, `ov008/Shop_RunSellItemList.c` = SRS)

SELL = `gShop` (ov008 0x02139b40, symbols.txt:84) +4, heap block 0x1d4,
non-zero only during Sell Loot (SRS:118-120, :352-353). CTRL+8 is 0 then.

| SELL+ | type | meaning | evidence |
|---|---|---|---|
| 0 | u32 | mode: 0 browse, 2 editor opening, 1 editing, 3 closing / selling | SRS:12, :120, :197, :222-275 |
| 4 | u16[0xcc] | loot ids in category | SRS:13; Shop_CollectSellCategoryItems.c:23-29 |
| 0x19c | u8 | item count (named hasSelectedItem) | SRS:14; Shop_SetSellCategory.c:32 |
| 0x19d / 0x19e / 0x19f | u8 | selected index (0xff when empty) / category 0-7 / quantity | SRS:15-17; Shop_SetSellCategory.c:31-37; SRS:200, :282-324 |
| 0x1a0 / 0x1a8 / 0x1b0 | u8[8] | saved selection / saved first visible / category empty (set once at entry) | Shop_HandleSellItemListMessage.c:175-182; SRS:128-139 |
| 0x1b8 | bits | bazaar-ingredient flag, bit (id - 0x1af) | SRS:20, :178-179; Shop_MarkSellConfirmationItems.c:11-28 |
| 0x1d2 / 0x1d3 | u8 | cancel / confirm requested by list events | SRS:21-22, :152-154 |

Elements: rows (Shop_DrawSellItemRow.c:63-117): name (message id+0x2af8,
dimmed when `ItemMenu_CanSellItem` = 0), held count, sell price, rank marks
(extended record +5: rank 3/4/5 -> 1/2/3 marks), icon. Tabs: loot
categories, name message 18101+c (group 18 / 101+c, eight
names; Shop_HandleSellCategoryPanelMessage.c:95-106),
id ranges `gShopSellCategoryItemBounds` {431, 459, 486, 507, 540, 574, 596,
614, 635} (Shop_IsItemInSellCategory.c:4-24). Help: 3 segments of message
39000+id (Shop_UpdateSellItemHelpText.c:35-52). Gil and Cancel panel as in
Buy/Sell. Quantity editor: the same QTY object; it shows the sell price
because CTRL+8 == 0 (HandleQuantitySelectorEvent.c:127-128).

Sub-states: browse (mode 0); refusal 0xc35a when
`ItemMenu_CanSellItem` = 0 (SRS:172-175); bazaar warning 0xc367 (two
choices) when the
ingredient bit is set (SRS:177-195; choice 0 = sell); editor (modes 2, 1,
3). Both windows are identified only by mode 0 + an open Obj message window
+ list hit test off; their ids are task locals (SRS:113, :182). Inputs match
the Buy/Sell list and editor, with max quantity = held (SRS:280-324), sale at
SRS:258-272.

## 3. Text

Message id = group*1000 + index (text.md "Message ids and groups"):
`system/rom/JD_message_%d.pak` entry = group, record = index. Ids used:

| text | id | group / index |
|---|---|---|
| item name | 0x2af8 + id | 11 / id |
| item description | 0x9858 + id | 39 / id |
| category name | 0x4656 + cat | 18 / 6 + cat |
| equipment type | 0x4662 + type | 18 / 18 + type |
| separator, one-handed suffix, two-handed suffix | 0x465f, 0x4660, 0x4661 | 18 / 15, 16, 17 |
| element, bonus effect | 0x46bc + e, 0x46c4 + b | 18 / 108 + e, 116 + b |
| consumable type line | 0x4686 | 18 / 54 |
| ability name, ability help | 0xbb8 + a, 0x7918 + a | 3 / a, 31 / a |
| lobby choices | 0x5e2b..0x5e2f | 24 / 107..111 |
| shop lines and errors | 0xc351..0xc367 | 50 / 1..23 (8 gil, 9 equipped, 10 not wanted, 15 can't carry, 17 limited stock, 23 loot warning) |
| buttons | 0x23c3, 0x23de, 0x233b | 9 / 155, 182, 19 |

Do not call `Msg_GetString` from the native view: its `% 1000` uses
`FX_ModS32`, which writes the hardware divider (FX_ModS32.c:5-7,
MsgGroupEventMessageRuntime.c:432). Read the loaded group instead:
`gMsgGroups` 0x0212e4e8 (symbols.txt:7956), 47 slots of 0x1c, +4 base id,
+0x10 table; record i text = table + u32 at table+6+10*i (MsgGroupEventMessageRuntime.c:430-437),
or read the pak from ROM. Text encoding: text.md "Encoding".

## 4. Icons and graphics

| graphic | source | evidence |
|---|---|---|
| item icon texels | `menu/icon_rom/itemicon%02d.pak`, bank = min(id>>8, 2), offset (id & 0xff)*0x80, 16x16 4bpp | UiMenuColorAndItemIconPaths.c:15-17, ItemIconBankLoads.c:140-163, ItemIcon_GetBankIndex.c:2-8 |
| item icon palette index | `itemicon0N.bhd` byte 4 + (id&0xff)/2, high nibble if odd, & 3 | ItemIconBankLoads.c:157-159; bhd paths UiMenuColorAndItemIconPaths.c:12-14 |
| item icon palettes | `menu/icon_rom/itemicon.plt`, texture palette size 0x60 (three 16-colour sets) | UiMenuColorAndItemIconPaths.c:18, ItemIcon_CreateTextureStrip.c:31-34 |
| category tab icons, frames, column headers, buttons' layout | DSL layout `menu/dsl_bin/<lang>/shop_menu_dsl.bin` (layouts 2, 3, 5, 0x19) | ItemMenuAndSelectResourceKeys.c:8-12, UiDsl_SubmitLoadDescriptor.c:12, UiDslArchivePathFormat.c:1-2; format not documented |
| Item Info BG / sprites / job-label atlas | `menu/nc_rom/<lang>/nc.pak` entries 0x25-0x2b, 0x40 | ItemInfoDetailView.c:293-416; sprites.md "Menu graphics resources" |
| job label | atlas index = position of label id in `gJobLabelIdsByAtlasIndexStorage` (0x0211e894); 4 copies of 0x80 bytes from atlas + ((a>>2)*64 + (a&3)*8)*0x20 (+0, +0x400, +0x80, +0x480) | JobLabel_GetAtlasIndex.c:5-17, ItemInfoDetailView.c:206-227 |
| Item Info stat layout | `menu/nc_rom/<lang>/SubResPos.bin` section 1 -> `gItemInfoViewLayoutPrefix` 0x02132c14 | ItemInfoDetailView.c:414, MenuGraphics_LoadSubResourcePositions.c:24-56 |

## 5. Actions (inject as DS input)

All rectangles are built at run time from DSL layout elements, so read them
from the HitRectSets listed under RAM anchors; no fixed numbers are in code.

| sub-state | input | effect | evidence |
|---|---|---|---|
| lobby | Up/Down, A, B, touch on rows | Obj list window: status 7 -> run choice (Fitting Room returns to the scene script), 9 -> farewell 0xc352 and exit (or sound 10 in the bazaar tutorial) | SRGM:131-157 |
| list | Up/Down (+X held to page), touch row | UiList cursor -> event 0x8000 -> LIST+0xa09/+0xa0c, `ItemInfo_SetItem` | HandleItemListEvent.c:142-186 |
| list | A, or release on a row without moving (event 0x8001 -> confirmPending) | check -> error window, or limited-stock notice, then quantity editor at 1 | RIL:377, :387-460 |
| list | B, or release on text panel 0x4a | leave to lobby (MenuTransition 6, or 9 from the permission page) | RIL:371-372, :462-467, :727-729 |
| list | Left / Right (repeat) | previous / next enabled category, wraps only on a fresh press | RIL:476-485, MoveCategorySelection.c:52-68 |
| list | press or hold on category rect n (flag 4) | select the n-th enabled category (n counts enabled tabs, not category ids) | RIL:378-386, :471-475; MoveCategorySelection.c:46-51; HandleCategoryPanelEvent.c:135-143 |
| list | L | Item Info item page <-> permission page | RIL:486-501 |
| list | R, or release on text panel 0x49 | ability preview until it closes | RIL:373-374, :503-546 |
| quantity | Up / Down | +1 / -1; on a fresh press wraps at max / 1 | RIL:662-682 |
| quantity | Right / Left | +10 / -10, clamped; on a fresh press wraps at max / 1 | RIL:683-707 |
| quantity | A, or release in QTY rect 0 (elements 0xd-0x13) | commit: gil animates by -price*n (buy) / +price*n (sell), then `Inventory_AdjustQuantity` | RIL:565-570, :597-628 |
| quantity | B, or release on text panel 0x4a | close editor (state 4 -> 1) | RIL:566-567, :630-635 |
| quantity | press/repeat in QTY rect 1 (element 0x1c) / rect 2 (element 0x1d) | Up / Down | RIL:571-589, GetQuantityTouchRegion.c:5-12 |
| error / notice windows | A or B | close (`cancelButtonAdvancesText = 1`) | MenuText_OpenMessageWindow.c:47-49; key handling in the Obj message window not traced |
| ability preview | Up/Down, touch row | move row; help popup follows | APR:596-637 |
| ability preview | Y (0x800) or release on text panel 0x48 | toggle help popup | APR:602-612, :520-528 |
| ability preview | B, R, release on panel 0x49, release outside every rect | close, back to list | APR:604-615, :641-642, :431 |
| ability preview | L | Item Info page toggle (handled by RIL) | RIL:518-533 |

Touch is ignored while any key is held (TouchHitRectRuntime.c:45). Text
panel rects: panel +0x8c HitRectSet, release = state 3
(UiTextPanel_PollTouchState.c:28-33).

## 6. Verdict on the existing reader (widescreen-redesign `port/runtime/native_hud.c`)

| claim | verdict |
|---|---|
| ITEM_MENU = 0x02132410 | confirmed: `gItemMenuControlStateStorage` (symbols.txt:8324) |
| +8 trade-state pointer | confirmed: list state, 0 outside Buy/Sell (RunBuyList.c:11-16) |
| state +0 phase 1..4 | values confirmed; meaning 1 list, 3 editor opening, 2 editor active, 4 editor closing (not monotonic) |
| state +4 buying(0)/selling, +8 u16 ids, +0xa08 count, +0xa09 selected, +0xa0c selected pointer | confirmed (RunItemList.c:17-24); ids are the current category only; +4 = 2 is the equipment list outside the shop |
| +0x18 editor object; +0x1c1 amount, +0x1c2 item, +0x1c0 | confirmed (SetQuantity.c:2-8, HandleQuantitySelectorEvent.c:9-11); +0x1c0 = `selectorState` 1 open / 2 closing (0 while opening); Sell Loot uses the same object |
| "vtable 0x0210899c" | wrong name, right value: it is the UiObj handler pointer at +0, `ItemMenu_HandleQuantitySelectorEvent` |
| ITEM_INFO = 0x02132634, +4 item | confirmed (`gItemInfoState`, ItemInfo_SetItem.c:11) |
| +0x20/+0x28/+0x2c/+0x3c flags | confirmed as flags, specific meanings: task active, permission page active, shutdown requested, graphics ready (section 1) |
| LOOT_STATE = 0x02139b44 (bazaar) | wrong: `gShop`+4, the Sell Loot block pointer, valid only with ov008 loaded (ov004 code occupies the address otherwise); the bazaar runtime is `gShop`+0 (Shop_RunRecipeSelectionMenu.c:169) |
| GIL = 0x0212d6fc | confirmed (`gMainSaveBlock` + 0x265c); it changes step by step during the buy/sell animation |
| calls ItemMenu_GetBuyPrice / GetSellPrice / Inventory_GetOwnedCount | confirmed write-free (section 2, getters) |

## One-screen view: permission page and ability preview (2026-12-01)

- Permission page: `port/ui/read_shop.c` read_permissions repeats
  ItemInfo_UpdateUnitTypeEquipmentPermissionTilemaps
  (ItemInfoEquipmentPermissionView.c:62-150) without the tilemaps: for each
  label in `gJobLabelIdsByAtlasIndexStorage` (0x0211e894), the label's first
  unit type (`JobLabel_GetUnitTypes`), known when its requirement record's
  save flag and first template are met (unit type 0x91: template 7 in the
  roster), and `UnitData_GetProperty(0, type, itemType + 0x8f)`. Every
  getter on that path was read and has no stores (see read_shop.c). The view
  draws the jobs four to a row in atlas order, job names from group 1
  (1000 + unit type), unknown ones as message 9154.
- Ability preview: read from the preview buffer (section 2) through
  `gItemMenuAbilityPreviewContext` when its task is set and the panel's
  lifecycle message (+0x1d2) is 3 or 5 (ItemMenu_IsAbilityPreviewBusy,
  APR:164-180); rows at buffer +0x6d4 (APR:396-399), cursor from the panel's
  UiList. The help popup is not drawn; the selected row's help text (group
  31) is always shown under the rows instead.

## Gaps

- What a permission value above 1 means (the page colours cells by
  3 - value, ItemInfoEquipmentPermissionView.c:127-128) is not established;
  the view lights every nonzero value.

- DSL layout format (`shop_menu_dsl.bin`, `hensei_dsl.bin`) is not
  documented: tab icons, column headers, frames and element positions are not
  established.
- Error-window identity: no RAM field holds the open message id; the doc's
  rule recomputes the check. The Obj message window's message storage was not
  inventoried.
- Ability AP limits need sysdata tables 2 and 3, which may not be resident in
  the shop (SystemDataTableLoads.c:96-107); read `system/rom/sysdata.pak`.
- Palette rows the Item Info icon uses (sub BG 0xd-0xf) and the writer of
  `gItemIconBankHeaders` are not established.
- Bazaar recipe menu, its sub-screen preview (`ShopSubDisplayPreview.c`) and
  the Fitting Room are not inventoried.
