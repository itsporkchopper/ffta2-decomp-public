#include "types.h"

extern u8 *func_020cb068(u32 a);
extern void func_02009594(void *p, u32 v, u32 n);
extern u8 *func_0205d828(u8 *a, u32 b);
extern u32 func_0206deac(u32 a);
extern void func_02059280(u8 *a);
extern u32 func_020a0788(void);
extern void func_02047dd8(void *a, u32 b);
extern u32 func_0206558c(u32 a);
extern void func_020727a0(u32 a, u32 b, u32 c);
extern u32 func_0205ea6c(u32 a, u32 b);
extern u32 func_02072480(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, s32 h, u32 i);
extern u32 func_020c37a8(u32 a);
extern void func_02049518(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_020e0ac0(u32 a, u32 b, u32 c, u32 d);
extern u32 func_020475bc(s32 a, s32 b);
extern u32 func_0201ead8(void);
extern u32 func_02064c54(u32 a, u8 *b, u8 *c, u8 *d);
extern u32 *func_020a0c74(void);
extern void func_020a2ae8(u32 a);
extern void func_0206e8f8(u32 a, u32 b, u32 c);
extern void func_020e0bc8(u32 a);
extern u32 func_02071d24(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 *l);
extern u32 func_02074614(u32 a, u8 *b, u32 c, u8 *d, u32 *e, u32 s, u32 f, u32 g, u32 h, u32 i, u32 j, u32 l, u32 k);
extern void func_02090640(void);
extern void func_02090550(u32 a);
extern void func_02047f38(void *a);

#pragma opt_strength_reduction off

typedef struct { s8 v[8]; } T4;
extern const T4 data_0211a170;

typedef struct { u32 w0; s16 h4; s16 h6; s16 h8; u8 dir; u8 pad; u32 w; } X;
typedef struct { u8 pad[0x90c]; struct { u32 p[3]; void (*f)(u32); } *t; u8 pad2[0x10]; u32 w920; u8 pad3[8]; u8 *q; } W;
typedef struct { u8 pad[0x18]; u8 b18; u8 b19; } Q;

#define R(v) ((s8)(v))

u32 func_02074a34(u32 a, u8 *b, u32 c, u32 *d, u32 x, u32 f8, u32 t)
{
    T4 tab;
    u8 *w;
    u32 v3c;
    u8 b39;
    u8 b38;
    u32 x2;
    u32 dir0;
    u32 tk;
    u32 z28;
    u8 *p;
    u32 r6;
    u32 r2;
    u32 rr;
    u32 ui;
    u32 kind;
    X xx;

    tab = data_0211a170;
    kind = func_020cb068((u16)*d)[0xb];
    if (kind != 0x10 && kind != 0x11) goto skip;
    ui = 0;
    goto lc;
lb:
    tab.v[ui * 2] = tab.v[ui * 2] * 2;
    (&tab.v[1])[ui * 2] = (&tab.v[1])[ui * 2] * 2;
    ui++;
lc:
    if (ui < 4) goto lb;
skip:
    func_02009594(&xx, 0, 0x10);
    p = func_0205d828(b + 0x1b8 + 0x9c00, c);
    dir0 = func_0206deac(c);
    func_02059280(p);
    tk = func_020a0788();
    func_02047dd8(&xx, *(u32 *)(b + 0xc000 + 0x90c));
    if (func_0206558c(c) == 0) ((W *)(b + 0xc000))->w920 = (u32)&xx;
    xx.h4 = *(u16 *)(p + 0x3c);
    xx.h6 = *(u16 *)(p + 0x3e);
    xx.h8 = *(u16 *)(p + 0x40);
    xx.h6 -= 0x20;
    xx.dir = dir0;
    b39 = dir0;
    b38 = dir0;
    func_020727a0(t, (u16)*d, 0);
    r2 = f8 ? 0 : func_0205ea6c(c, 0);
    if (func_02072480((u32)b, c, r2, (u16)*d, (u8)(*(s16 *)(p + 0x30) / 32), (u8)(*(s16 *)(p + 0x34) / 32),
                      R(tab.v[dir0 * 2] + *(s16 *)(p + 0x30) / 32), R((&tab.v[1])[dir0 * 2] + *(s16 *)(p + 0x34) / 32), 1) == 0) return 0;
    if (func_020c37a8(t) != 0) {
        func_02049518(*(u32 *)(b + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
    } else {
        func_020e0ac0(0, 3, 0x23de, 0);
        ((W *)(b + 0xc000))->t->f(1);
    }
    x2 = x;
    w = b + 0xc000;
    for (;;) {
        if (func_020c37a8(t) != 0) {
            Q *q = (Q *)((W *)w)->q;
            r6 = 0;
            rr = func_020475bc(R(q->b18 - *(s16 *)(p + 0x30) / 32), R(q->b19 - *(s16 *)(p + 0x34) / 32));
            if (rr != b39) b39 = rr;
            else r6 = 1;
        } else {
            r6 = func_0201ead8();
            if ((r6 & 0xf0) == 0) z28 = func_02064c54(0, p, &b39, &b38);
            if (z28 != 0) {
                r6 = z28;
                goto norm;
            }
            if ((*func_020a0c74() & 1) == 0) {
norm:
                if (r6 & 0x20) b39 = 1;
                else if (r6 & 0x10) b39 = 2;
                else if (r6 & 0x40) b39 = 3;
                else if (r6 & 0x80) b39 = 0;
            } else {
                if (r6 & 0x20) b39 = 0;
                else if (r6 & 0x10) b39 = 3;
                else if (r6 & 0x40) b39 = 1;
                else if (r6 & 0x80) b39 = 2;
            }
        }
        if (xx.dir != b39) {
            b38 = 0xff;
            xx.dir = b39;
            func_020a2ae8(6);
            func_0206e8f8(c, xx.dir, 0);
            r2 = f8 ? 0 : func_0205ea6c(c, 0);
            func_02072480((u32)b, c, r2, (u16)*d, (u8)(*(s16 *)(p + 0x30) / 32), (u8)(*(s16 *)(p + 0x34) / 32),
                          R(tab.v[xx.dir * 2] + *(s16 *)(p + 0x30) / 32), R((&tab.v[1])[xx.dir * 2] + *(s16 *)(p + 0x34) / 32), 1);
            if (func_020c37a8(t) != 0) func_02049518(((W *)w)->w920 * 0 + *(u32 *)(w + 0x90c), 8, 1, 0xa9, 0);
        } else if (r6 & 2) {
            func_020a2ae8(4);
            func_0206e8f8(c, dir0, 0);
            func_020e0bc8(0);
            r6 = 0;
            goto out;
        } else if (r6 & 1) {
            r2 = f8 ? 0 : func_0205ea6c(c, 0);
            r6 = func_02071d24((u32)b, c, r2, (u16)*d, (u8)(*(s16 *)(p + 0x30) / 32), (u8)(*(s16 *)(p + 0x34) / 32),
                               (u8)R(tab.v[xx.dir * 2] + *(s16 *)(p + 0x30) / 32), (u8)R((&tab.v[1])[xx.dir * 2] + *(s16 *)(p + 0x34) / 32), 1, 0, f8, &v3c);
            if (func_020c37a8(t) != 0) r6 = 1;
            if (r6 == 0) {
                func_020a2ae8(10);
            } else {
                func_020e0bc8(0);
                func_020a2ae8(1);
                ((W *)w)->w920 = 0;
                r6 = func_02074614(a, b, c, p, d, x2, (u8)R(tab.v[xx.dir * 2] + *(s16 *)(p + 0x30) / 32), (u8)R((&tab.v[1])[xx.dir * 2] + *(s16 *)(p + 0x34) / 32), 1, f8, v3c, 0, t);
                if (r6 != 0) goto out;
                if (func_0206558c(c) == 0) ((W *)w)->w920 = (u32)&xx;
                r2 = f8 ? 0 : func_0205ea6c(c, 0);
                func_02072480((u32)b, c, r2, (u16)*d, (u8)(*(s16 *)(p + 0x30) / 32), (u8)(*(s16 *)(p + 0x34) / 32),
                              R(tab.v[xx.dir * 2] + *(s16 *)(p + 0x30) / 32), R((&tab.v[1])[xx.dir * 2] + *(s16 *)(p + 0x34) / 32), 1);
                if (func_020c37a8(t) == 0) func_020e0ac0(0, 3, 0x23de, 0);
            }
        }
        ((W *)w)->t->f(1);
    }
out:
    func_02090640();
    func_02090550(0);
    ((W *)w)->w920 = 0;
    func_02047f38(&xx);
    func_020727a0(t, (u16)*d, tk);
    return r6;
}
