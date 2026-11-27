#include "types.h"

extern s32 Unit_GetRandomItemFromStockRecord(void);
extern void Text_SetPrimaryArgument(void);

s32 EventScript_ReadRandomStockItemForText(void)
{
    s32 r = Unit_GetRandomItemFromStockRecord();
    Text_SetPrimaryArgument();
    return r;
}
