#include "types.h"
extern s32 SaveData_GetByteVariable(s32 a);
extern s32 Unit_GetStockRecordItemAtIndex(s32 a, s32 b);
extern void Text_SetPrimaryArgument(void);
s32 EventScript_ReadSavedByteSelectedStockItemForText(void)
{
    s32 v = 0x14 - SaveData_GetByteVariable(3);
    s32 r = Unit_GetStockRecordItemAtIndex(v / 4 + 0x74, v & 3);
    Text_SetPrimaryArgument();
    return r;
}
