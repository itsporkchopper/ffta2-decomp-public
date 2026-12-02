#include "entry_data.h"
#include "menu_widget_grid.h"

extern u32 MenuWidget_HasNonzeroEntryResultCode(u32 entryId);
extern u32 MenuWidget_IsEntryFlagSet(u32 entryId);
extern u32 MenuWidget_HasAlternateEntryGridMessage(u32 entryId);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 entryId);
extern u8 gMenuWidgetEntryDisplayVariantGridNibbleCodeBase[];

void MenuWidget_PopulateEntryGridCell(MenuWidgetEntryGrid *grid, u32 entryId)
{
    MenuEntryDefinition *entryDefinition;
    EntryGridCellRecord *entryGridPlacement;
    MenuWidgetEntryGridCell *gridCell;
    u32 displayVariant;
    s32 neighborBitIndex;
    s32 col, row, cellIndex;
    u8 *gridCellBytes;
    s32 neighborBitValues[8];

    if (entryId == 0xffff) {
        return;
    }
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition->gridFlags.shownOnGrid == 0) {
        return;
    }
    entryGridPlacement = SystemData_GetEntryGridCellRecord(entryId);
    if (entryGridPlacement->column == 0xff || entryGridPlacement->row == 0xff) {
        return;
    }
    cellIndex = entryGridPlacement->column;
    cellIndex += entryGridPlacement->row * 20;
    gridCellBytes = (u8 *)grid->cells;
    *(u16 *)(gridCellBytes + cellIndex * 4) = entryId;
    gridCell = (MenuWidgetEntryGridCell *)(gridCellBytes + cellIndex * 4);
    switch (entryDefinition->entryKind) {
    case 1:
    case 2:
        gridCell->keptOnGrid = (u8)MenuWidget_HasNonzeroEntryResultCode(gridCell->entryId);
        if (gridCell->keptOnGrid) {
            gridCell->entryFlagSet = (u8)MenuWidget_IsEntryFlagSet(gridCell->entryId);
        }
        break;
    case 3:
        gridCell->entryFlagSet = (u8)MenuWidget_IsEntryFlagSet(gridCell->entryId);
        if (gridCell->entryFlagSet) {
            gridCell->keptOnGrid = 1;
        }
        break;
    }
    displayVariant = MenuWidget_GetEntryDisplayVariant(gridCell->entryId);
    if (displayVariant == 0) {
        return;
    }
    gridCell->displayCode = gMenuWidgetEntryDisplayVariantGridNibbleCodeBase[displayVariant];
    gridCell->hasAlternateGridMessage = (u8)MenuWidget_HasAlternateEntryGridMessage(gridCell->entryId);
    neighborBitValues[0] = entryGridPlacement->neighbors.n0;
    neighborBitValues[1] = entryGridPlacement->neighbors.n1;
    neighborBitValues[2] = entryGridPlacement->neighbors.n2;
    neighborBitValues[3] = entryGridPlacement->neighbors.n3;
    neighborBitValues[4] = entryGridPlacement->neighbors.n4;
    neighborBitValues[5] = entryGridPlacement->neighbors.n5;
    neighborBitValues[6] = entryGridPlacement->neighbors.n6;
    neighborBitValues[7] = entryGridPlacement->neighbors.n7;
    neighborBitIndex = 0;
    goto cond;
body:
    if (neighborBitValues[neighborBitIndex] != 0) {
        gridCell->neighborMask |= 1 << neighborBitIndex;
    }
    neighborBitIndex++;
cond:
    if (neighborBitIndex < 8) goto body;
}
