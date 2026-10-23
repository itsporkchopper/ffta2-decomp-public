#include "types.h"
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; } E;
typedef struct { u8 pad[0x24]; u8 b24[0x8e]; s16 hb2[4]; E e[4]; } O;
typedef struct { u8 pad[4]; u16 h4; u16 h6; u32 f8; } T;
extern T data_0211b494[];
extern const u8 data_0211b70c[];
extern s16 data_02114774[];
extern s32 func_02019d3c(s32 a, s32 b);
extern u8 *func_020b1888(void *a, s32 b);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_020ff910(O *op)
{
    u32 n;
    s32 i;
    E *eb;
    E *e;
    u8 *r;
    T *t;
    O *o;
    s32 h;
    s32 v;
    u32 u;
    o = op;
    i = 0;
    eb = (E *)((u8 *)o + 0xc4);
    goto cond;
body:
    h = o->hb2[i];
    if (h == 0) goto next;
    e = &eb[i];
    if (e->b2 == 4) goto next;
    t = &data_0211b494[i];
    n = data_0211b70c[e->b2];
    switch (e->b2) {
    case 0:
        u = (u16)func_02019d3c(e->b3 << 14, n);
        break;
    case 1:
        u = (u16)func_02019d3c((n - e->b3) << 14, n);
        break;
    case 2:
        u = 0;
        break;
    }
    v = (data_02114774[((s32)u >> 4) * 2] * 4) / 0x1000;
    if (h > 0) {
        r = func_020b1888(o->b24, t->h4);
        v = -v;
    } else {
        r = func_020b1888(o->b24, t->h6);
    }
    *(s16 *)(r + 0xe) = e->b1 + v;
    if (++e->b3 >= n) {
        e->b3 = 0;
        if (++e->b2 == 3) e->b2 = 0;
    }
next:
    i++;
cond:
    if (i < 4) goto body;
}
