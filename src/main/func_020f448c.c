#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 b0, b1; u16 h2; u16 l[8]; s32 f0 : 1; s32 f1 : 1; u8 b18; } W;
extern void *func_020f21b8(u32 id);
extern s32 func_020f2478(u32 id, W *w);
extern void func_020f4044(u32 id, s32 v);
extern void func_020f4178(u32 id);
extern void func_020f2ec0(u32 id, u32 a, u32 b);
void func_020f448c(u32 id, s32 v)
{
    W w;
    u16 *p;
    s32 n, k;
    func_020f21b8(id);
    n = func_020f2478(id, &w);
    if (id != w.h2) return;
    func_020f4044(id, v);
    k = 0;
    goto c0;
b0:
    p = w.l;
    func_020f4178(p[k]);
    if (id != p[k]) func_020f2ec0(p[k], 0, 0);
    k++;
c0:
    if (k < n) goto b0;
}
