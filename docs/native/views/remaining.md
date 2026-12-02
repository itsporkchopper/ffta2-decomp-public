# Remaining views: bazaar, auction, results, Scion, Territory

Per-sub-state inventories for the screens no other view covers, in the same
form as shop.md, battle.md and party.md. Paths are under `src/`. `sym:N` is
a line of `config/usa/arm9/symbols.txt`, `oNsym:N` a line of
`config/usa/arm9/overlays/ov00N/symbols.txt` (overlay symbols are valid
only while that overlay is loaded). Keys and touch flags: shop.md header
(X 0x400, Y 0x800, Start 0x8: main/Pad.c:40). Message id = group*1000 +
index, written id (group/index); message texts were read from
`system/rom/JD_message_0.pak` with `tools/ffta2text.py dump`. Never call
`Msg_GetString` (FX_ModS32 hardware divider, shop.md section 3); read the
loaded group or the ROM pak. All rows are code reading unless they say
otherwise; nothing here was checked at run time.

## 1. Bazaar (ov008, shop lobby choice 3)

RUN = ov008/Shop_RunRecipeSelectionMenu.c, SRGM = ov008/ShopRecipeGroupMenus.c,
SRIM = ov008/ShopRecipeIngredientMenus.c, SSDP = ov008/ShopSubDisplayPreview.c,
BRGL = ov008/Shop_BuildRecipeGroupList.s (hand-written asm),
ISW = main/ItemSelectWindowRuntime.c, MT = main/MenuTransition.c.
Mechanics: docs/mechanics/bazaar.md. A trade sets the result's listing bit
(it becomes buyable) and takes one of each chosen loot; it adds no item and
spends no gil (bazaar.md:4; RUN:388-405).

### RAM anchors

`gShop` 0x02139b40 (o8sym:84, 0x14): +0 R = bazaar block (heap 0x18c0), +4
loot-sale block, +8 preview stop requested, +0xc preview ready, +0x10 blink
phase (SSDP:88-92, :117-122, :877-878, :919, :959-960).

