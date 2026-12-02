#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "pad.h"
#include "system_data.h"
#include "save_data.h"
#include "ui_list.h"
#define XCAT2(a, b) a##b
#define XCAT(a, b) XCAT2(a, b)
#define WAITC(cnt, cond) \
    goto XCAT(c_, __LINE__); \
    XCAT(b_, __LINE__) : task->yieldCallback(cnt); \
    XCAT(c_, __LINE__) : if (cond) goto XCAT(b_, __LINE__);

typedef struct ItemMenuYieldAccess { u8 pad[0xc]; void (*yieldCallback)(s32); } ItemMenuYieldAccess;
typedef struct ItemMenuListStateAccess {
    s32 interactionState;
    s32 menuMode;
    u16 itemIds[0x100];
    u8 rows[8][0x100];
    u8 itemCount;
    u8 selectedIndex;
    u8 pada[2];
    u16 *selectedItem;
    s32 categoryIndex;
    u8 savedSelection[8];
    u8 savedScroll[8];
    u8 categoryDisabled[8];
} ItemMenuListStateAccess;
typedef struct ItemMenuControlAccess {
    s32 equipmentPermissionViewShown;
    u32 layoutResource;
    ItemMenuListStateAccess *listState;
    void *unit;
    u8 equipmentSlot;
    u8 savedFirstVisibleIndex;
    u8 savedSelectedIndex;
    u8 pad13;
    s32 equipmentListInputEnabled;
} ItemMenuControlAccess;
typedef struct ItemMenuSelectionCacheAccess {
    u32 f0;
    s32 savedCategoryIndex;
    u8 observedSelectionIndex;
} ItemMenuSelectionCacheAccess;
typedef struct ItemMenuPanelEventBits {
    u8 b0 : 1;
    u8 openEventReceived : 1;
    u8 closeEventReceived : 1;
} ItemMenuPanelEventBits;
typedef struct ItemMenuLinkedPanelAccess {
    u8 pad0[0x7c];
    struct ItemMenuLinkedPanelAccess *previousPanel;
    struct ItemMenuLinkedPanelAccess *nextPanel;
    ItemMenuPanelEventBits panelEventBits;
    u8 pad85[3];
    void *listWidget;
    s8 quantity;
    u8 pad8d;
    u8 confirmPending;
} ItemMenuLinkedPanelAccess;
typedef struct ItemDataFlagAccess {
    u8 pad[0x24];
    u8 lo : 5;
    u8 flag05 : 1;
} ItemDataFlagAccess;
typedef struct ItemMenuCheckRequestAccess {
    u16 itemId;
    u8 equippedCount;
    u8 ownedCount;
} ItemMenuCheckRequestAccess;

extern ItemMenuControlAccess gItemMenuControlStateStorage;
extern ItemMenuSelectionCacheAccess gShopOverlaySlotId;
extern char abs_0000c358[];
extern char abs_0000c35f[];
extern char abs_0000c35a[];
extern char abs_0000c359[];
extern char abs_0000c361[];

