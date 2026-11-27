#include "types.h"

typedef struct MenuWidgetEntryGridFlowFlags { s32 closingChildren : 1; s32 closingDetails : 1; s32 detailsHidden : 1; s32 openingDetails : 1; s32 b4 : 1; s32 skipChildShowTransition : 1; s32 skipChildHideTransition : 1; } MenuWidgetEntryGridFlowFlags;
typedef struct MenuWidgetEntryGridLifecycleFlags { s32 childrenReady : 1; s32 closeRequested : 1; s32 b2 : 1; s32 closed : 1; s32 destroyWhenClosed : 1; } MenuWidgetEntryGridLifecycleFlags;
typedef struct MenuWidgetEntryGridObjectFlagsView { s32 pad : 7; s32 b7 : 1; } MenuWidgetEntryGridObjectFlagsView;
typedef struct MenuWidgetEntryGridInitializationFlags { s32 startWithDetailsHidden : 1; s32 skipChildShowTransition : 1; s32 skipChildHideTransition : 1; } MenuWidgetEntryGridInitializationFlags;
typedef struct MenuWidgetEntryGridChildTransitionFlags { s32 skipShowTransition : 1; s32 skipHideTransition : 1; } MenuWidgetEntryGridChildTransitionFlags;

typedef struct MenuWidgetEntryGridWindowView {
    u8 pad0[0x78];
    MenuWidgetEntryGridObjectFlagsView objectFlags;
    u8 widgetKind;
    u8 pad7d[3];
    MenuWidgetEntryGridLifecycleFlags lifecycleFlags;
    u8 resultCode;
    u8 scrollDelayCounter;
    u16 selectedEntryId;
    u32 cells[400];
    u8 pad6c8[0x6d8 - 0x6c8 - 0];
    u8 pad6d8[0x704 - 0x6d8];
    s16 selectedCellIndex;
    s16 scrollX;
    s16 scrollY;
    u32 childObjects[7];
    u32 entryMessageRequest;
    MenuWidgetEntryGridFlowFlags gridFlowFlags;
    u32 resourceLoadGroup;
} MenuWidgetEntryGridWindowView;

typedef struct MenuWidgetEntryGridEvent { u32 kind; u32 f4; u32 f8; } MenuWidgetEntryGridEvent;