| R+ | type | meaning | evidence |
|---|---|---|---|
| 0 | u32 | state: 0 recipe-group list, 1 ingredient pick and after | SRGM:573; RUN:222, :274, :295, :302, :473 |
| 4 | ptr[0xcc] | inventory entry of loot 0x1af+i (+3 owned, s8) | BRGL:48-51; SRIM:159-160 |
| 0x334 | [106] x 0x30 | groups {u16 groupId; pad; ShopRecipeGroupData*; s32 recipeState[10]} | RUN:39-44; BRGL:170, :175 |
| recipeState | | 0 none; 1 exists, an ingredient not owned; 2 all owned; 3 already listed | BRGL:213, :254, :258-262 |
| 0x1714..0x1717 / 0x1718 | u8 x4 / u16 | group count, selected, first visible, back requested / group id under the cursor | RUN:49; SRGM:551, :557-558, :578; BRGL:380 |
| 0x171a / 0x18b3 | u16[0xcc] / u8 | owned loot ids of the current slot's category, sorted / count | SRIM:137-168 |
| 0x18b2 | u8 | may leave (nothing tradable, or after a trade) | RUN:176-199, :472 |
| 0x18b4 / 0x18b5 / 0x18b6 | u8 / s8 / u8[3] | selected choice / current slot 0-2 / slot category codes 1-8 (group's first recipe) | RUN:235-236, :313-328; SRIM:139-148 |
| 0x18ba / 0x18bc | u16 / u16 | pendingItemId (matched result, else 0) / group traded last (dimmed, refused) | SSDP:521, :554, :849; RUN:474; SRGM:351-355, :605 |

Preview state P = `gShopRecipePreviewSelection` 0x02139b60 (o8sym:86), static:

| P+ | meaning | evidence |
|---|---|---|
| 0 | u16 chosen loot per slot [3] | SSDP:50-51, :505 |
| 6 / 8 | recipe group id / matchedItemId | SSDP:52-53, :428, :552 |
| 0xa / 0xd | slot category codes [3] / per-slot IG masks [3] (bit g-1 = a recipe of IG g uses that loot) | SSDP:188-189, :435, :532 |
| 0x10..0x15 | mode (1 ingredient view), slot count, current slot (-1 none), matched IG, mask of IGs matching the chosen loot, marker tick | SSDP:399, :843, :430, :445, :240, :548-553, :851-856 |
| 0x34 | u16 msgIdCache[7]: 0-2 slot labels, 3-5 loot names, 6 (0x02139ba0) result text id | o8sym:101-102; SSDP:503, :569, :812 |
| 0x48 / 0x4a / 0x4d | y offset 0..0x30 / scroll step (0 settled) / bit0 redraw, bit1 show match | SSDP:829-850, :356, :61-62 |

Grade = IG = `ShopRecipeGroupEntry.indicatorGroup` 1..5, one per recipe in
a group (include/item_data.h:147-158; SSDP:532, :546-553). Loot rank A-E
(message 50019) and the row rank marks (extended record +5, shop.md:200-202)
are other fields; a link between them and IG is not established.

Panels (root UiObj, handler at +0): group list 0x02133c58 (o8sym:10; +0x80
help, +0x88 UiList, +0x100 HitRectSet; SRGM:434-442), group help 0x02133794
(o8sym:8), remove-button host 0x021348f0 (o8sym:14), item selector
`ItemSelect_HandleWindowEvent` 0x0210c2d0 (sym:6039; +0x80 bit 5 input off,
+0x85 pending action, +0x374 category count, +0x376 selected category,
+0x378 rows of 0x10 {cat, rowOff, u16 count, first, sel, u16* ids, u8* flags
(bit0 dimmed, bit1 chosen mark)}; ISW:20-36, :114-124), receipt help
`ItemMenu_HandleHelpPanelEvent` 0x021078a0 (sym:5963; +0xcc item;
RUN:421-423).

### Sub-states

| sub-state | RAM condition | evidence |
|---|---|---|
| group list | R != 0, R+0 == 0, group-list root present | RUN:172-222 |
| tutorial 50018 (list), 50019 (pick), 50021 (first pick) | save flag 0x45 == 0; no RAM id | RUN:207-211, :267-271, :283-290 |
| ingredient pick | R+0 == 1, selector present, selector +0x80 bit 5 clear, P+0x10 == 1, P+0x4a == 0 | RUN:229-272; SSDP:398-405 |
| trade confirm 50013 (two choices; choice 0 confirms) | R+0x18ba != 0, selector input off, Obj message window open | RUN:363-387; SRIM:176-190 |
| back-out confirm 50020 (two choices) | B with a slot filled; selector input off, message window open | RUN:293-311 |
| receipt 50014 (item-available notice with the item name), item page | R+0x18ba != 0, selector gone, help root 0x021078a0 present, gShop+0xc == 0, `gItemInfoState`+0x28 == 0 | RUN:388-466; MT:139-142; shop.md:79 |
| receipt, job grid (permission page) | as above, `gItemInfoState`+0x28 == 1 | RUN:455-463; MT:103-118; shop.md:80 |
| exit | R+0x1717 == 1; first visit sets flag 0x30 and runs queued mode script 6; R freed | RUN:216-220, :490-498; SRIM:257-272 |

No error windows: refusals are sounds (last-traded group SRGM:569-570; leave
before allowed :577-582; Y on an empty slot SSDP:493; A on a dimmed row
returns, ISW:302). No gil or quantity checks (bazaar.md:4). The two prompts
are told apart only by flow; window ids are task locals (RUN:133-135).

### Elements

| state | element | drawn by | data | native |
|---|---|---|---|---|
| list | group name, dimmed when g == R+0x18bc | SRGM:350-355 | 24000+g (24/g) | message table |
| list | 5 IG indicators per row, `shop_menu` rect 15+recipeState | SRGM:370-425 | R groups + `Shop_GetRecipeSlotIndicatorGroup` | reimplement from reads |
| list | help, 3 segments | SRGM:252-268 | 53000+group id (53/g); group 53 loaded only RUN:151-491 | gMsgGroups or ROM |
| list | Cancel panel 0x4a, dim until leaving is allowed | SRGM:587-595 | 9182 (9/182) | text panel |
| pick | category tabs (only codes in R+0x18b6) | main/ItemSelectCategoryPanel.c:99 | 18100+code (18/100+code) | selector +0x374.. |
| pick | rows: icon, name (dim if bit0), owned count, rank marks, chosen mark 0x2c | main/ItemSelect_DrawItemListRow.c:55-94 | 11000+id (11/id) | row ids/flags + `Inventory_GetOwnedCount` |
| pick | help | main/ItemSelect_SetItemHelp.c:18-35 | 39000+id (39/id) | message table |
| pick | panel 0x4b (remove button) 9160 (9/160), bright when the slot is filled | SRIM:22-29, :45 | P+0 | plain read |
| pick (sub) | slot category label | SSDP:809-812 | 18055+code (18/55+code) | P+0xa |
| pick (sub) | per slot: chosen loot name and icon; 5 IG pips lit by P+0xd | SSDP:503-505, :301-342, :640-657 | P+0, P+0xd | plain read |
| pick (sub) | IG indicators; matched one blinks (state 4) | SSDP:706-776 | R states, P+0x13 | reimplement |
| pick (sub) | result text: no match 24000+group; matched but owned count == 0 (not the listing flag) -> 18018 (placeholder name); else 11000+item | SSDP:558-569 | P+8, cache 0x02139ba0 | plain read |
| pick (sub) | result icon (palette 11 = blank) | SSDP:347-360, :777 | P+8 | ROM icon |
| receipt | description box (layout 5; no gil or Cancel since CTRL+8 == 0); panel 0x49 (item-info button) 9155; Item Info sheet / job grid on the sub engine | main/ItemMenu_HandleHelpPanelEvent.c:47, :58-67; main/ItemMenu_HandleItemListMessageHost.c:13; RUN:396; MT:139-142 | help +0xcc; `gItemInfoState`+4 | shop.md:121-122, :152-173 |

### Art

| graphic | source | evidence |
|---|---|---|
| list window, rows, help | `shop_menu` DSL (CTRL+4): layout 9 list (UiList 0xa, 5x1), 0xa row (text 4, indicators 0xb+6k..0xf+6k), 0xb help | SRGM:294-301, :481, :494-522; ffta2dsl dump |
| selector | layouts 0xc tabs, 0xd list (cell 0x18), 0x14 help | ItemSelectCategoryPanel.c:146; ItemSelect_HandleListPanelMessage.c:84; ItemSelect_HandleHelpPanelEvent.c:55 |
| sub-screen preview | nc.pak 0x45 BG palette, 0x46 chars, 0x47 tilemap, 0x48 OBJ palette, 0x49 sprites; positions SubResPos.bin section 2 -> `gShopPreviewGroupLabelRightX` 0x02139c6c (o8sym:115) | SSDP:894-898, :918 |
| preview sprite lists | 0x20+code category icon, 7+i slot frame, 0xf+i pips, 1-5 IG indicators, 6 result frame | SSDP:628-783 |
| item icons | shop.md section 4; sub BG map offsets 0xd2/0x1d2/0x2d2, palette +13; result at sprite texture +0x380 | SSDP:301-360 |

### Actions

| state | input | effect | evidence |
|---|---|---|---|
| list | Up/Down, touch row (list +0x100) | cursor -> R+0x1715/+0x1716/+0x1718, preview group | SRGM:537-561, :524, :598 |
| list | A or tap | state 1, or refusal sound (last-traded group) | SRGM:563-575 |
| list | B or panel 0x4a | leave if flag 0x30 or R+0x18b2, else refusal | SRGM:526, :576-583 |
| pick | Left/Right, touch tab (category panel +0x84, flag 4) | switch slot to the tab's category | ISW:234-271; RUN:312-335 |
| pick | Up/Down, touch row (list panel +0x98) | R+0x18b4 | ISW:282-296; RUN:336-348 |
| pick | A | fill the slot, recompute match, 50013 when matched | ISW:298-307; RUN:281-292, :363-387 |
| pick | B or panel 0x4a | nothing filled -> list; else 50020 | ISW:274-280, :310-311; RUN:293-311 |
| pick | Y or release on panel 0x4b | clear the current slot | RUN:351-360 |
| confirm | choice 0 | trade (above), flag 0x45, row-indicator bit; flag 0x2b for items 0xe3/0xe5 | RUN:388-405 |
| receipt | L/R (0x300) or panel 0x49 | item page <-> job grid (transitions 7/8) | RUN:448-464 |
| receipt | close the 50014 window (keys not traced) | back to the list (transitions 0xd/0xe) | RUN:435-475 |

Write-free: `Shop_GetRecipeSlotIndicatorGroup` (SRGM:214-229),
`Shop_GetPreviewIngredientBySlot`, `Shop_IsPreview{ScrollStopped,Ready}`
(SSDP:256-262, :410-413, :942-945), `Shop_GetRecipeGroupData`,
`ItemRecipe_GetData`, `ItemMenu_GetItemListingFlag`, `Inventory_GetOwnedCount`,
`ItemSelect_GetSelectedItem`. Never: `ItemSelect_TryConsumeResult` (ISW:360),
`Shop_SetPreview*` (SSDP:490-570), the preview and row drawers, the help-text
setters (Msg_GetString), `Shop_BuildRecipeGroupList` (BRGL:351).

## 2. Auction (ov005 hall, ov004 bidding)

ov004 and ov005 load at the same address 0x02132fc0 (o4sym:1, o5sym:1);
the resident one = `gLoadedOverlayId` 0x0211c114 (sym:6598;
main/OverlaySlots.c:3, :15): 4 bidding (main/Auction_RunScene.c:13), 5 hall
(ov005/AuctionSub_RunOverlayTask.c:17). So the reader's AUCTION_BOARD
0x02138dc0 = `gAuctionSub` (o5sym:90) and AUCTION_RUNTIME 0x0213e0d0 =
`gAuction`+8 (o4sym:207) are never valid together. No phase field exists:
sub-states derive from the fields below. A = ov004/Auction_Main.c, BR =
ov004/AuctionBidderRuntime.c, S = include/auction_state.h, AS = auction save
state 0x0212da8c (`gMainSaveBlock`+0x29ec; include/save_data.h:133-152, :206),
ov005 files are `ov005/AuctionSub_*.c`, the rest ov004.

### RAM anchors

| name | address / offset | meaning | evidence |
|---|---|---|---|
| gAuction | 0x0213e0c8: +0 main gfx, +4 aux gfx, +8 RT (0x8ef4 heap, 0 after exit) | | S:16-18, :231-235; BR:623, :815 |
| RT+0x60 / +0x64 | s32 timer counter (clamped to table 27 record u16 +8, by area) / roundLength | | S:157-158; A:259-263; BR:316 |
| RT+0x68[6] | s32 selection per bidder, [0] player: 0..3 chip, 4 none, 5 spent | | S:159; Auction_SelectBidderSlot.c:14-20; BR:886 |
| RT+0xcc / +0xd0[8] / +0x96d | tick count / tick frames / current tick (s8) | | S:168-169, :182; A:225-256 |
| RT+0x114+i*0x118 | lane i: +0x10 active, +0x12 points, +0x13 clan id, +0x14[4] chip disabled | | S:88-96; BR:478-487, :835 |
| chip counts / values | `gAuctionFirstBidderSlotValue0` 0x021318ac + 8i + k (u8) / `gAuctionBidderSlotTransferCounts` 0x0213dd80 = {1, 2, 3, 5} | | sym:8211-8218; o4sym:158; BR:484-487, :919 |
| clans | `gAuctionFirstBidderId` 0x021318e4[6]; count 0x021318a8; [0] = 0x20 player | | sym:8221, :8210; AuctionSub_AddConfiguredBidders.c:18 |
| RT+0x924[6] | ranking {s8 id, s32 points}, [0] winner | | S:174; Auction_PresentAndStoreBidderResult.c:47 |
| RT+0x96f / +0x972 / +0x973 | bidding running (u8) / round = lot index (s8) / round count | | S:184-188; A:129-137, :190, :359-360 |
| RT+0x9a0 / +0x9f0 | s32 retire dialog open / roundExitChoice (retired or skipped) | | S:191, :196; Auction_HandleRoundExitChoiceInput.c:28, :46, :85 |
| RT+0x34 / +0x8d9e[7] / +0x8dac | field UiObj (not zeroed after destroy) / result message ids / HitRectSet | | A:147-149, :332-336; Auction_InitializeMessageIds.c:9-25; Auction_RegisterInputHitRects.c:31-39 |
| lot | area `gAuctionSelectedAreaId` 0x021318a6 (sym:8208); item AS+0x2c+2*area | | Auction_RunRecordChoiceLoop.c:85, :97 |
| won lot n / fee / clan points | 0x021318e0[n] = 1 / 0x02131cd8 (table 32 u16 +4) / 0x0212d700 u16 (BOARD+0x158 mirror) | | sym:8220, :8284; AuctionSub_InitializeTypeValueRows.c:52; save_data.h:193; AuctionSub_Main.c:52-73 |
| BOARD = *`gAuctionSub` | 0x994 heap: +0x34 message window (-1 none), +0x3c fee, +0x40 prize, +0x44 balance windows, +0x390[16] text objects, +0x3e8 group, +0x3ef token-purchase choice (-1 none) | | include/auction_sub_state.h:9-10, :45-88 |

Root UiObj handlers (+0): field 0x02135ca4 (o4sym:69), lot widgets
0x021381f0/0x02138288/0x0213864c (:93-97), results 0x0213b74c/0x0213b380
(:139, :137); ov005 fee 0x0213430c, balance 0x021343f4, prize 0x021341ac,
token purchase 0x0213387c, records 0x02137160/0x021376b8 (o5sym:16-68).

### Sub-states

| sub-state | RAM condition | evidence |
|---|---|---|
| hall info message 44025-44027 | ovl 5, BOARD+0x34 != -1; A/B, touch or 0x78 frames | AuctionSub_SelectInfoMessageId.c:13-35; AuctionSub_RunInitialChoiceSequence.c:23-43 |
| hall board (lots, holders, totals) | ovl 5; sub BG + BOARD+0x390 | AuctionSub_RebuildDetailDisplay.c:64-190 |
| hall choice rows (16004-16006); help 44028/44038/44040/44042 | list window id is a task local | AuctionSub_CreateThreeChoiceWindow.c:41-57; AuctionSub_UpdateChoiceHelpState.c:21-61 |
| entry fee 44033 (fee in clan points; two choices) | short -> 44035; paid -> 44034; declined -> 44036 | AuctionSub_RunThreeChoiceWindow.c:74-104 |
| token purchase 44060+k (purchase question); 44056 can't hold more, 44057 not enough CP, 44058 quit | AS+0x9f bit 3; BOARD+0x3ef 0..3 buy, 4 done, 5 cancel | AuctionSub_Main.c:68-69; AuctionSub_RunActionChoiceList.c:49-86 |
| records lists / hall exit (choice 1; B with flag 0x4a) | handlers above | AuctionSub_Main.c:76-88; AuctionSub_RunThreeChoiceWindow.c:39-47 |
| lot choice 44066/44067 (round and lot; two choices) (+44100/44101), skip confirm 44064 | ovl 4, lot widgets live, RT+0x96f == 0, POWCNT bit 15 clear | Auction_RunRecordChoiceLoop.c:60-105; Auction_ShowChoiceMessageWithDescription.c:50-131 |
| skip confirm 44064 (Skip / Back, cursor on Back); Skip is disabled until AS+0xa1 bit 4 is set by a round's result | lot choice's second choice | Auction_RunRecordChoiceLoop.c:105; Auction_ShowChoiceMessageWithDescription.c:78-80; Auction_PresentAndStoreBidderResult.c:98 |
| lot skipped (AI-only round): waiting notice 44065, then the result | RT+0x9f0 == 1, bit 15 set, lot widget roots hidden but still in the registry | Auction_RunRecordChoiceLoop.c:107-117; Auction_RunBidderSequenceWithSpriteContexts.c:14-24; Auction_RunBidderStepsAndPresentResult (Obj window, then Auction_PresentAndStoreBidderResult) |
| round start 44023 / 44024; tutorial 44102-44105 while AS+0xa1 bit 4 == 0 | RT+0x34 != 0, RT+0x96f == 0 | A:147-188; Auction_RunBlinkSpriteMessageSequence.c:17 |
| bidding | RT+0x96f == 1, RT+0x9a0 == 0, bit 15 set | A:190-272 |
| retire confirm 44005 (Retire / Continue, cursor on Continue); a Start pressed while a tick's effects play is not seen | RT+0x9a0 == 1 | Auction_HandleRoundExitChoiceInput.c:22-46; A:237-248 (the effect waits) |
| retired: 44007 (waiting notice), then the result | RT+0x9f0 != 0, the lot widget roots destroyed | A:345-348; Auction_RunRecordChoiceLoop.c:139-152 |
| round result 44009 (round, lot and winner) (RT+0x8d9e[k]: [0] win, [6] point limit, [2..5] ties; base 44016 when group flag one) | loop left, RT+0x96f still 1 | A:273-329; Auction_PresentAndStoreBidderResult.c:47-95 |
| results screen (records list): counting | root `Auction_HandleProgressCounterListMessage` 0x0213b74c (o4sym:139) visible, RT+0xd60 == 0 | Auction_RunProgressCounterResults.c:70-77; Auction_HandleProgressCounterListMessage.c:76-210 |
| results screen: milestone award 44079-44081 (44081 with the item's icon) | RT+0xd60 == 1, a counter >= its table-29 byte +0 and its claimed bit clear; Obj message window | Auction_RunProgressCounterResults.c:78; Auction_ProcessProgressThresholdEvents.c:93-177 |
| results screen: waiting; panels 0x80 16024 (prizes button, only when RT+0x8d9d), 0x81 9182 | RT+0xd60 == 1, the prizes list root 0x0213b380 (o4sym:137) created hidden | Auction_RunProgressCounterResults.c:79-86 |
| results screen: prizes list (opened once by itself after an unlocking award, then by X or panel 0x80; B leaves) | root 0x0213b380 visible, RT+0x8ef0 == 0; its UiList at window+0x7c (selected row = columnCount * (scrollRow + cursorRow) + scrollColumn + cursorColumn, include/ui_list.h) | Auction_RunProgressCounterResults.c:79-162 |
| exit | flags 0x3a, 0x711, 0x4a set; RT freed | A:362-374 |

Run-time checks (2026-12-01, the `auction-rounds` row of
`tools/native/onescreen/fixtures.tsv`): rounds 2 and 3 run as round 1
(round banner, bidding, the round result over the field: the auction view
claims them); after round 3 the records list comes up on the bottom
screen (the top black), counts each counter up every 16 frames and, with the
synthetic Bonuses counter at 19, awards item 312 (`table 29` row 1 =
{20, 8, 312}, read from RAM at RT+0x95c) and sets saved+0xa0 bit 2. RAM
dumps of the --screens ds run: roots then are the list 0x0213b74c (and,
waiting, the hidden prizes list 0x0213b380 with flags 0x3 and the text
panel host 0x020deb14). Back in the hall (ov005), the fee and balance
windows (roots 0x0213430c, 0x021343f4) stay up beside the host's lines
from the results message on; BOARD+0x158 = 500, gAuctionChargeAmountArgument
(0x02131cd8, sym:8284) = 20, BOARD+0x3e8 (group) = 1. The prize preview
window (0x021341ac, created only when the house's group flag one is set,
AuctionSub_PrepareInfoWindowsAndMessage.c:34-35) is not reached: the
fixture's groupFlags are all 0 (the `auction-items` row reaches it, below).

Coverage (`--layout-check`, --screens wide, `auction/rounds.script` to
18770): `auction` view 1245 frames, fallback 38, `auction bidding` 10543
and 0. View shots name the fallback frames: 6020-6032 (ov004 coming up; why
no view claims them is not established; fallback in the old replay too)
and 17250-17266 (after the round-3 result: the ds dump at 17250 has
RT+0x972 == RT+0x973 == 3, so `auction_read` declines, and only the
text-panel host root 0x020def9c up, so `auction_read_records` declines;
both DS screens black). The release-auction replay without the poke, run to 21000
before the records view: `auction` 672 view / 371 fallback.

Run-time checks (2026-12-02, the `auction-items` and `auction-exits` rows;
synthetic pokes in docs/native/onescreen-fixtures.md). Item auction (group
1's flag one set; the game re-rolls the poked lots and prize before the
hall: lots 294/236/332, grand prize 321): the lot choice is
44067 and names the item with its icon (inline graphic id 10), the field's
lot reads `AS+0x2c+2*area`, the results name the item; the player wins
round 2 (Aegis Shield). Back in the hall, the prize window root 0x021341ac
is up beside the fee and balance windows (`auction_read_hall`:
prize 321), and the won lot is given as 44084 then 44085 with the item's
icon (AuctionSub_RunPendingOutcomeSequence.c:170-186); 44086 (:201) (all lots won)
is not reached. Prizes: with the 1st counter poked to 4, this auction's win
reaches milestone 5 (table 29 row 2 = {5, 3}): award 44079, RT+0x8d9d = 1,
saved+0x9f bit 4; the game then opens the prizes list by itself
(Auction_RunProgressCounterResults.c:97-122), row 0 unlocked (label 7139,
lines 44088), the other five 16025 / 44095-44099; B closes it and the
records wait with panel 0x80. Skip and retire (`auction-exits`): round 2's
lot skipped (44064, then the clans alone on the blue spectator picture,
engine A on top, the waiting notice and the result), round 3 retired after
Start (44005; engine A's picture black under the question, then the same
spectator picture). In both the reader sees RT+0x9f0 = 1; the lot widget
root 0x021381f0 is in the registry (hidden) for the skip and absent for the
retire (`AuctionSnapshot.lot_listed`; port/tests/read_auction_test.c).
Coverage (`--layout-check`, --screens wide): `auction/items.script` to
19000, `auction` 1362 view / 41 fallback, `auction bidding` 10543 / 0;
`auction/exits.script` to 13680, `auction` 917 / 15, `auction bidding`
6730 / 0. Which frames fall back in these two runs is not established
(in the auction-rounds run they were 6020-6032 and 17250-17266, above).

Designed (port/ui/view_auction.c): the prizes list as a centred sheet (six
rows, the selected one lit, its three lines below; a row click steers the
cursor, a click off the sheet is B, the hint bar's Prizes / Cancel are X /
B); skipping and retiring as spectating (the controls dimmed, the lit
Retire button or, for a skip, the Skip choice's description 44101; the
hint bar empty while the clans bid, OK while the result waits for A); the
retire question as a modal centred over the canvas (the field under it
covered); the hall's prize window as a row of the info panel (icon and
name). Inline graphics: text windows now draw their rows' inline graphics
(TextObject +0x128) through the font hook, and the hook draws ids 10 and 11
(the item icon slots) from the main-RAM copies Text_LoadInlineItemIcon keeps
(port/ui/inline_graphic.c), so the record names' token icons and the award,
lot and hall messages' item icons show; the item card the view drew under
the award is gone. Pointer tests: `auction-items-pointer.lines` (row,
close, reopen, close), `auction-exits-pointer.lines` (skip),
`auction-retire-pointer.lines` (retire).

The round-end SIGBUS (the `auction` row's old note: native `Heap_FreeById`
at frame 10627) was the rewrite, not the game or a view: frame 10647
(the A press at 10620) in both --screens ds and wide. `SpriteAnim_ReleaseLayer`
calls `manager->freeTexture((void *)layer->textureAddress)`
(main/SpriteAnim_ReleaseLayer.c:109), which the auction points at
`Auction_FreeSpriteTexture` (ov004/AuctionSpriteRuntime.c:30), defined
`(const char *fmt, ...)` and freeing `&fmt` (ov004/Auction_FreeSpriteTexture.c:3-5).
The rewrite gave variadic definitions a block parameter and the function
table entered them as they were, so the texture address (0xf470 in the
fixture) became the block and Heap_FreeById read DS 0x0000f470, outside
the window's 32 KB ITCM mapping (lldb: `SpriteAnim_ReleaseLayer+752`
`blr` through `khdays_function`, then `Auction_FreeSpriteTexture` as
`mov x1, x0; b Heap_FreeById`). Fixed in tools/native/references/emit.py
`direct_adapter` (commit 42442313e): variadic definitions get a
register-ABI entry and the table points at it.

