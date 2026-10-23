#include "types.h"
extern s32 func_02019d3c(s32, s32);
#pragma opt_strength_reduction off
u8 func_02070630(u8 *e, s32 n)
{
    s32 v;
    u8 *b;
    s32 i;
    s32 sum = 0;
    s32 cnt;
    if (n == 0) return 0;
    b = e + 4;
    cnt = sum;
    i = sum;
    goto cond;
body:
    v = *(s32 *)(b + i * 0x2c);
    i++;
    if (v != 0) cnt++;
    sum += v;
cond:
    if (i < n) goto body;
    if (cnt != 0) {
        v = func_02019d3c(sum * 100, cnt);
        if (v < 100) sum = 1;
        else sum = v / 100;
    }
    return sum;
}
