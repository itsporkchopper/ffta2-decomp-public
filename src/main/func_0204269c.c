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

void func_0204269c(s32 *o, s32 *a, s32 *b)
{
    s32 u, t;
    u = b[0];
    t = a[0];
    if (t > u) t = u;
    o[0] = t;
    u = b[2];
    t = a[2];
    if (t > u) t = u;
    o[2] = t;
    u = b[1];
    t = a[1];
    if (t < u) t = u;
    o[1] = t;
    u = b[3];
    t = a[3];
    if (t < u) t = u;
    o[3] = t;
}