### Elements

| element | drawn by | data | native |
|---|---|---|---|
| records row i: name 7128+i, value, gauge (full at the milestone), limit mark; step mark while counting | Auction_DrawProgressCounterListItem.c:33-74 | saved+2i (`AS` u16), table 29 byte 4i (RT+0x95c), RT+0xd6e+i | plain read |
| hall fee 16001 + value + 16002, balance (17062 in the view), prize 11000+item | AuctionSub_HandleChargeAmountWindowMessage.c:30; AuctionSub_HandleAvailableBalanceWindowMessage.c:37; AuctionSub_HandleItemPreviewMessage.c:37-39 | 0x02131cd8, BOARD+0x158, AS+0x5c+2*BOARD+0x3e8 | plain read |
| 6 lanes, row y 26i+14; clan name 13000+id (0x20 -> 13032) | BR:90; Auction_UploadMainGraphicsAndCreateText.c:28-38 | lane +0x13, +0x10 | plain read + message table |
| settled chips (x 0x24 + 6n), points digits x 0x1a | BR:90-97, :167, :186-200 | lane +0x12 | plain read |
| player's pending chip, bubble, count | BR:110-121, :168-176 | RT+0x68[0], chip counts | plain read |
| timer bar (width counter*0xd1/len, cap 0xd1), tick marks y 0xa9 | Auction_DrawProgressGauge.c:29-82; BR:214-223 | RT+0x60, +0x64, +0xd0 | recompute (game uses `_s32_div_f`, sym:745) |
| token table (sub BG0 rows 10+2i), round "N/M" tiles (8,1)/(10,1) | Auction_WriteBidderSlotTilemap.c:21-24; Auction_WriteOrdinalAndCountGlyphs.c:6-7 | chip counts; RT+0x972/+0x973 | plain read |
| lot text: area 4000+area or item 11000+item; retire label 16023 | Auction_ReplaceRecordOrItemTextObject.c:21-28; A:154 | lot | message table |
| lot widget: holder 13000+id, 3 lines 54000+id (`mini_map` layout 4) | Auction_UpdateSelectedRecordText.c:21-38 | | message table (the drawer calls Msg_GetString) |
| hall board totals; row i y 7+4i lot and holder | AuctionSub_WriteDetailByteTotals.c:35-37; AuctionSub_RebuildDetailDisplay.c:154-190 | byte var 0xa9+area | `Auction_GetAssignedBidder` |
| hall fee / balance / prize 11000+item | AuctionSub_HandleChargeAmountWindowMessage.c:30; AuctionSub_HandleAvailableBalanceWindowMessage.c:37; AuctionSub_HandleItemPreviewMessage.c:33-45 | 0x02131cd8, BOARD+0x158, AS+0x5c[group] | plain read |

