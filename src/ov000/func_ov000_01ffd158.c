#include "types.h"
typedef struct { s32 x, y, z; } V3;
extern V3 data_ov000_01fffd6c;
extern V3 data_ov000_01fffd78;
extern s16 data_02114774[8192];
extern void func_020052a0(V3 *, V3 *, V3 *, s32, void *);
#pragma opt_propagation off
#pragma opt_lifetimes off
void func_ov000_01ffd158(s32 x0, s32 y0, u32 ang, void *buf)
{
    s32 zero;
    V3 *pz;
    V3 *pa;
    s32 y;
    s32 x;
    s32 i;
    s32 cs, sn;
    V3 a;
    V3 z;
    V3 b;
    x = x0;
    y = y0;
    i = ((s32)(u16)ang >> 4) * 2;
    pa = &a;
    a = data_ov000_01fffd6c;
    a.x = (s32)((u32)a.x - ((u32)x << 5));
    a.y = (s32)((u32)a.y - ((u32)y << 5));
    zero = 0;
    pz = &z;
    ((volatile V3 *)pz)->x = zero;
    ((volatile V3 *)pz)->y = zero;
    ((volatile V3 *)pz)->z = zero;
    z.x = (s32)((u32)zero - ((u32)x << 5));
    z.y = (s32)((u32)zero - ((u32)y << 5));
    sn = data_02114774[i];
    cs = data_02114774[i + 1];
    b = data_ov000_01fffd78;
    b.y = -cs;
    b.x = sn;
    func_020052a0(pa, &b, pz, 1, buf);
}
