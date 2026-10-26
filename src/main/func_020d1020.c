#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off

typedef struct { u32 f0; u16 *f4; u16 *f8; u32 fc; u32 f10; } C;
typedef struct O {
    u8 p[0xfc];
    u8 f_fc;
    u8 f_fd;
    u8 b0 : 1;
    u8 b1 : 1;
} O;
typedef struct {
    u8 p0[4];
    u8 *f4;
    u8 p8[8];
    O *f10;
    u8 p14[0x208];
    C e[0x12];
} S;
extern u32 data_0211db74;
extern struct {
    u8 pad[0x1ef];
    u8 n;
} *data_021289dc;
extern u8 data_021315cc[];

extern s32 func_020672ec(void);
extern s32 func_02030e0c(u8 *, s32, s32);
extern void func_02009594(void *, u32, u32);
extern void func_02009650(void *, void *, u32);
extern s32 func_02029d7c(s32);
extern s32 func_02029dd8(s32);
extern s32 func_02086670(s32);
extern u32 func_0205d828(void *, u32);
extern void func_0205e9ac(u32, u32, s32);
extern u32 func_0205eb7c(void *, u32, void *);
extern void *func_02030214(u32, u32);
extern u32 func_0205ebfc(u32);
extern void func_0205ec60(u32, u32);
extern void func_020d1e80(S *);

static inline void add(S *s, O *o, u8 *g, u32 idx, u32 h)
{
    void *tmp;
    s->e[idx].f0 = h;
    func_0205e9ac(h, 0, -8);
    if (o->f_fd == 1 && o->b1 == 0) {
        s->e[idx].fc = func_0205eb7c(g + 0x1b8 + 0x9c00, h, &tmp);
        s->e[idx].f8 = func_02030214(s->e[idx].fc, 0);
        func_02009594(s->e[idx].f8, 0, s->e[idx].fc);
        s->e[idx].f10 = func_0205ebfc(h);
        if (data_0211db74 != 0) func_0205ec60(h, 0);
        s->e[idx].f4 = func_02030214(s->e[idx].fc, 0);
        func_02009650(tmp, s->e[idx].f4, s->e[idx].fc);
    }
}

u32 func_020d1020(S *s, s32 a, s32 b)
{
    s32 i, n = 0;
    O *o;
    u8 *g;
    u32 x, y, z, h;
    u32 z7;
    u32 z8;

    g = (u8 *)func_020672ec();
    h = func_02030e0c((u8 *)s, a, b);
    if (h == 0) return 0;
    o = s->f10;
    func_02009594(s->e, 0, 0x168);
    func_02009594(data_021315cc, 0, 0x14);
    switch (o->f_fc) {
    case 0:
        n = 0;
        h = *(u32 *)(g + 0xc358);
        goto c0;
    b0:
        add(s, o, g, n, h);
        h = *(u32 *)h;
        n++;
    c0:
        if (h != 0) goto b0;
        break;
    case 1:
        x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        if (x == 0) break;
        add(s, o, g, 0, x);
        break;
    case 2:
        x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
        if (x == 0) break;
        add(s, o, g, 0, x);
        break;
    case 3:
        x = func_02029d7c(*(s8 *)(s->f4 + 0x10b));
        y = func_02029dd8(*(s8 *)(s->f4 + 0x10b));
        x = func_02086670(x);
        y = func_02086670(y);
        x = func_0205d828(g + 0x1b8 + 0x9c00, x);
        y = func_0205d828(g + 0x1b8 + 0x9c00, y);
        n = 0;
        if (x != 0) {
            add(s, o, g, 0, x);
            n++;
        }
        if (y == 0) break;
        add(s, o, g, n, y);
        break;
    case 4:
        z = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        h = *(u32 *)(g + 0xc358);
        n = 0;
        goto c4;
    b4:
        if (h == z) { h = *(u32 *)h; goto c4; }
        i = 0;
        goto ci4;
    bi4:
        x = func_02086670(func_02029dd8(i));
        if (x == 0) {
            i = data_021289dc->n;
            goto ei4;
        }
        if (h == func_0205d828(g + 0x1b8 + 0x9c00, x)) goto ei4;
        i++;
    ci4:
        if (i < data_021289dc->n) goto bi4;
    ei4:
        if (i < data_021289dc->n) { h = *(u32 *)h; goto c4; }
        add(s, o, g, n, h);
        n++;
        h = *(u32 *)h;
    c4:
        if (h != 0) goto b4;
        break;
    case 5:
        i = 0;
        goto c5;
    b5:
        h = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(i)));
        add(s, o, g, i, h);
        i++;
    c5:
        if ((u32)i < data_021289dc->n) goto b5;
        break;
    case 6:
        x = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        if (x != 0) {
            add(s, o, g, 0, x);
        }
        i = 1;
        goto c6;
    b6:
        h = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(i - 1)));
        add(s, o, g, i, h);
        i++;
    c6:
        if ((u32)i < data_021289dc->n + 1) goto b6;
        break;
    case 7:
        z7 = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029d7c(*(s8 *)(s->f4 + 0x10b))));
        h = *(u32 *)(g + 0xc358);
        n = 0;
        goto c7;
    b7:
        if (h == z7) goto n7;
        add(s, o, g, n, h);
        n++;
    n7:
        h = *(u32 *)h;
    c7:
        if (h != 0) goto b7;
        break;
    case 8:
        z8 = func_0205d828(g + 0x1b8 + 0x9c00, func_02086670(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
        h = *(u32 *)(g + 0xc358);
        n = 0;
        goto c8;
    b8:
        if (h == z8) goto n8;
        add(s, o, g, n, h);
        n++;
    n8:
        h = *(u32 *)h;
    c8:
        if (h != 0) goto b8;
        break;
    }
    func_020d1e80(s);
    return 1;
}
