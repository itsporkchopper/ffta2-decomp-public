#include "types.h"

typedef struct { u32 a, b, c, d; } Q;
typedef struct { u32 f0; u16 *f4; u16 *f8; u32 fc; u32 f10; } C;
typedef struct {
    u8 p0[4];
    u8 *f4;
    u8 p8[8];
    struct O *f10;
    u8 p14[0x14];
    u32 f28;
    u8 p2c[0x1cc];
    Q q1f8;
    Q q208;
    u8 b218, b219, b21a, b21b;
    C e[0x12];
} S;
typedef struct O {
    u8 p[0xfc];
    u8 f_fc;
    u8 f_fd;
    u8 b0 : 1;
    u8 b1 : 1;
} O;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
} D;
extern D data_021315cc;
extern struct {
    u8 pad[0x1ef];
    u8 n;
} *data_021289dc;

extern s32 func_020672ec(void);
extern C *func_020d0fe0(S *, u32);
extern void func_02009650(void *, void *, u32);
extern u32 func_ov000_01fff668(void *, u32);
extern void func_ov000_01fff130(void *, void *, u32);
extern s32 func_02029d7c(s32);
extern s32 func_02029dd8(s32);
extern s32 func_02086670(s32);
extern u32 func_0205d828(void *, u32);
extern void func_020d1d28(O *, S *, u32, u32);
extern void func_020d1d6c(O *, S *, C *, u32, u32, u32);

