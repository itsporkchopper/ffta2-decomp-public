#include "pad.h"
#include "ui_list.h"

typedef struct {
    u8 pad[0x7c];
    void *previousWindow;
    void *nextWindow;
    u8 pad1[4];
    UiList *itemListWidget;
} ShopSellLinkedWindow;
typedef struct {
    u32 mode;
    u16 itemIds[0xcc];
    u8 hasSelectedItem;
    u8 selectedItemIndex;
    u8 selectedCategory;
    u8 sellQuantity;
    u8 pad[0x10];
    u8 categoryEmptyFlags[8];
    u8 confirmationItemBits[0x1d2 - 0x1b8];
    u8 cancelRequested;
    u8 confirmRequested;
} ShopSellState;
struct ShopRecipeRuntimeAccess;

typedef struct {
    struct ShopRecipeRuntimeAccess *recipeState;
    ShopSellState *sellState;
    u32 previewStopRequested;
    u32 previewReady;
    u8 previewBlinkPhase;
} ShopRuntime;
typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(u32);
} ShopSellTaskAccess;

ShopRuntime gShop;

extern void *ResourceHeap_Alloc(u32, u32);
extern void ResourceHeap_Free(u32, void *);
extern void MI_CpuFill8(void *, u32, u32);
extern void *UiObj_Create(u32, u32, void *, u32);
extern u32 Shop_CollectSellCategoryItems(void *, u8);
extern void Shop_SetSellCategory(void *, u32);
extern void Shop_MarkSellConfirmationItems(void);
extern void Shop_SelectSellCategory(u32, s32);
extern u32 UiWindow_GetDefaultNumericWindowState(void);


extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern s32 Inventory_GetOwnedCount(u32 itemId);
extern u32 ItemMenu_CanSellItem(u32);
extern u32 ItemMenu_GetSellPrice(u32);
extern void MenuText_ShowModalMessage(void *, void *, u32, u32, u32, u32);
extern void Sound_PlayMenuEffect(u32);
extern void Sound_PlayMenuExtEffect(u32);
extern void UiObj_SetHitTestEnabled(void *, u32);
extern u32 MenuText_OpenMessageWindow(u32, u32, u32, u32);
extern void *Shop_WaitForChoiceConfirmation(void *, u32);
extern u32 Obj_GetStateById(u32);
extern void Obj_DestroyById(u32 *);
extern void ItemMenu_OpenQuantitySelector(u32, s32);
extern void UiTextPanel_SetPaletteFlashEnabledById(u32, u32);
extern void ItemMenu_DismissPanels(u32, u32, void *, void *, void *, void *, u32);
extern u32 ItemMenu_PollQuantitySelectorOpen(void);
extern u32 ItemMenu_PollQuantitySelectorClosed(void);
extern u32 UiTextPanel_GetTouchStateById(u32);
extern u32 ItemMenu_GetQuantityTouchRegion(void);
extern void ItemMenu_RequestQuantitySelectorClose(void);
extern void UiWindow_AdjustDefaultAnimatedNumber(s32);
extern BOOL UiWindow_IsDefaultNumberAnimationComplete(void);
extern void Inventory_AdjustQuantity(u32, s32);
extern void ItemMenu_SetQuantity(u32);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern u32 UiObj_TestRegistryAbsence(void *);
extern void Shop_HandleSellCategoryPanelMessage(void);
extern void Shop_HandleSellItemListMessage(void);
extern void Shop_HandleSellItemHelpMessage(void);

static inline s32 calc1(UiList *x)
{
    if (x == 0) {
        return 0;
    }
    return x->columnCount * x->scrollRow + (x->scrollColumn + x->cursorColumn);
}

static inline s32 calc2(UiList *x)
{
    if (x == 0) {
        return 0;
    }
    return x->columnCount * (x->scrollRow + x->cursorRow) + (x->scrollColumn + x->cursorColumn);
}

