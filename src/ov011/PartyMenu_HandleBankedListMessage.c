#include "pad.h"
#include "ui_object.h"
#include "ui_list.h"

typedef struct {
    u16 *inventoryEntry;
    u32 itemNameTextAddress;
    u32 equipmentCheckFlags;
    s32 equipmentSelectionAllowed : 1;
    s32 reorderMarked : 1;
} PartyMenuBankedRowAccess;

typedef struct {
    PartyMenuBankedRowAccess rows[0x90];
    u8 order[0x90];
    s16 rowCount;
    s16 reorderSourceEntryIndex;
    s16 firstVisibleIndex;
    s16 selectedIndex;
} PartyMenuBankedItemBank;

typedef struct {
    u32 savedFirstVisibleIndex : 8;
    u32 savedSelectedIndex : 8;
    s32 itemReorderActive : 1;
} PartyMenuBankedSelectionBits;

typedef struct {
    s8 activeBankIndex;
    s8 bankCount;
    s8 equipmentSlotIndex;
    u8 bankContentMode;
    u8 pad4[2];
    s16 requestedTouchBankIndex;
    PartyMenuBankedItemBank banks[8];
    u8 pad[0x440];
    PartyMenuBankedSelectionBits reorderSelection;
} PartyMenuBankedListStateAccess;


typedef struct {
    u8 pad[0x5ec];
    u16 viewCode;
    u8 pad2[0x5f8 - 0x5ee];
    u32 viewArgument1;
    u32 viewArgument2;
    u16 requestedViewCode;
    u8 pad3[1];
    u8 savedTaskState;
    u8 pad4[0x620 - 0x604];
    u32 w620_0 : 11;
    s32 rememberedItemViewSelected : 1;
} PartyMenuBankedContextAccess;

typedef struct PartyMenuBankedWindowAccess PartyMenuBankedWindowAccess;
struct PartyMenuBankedWindowAccess {
    u8 pad[0x7c];
    UiList *listChild;
    u8 pad2[4];
    PartyMenuBankedContextAccess *context;
    u8 hitRects[0x1d0 - 0x88];
    void *bankTabsPanel;
    u8 pad3[0x1dc - 0x1d4];
    void (*destroyMessageCallback)(PartyMenuBankedWindowAccess *);
    void (*selectionChangedCallback)(PartyMenuBankedWindowAccess *, void *);
    s32 (*confirmationCallback)(PartyMenuBankedWindowAccess *, void *);
    u8 pad4[8];
    s32 (*windowResultCallback)(PartyMenuBankedWindowAccess *, u32);
    u8 messageWindowIdBytes[4];
    u32 choiceMode;
    s8 helpCloseWaitState;
    u8 pad5[3];
    u16 repeatInputBits;
    u16 pressedInputBits;
    u8 pad6[0x211 - 0x204];
    u8 windowResult;
    u16 messageId;
    u8 pad7[0x218 - 0x214];
    PartyMenuBankedListStateAccess *listState;
    u32 messageInputFlags : 8;
    s32 f8 : 1;
    s32 f9 : 1;
    s32 f10 : 1;
    s32 f11 : 1;
    s32 itemViewSelected : 1;
    s32 transitionRefreshPending : 1;
    s32 resultMessagePending : 1;
    s32 messageCloseWaitPending : 1;
    s32 f16 : 1;
    s32 f17 : 1;
};

typedef struct { s32 messageId; s32 controlEventId; s32 rowIndex; } PartyMenuBankedWindowMessage;

extern void PartyMenu_InitConfiguredWindow(PartyMenuBankedWindowAccess *, void *);
extern void PartyMenu_RefreshConfiguredListWindow(PartyMenuBankedWindowAccess *, void *);
extern void HitRects_Register(void *);
extern void HitRects_Unregister(void *);
extern void *PartyMenu_GetSelectedEntry(PartyMenuBankedWindowAccess *);
extern void ItemInfo_RequestMenuRestoreAfterUnitTypeEquipmentPermissionView(void);
extern void ItemInfo_RequestUnitTransition(void *, u32);
extern void ItemInfo_RequestItemToUnitViewTransition(void *);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void ItemInfo_RequestMenuRestoreAfterItemView(void);
extern void ItemInfo_ClearStatComparison(void);
extern void UiTextPanel_SetGroupOffset(u32, u32, u32);
extern void UiTextPanel_HideById(u32);
extern void PartyMenu_CleanupConfiguredWindow(PartyMenuBankedWindowAccess *, void *);



