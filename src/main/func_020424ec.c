#include "types.h"

typedef struct {
    u8 pad0[0x94];
    u8 h94[4];
    u32 a98;
    u32 a9c;
    u32 aa0;
    u32 aa4;
    s32 aa8;
    s32 aac;
    s32 ab0;
    s32 ab4;
    s32 ab8;
    s32 abc;
    s32 n : 4;
    u32 f4 : 1;
    u32 f5 : 1;
    u32 f6 : 1;
} S;

extern S data_0212903c[];

extern S *func_020421f4(u32, u32);

#pragma opt_strength_reduction off
S *func_020424ec(u32 a)
{
    s32 i = 0;
    goto cond;
body:
    if (data_0212903c[i + 2].f4 == 0) {
        goto out;
    }
    i++;
cond:
    if (i < 4) goto body;
out:
    return func_020421f4(a, i + 2);
}
