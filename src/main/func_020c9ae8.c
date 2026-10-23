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

#pragma opt_lifetimes off
s32 func_020c9ae8(E *pout, s32 max, void *x, void *t, T *ptab, s32 pcnt, u16 *flags, s32 pd, s32 h)
{
    s32 d = pd;
    s32 n = 0;
    u16 fl = 0;
    s32 i = 0;
    s32 o;
    T *tab = ptab;
    E *out = pout;
    s32 cnt = pcnt;
    s32 v;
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
    out[n].f10 = *(u32 *)&tab[i];
    out[n].f14 = tab[i].w4;
    out[n].f0c = tab[i].id;
    v = func_02045d94(x, t, tab[i].id, vh);
    if (v > 0xff) v = 0xff;
    if (v < 0) v = 0;
    out[n].b18 = v;
    if (func_02045764(tab[i].id) != 0) out[n].b19 = 1;
    n++;
next:
    i++;
cond:
    if (i < cnt && n < max) goto body;
    *flags |= fl;
    return n;
}
