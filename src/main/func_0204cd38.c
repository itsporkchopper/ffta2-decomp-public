#include "types.h"
#pragma opt_strength_reduction off

typedef struct E { u16 low : 10; u16 mid : 5; u16 flag : 1; } E;

void func_0204cd38(u8 *n, s32 v)
{
    u8 *b;
    s32 i = 0;
    s32 k;
    v = (u16)v;
    b = n + 0x26;
    goto lc;
body:
    ((E *)(b + k))->mid = v;
    i++;
lc:
    k = i * 4;
    if (((E *)(b + k))->flag == 1) goto body;
}
