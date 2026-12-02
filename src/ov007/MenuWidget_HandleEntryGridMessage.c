#include "resource_load_descriptor.h"
#include "pad.h"
#include "menu_widget_grid.h"

typedef struct MenuWidgetEntryGridInitializationFlags { s32 startWithDetailsHidden : 1; s32 skipChildShowTransition : 1; s32 skipChildHideTransition : 1; } MenuWidgetEntryGridInitializationFlags;
typedef struct MenuWidgetEntryGridChildTransitionFlags { s32 skipShowTransition : 1; s32 skipHideTransition : 1; } MenuWidgetEntryGridChildTransitionFlags;

typedef struct MenuWidgetEntryGridEvent { u32 kind; u32 f4; u32 f8; } MenuWidgetEntryGridEvent;

extern const ResourceLoadDescriptor gMenuWidgetEntryGridLoadDescriptors[2];
extern u8 gMenuWidgetEntryGridInitialResourceNameStorage[];

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
extern void UiObj_SetRect(MenuWidgetEntryGrid *window, s32 x, s32 y, u32 width, u32 height);
extern void MenuWidget_BuildEntryGrid(MenuWidgetEntryGrid *grid);
extern void UiObj_ShowTree(MenuWidgetEntryGrid *window);
extern void UiObj_HideTree(MenuWidgetEntryGrid *window);
extern void UiObj_Destroy(void *object);
extern u32 Stub_ReturnZero(MenuWidgetEntryGrid *p, u32 v);
extern u32 ResourceLoad_GetFilePayloadByKey(u32 loadGroup, void *resourceKey);
extern MenuWidgetObject *MenuWidget_CreateListHost(u32 layoutResource, MenuWidgetEntryGridChildTransitionFlags *transitionFlags);
extern MenuWidgetMaskedIconList *MenuWidget_CreateMaskedIconList(MenuWidgetEntryGridCell *cellRecords, s32 selectedCellIndex, u32 layoutResource, MenuWidgetEntryGrid *eventReceiver, MenuWidgetEntryGridChildTransitionFlags *transitionFlags);
extern void UiTextPanel_SetGroupOffset(s32 groupIndex, s32 offsetX, s32 offsetY);
extern void UiTextPanel_Show(u32 horizontalGroupIndex, u32 panelId, u32 messageId, u32 verticalSlotIndex);
extern MenuWidgetObject *MenuWidget_CreateItemIconTextList(u32 entryId, u32 layoutResource);
extern MenuWidgetObject *MenuWidget_CreateTextPanelHost(u32 requestOperand, u32 visibilityValue, u32 layoutResource);
extern MenuWidgetObject *MenuWidget_CreateScrollIndicator(u32 layoutResource);
extern MenuWidgetObject *MenuWidget_CreateOscillatingCellOverlay(u32 layoutResource);
extern MenuWidgetObject *MenuWidget_CreateCellOverlay(u32 layoutResource);
extern void MenuWidget_SetOscillatingCellOverlayVisibility(MenuWidgetObject *cellOverlay, u32 visible);
extern void MenuWidget_SetCellOverlayVisibility(MenuWidgetObject *cellOverlay, u32 visible);
extern void MenuWidget_StartGridCellOverlayMove(MenuWidgetEntryGrid *grid, s32 cellIndex, u32 duration);
extern void MenuWidget_GetMaskedIconGridBounds(MenuWidgetMaskedIconList *iconGrid, s16 *boundsOut);
extern void MenuWidget_ScrollGridSelectionIntoView(MenuWidgetEntryGrid *gridWindow, u32 animateScroll, u32 b);
extern void MenuWidget_ApplyGridScrollOffset(MenuWidgetEntryGrid *grid, s32 offsetX, s32 offsetY);
extern void MenuWidget_DestroyCompletedGridEntryMessageRequest(MenuWidgetEntryGrid *grid);
extern MenuWidgetObject *MenuWidget_DestroyGridChildWhenClosed(MenuWidgetObject *childObject);
extern void MenuWidget_SetEntryGridMaskedIconsVisible(MenuWidgetEntryGrid *grid, u32 visible);
extern void MenuWidget_StepGridScroll(MenuWidgetEntryGrid *grid);
extern BOOL MenuWidget_IsGridObjectReady(MenuWidgetObject *object);
extern void MenuWidget_SetIconGridInputSuppressed(MenuWidgetMaskedIconList *iconGrid, u32 suppressed);
extern void UiTextPanel_HideById(u32 panelId);
extern void MenuWidget_RequestGridObjectTreeClose(MenuWidgetObject *object);
extern BOOL MenuWidget_CanProcessGridInput(MenuWidgetEntryGrid *grid);