Art: DSL `auc_auction` 0 field, 1 blink; `mini_map` 0, 1, 4; `auc_sys` (ov004
6, 8; ov005 0, 2, 3, 6, 8, 0xa); `help` (o4sym:195-198; BR:64, :713-722;
AuctionSub_Initialize.c:119). Textures `auction/Auc_*.tex` (chip, chip2,
pointsign, figure, gauge bar, two localized bubbles; BR:418-422, :686-692,
:944-965), palettes ss_(not_)rule(_sel), gauge_pal.plt (BR:724-745); lot
icons at chars +0x6000 (Auction_LoadItemIconTileGraphics.c:46-54). Clan
images: not established.

Screens: ov004 BG tilemaps go to the sub engine (Auction_QueueMainTilemaps.c:8-9;
main/MenuGraphics_QueueSubBgTilemap.c:9); the field is drawn as UiTexture 3D
(BR:194, :221, :634); 3D is engine A's BG0 layer (onescreen-spike.md:13-15).
POWCNT1 bit 15 (engine A on top, GBATEK) is set when bidding begins
(Auction_RunRecordChoiceLoop.c:138) and for AI-only rounds
(Auction_RunBidderSequenceWithSpriteContexts.c:14, clear :24), cleared while
the retire dialog is open (Auction_ShowRoundExitChoiceMessage.c:86, set
:101), after the result (A:328) and at exit (A:363). So while bidding engine
A is on top and the sub-BG token buttons on the touch screen; in the lot
choice engine A is on the bottom. ov005 writes no POWCNT.

