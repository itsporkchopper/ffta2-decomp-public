#include "types.h"

extern struct { u8 p0; u8 f1; u8 p2[2]; s32 h; s32 w; } data_0211e0ec;

BOOL func_020e18d0(void)
{
    return data_0211e0ec.f1 != 0;
}
