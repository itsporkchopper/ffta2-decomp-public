#include "types.h"

extern s32 Unit_GetReverseIndexedStockItem(s32 a);
extern void Text_SetPrimaryArgument(u32 primaryArgument);

s32 EventScript_ReadReverseIndexedStockItemForText(s32 a)
{
    s32 itemId = Unit_GetReverseIndexedStockItem(a);
    Text_SetPrimaryArgument(itemId);
    return itemId;
}
