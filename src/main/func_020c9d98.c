#include "types.h"

typedef struct { u8 pad[8]; s32 f8; u8 pad2[0x10]; } E;

extern s32 func_02049d5c(void);
extern void func_0208a780(void *, void *, s32, s32, void *);
extern s32 func_020c9d50();

#pragma opt_strength_reduction off
s32 func_020c9d98(E *base, s32 n, s32 m)
{
    u8 buf[0x7c];
    s32 i;
    if (n <= m) return n;
    i = 0;
    goto cond;
body:
    base[i].f8 = func_02049d5c();
    i++;
cond:
    if (i < n) goto body;
    func_0208a780(buf, base, 0x1c, n, func_020c9d50);
    return m;
}
