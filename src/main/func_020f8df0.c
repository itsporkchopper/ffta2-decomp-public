#include "types.h"
extern struct { u16 h0; u16 p2; u32 f4; u32 f8; } data_02131bb8;
extern s32 func_02027de8(u32);
BOOL func_020f8df0(void)
{
    if (data_02131bb8.f8 == 0) return 0;
    return func_02027de8(data_02131bb8.f8) == 2;
}