extern u32 Touch_GetFlags(void);
extern u32 UiTextPanel_GetTouchStateById(u32 panelId);
extern void MenuWidget_CreateGridEntryMessageRequest(MenuWidgetEntryGrid *grid);
extern void MenuWidget_HandleGridListInput(MenuWidgetEntryGrid *grid);
extern BOOL MenuWidget_SelectGridCell(MenuWidgetEntryGrid *grid, u32 cellIndex, u32 b);
extern BOOL MenuWidget_HasNonzeroEntryResultCode(u32 entryId);
extern void ResourceLoad_RequestDestroy(u32 loadGroup);

#pragma opt_lifetimes off
u32 MenuWidget_HandleEntryGridMessage(MenuWidgetEntryGrid *grid, MenuWidgetEntryGridEvent *message)
{
    u32 z;
    s32 childIndex;
    u32 allChildrenReady;
    u32 r4;
    switch (message->kind) {
    case 1: {
        MenuWidgetEntryGridInitializationFlags *initializationFlags;
        if (message->f8 != 0) {
            MI_CpuCopy8((void *)message->f8, &grid->selectionAndScroll, sizeof(MenuWidgetGridSelectionAndScroll));
        } else {
            MI_CpuFill8(&grid->selectionAndScroll, 0, sizeof(MenuWidgetGridSelectionAndScroll));
        }
        grid->widget.kind = MENU_WIDGET_KIND_ENTRY_GRID;
        grid->widget.lifecycleWord = 0;
        grid->flowWord = 0;
        initializationFlags = (MenuWidgetEntryGridInitializationFlags *)message->f4;
        if (initializationFlags != 0) {
            grid->flowFlags.detailsHidden = initializationFlags->startWithDetailsHidden;
            if (grid->flowFlags.detailsHidden) {
                grid->flowFlags.startupDetailsHidden = 1;
            }
            grid->flowFlags.skipChildShowTransition = initializationFlags->skipChildShowTransition;
            grid->flowFlags.skipChildHideTransition = initializationFlags->skipChildHideTransition;
        }
        grid->resultCode = 0;
        grid->scrollDelayCounter = 0;
        MI_CpuFill8(&grid->scrollStepperX, 0, sizeof(LineStepper));
        MI_CpuFill8(&grid->scrollStepperY, 0, sizeof(LineStepper));
        grid->itemIconTextList = 0;
        grid->scrollIndicator = 0;
        grid->maskedIconList = 0;
        grid->listHost = 0;
        grid->oscillatingCellOverlay = 0;
        grid->cellOverlay = 0;
        grid->textPanelHost = 0;
        grid->entryMessageRequest = 0;
        grid->resourceLoadGroup = ResourceLoad_Start((u32)gMenuWidgetEntryGridLoadDescriptors, 2, (u32)grid);
        UiObj_SetRect(grid, 0, 0, 0x100, 0xc0);
        break;
    }
    case 7:
        MenuWidget_BuildEntryGrid(grid);
        grid->selectedEntryId = grid->cells[grid->selectedCellIndex].entryId;
        UiObj_ShowTree(grid);
        break;
    case 3: {
        s16 gridBounds[4];
        MenuWidgetEntryGridChildTransitionFlags childTransitionFlags;
        s16 initialOffsetX, initialOffsetY;
        grid->resultCode = 0;
        r4 = ResourceLoad_GetFilePayloadByKey(grid->resourceLoadGroup, gMenuWidgetEntryGridInitialResourceNameStorage);
        MI_CpuFill8(&childTransitionFlags, 0, 4);
        childTransitionFlags.skipShowTransition = grid->flowFlags.skipChildShowTransition;
        childTransitionFlags.skipHideTransition = grid->flowFlags.skipChildHideTransition;
        grid->listHost = MenuWidget_CreateListHost(r4, &childTransitionFlags);
        grid->maskedIconList = MenuWidget_CreateMaskedIconList(grid->cells, grid->selectedCellIndex, r4, grid, &childTransitionFlags);
        UiTextPanel_SetGroupOffset(0, 0, -0x36);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        if (grid->flowFlags.startupDetailsHidden == 0) {
            UiTextPanel_Show(0, 0x71, 0x23de, 1);
            grid->itemIconTextList = MenuWidget_CreateItemIconTextList(grid->selectedEntryId, r4);
            grid->textPanelHost = MenuWidget_CreateTextPanelHost(0x233b, grid->selectedEntryId != 0xffff, r4);
            grid->scrollIndicator = MenuWidget_CreateScrollIndicator(r4);
            grid->oscillatingCellOverlay = MenuWidget_CreateOscillatingCellOverlay(r4);
            MenuWidget_SetOscillatingCellOverlayVisibility(grid->oscillatingCellOverlay, 0);
            grid->cellOverlay = MenuWidget_CreateCellOverlay(r4);
            MenuWidget_SetCellOverlayVisibility(grid->cellOverlay, 0);
            MenuWidget_StartGridCellOverlayMove(grid, grid->selectedCellIndex, 0);
        }
        MenuWidget_GetMaskedIconGridBounds(grid->maskedIconList, gridBounds);
        grid->scrollMinX = gridBounds[0];
        grid->scrollMaxX = gridBounds[2] - 0x100;
        grid->scrollMinY = gridBounds[1];
        grid->scrollMaxY = gridBounds[3] - 0x8b;
        if (grid->scrollX == 0 && grid->scrollY == 0) {
            MenuWidget_ScrollGridSelectionIntoView(grid, 0, 0);
        } else {
            initialOffsetX = -grid->scrollX;
            initialOffsetY = -grid->scrollY;
            MenuWidget_ApplyGridScrollOffset(grid, initialOffsetX, initialOffsetY);
            grid->scrollStepperX.currentX = initialOffsetX;
            grid->scrollStepperY.currentX = initialOffsetY;
        }
        if (grid != 0) {
            grid->widget.object.dispatchSuppressed = 0;
        }
        break;
    }
    case 8:
        if (grid->entryMessageRequest != 0) {
            MenuWidget_DestroyCompletedGridEntryMessageRequest(grid);
        }
        if (grid->flowFlags.startupDetailsHidden == 0) {
            if (grid->flowFlags.closingDetails) {
                if (grid->scrollIndicator != 0) {
                    grid->scrollIndicator = MenuWidget_DestroyGridChildWhenClosed(grid->scrollIndicator);
                    if (grid->scrollIndicator != 0) {
                        break;
                    }
                }
                if (grid->itemIconTextList != 0) {
                    grid->itemIconTextList = MenuWidget_DestroyGridChildWhenClosed(grid->itemIconTextList);
                    if (grid->itemIconTextList != 0) {
                        break;
                    }
                }
                if (grid->textPanelHost != 0) {
                    grid->textPanelHost = MenuWidget_DestroyGridChildWhenClosed(grid->textPanelHost);
                    if (grid->textPanelHost != 0) {
                        break;
                    }
                }
                if (grid->oscillatingCellOverlay != 0) {
                    grid->oscillatingCellOverlay = MenuWidget_DestroyGridChildWhenClosed(grid->oscillatingCellOverlay);
                    if (grid->oscillatingCellOverlay != 0) {
                        break;
                    }
                }
                if (grid->cellOverlay != 0) {
                    grid->cellOverlay = MenuWidget_DestroyGridChildWhenClosed(grid->cellOverlay);
                    if (grid->cellOverlay != 0) {
                        break;
                    }
                }
                MenuWidget_SetEntryGridMaskedIconsVisible(grid, 0);
                grid->flowFlags.detailsHidden = 1;
                grid->flowFlags.closingDetails = 0;
                break;
            } else if (grid->flowFlags.detailsHidden) {
                MenuWidget_StepGridScroll(grid);
                break;
            } else if (grid->flowFlags.openingDetails) {
                r4 = 1;
                MenuWidget_SetEntryGridMaskedIconsVisible(grid, r4);
                if (grid->scrollIndicator != 0) {
                    if (MenuWidget_IsGridObjectReady(grid->scrollIndicator) == 0) {
                        r4 = 0;
                    }
                }
                if (grid->itemIconTextList != 0) {
                    if (MenuWidget_IsGridObjectReady(grid->itemIconTextList) == 0) {
                        r4 = 0;
                    }
                }
                if (grid->textPanelHost != 0) {
                    if (MenuWidget_IsGridObjectReady(grid->textPanelHost) == 0) {
                        r4 = 0;
                    }
                }
                if (grid->oscillatingCellOverlay != 0) {
                    if (MenuWidget_IsGridObjectReady(grid->oscillatingCellOverlay) == 0) {
                        r4 = 0;
                    }
                }
                if (grid->cellOverlay != 0) {
                    if (MenuWidget_IsGridObjectReady(grid->cellOverlay) == 0) {
                        r4 = 0;
                    }
                }
                if (r4 != 0) {
                    if (grid->maskedIconList != 0) {
                        MenuWidget_SetIconGridInputSuppressed(grid->maskedIconList, 0);
                    }
                    grid->flowFlags.openingDetails = 0;
                }
                break;
            }
        }
        if (grid->widget.lifecycleFlags.ready == 0) {
            childIndex = 0;
            allChildrenReady = 1;
            z = 0;
            goto c1;
b1:
            if (grid->children[childIndex] != 0) {
                if (MenuWidget_IsGridObjectReady(grid->children[childIndex]) == 0) {
                    allChildrenReady = z;
                }
            }
            childIndex++;
c1:
            if (childIndex < 7) goto b1;
            grid->widget.lifecycleFlags.ready = allChildrenReady;
            if (grid->widget.lifecycleFlags.ready != 0) {
                if (grid->flowFlags.startupDetailsHidden != 0 && grid->maskedIconList != 0) {
                    MenuWidget_SetIconGridInputSuppressed(grid->maskedIconList, 1);
                }
                if (grid->oscillatingCellOverlay != 0) {
                    MenuWidget_SetOscillatingCellOverlayVisibility(grid->oscillatingCellOverlay, 1);
                }
                if (grid->cellOverlay != 0) {
                    MenuWidget_SetCellOverlayVisibility(grid->cellOverlay, 1);
                }
                grid->flowFlags.startupDetailsHidden = 0;
            }
        } else {
            MenuWidget_StepGridScroll(grid);
        }
        if (grid->widget.lifecycleFlags.closeRequested) {
            UiTextPanel_HideById(0x71);
            childIndex = 0;
            goto c2;
b2:
            if (grid->children[childIndex] != 0) {
                MenuWidget_RequestGridObjectTreeClose(grid->children[childIndex]);
            }
            childIndex++;
c2:
            if (childIndex < 7) goto b2;
            grid->widget.lifecycleFlags.closeRequested = 0;
            grid->flowFlags.closingChildren = 1;
        } else if (grid->flowFlags.closingChildren) {
            childIndex = 0;
            goto c3;
b3:
            if (grid->children[childIndex] != 0) {
                grid->children[childIndex] = MenuWidget_DestroyGridChildWhenClosed(grid->children[childIndex]);
                if (grid->children[childIndex] != 0) {
                    return 0;
                }
            }
            childIndex++;
c3:
            if (childIndex < 7) goto b3;
            grid->flowFlags.closingChildren = 0;
            UiObj_HideTree(grid);
        }
        break;
    case 12:
        if (MenuWidget_CanProcessGridInput(grid) != 0) {
            if (grid->flowFlags.detailsHidden == 0 && grid->entryMessageRequest == 0) {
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
            u32 entryId = grid->cells[message->f8].entryId;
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
            grid->widget.object.dispatchSuppressed = 1;
        }
        break;
    case 6:
        grid->widget.lifecycleFlags.closed = 1;
        if (grid->widget.lifecycleFlags.destroyWhenClosed) {
            UiObj_Destroy(grid);
            grid->widget.lifecycleFlags.destroyWhenClosed = 0;
        }
        break;
    case 2:
        childIndex = 0;
        z = 0;
        goto c4;
b4:
        if (grid->children[childIndex] != 0) {
            UiObj_Destroy(grid->children[childIndex]);
            grid->children[childIndex] = (MenuWidgetObject *)z;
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