extern u8 gMenuWidgetEntryGridLoadDescriptors[];
extern u8 gMenuWidgetEntryGridInitialResourceNameStorage[];

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
extern u32 ResourceLoad_Start(void *loadDescriptors, u32 descriptorCount, void *receiver);
extern void UiObj_SetRect(MenuWidgetEntryGridWindowView *window, s32 x, s32 y, u32 width, u32 height);
extern void MenuWidget_BuildEntryGrid(MenuWidgetEntryGridWindowView *grid);
extern void UiObj_ShowTree(MenuWidgetEntryGridWindowView *window);
extern void UiObj_HideTree(MenuWidgetEntryGridWindowView *window);
extern void UiObj_Destroy(void *object);
extern u32 Stub_ReturnZero(MenuWidgetEntryGridWindowView *p, u32 v);
extern u32 ResourceLoad_GetFilePayloadByKey(u32 loadGroup, void *resourceKey);
extern u32 MenuWidget_CreateListHost(u32 layoutResource, MenuWidgetEntryGridChildTransitionFlags *transitionFlags);
extern u32 MenuWidget_CreateMaskedIconList(void *cellRecords, s32 selectedCellIndex, u32 layoutResource, MenuWidgetEntryGridWindowView *eventReceiver, MenuWidgetEntryGridChildTransitionFlags *transitionFlags);
extern void UiTextPanel_SetGroupOffset(s32 groupIndex, s32 offsetX, s32 offsetY);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern u32 MenuWidget_CreateItemIconTextList(u32 a, u32 b);
extern u32 MenuWidget_CreateTextPanelHost(u32 a, u32 b, u32 c);
extern u32 MenuWidget_CreateScrollIndicator(u32 a);
extern u32 MenuWidget_CreateOscillatingCellOverlay(u32 a);
extern u32 MenuWidget_CreateCellOverlay(u32 a);
extern void MenuWidget_SetOscillatingCellOverlayVisibility(u32 a, u32 b);
extern void MenuWidget_SetCellOverlayVisibility(u32 a, u32 b);
extern void MenuWidget_StartGridCellOverlayMove(MenuWidgetEntryGridWindowView *grid, s32 cellIndex, u32 duration);
extern void MenuWidget_GetMaskedIconGridBounds(u32 iconGrid, s16 *boundsOut);
extern void MenuWidget_ScrollGridSelectionIntoView(MenuWidgetEntryGridWindowView *p, u32 a, u32 b);
extern void MenuWidget_ApplyGridScrollOffset(MenuWidgetEntryGridWindowView *grid, s32 offsetX, s32 offsetY);
extern void MenuWidget_DestroyCompletedGridEntryMessageRequest(MenuWidgetEntryGridWindowView *grid);
extern u32 MenuWidget_DestroyGridChildWhenClosed(u32 childObject);
extern void MenuWidget_SetEntryGridMaskedIconsVisible(MenuWidgetEntryGridWindowView *p, u32 a);
extern void MenuWidget_StepGridScroll(MenuWidgetEntryGridWindowView *grid);
extern BOOL MenuWidget_IsGridObjectReady(u32 object);
extern void MenuWidget_SetIconGridInputSuppressed(u32 iconGrid, u32 suppressed);
extern void UiTextPanel_HideById(u32 a);
extern void MenuWidget_RequestGridObjectTreeClose(u32 object);
extern BOOL MenuWidget_CanProcessGridInput(MenuWidgetEntryGridWindowView *grid);
extern u32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern u32 UiTextPanel_GetTouchStateById(u32 panelId);
extern void MenuWidget_CreateGridEntryMessageRequest(MenuWidgetEntryGridWindowView *grid);
extern void MenuWidget_HandleGridListInput(MenuWidgetEntryGridWindowView *grid);
extern BOOL MenuWidget_SelectGridCell(MenuWidgetEntryGridWindowView *grid, u32 cellIndex, u32 b);
extern BOOL MenuWidget_HasNonzeroEntryResultCode(u32 entryId);
extern void ResourceLoad_RequestDestroy(u32 loadGroup);

