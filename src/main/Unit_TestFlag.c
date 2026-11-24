#include "types.h"
extern u32 Unit_GetProperty(u32 o, s32 k);
extern s32 BitArray_Test(u32 a, s32 k);
s32 Unit_TestFlag(u32 o, s32 k)
{
    return BitArray_Test(Unit_GetProperty(o, 0x27), k);
}
