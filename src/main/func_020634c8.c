#include "types.h"
extern u32 Unit_GetProperty(u32 o, s32 k);
BOOL func_020634c8(u32 o)
{
    return Unit_GetProperty(o, 0x29) == 0x359;
}
