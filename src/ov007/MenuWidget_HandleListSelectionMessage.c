#include "pad.h"
#include "menu_widget_kinds.h"

extern u8 gMenuWidgetResourceSource[];

extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
extern void MI_CpuFill8(void *dst, u32 fillValue, u32 byteCount);
extern u32 MenuWidget_GetHostListView(u32 presetIndex);
extern u32 MenuWidget_GetCompositeListView(u32 presetIndex);
extern u32 MenuWidget_FindListPresetViewIndex(u32 presetIndex, u32 viewId);
extern u32 MenuWidget_GetListPresetViewCount(u32 presetIndex);
extern void MenuWidget_RebuildAndSortContentLists(MenuWidgetListSelectionHost *window, u32 preferredValues);
extern void MenuWidget_ApplyListSelectionState(MenuWidgetListSelectionHost *window);
extern void UiObj_SetRect(MenuWidgetListSelectionHost *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ShowTree(MenuWidgetListSelectionHost *treeCursor);
extern void MenuWidget_Dismiss(void *widget);
extern void *MenuWidget_CreateTextChoice(u32 presetIndex, u32 selectedRecordIndex);
extern void *MenuWidget_CreateIndexedTextPanel(u32 viewId);
extern u32 MenuWidget_GetListPresetView(u32 presetIndex, u32 viewIndex);
extern void *MenuWidget_CreateList(u32 textPanelId, u32 presetIndex, MenuWidgetListSelectionRecord *selectionRecord);
extern void UiTextPanel_SetGroupOffset(u32 groupIndex, u32 offsetX, u32 offsetY);
extern void UiTextPanel_Show(u32 groupSelector, u32 panelId, u32 messageId, u32 verticalSlotIndex);
extern void MenuWidget_SetInteractionEnabled(void *widget, u32 enabled);
extern u32 MenuWidget_IsReady(void *widget);
extern void MenuWidget_CloseTree(void *widget);
extern void UiTextPanel_HideById(u32 panelId);
extern void *MenuWidget_PollClosedObject(void *object);
extern void UiObj_HideTree(MenuWidgetListSelectionHost *treeCursor);


extern u32 Touch_GetFlags(void);
extern u32 UiTextPanel_GetTouchStateById(u32 textPanelId);
extern u32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(void *hitRects, u32 touchX, u32 touchY, u32 flagMask);
extern void MenuWidget_SetTextChoiceSelection(void *textChoice, u32 selectedRecordIndex);
extern void MenuWidget_ApplyListRecord(void *contentList, MenuWidgetListSelectionRecord *selectionRecord, u32 configureMinimumRows);
extern void Sound_PlayMenuEffect(u32 effectId);
extern void MenuWidget_UpdateIndexedTextPanel(void *indexedTextPanel, u32 viewId);
extern u32 MenuWidget_SetHostListViewByChoiceKey(u32 presetIndex, u32 viewId);
extern u32 MenuWidget_SetCompositeListView(u32 presetIndex, u32 viewId);
extern void MenuWidget_RefreshListSelectionRecords(MenuWidgetListSelectionHost *window);
extern void Sound_PlayMenuHenseiEffect(u32 effectId);
extern u16 MenuWidget_GetListVisibleColumnBaseIndex(void *contentList);
extern void UiObj_Destroy(void *object);
extern u32 Stub_ReturnZero(MenuWidgetListSelectionHost *a, u32 b);

u32 MenuWidget_HandleListSelectionMessage(MenuWidgetListSelectionHost *window, u32 *message)
{
    MenuWidgetListSelectionWorkspace *selectionWorkspace;
    u32 pressedKeys;
    u32 r5;
    u32 recordSelectionChanged;
    u32 r7;
    u32 allChildrenReady;
    MenuWidgetListSelectionRecord *selectionRecord;

    switch (message[0]) {
    case 1: {
        u8 *initArgs = (u8 *)message[1];
        u32 initialViewId;
        u32 presetIndex;
        *(MenuWidgetListSelectionHost **)(gMenuWidgetResourceSource + 8) = window;
        if (message[2] != 0) {
            MI_CpuCopy8((void *)message[2], &window->restoredSelection, sizeof(MenuWidgetListSelectionSnapshot));
        } else {
            MI_CpuFill8(&window->restoredSelection, 0, sizeof(MenuWidgetListSelectionSnapshot));
            window->restoredSelection.selectedContentSelector = MENU_WIDGET_LIST_SELECTION_HOST_DEFAULT_CONTENT_SELECTOR;
        }
        window->kind = MENU_WIDGET_KIND_LIST_SELECTION_HOST;
        window->lifecycleWord = 0;
        window->closeWord = 0;
        window->resultCode = 0;
        window->presetIndex = initArgs[0];
        window->selectionWorkspace = *(MenuWidgetListSelectionWorkspace **)(initArgs + 4);
        window->textChoice = 0;
        window->indexedTextPanel = 0;
        window->contentList = 0;
        window->textPanelId = 0x60;
        MI_CpuFill8(window->selectionWorkspace, 0, sizeof(MenuWidgetListSelectionWorkspace));
        presetIndex = window->presetIndex;
        if (gMenuWidgetResourceSource[0] == 0) {
            initialViewId = MenuWidget_GetHostListView(presetIndex);
        } else {
            initialViewId = MenuWidget_GetCompositeListView(presetIndex);
        }
        window->viewIndex = MenuWidget_FindListPresetViewIndex(window->presetIndex, initialViewId);
        window->viewCount = MenuWidget_GetListPresetViewCount(window->presetIndex);
        MenuWidget_RebuildAndSortContentLists(window, 0);
        MenuWidget_ApplyListSelectionState(window);
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(window);
        break;
    }
    case 3:
        window->resultCode = 0;
        if (window->selectionWorkspace->recordCount >= 2) {
            if (window->textChoice != 0) {
                MenuWidget_Dismiss(window->textChoice);
            }
            window->textChoice = MenuWidget_CreateTextChoice(window->presetIndex, window->selectionWorkspace->selectedRecordIndex);
        }
        if (window->viewCount != 0) {
            if (window->indexedTextPanel != 0) {
                MenuWidget_Dismiss(window->indexedTextPanel);
            }
            window->indexedTextPanel = MenuWidget_CreateIndexedTextPanel(MenuWidget_GetListPresetView(window->presetIndex, window->viewIndex));
        }
        if (window->contentList != 0) {
            MenuWidget_Dismiss(window->contentList);
        }
        window->contentList = MenuWidget_CreateList(window->textPanelId, window->presetIndex, &window->selectionWorkspace->records[window->selectionWorkspace->selectedRecordIndex]);
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, window->textPanelId, 0x23de, 0);
        if (window != 0) {
            window->object.dispatchSuppressed = 0;
        }
        break;
    case 8:
        if (window->contentList != 0) {
            MenuWidget_SetInteractionEnabled(window->contentList, window->flags.interactionSuppressed == 0);
        }
        if (window->flags.interactionSuppressed == 0) {
            if (window->flags.ready == 0) {
                allChildrenReady = 1;
                if (window->textChoice != 0) {
                    if (MenuWidget_IsReady(window->textChoice) == 0) {
                        allChildrenReady = 0;
                    }
                }
                if (window->indexedTextPanel != 0) {
                    if (MenuWidget_IsReady(window->indexedTextPanel) == 0) {
                        allChildrenReady = 0;
                    }
                }
                if (window->contentList != 0) {
                    if (MenuWidget_IsReady(window->contentList) == 0) {
                        allChildrenReady = 0;
                    }
                }
                window->flags.ready = allChildrenReady;
            }
            if (window->flags.closeRequested != 0) {
                if (window->textChoice != 0) {
                    MenuWidget_CloseTree(window->textChoice);
                }
                if (window->indexedTextPanel != 0) {
                    MenuWidget_CloseTree(window->indexedTextPanel);
                }
                if (window->contentList != 0) {
                    MenuWidget_CloseTree(window->contentList);
                }
                UiTextPanel_HideById(window->textPanelId);
                window->flags.closeRequested = 0;
                window->closeFlags.childrenClosePending = 1;
            } else if (window->closeFlags.childrenClosePending != 0) {
                if (window->textChoice != 0) {
                    window->textChoice = MenuWidget_PollClosedObject(window->textChoice);
                }
                if (window->indexedTextPanel != 0) {
                    window->indexedTextPanel = MenuWidget_PollClosedObject(window->indexedTextPanel);
                }
                if (window->contentList != 0) {
                    window->contentList = MenuWidget_PollClosedObject(window->contentList);
                }
                if (window->textChoice == 0 && window->indexedTextPanel == 0 && window->contentList == 0) {
                    window->closeFlags.childrenClosePending = 0;
                    UiObj_HideTree(window);
                }
            }
        }
        break;
    case 12:
        pressedKeys = Pad_GetPressed();
        r5 = Pad_GetRepeat();
        r7 = Touch_GetFlags();
        recordSelectionChanged = 0;
        if (window->flags.ready != 0) {
            if (window->flags.interactionSuppressed == 0 && window->resultCode == 0) {
                if (r7 & 2) {
                    if (UiTextPanel_GetTouchStateById(0x63) == 3) {
                        pressedKeys = 0x800;
                    }
                }
                if (window->selectionWorkspace->recordCount >= 2) {
                    if ((r7 & 5) && (r7 = (u32)window->textChoice) != 0) {
                        u8 touchX;
                        u8 touchY;
                        if (Touch_GetPos(&touchX, &touchY) != 0) {
                            s32 hitRecordIndex = HitRects_FindAt(((MenuWidgetTextChoice *)r7)->hitRects, touchX, touchY, 4);
                            if (hitRecordIndex != -1 && hitRecordIndex != window->selectionWorkspace->selectedRecordIndex) {
                                pressedKeys = 0;
                                r5 = 0;
                                window->selectionWorkspace->selectedRecordIndex = hitRecordIndex;
                                recordSelectionChanged = 1;
                            }
                        }
                    }
                    if (r5 & 0x20) {
                        selectionWorkspace = window->selectionWorkspace;
                        if (selectionWorkspace->selectedRecordIndex != 0) {
                            selectionWorkspace->selectedRecordIndex--;
                            recordSelectionChanged = 1;
                        } else if (pressedKeys & 0x20) {
                            recordSelectionChanged = 1;
                            selectionWorkspace->selectedRecordIndex = selectionWorkspace->recordCount - 1;
                        }
                    } else if (r5 & 0x10) {
                        selectionWorkspace = window->selectionWorkspace;
                        if (selectionWorkspace->selectedRecordIndex < selectionWorkspace->recordCount - 1) {
                            selectionWorkspace->selectedRecordIndex++;
                            recordSelectionChanged = 1;
                        } else if (pressedKeys & 0x10) {
                            selectionWorkspace->selectedRecordIndex = 0;
                            recordSelectionChanged = 1;
                        }
                    }
                    if (recordSelectionChanged != 0) {
                        if (window->textChoice != 0) {
                            MenuWidget_SetTextChoiceSelection(window->textChoice, window->selectionWorkspace->selectedRecordIndex);
                        }
                        if (window->contentList != 0) {
                            MenuWidget_ApplyListRecord(window->contentList, &window->selectionWorkspace->records[window->selectionWorkspace->selectedRecordIndex], 0);
                        }
                        Sound_PlayMenuEffect(8);
                    }
                }
                if (recordSelectionChanged == 0 && window->indexedTextPanel != 0 && (pressedKeys & 0x800)) {
                    window->viewIndex++;
                    if (window->viewIndex == window->viewCount) {
                        window->viewIndex = 0;
                    }
                    r5 = MenuWidget_GetListPresetView(window->presetIndex, window->viewIndex);
                    MenuWidget_UpdateIndexedTextPanel(window->indexedTextPanel, r5);
                    r7 = window->presetIndex;
                    if (gMenuWidgetResourceSource[0] == 0) {
                        MenuWidget_SetHostListViewByChoiceKey(r7, r5);
                    } else {
                        MenuWidget_SetCompositeListView(r7, r5);
                    }
                    MenuWidget_RefreshListSelectionRecords(window);
                    MenuWidget_ApplyListRecord(window->contentList, &window->selectionWorkspace->records[window->selectionWorkspace->selectedRecordIndex], 0);
                    Sound_PlayMenuHenseiEffect(3);
                }
                if (window->selectionWorkspace->records[window->selectionWorkspace->selectedRecordIndex].valueCount == 0) {
                    if (pressedKeys & 2) {
                        window->resultCode = 2;
                    }
                }
            }
        }
        break;
    case 13:
        switch (message[1]) {
        case 0x8000:
            selectionRecord = &window->selectionWorkspace->records[window->selectionWorkspace->selectedRecordIndex];
            selectionRecord->selectedIndex = message[2];
            selectionRecord->firstVisibleIndex = MenuWidget_GetListVisibleColumnBaseIndex(window->contentList);
            selectionRecord->selectionRowOffset = selectionRecord->selectedIndex - selectionRecord->firstVisibleIndex;
            break;
        case 0x8001:
            if (window->selectionWorkspace->records[window->selectionWorkspace->selectedRecordIndex].valueCount != 0) {
                window->resultCode = 1;
            } else {
                return 1;
            }
            break;
        case 0x8002:
            window->resultCode = 2;
            break;
        }
        break;
    case 4:
        if (window != 0) {
            window->object.flagsWord |= 0x80;
        }
        break;
    case 6:
        window->flags.closed = 1;
        if (window->flags.destroyWhenClosed != 0) {
            UiObj_Destroy(window);
            window->flags.destroyWhenClosed = 0;
        }
        break;
    case 2:
        *(u32 *)(gMenuWidgetResourceSource + 8) = 0;
        if (window->textChoice != 0) {
            UiObj_Destroy(window->textChoice);
            window->textChoice = 0;
        }
        if (window->indexedTextPanel != 0) {
            UiObj_Destroy(window->indexedTextPanel);
            window->indexedTextPanel = 0;
        }
        if (window->contentList != 0) {
            UiObj_Destroy(window->contentList);
            window->contentList = 0;
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
