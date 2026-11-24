#include "types.h"
typedef struct { u8 pad[0x81]; u8 f81; } P;
typedef struct { u32 pad[5]; void *f14; } G;
extern G data_02131644;
extern P *UiTextPanel_FindById(u32);
extern void func_020dea48(P *, u32);
extern s32 func_020de914(P *, u32, u32, u32);
extern s32 func_020df128(u32, u32);
extern P *func_020df214(u32, u32);
#pragma opt_lifetimes off
s32 func_020e0a00(u32 a, u32 b, u32 c)
{
    P *p;
    u8 i;
    if (data_02131644.f14 == 0) return 0;
    p = UiTextPanel_FindById(b);
    if (p != 0) {
        i = p->f81;
        func_020dea48(p, 1);
        return func_020de914(p, b, i, c);
    }
    i = 0;
    goto cond;
body:
    if (func_020df128(a, i) == 0) goto out;
    i++;
cond:
    if (i < 3) goto body;
out:
    if (i >= 3) return 0;
    p = func_020df214(a, c);
    if (p == 0) return 0;
    return func_020de914(p, b, i, c);
}