### Actions (bidding: A:198-224, Auction_HandleBidderSlotInput.c:11-33)

| input | touch rect (inclusive, `gAuctionInputHitRects` 0x0213dd8c, o4sym:161, flag 4) | effect |
|---|---|---|
| Y / B / A / X | 1 (128,26)-(158,44) / 3 (152,44)-(182,62) / 2 (176,26)-(206,44) / 0 (128,6)-(206,24) | chip 0..3 (1, 2, 3, 5 points) |
| R | 5 (215,6)-(235,59) | none (4) |
| Start | 4 (136,176)-(240,192), new press only | retire dialog, not on the last tick (A:265-266) |

Keys act pressed or held; a chip with count 0 gives none and sound 0xb;
selections are spent by every bidder at each tick (A:225-231; BR:869-887).
Retire dialog: the marked choice retires, B continues
(Auction_ShowRoundExitChoiceMessage.c:89-91).

Write-free: `Auction_GetBidderSlotValue`, `Auction_IsBidderSlotActive`,
`Auction_FindBidderIndex`, `Auction_GetAssignedBidder`,
`Auction_GetAssignmentGroupFlagMaskOne`; `Auction_GetAssignmentGroupIndex`
only when `SystemData_GetTable(32)` != 0 (no null check). Do not call the
field handler (BR:131-152), `AuctionSub_UpdateChoiceHelpState`, or the text
creators (Msg_GetString).

## 3. Battle results and growth

Files are `src/main/`; a leading `UiWindow_` is dropped. F =
UiWindowEntryResultFlowRuntime.c, AD = ApplyAndDisplayUnitGrowthResults.c,
ER = UiWindowEntryResults.c, ERL = UiWindowEntryResultsList.c. Extends
battle.md section 1 rows "Battle clear banner".."Results: loot list".

### RAM anchors

