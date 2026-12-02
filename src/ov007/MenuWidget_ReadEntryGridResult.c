#include "menu_widget_grid.h"
typedef struct MenuWidgetGridSelectionResult { u8 resultCode; u8 contentCode; u16 entryId; } MenuWidgetGridSelectionResult;

u32 MenuWidget_ReadEntryGridResult(MenuWidgetEntryGrid *grid, MenuWidgetGridSelectionResult *out)
{
    u8 resultCode;
    if (out != 0) out->resultCode = 0;
    if (grid->flowFlags.detailsHidden) {
        if (out != 0) out->resultCode = 4;
        return 1;
    }
    if (grid->flowFlags.closingDetails) {
        if (out != 0) out->resultCode = 3;
        return 0;
    }
    if (grid->flowFlags.openingDetails) {
        if (out != 0) out->resultCode = 5;
        return 0;
    }
    resultCode = grid->resultCode;
    if (resultCode == 0) return 0;
    switch (resultCode) {
    case 0:
        return 0;
    default:
        break;
    }
    if (out != 0) {
        MenuWidgetEntryGridCell *selectedCell;
        out->resultCode = resultCode;
        selectedCell = &grid->cells[grid->selectedCellIndex];
        out->entryId = selectedCell->entryId;
        out->contentCode = selectedCell->displayCode;
    }
    return 1;
}
