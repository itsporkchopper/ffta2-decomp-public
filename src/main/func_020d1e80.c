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

void func_020d1e80(S *s)
{
    O *o;
    u8 *g;
    u32 col;
    u32 cr, cg, cb;
    u32 x, y, z;
    C *e;
    u32 i;
    u32 v;
    volatile u32 dead;
    Q t1, t2;
    Q *qp;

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
            x = *(u32 *)(g + 0xc358);
            goto c0;
        b0:
            func_020d1d28(o, s, x, col);
            x = *(u32 *)x;
        c0:
            if (x != 0) goto b0;
            return;
        case 1:
            x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
            if (x == 0) return;
            func_020d1d28(o, s, x, col);
            return;
        case 2:
            x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
            if (x == 0) return;
            func_020d1d28(o, s, x, col);
            return;
        case 3:
            x = func_02029d7c(*(s8 *)(s->f4 + 0x10b));
            y = func_02029dd8(*(s8 *)(s->f4 + 0x10b));
            x = func_02086670(x);
            y = func_02086670(y);
            x = func_0205d828(g + 0x1b8 + 0x9c00, x);
            y = func_0205d828(g + 0x1b8 + 0x9c00, y);
            if (x == 0) return;
            func_020d1d28(o, s, x, col);
            if (y == 0) return;
            func_020d1d28(o, s, y, col);
            return;
        case 4:
            z = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
            x = *(u32 *)(g + 0xc358);
            goto c4;
        b4:
            if (x == z) goto n4;
            i = 0;
            goto ci4;
        bi4:
            v = func_02086670(func_02029dd8(i));
            if (v == 0) {
                i = data_021289dc->n;
                goto ei4;
            }
            if (x == func_0205d828(g + 0x1b8 + 0x9c00, v)) goto ei4;
            i++;
        ci4:
            if (i < data_021289dc->n) goto bi4;
        ei4:
            if (i < data_021289dc->n) goto n4;
            func_020d1d28(o, s, x, col);
        n4:
            x = *(u32 *)x;
        c4:
            if (x != 0) goto b4;
            return;
        case 5:
            i = 0;
            goto c5;
        b5:
            x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(i)));
            if (x == 0) return;
            func_020d1d28(o, s, x, col);
            i++;
        c5:
            if (i < data_021289dc->n) goto b5;
            return;
        case 6:
            x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
            if (x == 0) return;
            func_020d1d28(o, s, x, col);
            i = 0;
            goto c6;
        b6:
            x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(i)));
            if (x == 0) return;
            func_020d1d28(o, s, x, col);
            i++;
        c6:
            if (i < data_021289dc->n) goto b6;
            return;
        case 7:
            z = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
            x = *(u32 *)(g + 0xc358);
            goto c7;
        b7:
            func_020d0fe0(s, x);
            if (x != z) func_020d1d28(o, s, x, col);
            x = *(u32 *)x;
        c7:
            if (x != 0) goto b7;
            return;
        case 8:
            z = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
            x = *(u32 *)(g + 0xc358);
            goto c8;
        b8:
            func_020d0fe0(s, x);
            if (x != z) func_020d1d28(o, s, x, col);
            x = *(u32 *)x;
        c8:
            if (x != 0) goto b8;
            return;
        }
        return;
    }
    if (o->f_fd != 1) return;
    cb = col & 0x1f;
    cg = ((col & 0x3e0) >> 5) & 0xff;
    cr = ((col & 0x7c00) >> 10) & 0xff;
    switch (o->f_fc) {
    case 0:
        i = 0;
        goto d0c;
    d0b:
        if (s->e[i].f0 == 0) return;
        func_020d1d6c(o, s, &s->e[i], cb, cg, cr);
        i++;
    d0c:
        if (i < 0x12) goto d0b;
        return;
    case 1:
        x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        if (x == 0) return;
        e = func_020d0fe0(s, x);
        if (e == 0) return;
        func_020d1d6c(o, s, e, cb, cg, cr);
        return;
    case 2:
        x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
        if (x == 0) return;
        e = func_020d0fe0(s, x);
        if (e == 0) return;
        func_020d1d6c(o, s, e, cb, cg, cr);
        return;
    case 3:
        x = func_02029d7c(*(s8 *)(s->f4 + 0x10b));
        y = func_02029dd8(*(s8 *)(s->f4 + 0x10b));
        x = func_02086670(x);
        y = func_02086670(y);
        x = func_0205d828(g + 0x1b8 + 0x9c00, x);
        y = func_0205d828(g + 0x1b8 + 0x9c00, y);
        if (x == 0) return;
        e = func_020d0fe0(s, x);
        if (e == 0) return;
        func_020d1d6c(o, s, e, cb, cg, cr);
        if (y == 0) return;
        e = func_020d0fe0(s, y);
        if (e == 0) return;
        func_020d1d6c(o, s, e, cb, cg, cr);
        return;
    case 4:
        z = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        x = *(u32 *)(g + 0xc358);
        goto e4c;
    e4b:
        if (x == z) goto e4n;
        i = 0;
        goto e4ic;
    e4ib:
        v = func_02086670(func_02029dd8(i));
        if (x == func_0205d828(g + 0x1b8 + 0x9c00, v)) goto e4ie;
        i++;
    e4ic:
        if (i < data_021289dc->n) goto e4ib;
    e4ie:
        if (i < data_021289dc->n) goto e4n;
        e = func_020d0fe0(s, x);
        if (e == 0) return;
        func_020d1d6c(o, s, e, cb, cg, cr);
    e4n:
        x = *(u32 *)x;
    e4c:
        if (x != 0) goto e4b;
        return;
    case 5:
        i = 0;
        goto e5c;
    e5b:
        x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(i)));
        if (x == 0) return;
        e = func_020d0fe0(s, x);
        if (e == 0) return;
        func_020d1d6c(o, s, e, cb, cg, cr);
        i++;
    e5c:
        if (i < data_021289dc->n) goto e5b;
        return;
    case 6:
        x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        if (x == 0) return;
        e = func_020d0fe0(s, x);
        if (e == 0) return;
        func_020d1d6c(o, s, e, cb, cg, cr);
        i = 0;
        goto e6c;
    e6b:
        x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(i)));
        if (x == 0) return;
        e = func_020d0fe0(s, x);
        if (e == 0) return;
        func_020d1d6c(o, s, e, cb, cg, cr);
        i++;
    e6c:
        if (i < data_021289dc->n) goto e6b;
        return;
    case 7:
        z = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        x = *(u32 *)(g + 0xc358);
        goto e7c;
    e7b:
        if (x == z) goto e7n;
        e = func_020d0fe0(s, x);
        if (e == 0) return;
        func_020d1d6c(o, s, e, cb, cg, cr);
    e7n:
        x = *(u32 *)x;
    e7c:
        if (x != 0) goto e7b;
        return;
    case 8:
        z = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
        x = *(u32 *)(g + 0xc358);
        goto e8c;
    e8b:
        if (x == z) goto e8n;
        e = func_020d0fe0(s, x);
        if (e == 0) return;
        func_020d1d6c(o, s, e, cb, cg, cr);
    e8n:
        x = *(u32 *)x;
    e8c:
        if (x != 0) goto e8b;
        return;
    }
}