extern void *UiObj_Create(void *, s32, void *, s32);
extern void ItemMenu_HandleCategoryPanelEvent();
extern void ItemMenu_HandleItemListEvent();
extern ItemMenuLinkedPanelAccess *ItemMenu_CreateHelpPanel(void);
extern ItemMenuLinkedPanelAccess *ItemMenu_CreateItemListMessageHost(void);
extern void UiObj_ShowTree(void *);
extern s32 ItemMenu_BuildItemList(u16 *, s32);
extern void ItemMenu_SetItemCategory(void *, s32, s32);
extern void ItemInfo_SetItem(u32);
extern void MenuTransition_Start(s32, void *);
extern void ItemMenu_EnsureAbilityPreviewContext(void);
extern void ItemMenu_LoadAbilityPreviewResources(void);
extern s32 UiWindow_GetDefaultNumericWindowState(void);
extern s32 ItemMenu_PollAbilityPreviewLoads(void);
extern u16 *Unit_GetProperty(void *, s32);
extern SaveMenuOptionFlags *SaveData_GetMenuOptionFlags(void);
extern void Unit_CheckEquipmentCandidate(void *, void *, s32, void *);
extern s32 Inventory_GetOwnedCount(s32);
extern s32 ItemMenu_GetItemCategory(u32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern s32 ItemMenu_IsEquipmentCostWindowReady(void);
extern void ItemMenu_SetEquipmentListState(s32);
extern void UiObj_SetHitTestEnabled(UiList *list, u8 enabled);
extern s32 ItemMenu_ReadEquipmentListResult(s32);
extern void ItemMenu_DismissPanels(s32, s32, void *, void *, void *, void *, void *);
extern void Sound_PlayMenuEffect(s32);
extern s32 ItemMenu_GetEquipmentListState(void);


extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, s32, s32, s32);
extern s32 ItemMenu_GetBuyPrice(u32);
extern s32 ItemMenu_CheckPurchase(u32, s32, s32);
extern s32 MenuText_OpenMessageWindow(s32, s32, s32, s32);
extern s32 Obj_GetStateById(s32);
extern void Obj_DestroyById(s32 *);
extern s32 Inventory_GetEquippedCount(u32 itemId);
extern s32 ItemMenu_CheckSale(u32, u32, u32);
extern void *ItemData_GetRecord(u32);
extern void MenuText_ShowModalMessage(void *, void *, s32, s32, s32, s32);
extern void ItemMenu_OpenQuantitySelector(s32, s32);
extern void ItemMenu_MoveCategorySelection(s32, s32);
extern s32 ItemMenu_IsAbilityPreviewBusy(void);
extern void ItemMenu_SetAbilityPreviewInputEnabled(s32);
extern void ItemInfo_RequestDetailView(s32);
extern void ItemInfo_RequestItemTransition(u32, s32, void *);
extern void ItemMenu_StartAbilityPreviewTask(u32);
extern s32 ItemMenu_PollQuantitySelectorOpen(void);
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
extern s32 ItemMenu_PollQuantitySelectorClosed(void);
extern s32 ItemMenu_GetSellPrice(u32);
extern s32 ItemMenu_GetQuantityTouchRegion(void);
extern void ItemMenu_RequestQuantitySelectorClose(void);
extern void ItemMenu_SetItemListingFlag(u32, s32);
extern void UiWindow_AdjustDefaultAnimatedNumber(s32);
extern s32 UiWindow_IsDefaultNumberAnimationComplete(void);
extern void Inventory_AdjustQuantity(u32, s32);
extern void ItemMenu_SetEquipmentRowIndicatorFlag(u32, s32);
extern s32 SaveData_GetUnitRosterBase(void);
extern void ItemMenu_SetQuantity(u8);
extern void Sound_PlayMenuExtEffect(s32);
extern s32 UiObj_TestRegistryAbsence(void *);
extern s32 ItemMenu_IsAbilityPreviewTaskIdle(void);
extern void ItemMenu_FreeAbilityPreviewContext(void);

