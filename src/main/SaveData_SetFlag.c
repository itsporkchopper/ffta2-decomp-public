#include "types.h"
extern u8 *SaveData_GetFlagArray(void);
extern void BitArray_Set(u8 *, u32, u32);
void SaveData_SetFlag(u32 a, u32 b)
{
    if (a > 0x7ff) a = 0x7ff;
    BitArray_Set(SaveData_GetFlagArray(), a, b);
}
