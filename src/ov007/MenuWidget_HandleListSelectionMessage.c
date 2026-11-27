#include "types.h"

typedef struct MenuWidgetPresetListSelectionRecord {
    u8 presetCode;
    u8 selectionOffset;
    u16 valueCount;
    u16 visibleColumnBaseIndex;
    u16 selectedValueIndex;
    void *values;
} MenuWidgetPresetListSelectionRecord;
typedef struct MenuWidgetPresetListSelectionWorkspacePrefix {
    u8 recordCount;
    u8 selectedRecordIndex;
    u8 pad[0x402];
    MenuWidgetPresetListSelectionRecord selectionRecords[1];
} MenuWidgetPresetListSelectionWorkspacePrefix;
typedef struct MenuWidgetListSelectionHostView {
    u8 pad0[0x78];
    u32 pad78 : 7;
    u32 f78_7 : 1;
    u32 pad78b : 24;
    u8 widgetKind;
    u8 pad7d[3];
    s32 childrenReady : 1;
    s32 closeRequested : 1;
    s32 closeStarted : 1;
    s32 closed : 1;
    s32 destroyWhenClosed : 1;
    s32 interactionSuppressed : 1;
    u32 pad80 : 26;
    u8 presetIndex;
    u8 viewIndex;
    u8 viewCount;
    u8 resultCode;
    u8 textPanelId;
    u8 pad89;
    u16 preferredPresetCode;
    u8 pad8c[0xa8 - 0x8c];
    MenuWidgetPresetListSelectionWorkspacePrefix *selectionWorkspace;
    void *textChoice;
    void *indexedTextPanel;
    void *contentList;
    s32 childrenClosePending : 1;
    u32 padb8 : 31;
} MenuWidgetListSelectionHostView;

extern u8 gMenuWidgetResourceSource[];

extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern void MI_CpuFill8(void *dst, u32 v, u32 n);
extern u32 MenuWidget_GetHostListView(u32 presetIndex);
extern u32 MenuWidget_GetCompositeListView(u32 presetIndex);
extern u32 MenuWidget_FindListPresetViewIndex(u32 presetIndex, u32 viewId);
extern u32 MenuWidget_GetListPresetViewCount(u32 presetIndex);
extern void MenuWidget_RebuildAndSortContentLists(MenuWidgetListSelectionHostView *window, u32 preferredValues);
extern void MenuWidget_ApplyListSelectionState(MenuWidgetListSelectionHostView *window);
extern void UiObj_SetRect(MenuWidgetListSelectionHostView *a, s32 b, s32 c, u32 d, u32 e);
extern void UiObj_ShowTree(MenuWidgetListSelectionHostView *a);
extern void MenuWidget_Dismiss(void *p);
extern void *MenuWidget_CreateTextChoice(u32 presetIndex, u32 selectedRecordIndex);
extern void *MenuWidget_CreateIndexedTextPanel(u32 viewId);
extern u32 MenuWidget_GetListPresetView(u32 presetIndex, u32 viewIndex);
extern void *MenuWidget_CreateList(u32 textPanelId, u32 presetIndex, MenuWidgetPresetListSelectionRecord *selectionRecord);
extern void UiTextPanel_SetGroupOffset(u32 a, u32 b, u32 c);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern void MenuWidget_SetInteractionEnabled(void *widget, u32 enabled);
extern u32 MenuWidget_IsReady(void *p);
extern void MenuWidget_CloseTree(void *p);
extern void UiTextPanel_HideById(u32 a);
extern void *MenuWidget_PollClosedObject(void *p);
extern void UiObj_HideTree(MenuWidgetListSelectionHostView *a);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Touch_GetFlags(void);
extern u32 UiTextPanel_GetTouchStateById(u32 textPanelId);
extern u32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(void *hitRects, u32 touchX, u32 touchY, u32 flagMask);
extern void MenuWidget_SetTextChoiceSelection(void *textChoice, u32 selectedRecordIndex);
extern void MenuWidget_ApplyListRecord(void *contentList, MenuWidgetPresetListSelectionRecord *selectionRecord, u32 c);
extern void Sound_PlayMenuEffect(u32 a);
extern void MenuWidget_UpdateIndexedTextPanel(void *indexedTextPanel, u32 viewId);
extern u32 MenuWidget_SetHostListViewByChoiceKey(u32 presetIndex, u32 viewId);
extern u32 MenuWidget_SetCompositeListView(u32 presetIndex, u32 viewId);
extern void MenuWidget_RefreshListSelectionRecords(MenuWidgetListSelectionHostView *a);
extern void Sound_PlayMenuHenseiEffect(u32 a);
extern u16 MenuWidget_GetListVisibleColumnBaseIndex(void *contentList);
extern void UiObj_Destroy(void *p);
extern u32 Stub_ReturnZero(MenuWidgetListSelectionHostView *a, u32 b);

