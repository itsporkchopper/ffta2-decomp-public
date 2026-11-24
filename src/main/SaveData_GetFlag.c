#include "types.h"
extern u8 *SaveData_GetFlagArray(void);
extern void BitArray_Test(u8 *, u32);
void SaveData_GetFlag(u32 a)
{
    if (a > 0x7ff) a = 0x7ff;
    BitArray_Test(SaveData_GetFlagArray(), a);
}
