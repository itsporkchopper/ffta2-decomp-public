#include "types.h"
extern u8 *SaveData_GetFlagArray(void);
extern void BitArray_Set(u8 *, u32, u32);
void SaveData_SetFlag(u32 flagIndex, u32 flagValue)
{
    if (flagIndex > 0x7ff) flagIndex = 0x7ff;
    BitArray_Set(SaveData_GetFlagArray(), flagIndex, flagValue);
}
