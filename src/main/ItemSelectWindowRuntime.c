#include "pad.h"

typedef struct {
    u8 loadType;
    u8 loadParameter;
    u16 pad;
    u32 operand;
} ItemSelectLoadDescriptor;

typedef struct {
    u8 categoryId;
    u8 selectionRowOffset;
    u16 itemCount;
    u16 firstVisibleIndex;
    u16 selectedItemIndex;
    u16 *itemIds;
    u8 *itemFlags;
} ItemSelectCategoryList;

typedef struct {
    u8 pad[0x78];
    u32 objectFlags;
    u8 pad7c[0x80 - 0x7c];
    s32 ready : 1;
    s32 closeRequested : 1;
    u32 closeRequestLatched : 1;
    u32 closed : 1;
    s32 destroyOnClose : 1;
    s32 inputDisabled : 1;
    u8 pad84;
    u8 pendingAction;
    u8 pad86[0x374 - 0x86];
    u16 categoryCount;
    u16 selectedCategoryIndex;
    ItemSelectCategoryList rows[1];
} ItemSelectWindowPrefix;

typedef struct { u8 pad[0x400]; ItemSelectLoadDescriptor recs[8]; } Sub;

typedef struct { u8 action; u8 pad; u16 categoryId; u16 itemId; } ItemSelectConsumedResultView;

typedef struct {
    u32 eventId;
    u32 argument0;
    u32 argument1;
} ItemSelectWindowMessage;

typedef struct {
    u8 b0;
    u8 pad[3];
    u32 layoutPayload;
} ItemSelectWindowCreationView;

extern const u8 gItemSelectWindowLayoutLoadKeyStorage[];
extern const u8 gItemSelectWindowLayoutPayloadKeyStorage[];
extern u8 gItemSelectSelectionConfirmationSuppressedStorage;
extern char abs_000023de[];

extern void MI_CpuCopy8(void *source, void *destination, s32 byteCount);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 SystemData_GetTable(s32 tableIndex);
extern void ItemSelect_BuildCategoryLists(void *categoryTableOut, s32 unused, void *itemIdBuffer, void *itemFlagBuffer, void *selectionState);
extern s32 ResourceLoad_Start(void *loadDescriptors, s32 descriptorCount, void *completionReceiver);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, s32 width, s32 height);
extern void *ResourceLoad_GetFilePayloadByKey(void *resourceLoadGroup, const void *resourceKey);
extern void UiObj_ShowTree(void *object);
extern void *ItemSelect_CreateCategoryPanel(s32 a, void *categoryTable, s32 layoutResource);
extern void *ItemSelect_CreateListPanel(s32 a, void *categoryContents, s32 layoutResource, void *parentWindow, s32 resourceLoadGroup);
extern void *ItemSelect_CreateHelpPanel(u32 itemId, s32 layoutResource);
extern void UiTextPanel_SetGroupOffset(s32 groupIndex, s32 xOffset, s32 yOffset);
extern void UiTextPanel_Show(s32 groupIndex, s32 panelId, s32 messageId, s32 verticalSlotIndex);
extern void UiTextPanel_HideById(s32 panelId);
extern void ItemSelect_RequestCloseTree(void *window);
extern void *ItemSelect_PollAndDestroyClosed(void *window);
extern s32 ItemSelect_IsReady(void *window);
extern void UiObj_HideTree(void *object);
extern void UiObj_Destroy(void *object);


extern s32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(void *hitRects, u32 touchX, u32 touchY, s32 filterMask);
extern void ItemSelect_SetCategorySelection(void *categoryPanel, u32 selectedIndex);
extern void ItemSelect_SetListContents(void *listPanel, void *categoryContents);
extern void ItemSelect_UpdateSelectedItemHelp(void *selectorWindow);
extern void Sound_PlayMenuEffect(s32 effectId);
extern s32 UiTextPanel_GetTouchStateById(s32 panelId);
extern void ItemSelect_ProcessListInput(void *listPanel);
extern s32 ItemSelect_GetFirstVisibleIndex(void *listPanel);
extern void ResourceLoad_RequestDestroy(void *resourceLoadGroup);
extern u16 ItemSelect_GetSelectedItem(void *listPanel);
extern void ItemSelect_SetListInputEnabled(void *listPanel, s32 enabled);
extern u32 Stub_ReturnZero(void *o, s32 v);

#define F(o, off, T) (*(T *)((u8 *)(o) + (off)))