| name | fields | evidence |
|---|---|---|
| flow block 0x02131ce0 | +0 resultCode byte: 2 when OUTCOME (0x0212ef07) == 1, else 4 (zeroed once read); +4 SEQ; +8 GROWTH | sym:8286-8289; F:46-51, :422-444; EventScriptSceneModeSequence.c:190 |
| GROWTH (UiObj 0x94, MODE 10) | +0x7c state: 1 audio fade, 2 EXP panel, 3 loot gap, 4 loot list, 5 destroy, 0x14 done; +0x7d delay; +0x7e u16 entry; +0x80 resultCode; +0x81 base gain (cap 0x63); +0x84 bit 4 loot pending; +0x88 EXP panel; +0x8c loot list | F:32-44, :183-288, :438-445 |
| EXP panel (UiObj 0xb4) | +0x7c phase (1 load, 3 built, 4 input, 5 closing); +0x80 entry; +0x84 resultCode; +0x85 base gain; +0x86 card count (<= 6); +0x8c bit 0 map mode (bonus hidden), bit 1 closing; +0x94+4i cards (valid at +0x7c >= 3) | HandleEntryUnitGrowthResultsMessage.c:7-24, :57-111 |
| unit card (UiObj 0x9c) | +0x80 Unit*; +0x86 resultCode; +0x87 u8 EXP gain; +0x88 u16 bonus; +0x98 bit 0 MVP, bit 1 bonus hidden, bit 2 level gained | HandleUnitGrowthResultMessage.c:7-19, :39-56; AD:6-17, :77 |
| loot list (UiObj 0xa8) | +0x7c (3 rows appearing, 4 input, 5 closing, 6 done); +0x80 frame counter; +0x85 count (<= 3); +0x86 u16 items[3]; +0x94 rows[3] | UpdateItemRewardList.c:3; UiWindowItemRewardList.c:27-72; PopulateItemRewardRow.c:2-5 |
| SEQ (UiObj 0xb8, world map) = `gUiWindowEntryResultSequenceObject` 0x02131ce4 (sym:8288) | +0x7c state 1-20; +0x7e/+0x7f entry index/count; +0x80 u16 entry ids; +0xa4 flags; +0xa8 text host; +0xac popup; +0xb0 EXP panel (dispatch) | EnterEntryResultFlowState.c:14-32; ProcessEntryResultFlowState.c:10-27; F:4-14, :410 |
| quest popup (UiObj 0xe8 = SEQ+0xac) | +0x7c (3 jingle, 4 input, 5 closing); +0x84 entry; +0x86 rows; +0x88+4r {u16 msg, u8 kind 0 gil / 1 item, u8 qty}; +0x9c u16 gil; +0x9e u16 AP; +0xa0 u8 CP; +0xa1 item count; +0xa2+4i {u16 id, u8 qty}; +0xb2 s16 counter deltas[4]; +0xd8 bit 0 mastered-marker child; values include the bonus | ER:27-33, :81-140; ERL:5-11, :63-141 |
| clear banner (UiObj 0x1a8 = WINSLOTS[12]) | +0xb4 variant (0 iff OUTCOME == 1); sequence +0xa2 current command, +0xa4 elapsed | HandleBattleClearSequenceMessage.c:14-23, :55, :73; UiSequence_ProcessCommands.c:5-21 |
| game over (UiObj 0x1b0 = WINSLOTS[11]) | +0xac state; same sequence fields | HandleGameOverSequenceMessage.c:3-8, :28-43 |
| save inputs | privilege selector secondary +0x13a0+0x22, base gain +0x13a0+0x20; loot count byte var 0xe; quest table +0x4c gil, +0x4e AP, +0x4f CP, +0x50/+0x54 items, +0x5a s8[4] deltas | include/save_data.h:345-348, :376; MenuWidget_GetItemRewardCount.c:5; MenuWidgetEntryFilteringRuntime.c:53-95 |

### Sub-states (flow order)

| sub-state | RAM condition | evidence |
|---|---|---|
| clear / fail banner (MODE 7; runs on defeat too, variant 1) | WINSLOTS[12] != 0 | EventScriptSceneModeSequence.c:176-184; HandleBattleClearSequenceMessage.c:97-99 |
| game over (MODE 15) | WINSLOTS[11] != 0 | EventScriptSceneModeSequence.c:128-131 |
| EXP cards (MODE 10) | GROWTH != 0, +0x7c == 2, +0x88 != 0; input live at panel +0x7c == 4 | F:189-197, :258-263; HandleEntryUnitGrowthResultsMessage.c:133-137 |
| level-up (per card) | card +0x98 bit 2 | AD:70-78 |
| loot gap | GROWTH +0x7c == 3 (+0x7d counts down from 10) | F:199-220, :264-274 |
| loot list | GROWTH +0x7c == 4, +0x8c != 0; only resultCode 2 or 3 (a battle produces only 2 or 4, so wins), law not broken (CTRLW bit 8), byte var 0xe +1 (cap 3) != 0 | F:202-223; MenuWidget_AdjustItemRewardCount.c:4-13 |
| clan privilege | no results screen; the selector only scales the bonus; a law break clears it | CalculateEntryUnitGrowthBonus.c:24-32; ApplyEntryResultBonus.c:8-42 |
| exit (battle) | GROWTH == 0 | F:225-226, :345 |
| map: quest text | SEQ != 0, SEQ+0xa8 != 0 (states 3, 8, 9, 12, 15, 18) | EnterEntryResultFlowState.c:72-168 |
| map: quest popup | SEQ+0xac != 0 (state 5, or 13 after a dispatch) | EnterEntryResultFlowState.c:119-120, :152-153 |
| map: dispatch EXP cards | SEQ+0xb0 != 0 (state 10), bonus hidden | EnterEntryResultFlowState.c:140-146 |
| map exit | SEQ == 0 | ProcessEntryResultFlowState.c:209-216; F:174-175 |

### Elements

| element | drawn by | data | native |
|---|---|---|---|
| card frame, MVP stars (element group 8, 0x3d/0x3f/0x40) | AD:32-50 | card +0x98 bit 0 | plain read |
| card name (0x2a) | AD:51-52 | Unit +0x0c & 0x7fff | message table / entered name |
| EXP gained (0x1a) | AD:53 | gain = base - base*(lvl - template byte 3)/10, min 1; 0 for resultCode 4 | card +0x87 |
| bonus number (0x1d, value 0x36) | AD:54-64 | slot prop 0x3b + gain*20/100*slot prop 0x35/100 (min 1) + privilege 10/20/30% of gain, cap 999, + byte var 0x194+slot with unit flag 0x800 | card +0x88 |
| old level (0x22) | AD:65-67 | pre-gain level; not stored in a field | not established (UiNumber storage unknown) |
| new level, arrow, level-up image (0x3a; group 0x25 hidden if none) | AD:68-80 | live level after `Unit_AddGrowthProgress` | Unit +0x1a |
| grid 2 x 3 cards | CreateEntryUnitGrowthResults.c:125-132 | | |
| loot row: frame, icon (3), name 11000+id (4) | PopulateItemRewardRow.c:20-33 | items chosen with Rand, inventory +1 (SelectAndRequestItemRewards.c:23-52) | loot +0x86+2i |
| popup title | ER:123-128 | 45048 quest name (token 17 = 6000+entry, Text_ResolveSubstitution.c:90-91) | popup +0x84 |
| popup reward rows | ER:85-130; DrawEntryResultsListRow.c:20-40 | gil row 45050; items 11000+id, icon, qty | popup +0x88.. |
| clan-points / ability-points rows (17062 / 17063) | ER:131-139 | CP; AP shown x10 cap 999 (AbilityProgress_GetDisplayValue.c:3-11) | popup +0xa0 / +0x9e |
| 4 counter deltas (group 0x61) | ER:141-188 | quest +0x5a; meaning not established | popup +0xb2 |
| mastered notice 45049 | HandleEntryResultsMessageChild.c:22-24 | when the AP grant returns true (ER:140) | +0xd8 bit 0 |
| clear banner image | UiWindowBattleClearChild.c:47-55 | variant 0 element 1, variant 1 element 0 | banner +0xb4 |