extern u32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(u32);
extern s32 PartyMenu_FindBankedListTouchHit(void *, u32);
extern s32 UiList_HandleInput(void *, s32, s32, s32, u32);
extern void UiList_SendIndexedControlEvent(void *, u32);
extern s32 ItemInfo_IsDetailTransitioning(void);
extern void UiObj_SetHitTestEnabled(void *, s32);
extern s32 PartyMenu_PollWindowInput(void *, void *, u32, void *);
extern s32 PartyMenu_CreateMessageWindow(s32, void *, s32, s32, s32);
extern s32 MenuTransition_IsIdle(void);
extern void ItemInfo_RequestRefresh(void);
extern void PartyMenu_PreviewEquipmentSelection(PartyMenuBankedWindowAccess *, s32);
extern s32 HelpWindow_IsClosed(void);
extern void UiTextPanel_SetHitRectsEnabled(u32, u32);
extern void UiTextPanel_SetPaletteFlashEnabledById(u32, u32);
extern void Sound_PlayMenuEffect(u32);
extern void Sound_PlayMenuHenseiEffect(u32);
extern void PartyMenu_BuildBankedItemRows(PartyMenuBankedWindowAccess *);
extern void PartyMenu_UpdateVisibleBankItemIcons(PartyMenuBankedWindowAccess *);
extern void UiList_SetScrollAndSelection(void *, u32, u32, u32);
extern void UiElements_ClearTextUploadMarks(void *);
extern void PartyMenu_BeginLinkedWindowHide(PartyMenuBankedWindowAccess *);
extern s32 PartyMenu_IsLastNonemptyBankSelected(PartyMenuBankedWindowAccess *);
extern s32 PartyMenu_AdvanceBankSelection(PartyMenuBankedWindowAccess *);
extern s32 PartyMenu_IsBankSelectionAtStart(PartyMenuBankedWindowAccess *);
extern s32 PartyMenu_SelectPreviousNonemptyBank(PartyMenuBankedWindowAccess *);
extern s32 PartyMenu_SelectBank(PartyMenuBankedWindowAccess *, s32);
extern void PartyMenu_RefreshCurrentBankView(PartyMenuBankedWindowAccess *);
extern void ItemInfo_ShowEquipment(s32);
extern s32 ItemInfo_RequestUnitTransitionForCurrentView(void *);
extern s32 ItemInfo_RequestItemTransition(u32, u32, u32);
extern void PartyMenu_FreeWindowStorage(PartyMenuBankedWindowAccess *);
extern s32 Stub_ReturnZero(PartyMenuBankedWindowAccess *, u32);

