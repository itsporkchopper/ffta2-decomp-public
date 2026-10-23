#include "types.h"
extern u8 *data_0212e4a4;
BOOL func_020837b8(u32 add)
{
    u8 *p = data_0212e4a4;
    u32 sum;
    s32 i;
    s32 idx;
    u8 *q;
    sum = 0;
    if (p == 0) return 1;
    q = p + 0x1000;
    i = sum = 0;
    idx = q[0xd];
    goto cond;
body:
    sum += *(u32 *)(p + idx * 16 + 0x810);
    idx = (u8)((idx + 1) % q[0xc]);
    i++;
cond:
    if (i < ((volatile u8 *)q)[0xf]) goto body;
    return sum + add <= 0xbc98;
}