Settled: no JP exists (no JP field or text in src/include); AP appears only in
the map popup (`UnitRoster_EvaluateEquipmentLearningProgress`, sole caller
ER:140); stat deltas are never shown (`Unit_AdvanceGrowthStage.c:37-45`
recomputes and keeps no old values); cards draw no face. Message ids: reward
header 17061; quest-expired / dispatch-returned notices 45046 / 45047; notices 49124+off
(OpenSegmentedSequenceMessage.c:64-65); privilege names 15051-15062.

Art: `quest_result` DSL (textures quest, win_sys_1/2, com_figure,
bt_battle_status): layouts 0 EXP title, 1 popup, 2 popup row, 3 mastered bar,
4 card, 5 loot header, 6 loot row (UiWindowEntryResultResourceKeys.c:7-14
and the handlers above); `battle_clear` layout 0
(UiWindowBattleClearResourceKeys.c:5-7); game over
`battle/bt_title/us/GameOver.ebn/.obn` (UiWindowGameOverResourcePathStrings.c:3-5;
docs/formats/ebn-obn.md); item icons per shop.md section 4. No faces, no nc.pak.

### Actions (no touch rects; "touch" = release, flag 2)

| sub-state | input | timing | evidence |
|---|---|---|---|
| clear banner | A/B, touch | live at command +0xa2 == 3, after 0x5a (victory) / 0x3c frames | BuildBattleClearSequence.c:52-68; UiSequence_ProcessCommands.c:105-121 |
| game over | A/B, touch | live at +0xa2 == 5, after the animation and 0x21c frames; auto at 0x564 | BuildGameOverSequence.c:62-74; UiSequence_ProcessCommands.c:123-143 |
| EXP cards | A/B, touch | after 0x38 frames with every card in phase 4 | HandleEntryUnitGrowthResultsMessage.c:69, :132-177 |
| loot list | A/B, touch | rows every 8 frames, then 0x3c-0x10-8(n-1) | UpdateItemRewardList.c:39-92 |
| quest popup | A/B, touch | after 0x3c frames | ERL:72, :112-141 |

Write-free: `Unit_GetProperty`, `SaveData_GetByteVariable`,
`EventScript_GetSceneCheckResult`, `AbilityProgress_GetDisplayValue`. Never:
`Unit_AddGrowthProgress`, `ApplyAndDisplay*`, `SelectAndRequestItemRewards`,
`MenuWidget_AdjustItemRewardCount` (all write). Read the card fields instead
of recomputing gain and bonus (divider use not established).

Drawn by the battle view (port/ui/view_battle.c, battle.md section 8):
EXP cards and loot list as a centred sheet; the clear banner keeps the
game's layer. Checked at run time (quest movie, physical frame 37700): the
card fields +0x80/+0x87/+0x88 match the DS cards (EXP 60 + 2, 60 + 2, 60 +
1); loot list +0x84 rows created, +0x85 count, +0x86 items (frame 37850, one
item 180).

Corrections to battle.md (rows by line): 79 MODE 7 also runs on defeat;
190 bonus formula and MVP bit as above; 191 "outcome codes 2/3" is the
resultCode, so loot drops only on a win; 193 no JP, AP only on the map, no
stat deltas; 264 game-over input waits for the animation plus 0x21c frames.

## 4. Scion dual-screen presentation

DSR = main/DualScreen3DRuntime.c. Only magic resources 0x152..0x15e take
this path (`Efx_RequestMagicResource.c:9-12`: status 2, id stored, handle -1;
the ids index audio archives `sumn_belias`..`sumn_zodiark`, DSR:36,
:616-628); handle -1 is the only route to `DualScreen3D_StartEffectTask`
(main/EfxPool_CreateInstance.c:102-105). Which ability or item records hold
those ids is not established.

| name | address | meaning | evidence |
|---|---|---|---|
| CTRL | `gDualScreen3D` 0x02131bb8 (sym:8269) | DualScreen3DControl | include/dual_screen_3d_state.h:6-15 |
| +4 effectRenderingEnabled (SCION_RENDERING) | 0x02131bbc | 0 at start, 1 once VRAM is set up, 0 at teardown | DSR:183, :252, :287 |
| +0x14 swapCount | 0x02131bcc | +1 per VBlank swap while enabled; parity = which half is drawn | DSR:349-355, :387, :403, :285 |
| +0x18 dualScreenEnabled (DUAL_SCREEN_ENABLED) | 0x02131bd0 | 1 at task start, 0 at teardown | DSR:402, :286 |
| STATUS | `gDualScreen3DEffectStatus` 0x0211e4b0 (sym:7492) | 2 requested/idle, 3 running, 5 finished (stays until next request) | DSR:566, :404, :330 |

| sub-state | RAM condition | evidence |
|---|---|---|
| starting, scene visible | STATUS 3, +0x18 == 1, +4 == 0, SUBSTATE (0x02130188) != 8: non-participants fade, fade to black | DSR:183-231 |
| starting, blacked out | as above, SUBSTATE == 8: scene tasks paused, sub display released | DSR:234-251 |
| running | +4 == 1 | DSR:252-284 |
| restoring | STATUS 3, +0x18 == 0, SUBSTATE 8 or 9 | DSR:285-312 |
| finishing (fade in) | STATUS 3, +0x18 == 0, SUBSTATE 7 | DSR:313-329 |

While running, each swap alternates the projection between the two halves of
a 256x384 canvas and POWCNT1 bit 15, with display capture on the other
screen (DSR:355-385; main/Scene3DProjection.c:58-63). What shows in
"starting" before the swaps is not established.

UI: DSR:234 calls `Scene_PauseRuntimeTaskSubset(0)`, which pauses the
draw-UI scene task (main/Scene_PauseRuntimeTaskSubset.c:8-10), the task that
draws UiObj roots, Obj windows and TextObjects (main/Scene_DrawUiTask.c:36-50);
it resumes at DSR:307-309. Update tasks keep running and DSR destroys
nothing, so the objects survive. The sub-display strip,
law/privilege text and sub OAM are released at SUBSTATE 8
(main/MenuGraphics_ReleaseSubDisplayResourcesForDualScreen3D.c:9-14) and
rebuilt at 9 -> 7 (main/MenuGraphics_UpdateSubDisplayTransitionState.c:160-256).
A native view therefore draws no UI while +4 == 1, only the 256x384 effect;
before DSR:234 the existing battle UI is still drawn. Write-free:
`DualScreen3D_IsEnabled`, `DualScreen3D_GetSwapParity`,
`DualScreen3D_GetEffectStatus` (DSR:411-419, :568-571),
`MenuGraphics_IsSubDisplayStateSeven`. Not `DualScreen3D_PollEffectFinished`
(writes the handle, DSR:109).

