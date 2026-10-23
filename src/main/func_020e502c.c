#include "types.h"
#pragma opt_strength_reduction off

typedef struct P { u8 type; u8 b; u16 pad; u32 v; } P;
typedef struct Q { u8 a; u8 b; u16 pad; u32 v; } Q;

extern s32 func_020e19a0(u32 a, u32 *buf, u32 n);
extern u32 func_020e4b98(P *p, u32 n, u32 b, u32 c);

u32 func_020e502c(u32 a, u32 b)
{
    P ents[20];
    u32 ids[20];
    s32 n;
    s32 i;
    if (a == 0) return 0;
    n = func_020e19a0(a, ids, 0x14);
    if (n == 0) return 0;
    i = 0;
    goto cond;
body:
    *(u8 *)((u8 *)ents + i * 8) = 2;
    *(u8 *)((u8 *)ents + 1 + i * 8) = 0xff;
    *(u32 *)((u8 *)ents + 4 + i * 8) = ids[i];
    i++;
cond:
    if (i < n) goto body;
    return func_020e4b98(ents, n, b, a);
}
