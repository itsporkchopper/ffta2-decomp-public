#include "types.h"
extern u8 *SaveData_GetFlagArray(void);
extern s32 BitArray_Test(u8 *, u32);
s32 SaveData_GetFlag(u32 flagIndex)
{
    if (flagIndex > 0x7ff) flagIndex = 0x7ff;
    return BitArray_Test(SaveData_GetFlagArray(), flagIndex);
}
