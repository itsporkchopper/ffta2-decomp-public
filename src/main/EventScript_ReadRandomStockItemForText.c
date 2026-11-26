#include "types.h"

extern s32 func_020f00d4(void);
extern void Text_SetPrimaryArgument(void);

s32 EventScript_ReadRandomStockItemForText(void)
{
    s32 r = func_020f00d4();
    Text_SetPrimaryArgument();
    return r;
}
