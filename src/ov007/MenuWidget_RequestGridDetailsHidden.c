#include "menu_widget_grid.h"

extern u32 gMenuWidgetEntryGridDetailResourceNameStorage[];
extern void UiTextPanel_HideById(u32 panelId);
extern u32 ResourceLoad_GetFilePayloadByKey(u32 loadGroup, void *resourceKey);
extern void UiTextPanel_SetGroupOffset(u32 groupIndex, u32 offsetX, s32 offsetY);
extern void UiTextPanel_Show(u32 groupSelector, u32 panelId, u32 messageId, u32 verticalSlotIndex);
extern void MenuWidget_RequestGridObjectTreeClose(MenuWidgetObject *object);
extern void MenuWidget_SetIconGridInputSuppressed(MenuWidgetMaskedIconList *iconGrid, u32 suppressed);
extern MenuWidgetObject *MenuWidget_CreateScrollIndicator(u32 layoutResource);
extern MenuWidgetObject *MenuWidget_CreateItemIconTextList(u32 entryId, u32 layoutResource);
extern MenuWidgetObject *MenuWidget_CreateTextPanelHost(u32 requestOperand, u32 visibilityValue, u32 layoutResource);
extern MenuWidgetObject *MenuWidget_CreateOscillatingCellOverlay(u32 layoutResource);
extern MenuWidgetObject *MenuWidget_CreateCellOverlay(u32 layoutResource);
extern void MenuWidget_StartGridCellOverlayMove(MenuWidgetEntryGrid *grid, s32 cellIndex, u32 duration);
extern void MenuWidget_SetOscillatingCellOverlayOrigin(MenuWidgetObject *cellOverlay, s32 originX, s32 originY);
extern void MenuWidget_SetCellOverlayOrigin(MenuWidgetObject *cellOverlay, s32 originX, s32 originY);

void MenuWidget_RequestGridDetailsHidden(MenuWidgetEntryGrid *grid, s32 hideDetails)
{
    u32 layoutResource;
    s32 x, y;

    if (grid == 0) return;
    if (grid->widget.kind != MENU_WIDGET_KIND_ENTRY_GRID) return;
    if (hideDetails != 0) {
        if (grid->flowFlags.closingDetails) return;
        if (grid->flowFlags.detailsHidden) return;
        UiTextPanel_HideById(0x71);
        if (grid->scrollIndicator != 0) MenuWidget_RequestGridObjectTreeClose(grid->scrollIndicator);
        if (grid->itemIconTextList != 0) MenuWidget_RequestGridObjectTreeClose(grid->itemIconTextList);
        if (grid->textPanelHost != 0) MenuWidget_RequestGridObjectTreeClose(grid->textPanelHost);
        if (grid->oscillatingCellOverlay != 0) MenuWidget_RequestGridObjectTreeClose(grid->oscillatingCellOverlay);
        if (grid->cellOverlay != 0) MenuWidget_RequestGridObjectTreeClose(grid->cellOverlay);
        MenuWidget_SetIconGridInputSuppressed(grid->maskedIconList, 1);
        grid->resultCode = 0;
        grid->flowFlags.closingDetails = 1;
    } else {
        if (!grid->flowFlags.detailsHidden) return;
        if (grid->flowFlags.openingDetails) return;
        layoutResource = ResourceLoad_GetFilePayloadByKey(grid->resourceLoadGroup, gMenuWidgetEntryGridDetailResourceNameStorage);
        UiTextPanel_SetGroupOffset(0, 0, -0x36);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, 0x71, 0x23de, 1);
        grid->scrollIndicator = MenuWidget_CreateScrollIndicator(layoutResource);
        grid->itemIconTextList = MenuWidget_CreateItemIconTextList(grid->selectedEntryId, layoutResource);
        grid->textPanelHost = MenuWidget_CreateTextPanelHost(0x233b, grid->selectedEntryId != 0xffff, layoutResource);
        grid->oscillatingCellOverlay = MenuWidget_CreateOscillatingCellOverlay(layoutResource);
        grid->cellOverlay = MenuWidget_CreateCellOverlay(layoutResource);
        MenuWidget_StartGridCellOverlayMove(grid, grid->selectedCellIndex, 0);
        x = (s16)-grid->scrollX;
        y = (s16)-grid->scrollY;
        MenuWidget_SetOscillatingCellOverlayOrigin(grid->oscillatingCellOverlay, x, y);
        MenuWidget_SetCellOverlayOrigin(grid->cellOverlay, x, y);
        grid->flowFlags.detailsHidden = 0;
        grid->flowFlags.openingDetails = 1;
    }
}
