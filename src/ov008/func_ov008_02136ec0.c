#include "types.h"

typedef struct {
    u8 pad[0x9e];
    s16 s9e;
    u8 pad1[2];
    s16 sa2;
    s16 sa4;
    s16 sa6;
    s16 sa8;
} X;
typedef struct {
    u8 pad[0x7c];
    void *f7c;
    void *f80;
    u8 pad1[4];
    X *x88;
} N;
typedef struct {
    u32 mode;
    u16 arr[0xcc];
    u8 f19c;
    u8 f19d;
    u8 f19e;
    u8 f19f;
    u8 pad[0x10];
    u8 f1b0[8];
    u8 bits[0x1d2 - 0x1b8];
    u8 f1d2;
    u8 f1d3;
} Q;
typedef struct {
    u32 a;
    Q *p;
} G;
typedef struct {
    u8 pad[0xc];
    void (*cb)(u32);
} C;

extern G data_ov008_02139b40;

extern void *func_021143f0(u32, u32);
extern void func_021144c8(u32, void *);
extern void MI_CpuFill8(void *, u32, u32);
extern void *UiObj_Create(u32, u32, void *, u32);
extern u32 func_ov008_02136c9c(void *, u8);
extern void func_ov008_02136d20(void *, u32);
extern void func_ov008_02136df0(void);
extern void func_ov008_021360d8(u32, s32);
extern u32 func_020e649c(void);
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 func_020ca450(void);
extern u32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern u32 func_020f151c(u32);
extern u32 func_02106e44(u32);
extern u32 func_02106eec(u32);
extern void func_02107098(void *, void *, u32, u32, u32, u32);
extern void func_020a2ae8(u32);
extern void func_020a2b30(u32);
extern void UiObj_SetHitTestEnabled(void *, u32);
extern u32 func_02106fdc(u32, u32, u32, u32);
extern void *func_ov008_02134c9c(void *, u32);
extern u32 Obj_GetStateById(u32);
extern void func_0205361c(u32 *);
extern void func_02108d50(u32, s32);
extern void func_020e0c78(u32, u32);
extern void func_021088c4(u32, u32, void *, void *, void *, void *, u32);
extern u32 func_02108d98(void);
extern u32 func_02108df4(void);
extern u32 func_020e0cc0(u32);
extern u32 func_02108e2c(void);
extern void func_02108dd4(void);
extern void func_020e63cc(s32);
extern u32 func_020e6448(void);
extern void func_020f1358(u32, s32);
extern void func_02108e6c(u32);
extern void func_020e639c(void);
extern u32 func_020b204c(void *);
extern void func_ov008_02135ca8(void);
extern void func_ov008_0213671c(void);
extern void func_ov008_02136318(void);

static inline s32 calc1(X *x)
{
    if (x == 0) {
        return 0;
    }
    return x->s9e * x->sa6 + (x->sa8 + x->sa2);
}

static inline s32 calc2(X *x)
{
    if (x == 0) {
        return 0;
    }
    return x->s9e * (x->sa6 + x->sa4) + (x->sa8 + x->sa2);
}