#pragma opt_lifetimes off
void Shop_RunSellItemList(ShopSellTaskAccess *task)
{
    u16 out[0xcc];
    ShopSellLinkedWindow *categoryPanel;
    ShopSellLinkedWindow *itemListWindow;
    ShopSellLinkedWindow *itemHelpWindow;
    s32 i;
    u32 k;
    u32 itemId;
    u32 m;
    u32 n;
    s32 touchedCategoryIndex;
    u32 quantityTouchRegion;
    u32 messageWindowId;
    u8 touchX;
    u8 touchY;

    m = 0;
    gShop.sellState = ResourceHeap_Alloc(4, 0x1d4);
    MI_CpuFill8(gShop.sellState, m, 0x1d4);
    gShop.sellState->mode = 0;
    categoryPanel = UiObj_Create(0, 0x21c, Shop_HandleSellCategoryPanelMessage, 0);
    itemListWindow = UiObj_Create(0, 0x214, Shop_HandleSellItemListMessage, 0);
    itemHelpWindow = UiObj_Create(0, 0x98, Shop_HandleSellItemHelpMessage, 0);
    categoryPanel->nextWindow = itemListWindow;
    itemListWindow->previousWindow = categoryPanel;
    itemListWindow->nextWindow = itemHelpWindow;
    itemHelpWindow->previousWindow = itemListWindow;
    i = 7;
    goto lc0;
lb0:
    if (Shop_CollectSellCategoryItems(out, i) != 0) {
        m = (u8)i;
        gShop.sellState->categoryEmptyFlags[i] = 0;
    } else {
        gShop.sellState->categoryEmptyFlags[i] = 1;
    }
    i--;
lc0:
    if (i >= 0) goto lb0;
    Shop_SetSellCategory(itemListWindow, m);
    Shop_MarkSellConfirmationItems();
    k = 1;
    goto lc1;
lb1:
    task->yieldCallback(k);
lc1:
    if (UiWindow_GetDefaultNumericWindowState() != 4) goto lb1;
    for (;;) {
        m = Pad_GetPressed();
        n = Pad_GetRepeat();
        k = Touch_GetFlags();
        if (gShop.sellState->cancelRequested != 0) {
            m = 2;
        } else if (gShop.sellState->confirmRequested != 0) {
            m = 1;
        }
        switch (gShop.sellState->mode) {
        case 0:
            touchedCategoryIndex = -1;
            if (k & 5) {
                if (Touch_GetPos(&touchX, &touchY) != 0) {
                    touchedCategoryIndex = HitRects_FindAt((u8 *)categoryPanel + 0xd4, touchX, touchY, 4);
                    if (touchedCategoryIndex != -1) {
                        m = 0;
                        n = m;
                    }
                }
            }
            if ((m & 1) && gShop.sellState->hasSelectedItem != 0) {
                itemId = gShop.sellState->itemIds[gShop.sellState->selectedItemIndex];
                Inventory_GetOwnedCount(itemId);
                if (ItemMenu_CanSellItem(itemId) == 0) {
                    MenuText_ShowModalMessage(task, itemListWindow->itemListWidget, 0xc35a, 1, 0xb, 0);
                    break;
                }
                Sound_PlayMenuEffect(1);
                {
                    s32 confirmationBitIndex = itemId - 0x1af;
                    if (gShop.sellState->confirmationItemBits[confirmationBitIndex >> 3] & (1 << (confirmationBitIndex & 7))) {
                        void *confirmed;
                        UiObj_SetHitTestEnabled(itemListWindow->itemListWidget, 0);
                        messageWindowId = MenuText_OpenMessageWindow(0xc367, 1, 0, 0);
                        confirmed = Shop_WaitForChoiceConfirmation(task, messageWindowId);
                        k = 1;
                        goto lc2;
                    lb2:
                        task->yieldCallback(k);
                    lc2:
                        if (Obj_GetStateById(messageWindowId) != 5) goto lb2;
                        Obj_DestroyById(&messageWindowId);
                        UiObj_SetHitTestEnabled(itemListWindow->itemListWidget, 1);
                        if (confirmed == 0) {
                            break;
                        }
                    }
                }
                gShop.sellState->mode = 2;
                UiObj_SetHitTestEnabled(itemListWindow->itemListWidget, 0);
                ItemMenu_OpenQuantitySelector(itemId, calc2(itemListWindow->itemListWidget) - calc1(itemListWindow->itemListWidget));
                gShop.sellState->sellQuantity = 1;
                break;
            }
            if (m & 2) {
                UiTextPanel_SetPaletteFlashEnabledById(0x4a, 1);
                Sound_PlayMenuEffect(4);
                ItemMenu_DismissPanels(0, 1, task, categoryPanel, itemListWindow, itemHelpWindow, 0);
                goto done;
            }
            if (touchedCategoryIndex != -1) {
                Shop_SelectSellCategory(1, touchedCategoryIndex);
                Shop_SetSellCategory(itemListWindow, gShop.sellState->selectedCategory);
            } else if (n & 0x20) {
                Shop_SelectSellCategory(1, -1);
                Shop_SetSellCategory(itemListWindow, gShop.sellState->selectedCategory);
            } else if (n & 0x10) {
                Shop_SelectSellCategory(0, -1);
                Shop_SetSellCategory(itemListWindow, gShop.sellState->selectedCategory);
            }
            break;
        case 2:
            if (ItemMenu_PollQuantitySelectorOpen() != 0) {
                gShop.sellState->mode = 1;
            }
            break;
        case 3:
            if (ItemMenu_PollQuantitySelectorClosed() != 0) {
                UiObj_SetHitTestEnabled(itemListWindow->itemListWidget, 1);
                gShop.sellState->mode = 0;
            }
            break;
        case 1: {
            u32 cnt;
            ShopSellState *sellState = ((volatile ShopRuntime *)&gShop)->sellState;
            itemId = sellState->itemIds[sellState->selectedItemIndex];
            cnt = ItemMenu_GetSellPrice(itemId);
            if (k & 2) {
                if (UiTextPanel_GetTouchStateById(0x4a) == 3) {
                    m = 2;
                } else if (ItemMenu_GetQuantityTouchRegion() == 0) {
                    m = 1;
                }
            } else if (k & 0xc) {
                quantityTouchRegion = ItemMenu_GetQuantityTouchRegion();
                if (quantityTouchRegion != 0 && quantityTouchRegion != -1) {
                    if (quantityTouchRegion == 2) {
                        n = 0x80;
                        if (k & 4) {
                            m = n;
                        }
                    } else if (quantityTouchRegion == 1) {
                        n = 0x40;
                        if (k & 4) {
                            m = n;
                        }
                    }
                }
            }
            if (m & 1) {
                s32 quantityDelta;
                gShop.sellState->mode = 3;
                ItemMenu_RequestQuantitySelectorClose();
                quantityDelta = -gShop.sellState->sellQuantity;
                Sound_PlayMenuEffect(1);
                UiWindow_AdjustDefaultAnimatedNumber(cnt * -quantityDelta);
                m = 1;
                goto lc3;
            lb3:
                task->yieldCallback(m);
            lc3:
                if (UiWindow_IsDefaultNumberAnimationComplete() == 0) goto lb3;
                Inventory_AdjustQuantity(itemId, (s8)quantityDelta);
                Shop_SetSellCategory(itemListWindow, gShop.sellState->selectedCategory);
            } else if (m & 2) {
                ItemMenu_RequestQuantitySelectorClose();
                gShop.sellState->mode = 3;
                Sound_PlayMenuEffect(4);
            } else {
                u32 quantityChanged = 0;
                u8 ownedCount = Inventory_GetOwnedCount(itemId);
                if (n & 0x40) {
                    quantityChanged = 1;
                    if (gShop.sellState->sellQuantity < ownedCount) {
                        gShop.sellState->sellQuantity = gShop.sellState->sellQuantity + 1;
                    } else if (m & 0x40) {
                        gShop.sellState->sellQuantity = 1;
                    } else {
                        quantityChanged = 0;
                    }
                } else if (n & 0x80) {
                    quantityChanged = 1;
                    if (gShop.sellState->sellQuantity > 1) {
                        gShop.sellState->sellQuantity = gShop.sellState->sellQuantity - 1;
                    } else if (m & 0x80) {
                        gShop.sellState->sellQuantity = ownedCount;
                    } else {
                        quantityChanged = 0;
                    }
                }
                if (n & 0x10) {
                    s32 steppedQuantity;
                    quantityChanged = 1;
                    steppedQuantity = gShop.sellState->sellQuantity + 10;
                    if (steppedQuantity <= ownedCount) {
                        gShop.sellState->sellQuantity = steppedQuantity;
                    } else if (gShop.sellState->sellQuantity != ownedCount) {
                        gShop.sellState->sellQuantity = ownedCount;
                    } else if (m & 0x10) {
                        gShop.sellState->sellQuantity = 1;
                    } else {
                        quantityChanged = 0;
                    }
                } else if (n & 0x20) {
                    s32 steppedQuantity;
                    quantityChanged = 1;
                    steppedQuantity = gShop.sellState->sellQuantity - 10;
                    if (steppedQuantity >= 1) {
                        gShop.sellState->sellQuantity = steppedQuantity;
                    } else if (gShop.sellState->sellQuantity != 1) {
                        gShop.sellState->sellQuantity = 1;
                    } else if (m & 0x20) {
                        gShop.sellState->sellQuantity = ownedCount;
                    } else {
                        quantityChanged = 0;
                    }
                }
                ItemMenu_SetQuantity(gShop.sellState->sellQuantity);
                if (quantityChanged != 0) {
                    Sound_PlayMenuExtEffect(1);
                }
            }
            break;
        }
        default:
            break;
        }
        task->yieldCallback(1);
    }
done:
    UiWindow_RequestDefaultNumericWindowClose();
    k = 1;
    goto lc4;
lb4:
    task->yieldCallback(k);
lc4:
    if (UiWindow_GetDefaultNumericWindowState() != 6) goto lb4;
    k = 1;
lw5:
    if (UiObj_TestRegistryAbsence(categoryPanel) == 0 || UiObj_TestRegistryAbsence(itemListWindow) == 0 || UiObj_TestRegistryAbsence(itemHelpWindow) == 0) {
        task->yieldCallback(k);
        goto lw5;
    }
    ResourceHeap_Free(4, gShop.sellState);
    gShop.sellState = 0;
}

#pragma opt_lifetimes reset
