#include "types.h"

extern s32 func_02094160(u32);
extern s32 Unit_GetProperty(s32, s32);

s32 func_02113768(u32 a)
{
    return Unit_GetProperty(func_02094160(a & 0xff), 0x1d);
}
