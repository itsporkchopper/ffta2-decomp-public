#include "types.h"
extern s32 SaveData_GetByteVariable(s32 variableIndex);
extern s32 Unit_GetStockRecordItemAtIndex(s32 stockRecordId, s32 itemSlot);
extern void Text_SetPrimaryArgument(u32 primaryArgument);
s32 EventScript_ReadSavedByteSelectedStockItemForText(void)
{
    s32 stockItemIndex = 0x14 - SaveData_GetByteVariable(3);
    s32 itemId = Unit_GetStockRecordItemAtIndex(stockItemIndex / 4 + 0x74, stockItemIndex & 3);
    Text_SetPrimaryArgument(itemId);
    return itemId;
}
