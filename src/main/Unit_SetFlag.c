#include "types.h"
extern u32 Unit_GetProperty(u32 unit, s32 k);
extern s32 BitArray_Set(u32 bitArray, s32 i, s32 c);
s32 Unit_SetFlag(u32 o, s32 flagIndex, s32 c)
{
    return BitArray_Set(Unit_GetProperty(o, 0x27), flagIndex, c);
}