void ItemMenu_RunItemList(ItemMenuYieldAccess *task)
{
    s32 r4;
    s32 itemIndex;
    ItemMenuLinkedPanelAccess *categoryPanel;
    ItemMenuLinkedPanelAccess *listPanel;
    ItemMenuLinkedPanelAccess *helpPanel;
    s32 scratchValue;
    s32 equipmentItemCount;
    u16 categoryItems[0x100];
    u16 equipmentItems[0x100];
    s32 compatibilityResult;
    ItemMenuCheckRequestAccess itemCheck;
    s32 errorWindowId;
    u8 touchX;
    u8 touchY;
    s32 loadedItemTable;
    ItemMenuLinkedPanelAccess *linkedPanel;
    u16 equippedItemId;
    s32 sellPrice;
    void *itemRecord;
    s32 priceDelta;
    s32 quantityDelta;
    s32 quantityInputAccepted;
    s32 forcedSingleQuantity;
    u32 repeatKeys;
    u32 touchFlags;
    u32 purchaseBudget;

    loadedItemTable = 0;
    if (SystemData_GetTable(SYSTEM_DATA_ADJUSTMENT) == 0) {
        loadedItemTable = 1;
        SystemData_LoadTable(SYSTEM_DATA_ADJUSTMENT, -1);
        r4 = 1;
        WAITC(r4, SystemData_PollLoads() == 0)
    }
    categoryPanel = UiObj_Create(0, 0x21c, ItemMenu_HandleCategoryPanelEvent, 0);
    listPanel = UiObj_Create(0, 0x210, ItemMenu_HandleItemListEvent, 0);
    helpPanel = ItemMenu_CreateHelpPanel();
    linkedPanel = ItemMenu_CreateItemListMessageHost();
    categoryPanel->nextPanel = listPanel;
    listPanel->previousPanel = categoryPanel;
    listPanel->nextPanel = helpPanel;
    helpPanel->previousPanel = listPanel;
    helpPanel->nextPanel = linkedPanel;
    linkedPanel->previousPanel = helpPanel;
    UiObj_ShowTree(helpPanel);
    gItemMenuControlStateStorage.listState->interactionState = 1;
    if (gItemMenuControlStateStorage.listState->menuMode != 2) {
        scratchValue = 0;
        r4 = 7;
        goto c_loop1;
    b_loop1:
        if (ItemMenu_BuildItemList(categoryItems, (u8)r4) != 0) {
            scratchValue = r4;
            gItemMenuControlStateStorage.listState->categoryDisabled[r4] = 0;
        } else {
            gItemMenuControlStateStorage.listState->categoryDisabled[r4] = 1;
        }
        r4 = r4 - 1;
    c_loop1:
        if (r4 >= 0) goto b_loop1;
        ItemMenu_SetItemCategory(listPanel, (u8)scratchValue, 1);
        ItemInfo_SetItem(*gItemMenuControlStateStorage.listState->selectedItem);
        MenuTransition_Start(5, task);
        gItemMenuControlStateStorage.equipmentPermissionViewShown = 0;
        ItemMenu_EnsureAbilityPreviewContext();
        ItemMenu_LoadAbilityPreviewResources();
        r4 = 1;
        WAITC(r4, UiWindow_GetDefaultNumericWindowState() != 4)
        r4 = 1;
        WAITC(r4, ItemMenu_PollAbilityPreviewLoads() == 0)
        goto L_929c;
    }
    equippedItemId = Unit_GetProperty(gItemMenuControlStateStorage.unit, 0x25)[gItemMenuControlStateStorage.equipmentSlot];
    if (SaveData_GetMenuOptionFlags()->hideDisallowedEquipmentCandidates == 1) {
        r4 = 0;
        goto c_fill;
    b_fill:
        gItemMenuControlStateStorage.listState->categoryDisabled[r4] = 1;
        r4 = r4 + 1;
    c_fill:
        if (r4 < 8) goto b_fill;
    } else {
        gItemMenuControlStateStorage.listState->categoryDisabled[7] = 1;
    }
    r4 = 0;
    goto c_outer;
b_outer:
    equipmentItemCount = ItemMenu_BuildItemList(equipmentItems, (u8)r4);
    itemIndex = 0;
    goto c_inner;
b_inner:
    itemCheck.equippedCount = 0;
    itemCheck.ownedCount = 1;
    itemCheck.itemId = equipmentItems[itemIndex];
    Unit_CheckEquipmentCandidate(gItemMenuControlStateStorage.unit, &itemCheck, gItemMenuControlStateStorage.equipmentSlot, &compatibilityResult);
    if (compatibilityResult != 0) {
        gItemMenuControlStateStorage.listState->categoryDisabled[r4] = 0;
        if (Inventory_GetOwnedCount(equipmentItems[itemIndex]) < 0x63) {
            gItemMenuControlStateStorage.listState->rows[r4][itemIndex] &= ~1;
        } else {
            gItemMenuControlStateStorage.listState->rows[r4][itemIndex] |= 1;
        }
    } else {
        gItemMenuControlStateStorage.listState->rows[r4][itemIndex] |= 1;
    }
    itemIndex = itemIndex + 1;
c_inner:
    if (itemIndex < equipmentItemCount) goto b_inner;
    r4 = r4 + 1;
c_outer:
    if (r4 < 7) goto b_outer;
    {
        s32 categoryIndex = gShopOverlaySlotId.savedCategoryIndex;
        if (categoryIndex == 9) {
            categoryIndex = ItemMenu_GetItemCategory(equippedItemId);
            if (categoryIndex == 9 || gItemMenuControlStateStorage.listState->categoryDisabled[categoryIndex] == 1) {
                categoryIndex = 0;
                r4 = 0;
                goto c_find;
            b_find:
                if (gItemMenuControlStateStorage.listState->categoryDisabled[r4] == 0) {
                    categoryIndex = r4;
                    goto L_9200;
                }
                r4 = r4 + 1;
            c_find:
                if (r4 < 7) goto b_find;
            }
        }
    L_9200:
        ItemMenu_SetItemCategory(listPanel, (u8)categoryIndex, 1);
    }
    if (gShopOverlaySlotId.savedCategoryIndex != 9) {
        gItemMenuControlStateStorage.listState->selectedIndex = gItemMenuControlStateStorage.savedSelectedIndex;
        {
            u8 selectedIndex = gItemMenuControlStateStorage.savedSelectedIndex;
            gItemMenuControlStateStorage.listState->selectedItem = &gItemMenuControlStateStorage.listState->itemIds[selectedIndex];
            gItemMenuControlStateStorage.listState->savedSelection[gShopOverlaySlotId.savedCategoryIndex] = selectedIndex;
        }
        gItemMenuControlStateStorage.listState->savedScroll[gShopOverlaySlotId.savedCategoryIndex] = gItemMenuControlStateStorage.savedFirstVisibleIndex;
        UiList_SetScrollAndSelection(listPanel->listWidget, gItemMenuControlStateStorage.savedFirstVisibleIndex, gItemMenuControlStateStorage.savedSelectedIndex, 0);
    }
    r4 = 1;
    WAITC(r4, ItemMenu_IsEquipmentCostWindowReady() == 0)
L_929c:
    if (gItemMenuControlStateStorage.listState->menuMode == 2) ItemMenu_SetEquipmentListState(2);
L_92b8:
    if (gItemMenuControlStateStorage.listState->menuMode != 2) goto L_9524;
    if (listPanel->listWidget != 0) {
        if (gItemMenuControlStateStorage.equipmentListInputEnabled != 0 && gItemMenuControlStateStorage.listState->interactionState == 1) {
            UiObj_SetHitTestEnabled(listPanel->listWidget, 1);
        } else {
            UiObj_SetHitTestEnabled(listPanel->listWidget, 0);
        }
    }
    switch (ItemMenu_ReadEquipmentListResult(0)) {
    case 2:
        task->yieldCallback(1);
        ItemMenu_SetEquipmentListState(3);
        goto L_9524;
    case 3:
        if (gShopOverlaySlotId.observedSelectionIndex != gItemMenuControlStateStorage.listState->selectedIndex) {
            gShopOverlaySlotId.observedSelectionIndex = gItemMenuControlStateStorage.listState->selectedIndex;
            ItemMenu_SetEquipmentListState(0xa);
        }
        if (gItemMenuControlStateStorage.equipmentListInputEnabled != 0) goto L_9524;
        task->yieldCallback(1);
        goto L_92b8;
    case 7:
    case 8:
    case 9:
    case 10:
        ItemMenu_SetEquipmentListState(3);
        task->yieldCallback(1);
        goto L_92b8;
    case 4:
        ItemMenu_SetEquipmentListState(5);
        if (gShopOverlaySlotId.savedCategoryIndex == 9) {
            ItemMenu_DismissPanels(1, 1, task, categoryPanel, listPanel, helpPanel, linkedPanel);
            gShopOverlaySlotId.observedSelectionIndex = 0xff;
            goto L_a158;
        }
        Sound_PlayMenuEffect(8);
        ItemMenu_DismissPanels(0, 0, task, categoryPanel, listPanel, helpPanel, 0);
        r4 = 1;
    L_942c:
        if (categoryPanel->panelEventBits.closeEventReceived != 0 && listPanel->panelEventBits.closeEventReceived != 0 && helpPanel->panelEventBits.closeEventReceived != 0) {
            ItemMenu_SetEquipmentListState(6);
            task->yieldCallback(1);
            ItemMenu_SetEquipmentListState(0);
        } else {
            task->yieldCallback(r4);
            goto L_942c;
        }
        r4 = 1;
        WAITC(r4, ItemMenu_GetEquipmentListState() != 1)
        UiObj_ShowTree(categoryPanel);
        UiObj_ShowTree(listPanel);
        UiObj_ShowTree(helpPanel);
        r4 = 1;
    L_94c8:
        if (categoryPanel->panelEventBits.openEventReceived != 0 && listPanel->panelEventBits.openEventReceived != 0 && helpPanel->panelEventBits.openEventReceived != 0) {
            ItemMenu_SetEquipmentListState(2);
            goto L_92b8;
        }
        task->yieldCallback(r4);
        goto L_94c8;
    default:
        task->yieldCallback(1);
        goto L_92b8;
    }
L_9524:
    if (listPanel->panelEventBits.openEventReceived == 0) goto L_a148;
    itemIndex = Pad_GetPressed();
    repeatKeys = Pad_GetRepeat();
    touchFlags = Touch_GetFlags();
    r4 = touchFlags;
    switch (gItemMenuControlStateStorage.listState->interactionState) {
    case 1:
        scratchValue = -1;
        if (r4 & 2) {
            if (UiTextPanel_GetTouchStateById(0x4a) == 3) {
                itemIndex = 2;
            } else if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                itemIndex = 0x100;
            }
        }
        if (listPanel->confirmPending != 0) itemIndex = 1;
        if (r4 & 5) {
            if (Touch_GetPos(&touchX, &touchY) != 0) {
                scratchValue = HitRects_FindAt((u8 *)categoryPanel + 0xd4, touchX, touchY, 4);
                if (scratchValue != -1) {
                    itemIndex = 0;
                    repeatKeys = itemIndex;
                }
            }
        }
        if ((itemIndex & 1) && gItemMenuControlStateStorage.listState->itemCount != 0) {
            r4 = *gItemMenuControlStateStorage.listState->selectedItem;
            scratchValue = (u8)Inventory_GetOwnedCount(r4);
            errorWindowId = -1;
            itemIndex = 0;
            if (gItemMenuControlStateStorage.listState->menuMode == 0) {
                s32 purchaseCheck = ItemMenu_CheckPurchase(r4, ItemMenu_GetBuyPrice(r4), scratchValue);
                if (purchaseCheck == 1) {
                    errorWindowId = MenuText_OpenMessageWindow((s32)abs_0000c358, 1, 0xb, itemIndex);
                } else if (purchaseCheck == 2) {
                    errorWindowId = MenuText_OpenMessageWindow((s32)abs_0000c35f, 1, 0xb, itemIndex);
                }
            L_96a4:
                if (errorWindowId == -1) goto L_97f4;
                UiObj_SetHitTestEnabled(listPanel->listWidget, 0);
                r4 = 1;
                WAITC(r4, Obj_GetStateById(errorWindowId) != 5)
                Obj_DestroyById(&errorWindowId);
                UiObj_SetHitTestEnabled(listPanel->listWidget, 1);
                goto L_a148;
            } else if (gItemMenuControlStateStorage.listState->menuMode == 1) {
                s32 saleCheck;
                u8 equippedCount = Inventory_GetEquippedCount(r4);
                saleCheck = ItemMenu_CheckSale(r4, equippedCount, scratchValue);
                if (saleCheck == 1) {
                    errorWindowId = MenuText_OpenMessageWindow((s32)abs_0000c35a, 1, 0xb, itemIndex);
                } else if (saleCheck == 2) {
                    errorWindowId = MenuText_OpenMessageWindow((s32)abs_0000c359, 1, 0xb, itemIndex);
                } else if (saleCheck == 3) {
                    goto L_a148;
                }
                if (errorWindowId == -1) goto L_97f4;
                UiObj_SetHitTestEnabled(listPanel->listWidget, 0);
                r4 = 1;
                WAITC(r4, Obj_GetStateById(errorWindowId) != 5)
                Obj_DestroyById(&errorWindowId);
                UiObj_SetHitTestEnabled(listPanel->listWidget, 1);
                goto L_a148;
            } else if (gItemMenuControlStateStorage.listState->menuMode == 2) {
                ItemMenuListStateAccess *listState = gItemMenuControlStateStorage.listState;
                if (listState->rows[listState->categoryIndex][listState->selectedIndex] & 1) {
                    ItemMenu_SetEquipmentListState(8);
                    goto L_a148;
                }
            }
        L_97f4:
            Sound_PlayMenuEffect(1);
            if (gItemMenuControlStateStorage.listState->menuMode == 0 || gItemMenuControlStateStorage.listState->menuMode == 2) {
                s32 itemIdValid;
                if (r4 != 0 && (u32)r4 < 0x19c) itemIdValid = 1;
                else itemIdValid = 0;
                if (itemIdValid != 0) itemIndex = (s32)ItemData_GetRecord(r4);
                if (itemIndex != 0) {
                    if (((ItemDataFlagAccess *)itemIndex)->flag05 == 1) {
                        itemIndex = gItemMenuControlStateStorage.equipmentListInputEnabled;
                        gItemMenuControlStateStorage.equipmentListInputEnabled = 0;
                        MenuText_ShowModalMessage(task, listPanel->listWidget, (s32)abs_0000c361, 1, 0, 0);
                        gItemMenuControlStateStorage.equipmentListInputEnabled = itemIndex;
                    }
                }
            }
            gItemMenuControlStateStorage.listState->interactionState = 3;
            {
                UiList *listWidget = listPanel->listWidget;
                s32 selectedIndex, firstVisibleIndex;
                if (listWidget == 0) selectedIndex = 0;
                else selectedIndex = listWidget->columnCount * (listWidget->scrollRow + listWidget->cursorRow) + (listWidget->scrollColumn + listWidget->cursorColumn);
                if (listWidget == 0) firstVisibleIndex = 0;
                else firstVisibleIndex = listWidget->columnCount * listWidget->scrollRow + (listWidget->scrollColumn + listWidget->cursorColumn);
                ItemMenu_OpenQuantitySelector(r4, selectedIndex - firstVisibleIndex);
            }
            UiObj_SetHitTestEnabled(listPanel->listWidget, 0);
            listPanel->quantity = 1;
            goto L_a148;
        }
        if (itemIndex & 2) {
            Sound_PlayMenuEffect(4);
            if (gItemMenuControlStateStorage.listState->menuMode != 2) {
                ItemMenu_DismissPanels(0, 1, task, categoryPanel, listPanel, helpPanel, linkedPanel);
                goto L_a158;
            }
            ItemMenu_SetEquipmentListState(9);
            goto L_a148;
        }
        if (scratchValue != -1) {
            ItemMenu_MoveCategorySelection(1, scratchValue);
            ItemMenu_SetItemCategory(listPanel, (u8)gItemMenuControlStateStorage.listState->categoryIndex, 1);
            goto L_a148;
        }
        if (repeatKeys & 0x20) {
            ItemMenu_MoveCategorySelection(1, -1);
            ItemMenu_SetItemCategory(listPanel, (u8)gItemMenuControlStateStorage.listState->categoryIndex, 1);
            goto L_a148;
        }
        if (repeatKeys & 0x10) {
            ItemMenu_MoveCategorySelection(0, -1);
            ItemMenu_SetItemCategory(listPanel, (u8)gItemMenuControlStateStorage.listState->categoryIndex, 1);
            goto L_a148;
        }
        if (gItemMenuControlStateStorage.listState->menuMode != 2 && (itemIndex & 0x200) && ItemMenu_IsAbilityPreviewBusy() == 0) {
            ItemMenu_SetAbilityPreviewInputEnabled(0);
            if (gItemMenuControlStateStorage.equipmentPermissionViewShown != 0) {
                Sound_PlayMenuEffect(0x10);
                gItemMenuControlStateStorage.equipmentPermissionViewShown = 0;
                MenuTransition_Start(8, task);
                ItemInfo_SetItem(*gItemMenuControlStateStorage.listState->selectedItem);
            } else {
                Sound_PlayMenuEffect(0x10);
                gItemMenuControlStateStorage.equipmentPermissionViewShown = 1;
                ItemInfo_RequestDetailView(0);
                ItemInfo_RequestItemTransition(*gItemMenuControlStateStorage.listState->selectedItem, 1, task);
            }
            ItemMenu_SetAbilityPreviewInputEnabled(1);
            goto L_a148;
        }
        if (gItemMenuControlStateStorage.listState->menuMode == 2) goto L_a148;
        if ((itemIndex & 0x100) == 0 || *gItemMenuControlStateStorage.listState->selectedItem == 0) goto L_a148;
        Sound_PlayMenuEffect(8);
        ItemMenu_DismissPanels(0, 0, task, categoryPanel, listPanel, helpPanel, 0);
        r4 = 1;
    L_9b10:
        if (categoryPanel->panelEventBits.closeEventReceived == 0 || listPanel->panelEventBits.closeEventReceived == 0 || helpPanel->panelEventBits.closeEventReceived == 0) {
            task->yieldCallback(r4);
            goto L_9b10;
        }
        ItemMenu_StartAbilityPreviewTask(*gItemMenuControlStateStorage.listState->selectedItem);
        equipmentItemCount = 0;
        scratchValue = 1;
        itemIndex = 0;
        goto L_9c0c;
    L_9b78:
        if (Pad_GetPressed() & 0x200) {
            if (ItemMenu_IsAbilityPreviewBusy() == 0) {
                ItemMenu_SetAbilityPreviewInputEnabled(equipmentItemCount);
                if (gItemMenuControlStateStorage.equipmentPermissionViewShown != 0) {
                    Sound_PlayMenuEffect(0x10);
                    gItemMenuControlStateStorage.equipmentPermissionViewShown = itemIndex;
                    MenuTransition_Start(8, task);
                    ItemInfo_SetItem(*gItemMenuControlStateStorage.listState->selectedItem);
                } else {
                    Sound_PlayMenuEffect(0x10);
                    gItemMenuControlStateStorage.equipmentPermissionViewShown = scratchValue;
                    ItemInfo_RequestDetailView(0);
                    ItemInfo_RequestItemTransition(*gItemMenuControlStateStorage.listState->selectedItem, 1, task);
                }
                ItemMenu_SetAbilityPreviewInputEnabled(1);
            }
        }
        task->yieldCallback(1);
    L_9c0c:
        if (ItemMenu_IsAbilityPreviewTaskIdle() == 0) goto L_9b78;
        UiObj_ShowTree(categoryPanel);
        UiObj_ShowTree(listPanel);
        UiObj_ShowTree(helpPanel);
        r4 = 1;
    L_9c34:
        if (categoryPanel->panelEventBits.openEventReceived == 0 || listPanel->panelEventBits.openEventReceived == 0 || helpPanel->panelEventBits.openEventReceived == 0) {
            task->yieldCallback(r4);
            goto L_9c34;
        }
        goto L_a148;
    case 3:
        if (ItemMenu_PollQuantitySelectorOpen() != 0) {
            gItemMenuControlStateStorage.listState->interactionState = 2;
            UiTextPanel_SetNormalBrightnessById(0x49, 0);
        }
        goto L_a148;
    case 4:
        if (ItemMenu_PollQuantitySelectorClosed() != 0) {
            gItemMenuControlStateStorage.listState->interactionState = 1;
            UiObj_SetHitTestEnabled(listPanel->listWidget, 1);
        }
        goto L_a148;
    case 2:
        scratchValue = *gItemMenuControlStateStorage.listState->selectedItem;
        equipmentItemCount = ItemMenu_GetBuyPrice(scratchValue);
        sellPrice = ItemMenu_GetSellPrice(scratchValue);
        itemRecord = 0;
        if (r4 & 2) {
            if (UiTextPanel_GetTouchStateById(0x4a) == 3) {
                itemIndex = 2;
            } else if (ItemMenu_GetQuantityTouchRegion() == 0) {
                itemIndex = 1;
            }
        } else if (r4 & 0xc) {
            s32 touchRegion = ItemMenu_GetQuantityTouchRegion();
            if (touchRegion != 0 && touchRegion != -1) {
                if (touchRegion == 2) {
                    if (r4 & 4) {
                        itemIndex = 0x80;
                        repeatKeys = itemIndex;
                    } else {
                        repeatKeys = 0x80;
                    }
                } else if (touchRegion == 1) {
                    if (r4 & 4) {
                        itemIndex = 0x40;
                        repeatKeys = itemIndex;
                    } else {
                        repeatKeys = 0x40;
                    }
                }
            }
        }
        {
            s32 itemIdValid;
            if (scratchValue != 0 && (u32)scratchValue < 0x19c) itemIdValid = 1;
            else itemIdValid = 0;
            if (itemIdValid != 0) itemRecord = ItemData_GetRecord(scratchValue);
        }
        if (itemIndex & 1) {
            gItemMenuControlStateStorage.listState->interactionState = 4;
            itemIndex = 0;
            UiTextPanel_SetNormalBrightnessById(0x49, 1);
            ItemMenu_RequestQuantitySelectorClose();
            Sound_PlayMenuEffect(1);
            if (gItemMenuControlStateStorage.listState->menuMode == 0) {
                quantityDelta = listPanel->quantity;
                priceDelta = -equipmentItemCount * quantityDelta;
                {
                    s32 itemIdValid;
                    if (scratchValue != 0 && (u32)scratchValue < 0x19c) itemIdValid = 1;
                    else itemIdValid = 0;
                    if (itemIdValid != 0) {
                        if (((ItemDataFlagAccess *)itemRecord)->flag05 == 1) ItemMenu_SetItemListingFlag(scratchValue, 0);
                    }
                }
                itemIndex = 1;
            } else if (gItemMenuControlStateStorage.listState->menuMode == 1) {
                quantityDelta = -listPanel->quantity;
                priceDelta = sellPrice * -quantityDelta;
            } else if (gItemMenuControlStateStorage.listState->menuMode == 2) {
                ItemMenu_SetEquipmentListState(7);
                goto L_a148;
            }
            UiWindow_AdjustDefaultAnimatedNumber(priceDelta);
            r4 = 1;
            WAITC(r4, UiWindow_IsDefaultNumberAnimationComplete() == 0)
            Inventory_AdjustQuantity(*gItemMenuControlStateStorage.listState->selectedItem, (s8)quantityDelta);
            ItemMenu_SetItemCategory(listPanel, (u8)gItemMenuControlStateStorage.listState->categoryIndex, 0);
            if (itemIndex != 0) ItemMenu_SetEquipmentRowIndicatorFlag(scratchValue, 0);
            goto L_a148;
        }
        if (itemIndex & 2) {
            gItemMenuControlStateStorage.listState->interactionState = 4;
            UiTextPanel_SetNormalBrightnessById(0x49, 1);
            ItemMenu_RequestQuantitySelectorClose();
            Sound_PlayMenuEffect(4);
            goto L_a148;
        }
        r4 = 0;
        quantityInputAccepted = 0;
        forcedSingleQuantity = 0;
        if (gItemMenuControlStateStorage.listState->menuMode == 0) {
            scratchValue = (u8)Inventory_GetOwnedCount(scratchValue);
            goto L_9f9c;
        L_9f88:
            r4 = (u8)(r4 + 1);
            if (r4 + scratchValue == 0x63) goto L_9fb8;
        L_9f9c:
            purchaseBudget = SAVE_MAIN_BLOCK_FROM_ROSTER((u8 *)SaveData_GetUnitRosterBase())->gil;
            if ((u32)((r4 + 1) * equipmentItemCount) <= purchaseBudget) goto L_9f88;
        L_9fb8:
            if (itemRecord != 0) {
                if (((ItemDataFlagAccess *)itemRecord)->flag05 == 1) {
                    r4 = 1;
                    forcedSingleQuantity = r4;
                }
            }
        } else if (gItemMenuControlStateStorage.listState->menuMode == 1) {
            r4 = (u8)(Inventory_GetOwnedCount(scratchValue) - Inventory_GetEquippedCount(scratchValue));
        } else if (gItemMenuControlStateStorage.listState->menuMode == 2) {
            r4 = 1;
            forcedSingleQuantity = r4;
        }
        if (repeatKeys & 0x40) {
            s32 quantity = listPanel->quantity;
            quantityInputAccepted = 1;
            if (quantity < r4) {
                listPanel->quantity = quantity + 1;
            } else if (itemIndex & 0x40) {
                listPanel->quantity = 1;
            } else {
                quantityInputAccepted = 0;
            }
        } else if (repeatKeys & 0x80) {
            s32 quantity = listPanel->quantity;
            quantityInputAccepted = 1;
            if (quantity > 1) {
                listPanel->quantity = quantity - 1;
            } else if (itemIndex & 0x80) {
                listPanel->quantity = r4;
            } else {
                quantityInputAccepted = 0;
            }
        }
        if (repeatKeys & 0x10) {
            s32 quantity = listPanel->quantity;
            quantityInputAccepted = 1;
            if (quantity + 10 <= r4) {
                listPanel->quantity = quantity + 10;
            } else if (quantity != r4) {
                listPanel->quantity = r4;
            } else if (itemIndex & 0x10) {
                listPanel->quantity = quantityInputAccepted;
            } else {
                quantityInputAccepted = 0;
            }
        } else if (repeatKeys & 0x20) {
            s32 quantity = listPanel->quantity;
            quantityInputAccepted = 1;
            if (quantity - 10 >= 1) {
                listPanel->quantity = quantity - 10;
            } else if (quantity != 1) {
                listPanel->quantity = quantityInputAccepted;
            } else if (itemIndex & 0x20) {
                listPanel->quantity = r4;
            } else {
                quantityInputAccepted = 0;
            }
        }
        ItemMenu_SetQuantity(listPanel->quantity);
        if (quantityInputAccepted != 0) {
            if (forcedSingleQuantity != 0) Sound_PlayMenuEffect(0xa);
            else Sound_PlayMenuExtEffect(1);
        }
        goto L_a148;
    default:
        goto L_a148;
    }
L_a148:
    task->yieldCallback(1);
    goto L_92b8;
L_a158:
    r4 = 1;
L_a15c:
    if (UiObj_TestRegistryAbsence(categoryPanel) == 0 || UiObj_TestRegistryAbsence(listPanel) == 0 || UiObj_TestRegistryAbsence(helpPanel) == 0 || UiObj_TestRegistryAbsence(linkedPanel) == 0) {
        task->yieldCallback(r4);
        goto L_a15c;
    }
    if (gItemMenuControlStateStorage.listState->menuMode != 2) {
        if (gItemMenuControlStateStorage.equipmentPermissionViewShown != 0) MenuTransition_Start(9, task);
        else MenuTransition_Start(6, task);
        ItemMenu_FreeAbilityPreviewContext();
    } else {
        ItemMenu_SetEquipmentListState(6);
        task->yieldCallback(1);
        ItemMenu_SetEquipmentListState(0);
    }
    if (loadedItemTable == 0) return;
    SystemData_FreeTable(SYSTEM_DATA_ADJUSTMENT);
}
