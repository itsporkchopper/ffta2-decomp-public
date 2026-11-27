#include "types.h"

extern s32 Unit_GetReverseIndexedStockItem(void);
extern void Text_SetPrimaryArgument(void);

s32 EventScript_ReadReverseIndexedStockItemForText(void)
{
    s32 r = Unit_GetReverseIndexedStockItem();
    Text_SetPrimaryArgument();
    return r;
}
