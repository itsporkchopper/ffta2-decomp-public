#include "types.h"
extern s32 func_0203c094(void *, u32, void *, s32);
extern u8 data_021199c4[];
s32 func_0203c0d8(void *a, u32 b)
{
    s32 r = func_0203c094(a, b, data_021199c4, 0x1c);
    if (r < 0) r = 2;
    return r;
}