#pragma opt_strength_reduction off
void func_020d1e80(S *s)
{
    volatile u32 dead;
    u32 va;
    u32 zb;
    u32 cg;
    u32 vb;
    O *o;
    u32 yb;
    s32 col;
    u8 *g;
    u32 za;
    C *e;
    C *eb;
    u32 cb;
    u32 xa;
    u32 ya;
    Q t1, t2;
    Q *qp;
    u32 cr;
    u32 ib;
    u32 ia;
    u32 v;
    u32 xb;
    u32 lp;
    u32 ic;
    g = (u8 *)func_020672ec();
    o = s->f10;
    if (data_021315cc.f0 != 0) {
        if (o->f_fd == 1 && o->f_fc == 2) {
            e = func_020d0fe0(s, data_021315cc.f8);
            if (e != 0) func_02009650((void *)data_021315cc.fc, e->f4, data_021315cc.f10);
            data_021315cc.f0 = 0;
        }
    }
    if (o->b1 == 0) {
        v = func_ov000_01fff668((u8 *)o + 0xb8, s->f28);
        *(u32 *)&s->b218 = v;
        dead = v;
        s->b218 = s->b218 << 1;
        if (s->b218 > 0x1f) s->b218 = 0x1f;
        s->b219 = s->b219 << 1;
        if (s->b219 > 0x1f) s->b219 = 0x1f;
        s->b21a = s->b21a << 1;
        if (s->b21a > 0x1f) s->b21a = 0x1f;
        col = (u16)(s->b218 | (s->b219 << 5) | (s->b21a << 10));
        s->b21b = s->b21b << 1;
        if (s->b21b == 0) {
            s->b21b = 1;
        } else if (s->b21b > 0x1f) {
            s->b21b = 0x1f;
        }
    }
    func_ov000_01fff130(&t1, (u8 *)o + 0x50, s->f28);
    qp = &s->q1f8;
    *qp = t1;
    s->q1f8.c = (u16)s->q1f8.c;
    func_ov000_01fff130(&t2, (u8 *)o + 0x84, s->f28);
    qp = &s->q208;
    *qp = t2;

    if (o->f_fd == 0) {
        switch (o->f_fc) {
        case 0:
            xa = *(u32 *)(g + 0xc358);
            goto c0;
        b0:
            func_020d1d28(o, s, xa, col);
            xa = *(u32 *)xa;
        c0:
            if (xa != 0) goto b0;
            return;
        case 1:
            xa = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
            if (xa == 0) return;
            func_020d1d28(o, s, xa, col);
            return;
        case 2:
            xa = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
            if (xa == 0) return;
            func_020d1d28(o, s, xa, col);
            return;
        case 3:
            xa = func_02029d7c(*(s8 *)(s->f4 + 0x10b));
            ya = func_02029dd8(*(s8 *)(s->f4 + 0x10b));
            xa = func_02086670(xa);
            ya = func_02086670(ya);
            xa = func_0205d828(g + 0x1b8 + 0x9c00, xa);
            ya = func_0205d828(g + 0x1b8 + 0x9c00, ya);
            if (xa == 0) return;
            func_020d1d28(o, s, xa, col);
            if (ya == 0) return;
            func_020d1d28(o, s, ya, col);
            return;
        case 4:
            za = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
            lp = *(u32 *)(g + 0xc358);
            goto c4;
        b4:
            if (lp == za) {
                lp = *(u32 *)lp;
                goto c4;
            }
            ic = 0;
            goto ci4;
        bi4:
            va = func_02086670(func_02029dd8(ic));
            if (va == 0) {
                ic = data_021289dc->n;
                goto ei4;
            }
            if (lp == func_0205d828(g + 0x1b8 + 0x9c00, va)) goto ei4;
            ic++;
        ci4:
            if (ic < data_021289dc->n) goto bi4;
        ei4:
            if (ic < data_021289dc->n) {
                lp = *(u32 *)lp;
                goto c4;
            }
            func_020d1d28(o, s, lp, col);
            lp = *(u32 *)lp;
        c4:
            if (lp != 0) goto b4;
            return;
        case 5:
            ia = 0;
            goto c5;
        b5:
            xa = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(ia)));
            if (xa == 0) return;
            func_020d1d28(o, s, xa, col);
            ia++;
        c5:
            if (ia < data_021289dc->n) goto b5;
            return;
        case 6:
            xa = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
            if (xa == 0) return;
            func_020d1d28(o, s, xa, col);
            ia = 0;
            goto c6;
        b6:
            xa = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(ia)));
            if (xa == 0) return;
            func_020d1d28(o, s, xa, col);
            ia++;
        c6:
            if (ia < data_021289dc->n) goto b6;
            return;
        case 7:
            za = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
            xa = *(u32 *)(g + 0xc358);
            g = (u8 *)za;
            goto c7;
        b7:
            func_020d0fe0(s, xa);
            if (xa != (u32)g) func_020d1d28(o, s, xa, col);
            xa = *(u32 *)xa;
        c7:
            if (xa != 0) goto b7;
            return;
        case 8:
            za = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
            xa = *(u32 *)(g + 0xc358);
            g = (u8 *)za;
            goto c8;
        b8:
            func_020d0fe0(s, xa);
            if (xa != (u32)g) func_020d1d28(o, s, xa, col);
            xa = *(u32 *)xa;
        c8:
            if (xa != 0) goto b8;
            return;
        }
    } else {
    if (o->f_fd != 1) return;
    cg = (u8)((col & 0x3e0) >> 5);
    cb = col & 0x1f;
    cr = (u8)((col & 0x7c00) >> 10);
    switch (o->f_fc) {
    case 0:
        eb = s->e;
        ib = 0;
        goto d0c;
    d0b:
        if (eb[ib].f0 == 0) return;
        func_020d1d6c(o, s, &eb[ib], cb, cg, cr);
        ib++;
    d0c:
        if (ib < 0x12) goto d0b;
        return;
    case 1:
        xb = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        if (xb == 0) return;
        eb = func_020d0fe0(s, xb);
        if (eb == 0) return;
        func_020d1d6c(o, s, eb, cb, cg, cr);
        return;
    case 2:
        xb = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
        if (xb == 0) return;
        eb = func_020d0fe0(s, xb);
        if (eb == 0) return;
        func_020d1d6c(o, s, eb, cb, cg, cr);
        return;
    case 3:
        xb = func_02029d7c(*(s8 *)(s->f4 + 0x10b));
        yb = func_02029dd8(*(s8 *)(s->f4 + 0x10b));
        xb = func_02086670(xb);
        yb = func_02086670(yb);
        xb = func_0205d828(g + 0x1b8 + 0x9c00, xb);
        yb = func_0205d828(g + 0x1b8 + 0x9c00, yb);
        if (xb == 0) return;
        eb = func_020d0fe0(s, xb);
        if (eb == 0) return;
        func_020d1d6c(o, s, eb, cb, cg, cr);
        if (yb == 0) return;
        eb = func_020d0fe0(s, yb);
        if (eb == 0) return;
        func_020d1d6c(o, s, eb, cb, cg, cr);
        return;
    case 4:
        zb = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        xb = *(u32 *)(g + 0xc358);
        goto e4c;
    e4b:
        if (xb == zb) {
            xb = *(u32 *)xb;
            goto e4c;
        }
        ib = 0;
        goto e4ic;
    e4ib:
        vb = func_02086670(func_02029dd8(ib));
        if (xb == func_0205d828(g + 0x1b8 + 0x9c00, vb)) goto e4ie;
        ib++;
    e4ic:
        if (ib < data_021289dc->n) goto e4ib;
    e4ie:
        if (ib < data_021289dc->n) {
            xb = *(u32 *)xb;
            goto e4c;
        }
        eb = func_020d0fe0(s, xb);
        if (eb == 0) return;
        func_020d1d6c(o, s, eb, cb, cg, cr);
        xb = *(u32 *)xb;
    e4c:
        if (xb != 0) goto e4b;
        return;
    case 5:
        ib = 0;
        goto e5c;
    e5b:
        xb = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(ib)));
        if (xb == 0) return;
        eb = func_020d0fe0(s, xb);
        if (eb == 0) return;
        func_020d1d6c(o, s, eb, cb, cg, cr);
        ib++;
    e5c:
        if (ib < data_021289dc->n) goto e5b;
        return;
    case 6:
        xb = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        if (xb == 0) return;
        eb = func_020d0fe0(s, xb);
        if (eb == 0) return;
        func_020d1d6c(o, s, eb, cb, cg, cr);
        ib = 0;
        goto e6c;
    e6b:
        xb = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(ib)));
        if (xb == 0) return;
        eb = func_020d0fe0(s, xb);
        if (eb == 0) return;
        func_020d1d6c(o, s, eb, cb, cg, cr);
        ib++;
    e6c:
        if (ib < data_021289dc->n) goto e6b;
        return;
    case 7:
        zb = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        xb = *(u32 *)(g + 0xc358);
        g = (u8 *)zb;
        goto e7c;
    e7b:
        if (xb == (u32)g) goto e7n;
        eb = func_020d0fe0(s, xb);
        if (eb == 0) return;
        func_020d1d6c(o, s, eb, cb, cg, cr);
    e7n:
        xb = *(u32 *)xb;
    e7c:
        if (xb != 0) goto e7b;
        return;
    case 8:
        zb = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
        xb = *(u32 *)(g + 0xc358);
        g = (u8 *)zb;
        goto e8c;
    e8b:
        if (xb == (u32)g) goto e8n;
        eb = func_020d0fe0(s, xb);
        if (eb == 0) return;
        func_020d1d6c(o, s, eb, cb, cg, cr);
    e8n:
        xb = *(u32 *)xb;
    e8c:
        if (xb != 0) goto e8b;
        return;
    }
    }
}
