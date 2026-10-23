#include "types.h"
typedef struct {
    u32 f0;
    s32 f4;
    u8 pad[0x24];
} E;
extern s32 func_02019d3c(s32, s32);
#pragma opt_strength_reduction off
u8 func_02070630(E *e, s32 n)
{
    s32 sum = 0;
    s32 cnt;
    s32 i;
    s32 v;
    if (n == 0) return 0;
    cnt = 0;
    i = 0;
    goto cond;
body:
    v = e[i].f4;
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