u32 MenuWidget_HandleListSelectionMessage(MenuWidgetListSelectionHostView *window, u32 *message)
{
    MenuWidgetPresetListSelectionWorkspacePrefix *selectionWorkspace;
    u32 pressedKeys;
    u32 r5;
    u32 recordSelectionChanged;
    u32 r7;
    u32 allChildrenReady;
    MenuWidgetPresetListSelectionRecord *selectionRecord;

    switch (message[0]) {
    case 1: {
        u8 *initArgs = (u8 *)message[1];
        u32 initialViewId;
        u32 presetIndex;
        *(MenuWidgetListSelectionHostView **)(gMenuWidgetResourceSource + 8) = window;
        if (message[2] != 0) {
            MI_CpuCopy8((void *)message[2], &window->preferredPresetCode, 0x1e);
        } else {
            MI_CpuFill8(&window->preferredPresetCode, 0, 0x1e);
            window->preferredPresetCode = 0xb;
        }
        window->widgetKind = 0;
        *(u32 *)((u8 *)window + 0x80) = 0;
        *(u32 *)((u8 *)window + 0xb8) = 0;
        window->resultCode = 0;
        window->presetIndex = initArgs[0];
        window->selectionWorkspace = *(MenuWidgetPresetListSelectionWorkspacePrefix **)(initArgs + 4);
        window->textChoice = 0;
        window->indexedTextPanel = 0;
        window->contentList = 0;
        window->textPanelId = 0x60;
        MI_CpuFill8(window->selectionWorkspace, 0, 0x428);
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
        window->contentList = MenuWidget_CreateList(window->textPanelId, window->presetIndex, &window->selectionWorkspace->selectionRecords[window->selectionWorkspace->selectedRecordIndex]);
        UiTextPanel_SetGroupOffset(0, 0, 0);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, window->textPanelId, 0x23de, 0);
        if (window != 0) {
            window->f78_7 = 0;
        }
        break;
    case 8:
        if (window->contentList != 0) {
            MenuWidget_SetInteractionEnabled(window->contentList, window->interactionSuppressed == 0);
        }
        if (window->interactionSuppressed == 0) {
            if (window->childrenReady == 0) {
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
                window->childrenReady = allChildrenReady;
            }
            if (window->closeRequested != 0) {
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
                window->closeRequested = 0;
                window->childrenClosePending = 1;
            } else if (window->childrenClosePending != 0) {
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
                    window->childrenClosePending = 0;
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
        if (window->childrenReady != 0) {
            if (window->interactionSuppressed == 0 && window->resultCode == 0) {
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
                            s32 hitRecordIndex = HitRects_FindAt((u8 *)r7 + 0x84, touchX, touchY, 4);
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
                            MenuWidget_ApplyListRecord(window->contentList, &window->selectionWorkspace->selectionRecords[window->selectionWorkspace->selectedRecordIndex], 0);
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
                    MenuWidget_ApplyListRecord(window->contentList, &window->selectionWorkspace->selectionRecords[window->selectionWorkspace->selectedRecordIndex], 0);
                    Sound_PlayMenuHenseiEffect(3);
                }
                if (window->selectionWorkspace->selectionRecords[window->selectionWorkspace->selectedRecordIndex].valueCount == 0) {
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
            selectionRecord = &window->selectionWorkspace->selectionRecords[window->selectionWorkspace->selectedRecordIndex];
            selectionRecord->selectedValueIndex = message[2];
            selectionRecord->visibleColumnBaseIndex = MenuWidget_GetListVisibleColumnBaseIndex(window->contentList);
            selectionRecord->selectionOffset = selectionRecord->selectedValueIndex - selectionRecord->visibleColumnBaseIndex;
            break;
        case 0x8001:
            if (window->selectionWorkspace->selectionRecords[window->selectionWorkspace->selectedRecordIndex].valueCount != 0) {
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
            *(u32 *)((u8 *)window + 0x78) |= 0x80;
        }
        break;
    case 6:
        window->closed = 1;
        if (window->destroyWhenClosed != 0) {
            UiObj_Destroy(window);
            window->destroyWhenClosed = 0;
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
