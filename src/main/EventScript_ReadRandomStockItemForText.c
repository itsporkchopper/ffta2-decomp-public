#include "types.h"

extern s32 Unit_GetRandomItemFromStockRecord(u32 a);
extern void Text_SetPrimaryArgument(u32 primaryArgument);

s32 EventScript_ReadRandomStockItemForText(u32 a)
{
    s32 itemId = Unit_GetRandomItemFromStockRecord(a);
    Text_SetPrimaryArgument(itemId);
    return itemId;
}