What the DS shows in each phase (DS shots of the Belias replay, fixture
`scion`, physical frames): 22330-22505 the battle as before (the upper
screen's unit card, the lower the map), the map fitted in view
(`Map_FitViewToMapBounds`, DSR:227), non-participants fading, then both
screens fading to black (`Graphics_FadeToBlack(3, 0x3c)`, DSR:229); 22506
black (SUBSTATE 8 from DSR:235); 22507-23079 the effect, ending white
(`Graphics_FadeToWhite(3, 0)`, DSR:270); from 23080 both screens white
while the battle is rebuilt (+0x18 already 0, DSR:286; white in the shots
at 23080, 23081 and 23100); by 23120 the battle fading in from white
(`Graphics_RequestWhiteModeFadeIn(3, 0x3c)`, DSR:327) until status 5
(DSR:330; 23162).

View (`port/ui/view_scion.c`, registered ahead of the battle view), by
phase (`scion_phase`, port/ui/read_story.c: STATUS, +0x18, +4 and
SUBSTATE above):
- fading (STATUS 3, +0x18 1, +4 0, SUBSTATE not 8): the battle as the
  battle view draws it (its match and build, called with the sub-state
  set to battle), over the widened 3D, which the presentation shows faded
  as the DS fades (seen in the present shots; the code path that applies
  engine A's brightness to it was not traced); the battle view's panels
  are faded the same way
  (`shell_brightness_art`, only the canvas's drawn pixels). For the 3D,
  `scene_map_loaded` counts the map as loaded in this phase
  (port/ui/scene.c);
- black and running: one 256x384 picture, the upper screen (POWCNT1 bit
  15, as the DS shots read it) above the lower, each line as the DS
  displays it (`compose_display`: layers or the VRAM capture), 1:1 and
  centred, 12 rows cut at the top and bottom to fit 360, the canvas around
  it filled from the picture's edges;
- restoring (STATUS 3, +0x18 0): while the lower screen is one colour
  (white), the whole canvas in it (`shell_transition`); then the battle as
  in "fading", faded in from white.
Before this round the fading frames were the two DS screens stacked and
the restoring ones the battle view over an empty dark room while the DS
was white.

## 5. Territory mini map (scene 6, ov006)

MMR = ov006/WorldMapMiniRuntime.c. Scene 6 = `WorldMapMini_RunScene`
(main/SceneTaskTable.c:122; loads ov006, runs `WorldMapMini_Run`,
main/WorldMapMini_RunScene.c:12-16). Mode = previous submode if 2 or 6, else
6 (MMR:1177-1186): 6 = Territory (sub engine untouched, MMR:1232-1233; the
upper clan card is MenuGraphics descriptor 3, main/MenuGraphicsSceneTasks.c:53),
2 = adds the auction lineup on sub BG/OBJ (MMR:1189, :1199-1231, :1281-1307).
Display layout 8 (MMR:1188); its physical screen is not established.

| name | address / field | meaning | evidence |
|---|---|---|---|
| ST | `gWorldMapMiniRuntimeState` 0x02136200 (o6sym:57) -> 0x5d8 heap, 0 outside | | MMR:1172-1173, :1466-1467 |
| mode | `gWorldMapMiniReturnSceneSubmode` 0x02136100 u16 (o6sym:41) | 2 or 6 | MMR:1185-1186 |
| SEL | `gAuctionSelectedAreaId` 0x021318a6 s8 (sym:8208) | mode 6: from byte var 0x16, then the last hovered enabled area (kept off-area) | MMR:1279-1292, :1667-1670 |
| ST+0x2c | cursor EFX slot; slot +0x40/+0x44 x/y px (x 8..0xf8, y 0x14..0x78) | | MMR:1318-1321, :1628-1635 |
| ST+0x54+8a | area a rect {s16 x, y; u16 w, h}, a 1..19 | | MMR:139-147 |
| ST+0xfc | hover TextObject id (-1 none) | | MMR:285-312 |
| ST+0x24c / +0x258 | hovered area (0 none) / last input area | | MMR:1636, :1670-1672 |
| ST+0x5d4 | info message id | | MMR:319-328 |
| owner / enabled | byte var 0xa9+a (0x0212d8dd+a) / save flag 0x50+a | | Auction_GetAssignedBidder.c:5; main/WorldMap_IsAreaEntryEnabled.c:5 |

Sub-states: browse (ST != 0; ST+0x24c == 0 or an area id, MMR:1636-1673);
the info window is always shown (MMR:1301); exit after B: fade, windows
destroyed, ST = 0 (MMR:1689-1697, :1399-1467). Loading has no flag (not
established).

UAEV = ov006/WorldMapMini_UpdateAreaElementVisuals.c.

| element | data | evidence | native |
|---|---|---|---|
| frame | `mini_map` layout 0 (tex mini_world_back) | ov006/WorldMapMini_HandleBaseWindowMessage.c:20-25 | DSL art |
| area markers | layout 1 group element 0, 19 children (area = index+1), tex mini_world_gra; shown when flag 0x50+a | MMR:132-147, :163-167 | `WorldMap_IsAreaEntryEnabled` |
| marker colour / palette | non-empty table-32 group k colours its 5 linked areas {27..31}[k]; rule palette when owner 0x20 or group flag bit 0; Sel when a == SEL | MMR:209-226; UAEV:59-74, :101-104 | table 32 + `Auction_GetAssignedBidder` |
| owner badge | layout 1 group 0x14 child a-1 (auc_foundation_4bit) | MMR:148; UAEV:75-92 | as above |
| hover name | 4000+a (4/a) at rect centre (-8, -6) | MMR:288-308 | ST+0x24c, message table |
| info window (layout 4) | owner 13032 (player) or 13000+owner; body 3 segments of 54000+owner (meaning not established) | ov006/WorldMapMini_HandleAreaInfoWindowMessage.c:37-74 | SEL + owner |
| Cancel | text panel 0x80, 9182 | MMR:1314-1316 | text panel |

Actions: d-pad held moves the cursor 3 px/frame (MMR:1628-1631); a held touch
outside the 16x16 cursor box steers it (MMR:1600-1626); B or release on panel
0x80 exits with sound 4 (MMR:1685-1692); A, L, R, X, Y unhandled. Exit queues
`EventScript_QueueSceneEntry(result == 2 ? 2 : 6)` (main/WorldMapMini_RunScene.c:15);
the route back to the clan menu goes through event file 0x25
(main/EventScript_QueueSceneEntry.c:13-27) and is not established in C.
Write-free: `Auction_GetAssignedBidder`, `WorldMap_IsAreaEntryEnabled`,
`WorldMapMini_GetAreaAt` (MMR:1491-1506, needs ST), table-32 getters as in
section 2. Do not call `WorldMapMini_UpdateAreaText` or the info-window
handler (write, Msg_GetString). Correction to clan-travel.md:255: the owner
text follows SEL, the last hovered enabled area.

## Gaps

- Bazaar: the key that closes the 50014 receipt; element contents of
  layouts 0xc/0xd/0x14 and nc.pak 0x45-0x49 sprites; job-grid lock rule
  beyond shop.md:171-173.
- Auction: what 44065 (skip) and 44007 rounds show; won/lost back in the
  hall (`AuctionSub_RunPendingOutcomeSequence`); clan images (table 28);
  engine of Obj windows; writer of RT+0x970.
- Results: where the old level is stored (UiNumber); entry states
  0xa/7/8/12 and the four counter deltas; images behind `battle_clear` and
  `quest_result` rects; physical screen per object; MODE 7 -> 10 order.
- Scion: ability/item records with ids 0x152..0x15e; the screen in
  "starting" before the first swap.
- Territory: physical screen; event path back to the clan menu; group 54.