#pragma opt_lifetimes off
u32 MenuWidget_HandleEntryGridMessage(MenuWidgetEntryGridWindowView *grid, MenuWidgetEntryGridEvent *message)
{
    u32 z;
    s32 childIndex;
    u32 allChildrenReady;
    u32 r4;
    switch (message->kind) {
    case 1: {
        MenuWidgetEntryGridInitializationFlags *initializationFlags;
        if (message->f8 != 0) {
            MI_CpuCopy8((void *)message->f8, &grid->selectedCellIndex, 6);
        } else {
            MI_CpuFill8(&grid->selectedCellIndex, 0, 6);
        }
        grid->widgetKind = 10;
        *(u32 *)&grid->lifecycleFlags = 0;
        *(u32 *)&grid->gridFlowFlags = 0;
        initializationFlags = (MenuWidgetEntryGridInitializationFlags *)message->f4;
        if (initializationFlags != 0) {
            grid->gridFlowFlags.detailsHidden = initializationFlags->startWithDetailsHidden;
            if (grid->gridFlowFlags.detailsHidden) {
                grid->gridFlowFlags.b4 = 1;
            }
            grid->gridFlowFlags.skipChildShowTransition = initializationFlags->skipChildShowTransition;
            grid->gridFlowFlags.skipChildHideTransition = initializationFlags->skipChildHideTransition;
        }
        grid->resultCode = 0;
        grid->scrollDelayCounter = 0;
        MI_CpuFill8((u8 *)grid + 0x6d8, 0, 0x16);
        MI_CpuFill8((u8 *)grid + 0x6ee, 0, 0x16);
        grid->childObjects[1] = 0;
        grid->childObjects[0] = 0;
        grid->childObjects[5] = 0;
        grid->childObjects[6] = 0;
        grid->childObjects[3] = 0;
        grid->childObjects[4] = 0;
        grid->childObjects[2] = 0;
        grid->entryMessageRequest = 0;
        grid->resourceLoadGroup = ResourceLoad_Start(gMenuWidgetEntryGridLoadDescriptors, 2, grid);
        UiObj_SetRect(grid, 0, 0, 0x100, 0xc0);
        break;
    }
    case 7:
        MenuWidget_BuildEntryGrid(grid);
        grid->selectedEntryId = *(u16 *)&grid->cells[grid->selectedCellIndex];
        UiObj_ShowTree(grid);
        break;
    case 3: {
        s16 gridBounds[4];
        MenuWidgetEntryGridChildTransitionFlags childTransitionFlags;
        s16 initialOffsetX, initialOffsetY;
        grid->resultCode = 0;
        r4 = ResourceLoad_GetFilePayloadByKey(grid->resourceLoadGroup, gMenuWidgetEntryGridInitialResourceNameStorage);
        MI_CpuFill8(&childTransitionFlags, 0, 4);
        childTransitionFlags.skipShowTransition = grid->gridFlowFlags.skipChildShowTransition;
        childTransitionFlags.skipHideTransition = grid->gridFlowFlags.skipChildHideTransition;
        grid->childObjects[6] = MenuWidget_CreateListHost(r4, &childTransitionFlags);
        grid->childObjects[5] = MenuWidget_CreateMaskedIconList(grid->cells, grid->selectedCellIndex, r4, grid, &childTransitionFlags);
        UiTextPanel_SetGroupOffset(0, 0, -0x36);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        if (grid->gridFlowFlags.b4 == 0) {
            UiTextPanel_Show(0, 0x71, 0x23de, 1);
            grid->childObjects[1] = MenuWidget_CreateItemIconTextList(grid->selectedEntryId, r4);
            grid->childObjects[2] = MenuWidget_CreateTextPanelHost(0x233b, grid->selectedEntryId != 0xffff, r4);
            grid->childObjects[0] = MenuWidget_CreateScrollIndicator(r4);
            grid->childObjects[3] = MenuWidget_CreateOscillatingCellOverlay(r4);
            MenuWidget_SetOscillatingCellOverlayVisibility(grid->childObjects[3], 0);
            grid->childObjects[4] = MenuWidget_CreateCellOverlay(r4);
            MenuWidget_SetCellOverlayVisibility(grid->childObjects[4], 0);
            MenuWidget_StartGridCellOverlayMove(grid, grid->selectedCellIndex, 0);
        }
        MenuWidget_GetMaskedIconGridBounds(grid->childObjects[5], gridBounds);
        *(s16 *)((u8 *)grid + 0x6d0) = gridBounds[0];
        *(s16 *)((u8 *)grid + 0x6d4) = gridBounds[2] - 0x100;
        *(s16 *)((u8 *)grid + 0x6d2) = gridBounds[1];
        *(s16 *)((u8 *)grid + 0x6d6) = gridBounds[3] - 0x8b;
        if (grid->scrollX == 0 && grid->scrollY == 0) {
            MenuWidget_ScrollGridSelectionIntoView(grid, 0, 0);
        } else {
            initialOffsetX = -grid->scrollX;
            initialOffsetY = -grid->scrollY;
            MenuWidget_ApplyGridScrollOffset(grid, initialOffsetX, initialOffsetY);
            *(s16 *)((u8 *)grid + 0x6d8) = initialOffsetX;
            *(s16 *)((u8 *)grid + 0x6ee) = initialOffsetY;
        }
        if (grid != 0) {
            grid->objectFlags.b7 = 0;
        }
        break;
    }
    case 8:
        if (grid->entryMessageRequest != 0) {
            MenuWidget_DestroyCompletedGridEntryMessageRequest(grid);
        }
        if (grid->gridFlowFlags.b4 == 0) {
            if (grid->gridFlowFlags.closingDetails) {
                if (grid->childObjects[0] != 0) {
                    grid->childObjects[0] = MenuWidget_DestroyGridChildWhenClosed(grid->childObjects[0]);
                    if (grid->childObjects[0] != 0) {
                        break;
                    }
                }
                if (grid->childObjects[1] != 0) {
                    grid->childObjects[1] = MenuWidget_DestroyGridChildWhenClosed(grid->childObjects[1]);
                    if (grid->childObjects[1] != 0) {
                        break;
                    }
                }
                if (grid->childObjects[2] != 0) {
                    grid->childObjects[2] = MenuWidget_DestroyGridChildWhenClosed(grid->childObjects[2]);
                    if (grid->childObjects[2] != 0) {
                        break;
                    }
                }
                if (grid->childObjects[3] != 0) {
                    grid->childObjects[3] = MenuWidget_DestroyGridChildWhenClosed(grid->childObjects[3]);
                    if (grid->childObjects[3] != 0) {
                        break;
                    }
                }
                if (grid->childObjects[4] != 0) {
                    grid->childObjects[4] = MenuWidget_DestroyGridChildWhenClosed(grid->childObjects[4]);
                    if (grid->childObjects[4] != 0) {
                        break;
                    }
                }
                MenuWidget_SetEntryGridMaskedIconsVisible(grid, 0);
                grid->gridFlowFlags.detailsHidden = 1;
                grid->gridFlowFlags.closingDetails = 0;
                break;
            } else if (grid->gridFlowFlags.detailsHidden) {
                MenuWidget_StepGridScroll(grid);
                break;
            } else if (grid->gridFlowFlags.openingDetails) {
                r4 = 1;
                MenuWidget_SetEntryGridMaskedIconsVisible(grid, r4);
                if (grid->childObjects[0] != 0) {
                    if (MenuWidget_IsGridObjectReady(grid->childObjects[0]) == 0) {
                        r4 = 0;
                    }
                }
                if (grid->childObjects[1] != 0) {
                    if (MenuWidget_IsGridObjectReady(grid->childObjects[1]) == 0) {
                        r4 = 0;
                    }
                }
                if (grid->childObjects[2] != 0) {
                    if (MenuWidget_IsGridObjectReady(grid->childObjects[2]) == 0) {
                        r4 = 0;
                    }
                }
                if (grid->childObjects[3] != 0) {
                    if (MenuWidget_IsGridObjectReady(grid->childObjects[3]) == 0) {
                        r4 = 0;
                    }
                }
                if (grid->childObjects[4] != 0) {
                    if (MenuWidget_IsGridObjectReady(grid->childObjects[4]) == 0) {
                        r4 = 0;
                    }
                }
                if (r4 != 0) {
                    if (grid->childObjects[5] != 0) {
                        MenuWidget_SetIconGridInputSuppressed(grid->childObjects[5], 0);
                    }
                    grid->gridFlowFlags.openingDetails = 0;
                }
                break;
            }
        }
        if (grid->lifecycleFlags.childrenReady == 0) {
            childIndex = 0;
            allChildrenReady = 1;
            z = 0;
            goto c1;
b1:
            if (grid->childObjects[childIndex] != 0) {
                if (MenuWidget_IsGridObjectReady(grid->childObjects[childIndex]) == 0) {
                    allChildrenReady = z;
                }
            }
            childIndex++;
c1:
            if (childIndex < 7) goto b1;
            grid->lifecycleFlags.childrenReady = allChildrenReady;
            if (grid->lifecycleFlags.childrenReady != 0) {
                if (grid->gridFlowFlags.b4 != 0 && grid->childObjects[5] != 0) {
                    MenuWidget_SetIconGridInputSuppressed(grid->childObjects[5], 1);
                }
                if (grid->childObjects[3] != 0) {
                    MenuWidget_SetOscillatingCellOverlayVisibility(grid->childObjects[3], 1);
                }
                if (grid->childObjects[4] != 0) {
                    MenuWidget_SetCellOverlayVisibility(grid->childObjects[4], 1);
                }
                grid->gridFlowFlags.b4 = 0;
            }
        } else {
            MenuWidget_StepGridScroll(grid);
        }
        if (grid->lifecycleFlags.closeRequested) {
            UiTextPanel_HideById(0x71);
            childIndex = 0;
            goto c2;
b2:
            if (grid->childObjects[childIndex] != 0) {
                MenuWidget_RequestGridObjectTreeClose(grid->childObjects[childIndex]);
            }
            childIndex++;
c2:
            if (childIndex < 7) goto b2;
            grid->lifecycleFlags.closeRequested = 0;
            grid->gridFlowFlags.closingChildren = 1;
        } else if (grid->gridFlowFlags.closingChildren) {
            childIndex = 0;
            goto c3;
b3:
            if (grid->childObjects[childIndex] != 0) {
                grid->childObjects[childIndex] = MenuWidget_DestroyGridChildWhenClosed(grid->childObjects[childIndex]);
                if (grid->childObjects[childIndex] != 0) {
                    return 0;
                }
            }
            childIndex++;
c3:
            if (childIndex < 7) goto b3;
            grid->gridFlowFlags.closingChildren = 0;
            UiObj_HideTree(grid);
        }
        break;
    case 12:
        if (MenuWidget_CanProcessGridInput(grid) != 0) {
            if (grid->gridFlowFlags.detailsHidden == 0 && grid->entryMessageRequest == 0) {
                r4 = Pad_GetPressed();
                if (Touch_GetFlags() & 2) {
                    if (UiTextPanel_GetTouchStateById(0x70) == 3) {
                        r4 = 0x800;
                    }
                }
                if (r4 & 0x800) {
                    MenuWidget_CreateGridEntryMessageRequest(grid);
                    break;
                }
            }
            if (grid->entryMessageRequest == 0) {
                MenuWidget_HandleGridListInput(grid);
            }
        }
        break;
    case 13:
        switch (message->f4) {
        case 0x8000:
            MenuWidget_SelectGridCell(grid, message->f8, 0);
            break;
        case 0x8001: {
            u32 entryId = *(u16 *)&grid->cells[message->f8];
            if (entryId == 0xffff) {
                return 1;
            }
            if (MenuWidget_HasNonzeroEntryResultCode(entryId)) {
                grid->resultCode = 1;
                break;
            }
            return 1;
        }
        case 0x8002:
            grid->resultCode = 2;
            break;
        }
        break;
    case 4:
        if (grid != 0) {
            grid->objectFlags.b7 = 1;
        }
        break;
    case 6:
        grid->lifecycleFlags.closed = 1;
        if (grid->lifecycleFlags.destroyWhenClosed) {
            UiObj_Destroy(grid);
            grid->lifecycleFlags.destroyWhenClosed = 0;
        }
        break;
    case 2:
        childIndex = 0;
        z = 0;
        goto c4;
b4:
        if (grid->childObjects[childIndex] != 0) {
            UiObj_Destroy((void *)grid->childObjects[childIndex]);
            grid->childObjects[childIndex] = z;
        }
        childIndex++;
c4:
        if (childIndex < 7) goto b4;
        if (grid->resourceLoadGroup != 0) {
            ResourceLoad_RequestDestroy(grid->resourceLoadGroup);
            grid->resourceLoadGroup = 0;
        }
        break;
    default:
        return Stub_ReturnZero(grid, 0);
    }
    return 0;
}