#pragma opt_lifetimes off
void func_ov008_02136ec0(C *o)
{
    u16 out[0xcc];
    N *a;
    N *b;
    N *c;
    s32 i;
    u32 k;
    u32 v;
    u32 m;
    u32 n;
    s32 t;
    u32 w;
    u32 h;
    u8 x11;
    u8 x10;

    m = 0;
    data_ov008_02139b40.p = func_021143f0(4, 0x1d4);
    MI_CpuFill8(data_ov008_02139b40.p, m, 0x1d4);
    data_ov008_02139b40.p->mode = 0;
    a = UiObj_Create(0, 0x21c, func_ov008_02135ca8, 0);
    b = UiObj_Create(0, 0x214, func_ov008_0213671c, 0);
    c = UiObj_Create(0, 0x98, func_ov008_02136318, 0);
    a->f80 = b;
    b->f7c = a;
    b->f80 = c;
    c->f7c = b;
    i = 7;
    goto lc0;
lb0:
    if (func_ov008_02136c9c(out, i) != 0) {
        m = (u8)i;
        data_ov008_02139b40.p->f1b0[i] = 0;
    } else {
        data_ov008_02139b40.p->f1b0[i] = 1;
    }
    i--;
lc0:
    if (i >= 0) goto lb0;
    func_ov008_02136d20(b, m);
    func_ov008_02136df0();
    k = 1;
    goto lc1;
lb1:
    o->cb(k);
lc1:
    if (func_020e649c() != 4) goto lb1;
    for (;;) {
        m = Pad_GetPressed();
        n = Pad_GetRepeat();
        k = func_020ca450();
        if (data_ov008_02139b40.p->f1d2 != 0) {
            m = 2;
        } else if (data_ov008_02139b40.p->f1d3 != 0) {
            m = 1;
        }
        switch (data_ov008_02139b40.p->mode) {
        case 0:
            t = -1;
            if (k & 5) {
                if (Touch_GetPos(&x11, &x10) != 0) {
                    t = HitRects_FindAt((u8 *)a + 0xd4, x11, x10, 4);
                    if (t != -1) {
                        m = 0;
                        n = m;
                    }
                }
            }
            if ((m & 1) && data_ov008_02139b40.p->f19c != 0) {
                v = data_ov008_02139b40.p->arr[data_ov008_02139b40.p->f19d];
                func_020f151c(v);
                if (func_02106e44(v) == 0) {
                    func_02107098(o, b->x88, 0xc35a, 1, 0xb, 0);
                    break;
                }
                func_020a2ae8(1);
                {
                    s32 q = v - 0x1af;
                    if (data_ov008_02139b40.p->bits[q >> 3] & (1 << (q & 7))) {
                        void *r;
                        UiObj_SetHitTestEnabled(b->x88, 0);
                        h = func_02106fdc(0xc367, 1, 0, 0);
                        r = func_ov008_02134c9c(o, h);
                        k = 1;
                        goto lc2;
                    lb2:
                        o->cb(k);
                    lc2:
                        if (Obj_GetStateById(h) != 5) goto lb2;
                        func_0205361c(&h);
                        UiObj_SetHitTestEnabled(b->x88, 1);
                        if (r == 0) {
                            break;
                        }
                    }
                }
                data_ov008_02139b40.p->mode = 2;
                UiObj_SetHitTestEnabled(b->x88, 0);
                func_02108d50(v, calc2(b->x88) - calc1(b->x88));
                data_ov008_02139b40.p->f19f = 1;
                break;
            }
            if (m & 2) {
                func_020e0c78(0x4a, 1);
                func_020a2ae8(4);
                func_021088c4(0, 1, o, a, b, c, 0);
                goto done;
            }
            if (t != -1) {
                func_ov008_021360d8(1, t);
                func_ov008_02136d20(b, data_ov008_02139b40.p->f19e);
            } else if (n & 0x20) {
                func_ov008_021360d8(1, -1);
                func_ov008_02136d20(b, data_ov008_02139b40.p->f19e);
            } else if (n & 0x10) {
                func_ov008_021360d8(0, -1);
                func_ov008_02136d20(b, data_ov008_02139b40.p->f19e);
            }
            break;
        case 2:
            if (func_02108d98() != 0) {
                data_ov008_02139b40.p->mode = 1;
            }
            break;
        case 3:
            if (func_02108df4() != 0) {
                UiObj_SetHitTestEnabled(b->x88, 1);
                data_ov008_02139b40.p->mode = 0;
            }
            break;
        case 1: {
            u32 cnt;
            Q *q = ((volatile G *)&data_ov008_02139b40)->p;
            v = q->arr[q->f19d];
            cnt = func_02106eec(v);
            if (k & 2) {
                if (func_020e0cc0(0x4a) == 3) {
                    m = 2;
                } else if (func_02108e2c() == 0) {
                    m = 1;
                }
            } else if (k & 0xc) {
                w = func_02108e2c();
                if (w != 0 && w != -1) {
                    if (w == 2) {
                        n = 0x80;
                        if (k & 4) {
                            m = n;
                        }
                    } else if (w == 1) {
                        n = 0x40;
                        if (k & 4) {
                            m = n;
                        }
                    }
                }
            }
            if (m & 1) {
                s32 d;
                data_ov008_02139b40.p->mode = 3;
                func_02108dd4();
                d = -data_ov008_02139b40.p->f19f;
                func_020a2ae8(1);
                func_020e63cc(cnt * -d);
                m = 1;
                goto lc3;
            lb3:
                o->cb(m);
            lc3:
                if (func_020e6448() == 0) goto lb3;
                func_020f1358(v, (s8)d);
                func_ov008_02136d20(b, data_ov008_02139b40.p->f19e);
            } else if (m & 2) {
                func_02108dd4();
                data_ov008_02139b40.p->mode = 3;
                func_020a2ae8(4);
            } else {
                u32 ch = 0;
                u8 mx = func_020f151c(v);
                if (n & 0x40) {
                    ch = 1;
                    if (data_ov008_02139b40.p->f19f < mx) {
                        data_ov008_02139b40.p->f19f = data_ov008_02139b40.p->f19f + 1;
                    } else if (m & 0x40) {
                        data_ov008_02139b40.p->f19f = 1;
                    } else {
                        ch = 0;
                    }
                } else if (n & 0x80) {
                    ch = 1;
                    if (data_ov008_02139b40.p->f19f > 1) {
                        data_ov008_02139b40.p->f19f = data_ov008_02139b40.p->f19f - 1;
                    } else if (m & 0x80) {
                        data_ov008_02139b40.p->f19f = mx;
                    } else {
                        ch = 0;
                    }
                }
                if (n & 0x10) {
                    s32 g;
                    ch = 1;
                    g = data_ov008_02139b40.p->f19f + 10;
                    if (g <= mx) {
                        data_ov008_02139b40.p->f19f = g;
                    } else if (data_ov008_02139b40.p->f19f != mx) {
                        data_ov008_02139b40.p->f19f = mx;
                    } else if (m & 0x10) {
                        data_ov008_02139b40.p->f19f = 1;
                    } else {
                        ch = 0;
                    }
                } else if (n & 0x20) {
                    s32 g;
                    ch = 1;
                    g = data_ov008_02139b40.p->f19f - 10;
                    if (g >= 1) {
                        data_ov008_02139b40.p->f19f = g;
                    } else if (data_ov008_02139b40.p->f19f != 1) {
                        data_ov008_02139b40.p->f19f = 1;
                    } else if (m & 0x20) {
                        data_ov008_02139b40.p->f19f = mx;
                    } else {
                        ch = 0;
                    }
                }
                func_02108e6c(data_ov008_02139b40.p->f19f);
                if (ch != 0) {
                    func_020a2b30(1);
                }
            }
            break;
        }
        default:
            break;
        }
        o->cb(1);
    }
done:
    func_020e639c();
    k = 1;
    goto lc4;
lb4:
    o->cb(k);
lc4:
    if (func_020e649c() != 6) goto lb4;
    k = 1;
lw5:
    if (func_020b204c(a) == 0 || func_020b204c(b) == 0 || func_020b204c(c) == 0) {
        o->cb(k);
        goto lw5;
    }
    func_021144c8(4, data_ov008_02139b40.p);
    data_ov008_02139b40.p = 0;
}

#pragma opt_lifetimes reset
