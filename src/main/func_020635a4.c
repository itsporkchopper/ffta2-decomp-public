#include "types.h"
extern s32 func_0205e9f4(u32 o, s32 k);
extern s32 Unit_TestFlag(u32 o, s32 k);
s32 func_020635a4(u32 o)
{
    if (func_0205e9f4(o, 0x14c) != 0) return 1;
    return Unit_TestFlag(o, 8);
}
