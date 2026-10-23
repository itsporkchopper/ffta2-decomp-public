#include "types.h"
extern struct { u16 h0; u16 p2; u32 f4; u32 f8; } data_02131bb8;
extern u32 func_020241e0(s32, u32, s32);
void func_020f8dc8(void)
{
    data_02131bb8.f8 = func_020241e0(3, data_02131bb8.h0, 1);
}
