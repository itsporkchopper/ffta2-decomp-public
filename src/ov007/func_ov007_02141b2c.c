#include "types.h"

typedef struct { u16 a; u16 b; } E;
typedef struct {
    u8 pad[0x86];
    u16 id;
    E e[400];
} S;

extern s32 func_020f5e4c(u32 id);

#pragma opt_strength_reduction off
u32 func_ov007_02141b2c(S *s, s32 flag)
{
    s32 best = 400;
    s32 i, v;
    s32 cur, lim;

    if (s == 0) return 0xffff;
    cur = func_020f5e4c(s->id);
    if (cur == 0xffff) {
        if (flag != 0) cur = 0x200;
        else cur = 0xffff - 0x10000;
    }
    if (flag != 0) lim = 0;
    else lim = 0x200;
    i = 0;
    goto cond;
body:
    v = func_020f5e4c(s->e[i].a);
    if (v == 0xffff) goto next;
    if (flag != 0) {
        if (v >= cur) goto next;
        if ((u32)v <= (u32)lim) goto next;
    } else {
        if (v <= cur) goto next;
        if ((u32)v >= (u32)lim) goto next;
    }
    lim = v;
    best = i;
next:
    i++;
cond:
    if (i < 400) goto body;
    if (best != 400) return s->e[best].a;
    if (flag != 0) return s->e[*(u16 *)((u8 *)s + 0x6ca)].a;
    return s->e[*(u16 *)((u8 *)s + 0x6c8)].a;
}