u32 ItemSelect_HandleWindowEvent(ItemSelectWindowPrefix *window, ItemSelectWindowMessage *message)
{
    switch (message->eventId) {
    case 1: {
        ItemSelectWindowCreationView *creationArguments;
        ItemSelectLoadDescriptor *loadDescriptors;
        ItemSelectLoadDescriptor *loadDescriptor;
        u8 *bp;
        u32 layoutPayload;
        u32 idx;
        s32 loadDescriptorCount;
        creationArguments = (ItemSelectWindowCreationView *)message->argument0;
        if (message->argument1 != 0) {
            MI_CpuCopy8((void *)message->argument1, (u8 *)window + 0x86, 0x88);
        } else {
            MI_CpuFill8((u8 *)window + 0x86, 0, 0x88);
        }
        F(window, 0x7c, u8) = 0x13;
        F(window, 0x80, u32) = 0;
        F(window, 0x85, u8) = 0;
        F(window, 0x84, u8) = creationArguments->b0;
        F(window, 0x404, u32) = creationArguments->layoutPayload;
        F(window, 0x3f8, u32) = 0;
        F(window, 0x3fc, u32) = 0;
        F(window, 0x400, u32) = 0;
        F(window, 0x44c, u32) &= ~1;
        F(window, 0x44c, u32) &= ~2;
        F(window, 0x408, u8) = 0x4a;
        MI_CpuFill8((u8 *)window + 0x10e, 0, 0x198);
        if (SystemData_GetTable(0x12) != 0) {
            ItemSelect_BuildCategoryLists((u8 *)window + 0x374, F(window, 0x84, u8), (u8 *)window + 0x10e, (u8 *)window + 0x2a6, (u8 *)window + 0x86);
            F(window, 0x44c, u32) |= 2;
        }
        F(window, 0x409, u8) = 0;
        layoutPayload = F(window, 0x404, u32);
        if (layoutPayload != 0) {
            loadDescriptor = &((Sub *)((u8 *)window + 0xc))->recs[F(window, 0x409, u8)];
            loadDescriptor->loadType = 0xf;
            loadDescriptor->loadParameter = 0xff;
            loadDescriptor->operand = layoutPayload;
        } else {
            loadDescriptor = &((Sub *)((u8 *)window + 0xc))->recs[F(window, 0x409, u8)];
            loadDescriptor->loadType = 1;
            loadDescriptor->loadParameter = 0xff;
            loadDescriptor->operand = (u32)gItemSelectWindowLayoutLoadKeyStorage;
        }
        bp = (u8 *)window + 0xc;
        loadDescriptors = (ItemSelectLoadDescriptor *)(bp + 0x400);
        loadDescriptorCount = ++F(window, 0x409, u8);
        loadDescriptor = &loadDescriptors[loadDescriptorCount];
        loadDescriptor->loadType = 3; loadDescriptor->loadParameter = 6; loadDescriptor->operand = 0xb;
        loadDescriptorCount = ++F(window, 0x409, u8);
        loadDescriptor = &loadDescriptors[loadDescriptorCount];
        loadDescriptor->loadType = 3; loadDescriptor->loadParameter = 6; loadDescriptor->operand = 0x12;
        loadDescriptorCount = ++F(window, 0x409, u8);
        loadDescriptor = &loadDescriptors[loadDescriptorCount];
        loadDescriptor->loadType = 3; loadDescriptor->loadParameter = 6; loadDescriptor->operand = 0x27;
        loadDescriptorCount = ++F(window, 0x409, u8);
        loadDescriptor = &loadDescriptors[loadDescriptorCount];
        loadDescriptor->loadType = 4; loadDescriptor->loadParameter = 6; loadDescriptor->operand = 0x12;
        loadDescriptorCount = ++F(window, 0x409, u8);
        loadDescriptor = &loadDescriptors[loadDescriptorCount];
        loadDescriptor->loadType = 0xb; loadDescriptor->loadParameter = 0xff; loadDescriptor->operand = 8;
        loadDescriptorCount = ++F(window, 0x409, u8);
        F(window, 0x450, s32) = ResourceLoad_Start(loadDescriptors, loadDescriptorCount, window);
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        break;
    }
    case 7:
        if (F(window, 0x404, u32) == 0) {
            F(window, 0x404, void *) = ResourceLoad_GetFilePayloadByKey(F(window, 0x450, void *), gItemSelectWindowLayoutPayloadKeyStorage);
        }
        if (!((F(window, 0x44c, s32) << 30) >> 31)) {
            ItemSelect_BuildCategoryLists((u8 *)window + 0x374, F(window, 0x84, u8), (u8 *)window + 0x10e, (u8 *)window + 0x2a6, (u8 *)window + 0x86);
            F(window, 0x44c, u32) |= 2;
        }
        UiObj_ShowTree(window);
        break;
    case 3: {
        ItemSelectCategoryList *selectedCategory;
        u32 initialHelpItemId;
        F(window, 0x85, u8) = 0;
        F(window, 0x3f8, void *) = ItemSelect_CreateCategoryPanel(F(window, 0x84, u8), (u8 *)window + 0x374, F(window, 0x404, s32));
        F(window, 0x3fc, void *) = ItemSelect_CreateListPanel(F(window, 0x84, u8), &window->rows[window->selectedCategoryIndex], F(window, 0x404, s32), window, F(window, 0x450, s32));
        selectedCategory = &window->rows[window->selectedCategoryIndex];
        if (selectedCategory->itemCount == 0) {
            initialHelpItemId = 0xffff;
        } else {
            initialHelpItemId = selectedCategory->itemIds[selectedCategory->selectedItemIndex];
        }
        F(window, 0x400, void *) = ItemSelect_CreateHelpPanel(initialHelpItemId, F(window, 0x404, s32));
        if (window != 0) window->objectFlags &= ~0x80;
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0xb0);
        UiTextPanel_Show(0, F(window, 0x408, u8), (s32)abs_000023de, 0);
        break;
    }
    case 8:
        if (window->closeRequested) {
            if (F(window, 0x3f8, void *) != 0) ItemSelect_RequestCloseTree(F(window, 0x3f8, void *));
            if (F(window, 0x3fc, void *) != 0) ItemSelect_RequestCloseTree(F(window, 0x3fc, void *));
            if (F(window, 0x400, void *) != 0) ItemSelect_RequestCloseTree(F(window, 0x400, void *));
            UiTextPanel_HideById(F(window, 0x408, u8));
            window->closeRequested = 0;
            F(window, 0x44c, u32) &= ~1;
            F(window, 0x44c, u32) |= 1;
        } else if (F(window, 0x44c, s32) << 31 >> 31) {
            if (F(window, 0x3f8, void *) != 0) F(window, 0x3f8, void *) = ItemSelect_PollAndDestroyClosed(F(window, 0x3f8, void *));
            if (F(window, 0x3fc, void *) != 0) F(window, 0x3fc, void *) = ItemSelect_PollAndDestroyClosed(F(window, 0x3fc, void *));
            if (F(window, 0x400, void *) != 0) F(window, 0x400, void *) = ItemSelect_PollAndDestroyClosed(F(window, 0x400, void *));
            if (F(window, 0x3f8, void *) == 0 && F(window, 0x3fc, void *) == 0 && F(window, 0x400, void *) == 0) {
                F(window, 0x44c, u32) &= ~1;
                UiObj_HideTree(window);
            }
        } else if (!window->ready) {
            s32 childPanelsReady = 1;
            if (F(window, 0x3f8, void *) != 0) {
                if (ItemSelect_IsReady(F(window, 0x3f8, void *)) == 0) childPanelsReady = 0;
            }
            if (F(window, 0x3fc, void *) != 0) {
                if (ItemSelect_IsReady(F(window, 0x3fc, void *)) == 0) childPanelsReady = 0;
            }
            if (F(window, 0x400, void *) != 0) {
                if (ItemSelect_IsReady(F(window, 0x400, void *)) == 0) childPanelsReady = 0;
            }
            window->ready = childPanelsReady;
        }
        break;
    case 12: {
        s32 effectivePressedButtons, effectiveRepeatButtons, touchFlags, categoryChanged;
        u8 touchX, touchY;
        effectivePressedButtons = Pad_GetPressed();
        effectiveRepeatButtons = Pad_GetRepeat();
        touchFlags = Touch_GetFlags();
        categoryChanged = 0;
        if (!window->ready) break;
        if (window->inputDisabled || F(window, 0x85, u8) != 0) break;
        if (window->categoryCount >= 2) {
            void *categoryPanel;
            if ((touchFlags & 5) != 0 && (categoryPanel = F(window, 0x3f8, void *)) != 0) {
                if (Touch_GetPos(&touchX, &touchY) != 0) {
                    s32 touchedCategoryIndex = HitRects_FindAt((u8 *)categoryPanel + 0x84, touchX, touchY, 4);
                    if (touchedCategoryIndex != -1 && touchedCategoryIndex != window->selectedCategoryIndex) {
                        effectivePressedButtons = categoryChanged;
                        effectiveRepeatButtons = effectivePressedButtons;
                        window->selectedCategoryIndex = (u8)touchedCategoryIndex;
                        categoryChanged = 1;
                    }
                }
            }
            if (effectiveRepeatButtons & 0x20) {
                if (window->selectedCategoryIndex != 0) {
                    window->selectedCategoryIndex = window->selectedCategoryIndex - 1;
                    categoryChanged = 1;
                } else if (effectivePressedButtons & 0x20) {
                    categoryChanged = 1;
                    window->selectedCategoryIndex = (u8)(window->categoryCount - 1);
                }
            } else if (effectiveRepeatButtons & 0x10) {
                if (window->selectedCategoryIndex < window->categoryCount - 1) {
                    window->selectedCategoryIndex = window->selectedCategoryIndex + 1;
                    categoryChanged = 1;
                } else if (effectivePressedButtons & 0x10) {
                    window->selectedCategoryIndex = 0;
                    categoryChanged = 1;
                }
            }
            if (categoryChanged != 0) {
                if (F(window, 0x3f8, void *) != 0) ItemSelect_SetCategorySelection(F(window, 0x3f8, void *), (u8)window->selectedCategoryIndex);
                if (F(window, 0x3fc, void *) != 0) ItemSelect_SetListContents(F(window, 0x3fc, void *), &window->rows[window->selectedCategoryIndex]);
                ItemSelect_UpdateSelectedItemHelp(window);
                F(window, 0x85, u8) = 3;
                Sound_PlayMenuEffect(8);
                break;
            }
        }
        if (window->rows[window->selectedCategoryIndex].itemCount == 0) {
            if (touchFlags & 2) {
                if (UiTextPanel_GetTouchStateById(F(window, 0x408, u8)) == 3) effectivePressedButtons = 2;
            }
            if (effectivePressedButtons & 2) {
                F(window, 0x85, u8) = 2;
                Sound_PlayMenuEffect(4);
            }
        } else {
            if (F(window, 0x85, u8) == 0) ItemSelect_ProcessListInput(F(window, 0x3fc, void *));
        }
        break;
    }
    case 13: {
        u32 listNotificationId = message->argument0;
        switch (listNotificationId) {
        case 0x8000: {
            ItemSelectCategoryList *selectedCategory = &window->rows[window->selectedCategoryIndex];
            ItemSelect_UpdateSelectedItemHelp(window);
            selectedCategory->selectedItemIndex = message->argument1;
            selectedCategory->firstVisibleIndex = ItemSelect_GetFirstVisibleIndex(F(window, 0x3fc, void *));
            selectedCategory->selectionRowOffset = selectedCategory->selectedItemIndex - selectedCategory->firstVisibleIndex;
            F(window, 0x85, u8) = 4;
            break;
        }
        case 0x8001: {
            u8 *categoryAccessBase = (u8 *)window + window->selectedCategoryIndex * 0x10;
            u8 itemFlags = F(categoryAccessBase, 0x384, u8 *)[message->argument1];
            if (gItemSelectSelectionConfirmationSuppressedStorage == 1) break;
            if (itemFlags & 1) return 1;
            if (F(categoryAccessBase, 0x37a, u16) != 0) {
                F(window, 0x85, u8) = 1;
                break;
            }
            return 1;
            break;
        }
        case 0x8002: {
            F(window, 0x85, u8) = 2;
        }
        }
        break;
    }
    case 4:
        if (window != 0) window->objectFlags |= 0x80;
        break;
    case 6:
        window->closed = 1;
        if (window->destroyOnClose) {
            UiObj_Destroy(window);
            window->destroyOnClose = 0;
        }
        break;
    case 2:
        if (F(window, 0x3f8, void *) != 0) {
            UiObj_Destroy(F(window, 0x3f8, void *));
            F(window, 0x3f8, u32) = 0;
        }
        if (F(window, 0x3fc, void *) != 0) {
            UiObj_Destroy(F(window, 0x3fc, void *));
            F(window, 0x3fc, u32) = 0;
        }
        if (F(window, 0x400, void *) != 0) {
            UiObj_Destroy(F(window, 0x400, void *));
            F(window, 0x400, u32) = 0;
        }
        if (F(window, 0x450, void *) != 0) {
            ResourceLoad_RequestDestroy(F(window, 0x450, void *));
            F(window, 0x450, u32) = 0;
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

s32 ItemSelect_ConsumeResult(ItemSelectWindowPrefix *selector, ItemSelectConsumedResultView *result)
{
    u8 action = selector->pendingAction;
    if (action == 0) return 0;
    switch (action) { case 0: return 0; default: break; }
    if (result != 0) {
        result->action = action;
        result->categoryId = selector->rows[selector->selectedCategoryIndex].categoryId;
        result->itemId = ItemSelect_GetSelectedItem(F(selector, 0x3fc, void *));
    }
    selector->pendingAction = 0;
    return 1;
}

void ItemSelect_SetInputEnabled(ItemSelectWindowPrefix *selectorWindow, s32 enabled)
{
    if (selectorWindow == 0) return;
    selectorWindow->inputDisabled = (enabled == 0);
    ItemSelect_SetListInputEnabled(F(selectorWindow, 0x3fc, void *), enabled);
}

void ItemSelect_SetSelectionConfirmationSuppressed(u8 suppressionValue)
{
    gItemSelectSelectionConfirmationSuppressedStorage = suppressionValue;
}
#undef F
