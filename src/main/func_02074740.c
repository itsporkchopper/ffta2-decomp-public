#include "types.h"

extern u32 func_0205ea6c(u32 a, u32 b);
extern u32 func_02072480(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i);
extern u32 func_020c37a8(u32 a);
extern void func_020a06a0(s16 *a, s16 *b, s16 *c);
extern void func_020a06e4(u32 a, u32 b);
extern void func_020a2ae8(u32 a);
extern void func_02049518(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_020e0ac0(u32 a, u32 b, u32 c, u32 d);
extern void func_0201ead8(void);
extern u32 func_02061600(void);
extern void func_020e0bc8(u32 a);
extern void func_02090640(void);
extern void func_02090550(u32 a);
extern u32 func_02071d24(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, s16 *l);
extern u32 func_02074614(u32 a, u32 b, u32 c, u32 d, u32 *e, u32 s, u32 f, u32 g, u32 h, u32 i, u32 j, u32 l, u32 k);

#pragma opt_common_subs off

typedef struct { u8 pad[0x30]; s16 x; s16 pad2; s16 y; } P;
typedef struct { u8 pad[0x18]; u8 b18; u8 b19; } Q;
typedef struct { u8 pad[0x90c]; struct { u32 p[3]; void (*f)(u32); } *t; u8 pad2[0x1c]; Q *q; } W;

u32 func_02074740(u32 a, u8 *b, u32 c, P *d, u32 *e, u32 s, u32 t)
{
    u8 x4;
    u8 x5;
    u32 k;
    u32 ok;
    Q *q;
    u8 *w;
    s16 v36;
    s16 v34;
    s16 v32;
    s16 v30;
    s16 v2e;
    s16 v2c;
    s16 v38[2];

    for (;;) {
        if (func_02072480((u32)b, c, func_0205ea6c(c, 0), (u16)*e, (u8)(d->x / 32), (u8)(d->y / 32), 0, 0, 0) == 0) return 0;
        if (func_020c37a8(t) != 0) {
            q = ((W *)(b + 0xc000))->q;
            func_020a06a0(&v36, &v34, &v32);
            if (!(q->b18 == v36 && q->b19 == v32)) {
                func_020a06e4(q->b18, q->b19);
                func_020a2ae8(6);
            }
            x4 = q->b18;
            x5 = q->b19;
            func_02049518(*(u32 *)(b + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
        } else {
            func_020e0ac0(0, 3, 0x23de, 0);
        }
        w = b + 0xc000;
        if (func_020c37a8(t) != 0) {
            k = 1;
        } else {
            func_0201ead8();
            k = func_02061600();
        }
        if (k & 2) {
            func_020a2ae8(4);
            func_020e0bc8(0);
            func_02090640();
            func_02090550(0);
            return 0;
        }
        if (k & 1) {
            if (func_020c37a8(t) == 0) {
                func_020a06a0(&v30, &v2e, &v2c);
                x4 = v30;
                x5 = v2c;
            }
            ok = func_02071d24((u32)b, c, func_0205ea6c(c, 0), (u16)*e, (u8)(d->x / 32), (u8)(d->y / 32), x4, x5, 0, 0, 0, v38);
            if (func_020c37a8(t) != 0) ok = 1;
            if (ok == 0) {
                func_020a2ae8(10);
                goto l10;
            }
            func_020a2ae8(1);
            func_020e0bc8(0);
            if (func_02074614(a, (u32)b, c, (u32)d, e, s, x4, x5, 1, 0, *(u32 *)v38, 0, t) != 0) return 1;
            ((W *)(b + 0xc000))->t->f(1);
            continue;
        }
l10:
        ((W *)w)->t->f(1);
    }
}
