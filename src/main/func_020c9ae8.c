#include "types.h"

typedef struct { u16 id; u16 pad; u32 w4; } T;
typedef struct { u8 p0[0xc]; u32 f0c; u32 f10; u32 f14; u8 b18; u8 b19; u8 p1[2]; } E;

extern s32 func_0204570c(u32);
extern s32 func_02045748(u32);
extern s32 func_020458a8(u32);
extern s32 func_020456c8(u32);
extern s32 func_02045764(u32);
extern s32 func_02047104(u32);
extern s32 func_020470d0(u32);
extern s32 func_02045f50(s32, s32, s32, u32, s32, s32, s32, s32, s32);
extern s32 func_0204588c(u32);
extern s32 func_02046e6c(u32);
extern s32 func_02045728(u32);
extern s32 func_02045d94(void *, void *, u32, s32);

#pragma opt_strength_reduction off
s32 func_020c9ae8(E *out, s32 max, void *x, void *t, T *tab, s32 cnt, u16 *flags, s32 d, s32 h)
{
    u16 fl = 0;
    s32 n = 0;
    s32 i = 0;
    s32 v;
    s32 o;
    volatile s32 vh = h;
    goto cond;
body:
    if (func_0204570c(tab[i].id) != 0) fl |= 1;
    if (func_02045748(tab[i].id) != 0) fl |= 2;
    if (func_020458a8(tab[i].id) != 0) fl |= 4;
    if (func_020456c8(tab[i].id) != 0) fl |= 0x20;
    if (func_02045764(tab[i].id) != 0) fl |= 0x100;
    if (func_02047104(tab[i].id) != 0) {
        if (func_020470d0(tab[i].id) != 0) {
            if (func_02045f50(0, 0, 0, tab[i].id, 0, 0, 0, 0, 0) <= 0) goto next;
        }
        fl |= 0x10;
    }
    if (func_0204588c(tab[i].id) != 0) fl |= 0x40;
    if (func_02046e6c(tab[i].id) != 0) fl |= 0x80;
    if (func_0204570c(tab[i].id) != 0) goto next;
    if (func_0204588c(tab[i].id) != 0) goto next;
    if (func_02046e6c(tab[i].id) != 0) goto next;
    if (d != 0 && func_02045728(tab[i].id) == 0) goto next;
    o = n * 0x1c;
    *(u32 *)((u8 *)out + o + 0x10) = *(u32 *)&tab[i];
    *(u32 *)((u8 *)out + o + 0x14) = tab[i].w4;
    *(u32 *)((u8 *)out + o + 0xc) = tab[i].id;
    v = func_02045d94(x, t, tab[i].id, vh);
    if (v > 0xff) v = 0xff;
    if (v < 0) v = 0;
    *((u8 *)out + o + 0x18) = v;
    if (func_02045764(tab[i].id) != 0) *((u8 *)out + o + 0x19) = 1;
    n++;
next:
    i++;
cond:
    if (i < cnt && n < max) goto body;
    *flags |= fl;
    return n;
}
