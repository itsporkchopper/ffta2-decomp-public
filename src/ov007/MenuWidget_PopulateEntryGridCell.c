#include "types.h"

typedef struct MenuWidgetEntryDefinitionGridPrefix { u8 kind; u8 p1; u8 p2; u8 gridCellPopulationEnabled : 1; } MenuWidgetEntryDefinitionGridPrefix;
typedef struct MenuWidgetEntryGridPlacementPrefix { u8 col; u8 row; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; } MenuWidgetEntryGridPlacementPrefix;
typedef struct MenuWidgetEntryGridCell { u16 entryId; u8 neighborMask; u8 displayCode : 4; u8 b4 : 1; u8 b5 : 1; u8 hasAlternateGridMessage : 1; } MenuWidgetEntryGridCell;

extern MenuWidgetEntryDefinitionGridPrefix *SystemData_GetMenuEntryDefinition(u32 entryId);
extern MenuWidgetEntryGridPlacementPrefix *SystemData_GetEntryGridCellRecord(u32 entryId);
extern u32 MenuWidget_HasNonzeroEntryResultCode(u32 entryId);
extern u32 MenuWidget_IsEntryFlagSet(u32 entryId);
extern u32 MenuWidget_HasAlternateEntryGridMessage(u32 entryId);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 entryId);
extern u8 gMenuWidgetEntryDisplayVariantGridNibbleCodeBase[];

void MenuWidget_PopulateEntryGridCell(u8 *entryGridState, u32 entryId)
{
    MenuWidgetEntryDefinitionGridPrefix *entryDefinition;
    MenuWidgetEntryGridPlacementPrefix *entryGridPlacement;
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
    if (entryDefinition->gridCellPopulationEnabled == 0) {
        return;
    }
    entryGridPlacement = SystemData_GetEntryGridCellRecord(entryId);
    if (entryGridPlacement->col == 0xff || entryGridPlacement->row == 0xff) {
        return;
    }
    cellIndex = entryGridPlacement->col;
    cellIndex += entryGridPlacement->row * 20;
    gridCellBytes = entryGridState + 0x88;
    *(u16 *)(gridCellBytes + cellIndex * 4) = entryId;
    gridCell = (MenuWidgetEntryGridCell *)(gridCellBytes + cellIndex * 4);
    switch (entryDefinition->kind) {
    case 1:
    case 2:
        gridCell->b4 = (u8)MenuWidget_HasNonzeroEntryResultCode(gridCell->entryId);
        if (gridCell->b4) {
            gridCell->b5 = (u8)MenuWidget_IsEntryFlagSet(gridCell->entryId);
        }
        break;
    case 3:
        gridCell->b5 = (u8)MenuWidget_IsEntryFlagSet(gridCell->entryId);
        if (gridCell->b5) {
            gridCell->b4 = 1;
        }
        break;
    }
    displayVariant = MenuWidget_GetEntryDisplayVariant(gridCell->entryId);
    if (displayVariant == 0) {
        return;
    }
    gridCell->displayCode = gMenuWidgetEntryDisplayVariantGridNibbleCodeBase[displayVariant];
    gridCell->hasAlternateGridMessage = (u8)MenuWidget_HasAlternateEntryGridMessage(gridCell->entryId);
    neighborBitValues[0] = entryGridPlacement->b0;
    neighborBitValues[1] = entryGridPlacement->b1;
    neighborBitValues[2] = entryGridPlacement->b2;
    neighborBitValues[3] = entryGridPlacement->b3;
    neighborBitValues[4] = entryGridPlacement->b4;
    neighborBitValues[5] = entryGridPlacement->b5;
    neighborBitValues[6] = entryGridPlacement->b6;
    neighborBitValues[7] = entryGridPlacement->b7;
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