#pragma opt_propagation off
s32 PartyMenu_HandleBankedListMessage(PartyMenuBankedWindowAccess *window, PartyMenuBankedWindowMessage *msg)
{
    PartyMenuBankedListStateAccess *listState = window->listState;
    s32 z = 0;

    switch (msg->messageId) {
    case 1:
        PartyMenu_InitConfiguredWindow(window, msg);
        break;
    case 3:
        PartyMenu_RefreshConfiguredListWindow(window, msg);
        window->itemViewSelected = window->context->rememberedItemViewSelected;
        break;
    case 5:
        if (window->listChild != 0) {
            HitRects_Register(window->hitRects);
        }
        if (window->f16) {
            window->messageCloseWaitPending = 1;
            window->messageId = 0xcba4;
            window->messageInputFlags = 4;
            *(u32 *)window->messageWindowIdBytes = PartyMenu_CreateMessageWindow(window->messageId, 0, 1, (u8)window->messageInputFlags, 0);
            UiObj_SetHitTestEnabled(window->listChild, 0);
            UiTextPanel_SetHitRectsEnabled(0x49, 0);
            UiTextPanel_SetHitRectsEnabled(0x24, 0);
        }
        break;
    case 4:
        if (window->listChild != 0) {
            HitRects_Unregister(window->hitRects);
        }
        if (window->itemViewSelected && !window->f17) {
            if (listState->bankContentMode == 2) {
                ItemInfo_RequestMenuRestoreAfterUnitTypeEquipmentPermissionView();
            } else {
                ItemInfo_RequestUnitTransition(PartyMenu_GetSelectedEntry(window), 0);
            }
            window->itemViewSelected = 0;
        }
        if (listState->bankContentMode == 1) {
            if (!window->itemViewSelected && !window->f17) {
                ItemInfo_RequestItemToUnitViewTransition(PartyMenu_GetSelectedEntry(window));
            }
        } else if (listState->bankContentMode == 2) {
            UiWindow_RequestDefaultNumericWindowClose();
            if (!window->itemViewSelected && !window->f17) {
                if (window->context->requestedViewCode != 0xd) {
                    ItemInfo_RequestMenuRestoreAfterItemView();
                }
            }
        } else {
            if (!window->itemViewSelected && !window->f17) {
                ItemInfo_ClearStatComparison();
            }
        }
        window->context->rememberedItemViewSelected = window->itemViewSelected;
        UiTextPanel_SetGroupOffset(2, 0, 0);
        UiTextPanel_HideById(0x24);
        if (!window->f17) {
            UiTextPanel_HideById(0x49);
        }
        break;
    case 6:
        PartyMenu_CleanupConfiguredWindow(window, msg);
        break;
    case 12: {
        s32 pressedInputBits = Pad_GetPressed();
        s32 repeatInputBits = Pad_GetRepeat();
        s32 heldInputBits = Pad_GetHeld();
        u32 touchFlags = Touch_GetFlags();
        s32 touchHitIndex = -1;
        if (touchFlags & 2) {
            if (UiTextPanel_GetTouchStateById(0x24) == 3) {
                pressedInputBits = 2;
            } else if (UiTextPanel_GetTouchStateById(0x49) == 3) {
                pressedInputBits = 0x100;
            }
        } else if (touchFlags & 5) {
            touchHitIndex = PartyMenu_FindBankedListTouchHit(window->bankTabsPanel, touchFlags);
            if (touchHitIndex != -1 && listState->requestedTouchBankIndex != touchHitIndex) {
                repeatInputBits = 0x10;
                if (touchFlags & 4) {
                    pressedInputBits = repeatInputBits;
                }
            }
        }
        if (UiList_HandleInput(window->listChild, pressedInputBits, repeatInputBits, heldInputBits, touchFlags) != 0) {
            break;
        }
        if ((listState->bankCount > 1 && (repeatInputBits & 0x30)) || (pressedInputBits & 0x30)) {
            window->repeatInputBits = repeatInputBits;
            window->pressedInputBits = pressedInputBits;
            if (!listState->reorderSelection.itemReorderActive) {
                listState->requestedTouchBankIndex = touchHitIndex;
            }
            UiList_SendIndexedControlEvent(window->listChild, 0x8004);
        } else if (pressedInputBits & 0x100) {
            UiList_SendIndexedControlEvent(window->listChild, 0x8007);
        } else if (pressedInputBits & 0x200) {
            UiList_SendIndexedControlEvent(window->listChild, 0x8006);
        } else if (pressedInputBits & 0x800) {
            if (listState->bankContentMode == 1 && !listState->reorderSelection.itemReorderActive) {
                UiList_SendIndexedControlEvent(window->listChild, 0x8003);
            }
        }
        break;
    }
    case 8: {
        s32 listInputEnabled = (ItemInfo_IsDetailTransitioning() == 1) ? z : 1;
        if (window->listChild != 0) {
            window->listChild->inputEnabled = listInputEnabled;
        }
        if (window->resultMessagePending) {
            UiObj_SetHitTestEnabled(window->listChild, 0);
            if (PartyMenu_PollWindowInput(window->messageWindowIdBytes, &window->windowResult, 0, window->choiceMode) != 0) {
                s32 callbackResult = 0;
                if (window->windowResultCallback != 0) {
                    callbackResult = window->windowResultCallback(window, window->windowResult);
                }
                window->resultMessagePending = 0;
                if (callbackResult == 0 && !window->messageCloseWaitPending && !window->f16) {
                    UiObj_SetHitTestEnabled(window->listChild, 1);
                }
            }
            break;
        }
        if (window->transitionRefreshPending) {
            if (MenuTransition_IsIdle() == 0) {
                break;
            }
            if (!window->itemViewSelected && listState->bankContentMode == 0) {
                PartyMenuBankedListStateAccess *currentListState = window->listState;
                PartyMenuBankedItemBank *bank = &currentListState->banks[currentListState->activeBankIndex];
                UiList *selectionList = window->listChild;
                s32 selectedRowIndex;
                u16 *itemIdPointer;
                if (selectionList == 0) {
                    selectedRowIndex = 0;
                } else {
                    selectedRowIndex = selectionList->columnCount * (selectionList->scrollRow + selectionList->cursorRow)
                        + (selectionList->scrollColumn + selectionList->cursorColumn);
                }
                itemIdPointer = bank->rows[bank->order[selectedRowIndex]].inventoryEntry;
                if (itemIdPointer != 0) {
                    z = *itemIdPointer;
                }
                ItemInfo_RequestRefresh();
                PartyMenu_PreviewEquipmentSelection(window, z);
            }
            window->transitionRefreshPending = 0;
        }
        if (window->helpCloseWaitState != 0) {
            if (HelpWindow_IsClosed() != 0) {
                window->helpCloseWaitState = 0;
            }
            if (window->helpCloseWaitState == 0 && !window->messageCloseWaitPending && !window->f16) {
                UiObj_SetHitTestEnabled(window->listChild, 1);
            }
        } else if (window->messageCloseWaitPending) {
            if (PartyMenu_PollWindowInput(window->messageWindowIdBytes, 0, (u8)window->messageInputFlags, 0) != 0) {
                window->messageCloseWaitPending = 0;
                window->f16 = 0;
                window->helpCloseWaitState = 6;
                UiTextPanel_SetHitRectsEnabled(0x49, 1);
                UiTextPanel_SetHitRectsEnabled(0x24, 1);
            }
        }
        break;
    }
    case 13:
        switch (msg->controlEventId - 0x8000) {
        case 0:
            if (window->selectionChangedCallback != 0) {
                window->selectionChangedCallback(window, msg);
            }
            break;
        case 1:
            if (window->confirmationCallback != 0) {
                s32 callbackResult = window->confirmationCallback(window, msg);
                if (callbackResult == 2) {
                    window->resultMessagePending = 1;
                    *(u32 *)window->messageWindowIdBytes = PartyMenu_CreateMessageWindow(window->messageId, &window->choiceMode, 1, 0, 0);
                    UiObj_SetHitTestEnabled(window->listChild, z);
                }
                return callbackResult;
            }
            return 1;
        case 2: {
            PartyMenuBankedItemBank *bank = &listState->banks[listState->activeBankIndex];
            PartyMenuBankedRowAccess *selectedRow = &bank->rows[bank->order[msg->rowIndex]];
            UiTextPanel_SetPaletteFlashEnabledById(0x24, 1);
            if (listState->reorderSelection.itemReorderActive) {
                selectedRow->reorderMarked = 0;
                listState->reorderSelection.itemReorderActive = 0;
                PartyMenu_BuildBankedItemRows(window);
                UiList_SetScrollAndSelection(window->listChild, listState->reorderSelection.savedFirstVisibleIndex, listState->reorderSelection.savedSelectedIndex, 0);
                PartyMenu_UpdateVisibleBankItemIcons(window);
                if (window->listChild != 0 && window->listChild->renderObject != 0) {
                    UiElements_ClearTextUploadMarks(&window->listChild->renderObject->elementStorage);
                }
            } else {
                window->f17 = 0;
                PartyMenu_BeginLinkedWindowHide(window);
            }
            break;
        }
        case 3:
            Sound_PlayMenuEffect(0xb);
            window->messageId = 0xcb92;
            window->resultMessagePending = 1;
            *(u32 *)window->messageWindowIdBytes = PartyMenu_CreateMessageWindow(window->messageId, &window->choiceMode, 1, 0, 0);
            UiObj_SetHitTestEnabled(window->listChild, z);
            break;
        case 4:
            if (listState->reorderSelection.itemReorderActive) {
                if (window->pressedInputBits != 0) {
                    Sound_PlayMenuEffect(0xa);
                }
            } else {
                if (listState->requestedTouchBankIndex == z - 1) {
                    if (window->repeatInputBits & 0x10) {
                        if (PartyMenu_IsLastNonemptyBankSelected(window) == 0) {
                            z = PartyMenu_AdvanceBankSelection(window);
                        } else if (window->pressedInputBits & 0x10) {
                            z = PartyMenu_AdvanceBankSelection(window);
                        }
                    } else if (window->repeatInputBits & 0x20) {
                        if (PartyMenu_IsBankSelectionAtStart(window) == 0) {
                            z = PartyMenu_SelectPreviousNonemptyBank(window);
                        } else if (window->pressedInputBits & 0x20) {
                            z = PartyMenu_SelectPreviousNonemptyBank(window);
                        }
                    }
                } else {
                    z = PartyMenu_SelectBank(window, listState->requestedTouchBankIndex);
                }
                if (z != 0) {
                    Sound_PlayMenuEffect(8);
                    PartyMenu_RefreshCurrentBankView(window);
                }
            }
            break;
        case 5:
            break;
        case 7: {
            PartyMenuBankedItemBank *bank;
            UiTextPanel_SetPaletteFlashEnabledById(0x49, 1);
            if (listState->bankContentMode == 0) {
                ItemInfo_ShowEquipment(listState->equipmentSlotIndex);
            }
            window->f17 = 1;
            bank = &window->listState->banks[window->listState->activeBankIndex];
            Sound_PlayMenuEffect(8);
            window->context->savedTaskState = 0xf;
            window->context->viewArgument1 = *bank->rows[bank->order[msg->rowIndex]].inventoryEntry;
            window->context->viewArgument2 = window->context->viewCode;
            window->context->requestedViewCode = 0xd;
            window->f10 = 0;
            PartyMenu_BeginLinkedWindowHide(window);
            break;
        }
        case 6: {
            UiTextPanel_SetPaletteFlashEnabledById(0x49, z);
            if (window->itemViewSelected) {
                if (ItemInfo_RequestUnitTransitionForCurrentView(PartyMenu_GetSelectedEntry(window)) != 0) {
                    window->itemViewSelected = 0;
                    window->transitionRefreshPending = 1;
                }
            } else {
                PartyMenuBankedListStateAccess *currentListState = window->listState;
                PartyMenuBankedItemBank *bank = &currentListState->banks[currentListState->activeBankIndex];
                u16 *rowValuePointer = bank->rows[bank->order[msg->rowIndex]].inventoryEntry;
                if (rowValuePointer != 0) {
                    z = *rowValuePointer;
                }
                if (ItemInfo_RequestItemTransition(z, 0, 0) != 0) {
                    window->itemViewSelected = 1;
                    window->transitionRefreshPending = 1;
                }
            }
            if (window->transitionRefreshPending) {
                Sound_PlayMenuEffect(0x10);
                window->helpCloseWaitState = 6;
                UiObj_SetHitTestEnabled(window->listChild, 0);
            }
            break;
        }
        }
        break;
    case 2:
        if (window->destroyMessageCallback != 0) {
            window->destroyMessageCallback(window);
        }
        PartyMenu_FreeWindowStorage(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
