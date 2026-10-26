#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
typedef struct { u32 v[4]; } V4;
typedef struct {
    u32 b0 : 5;
    u32 f5 : 1;
    u32 f6 : 1;
} Fl;
typedef struct {
    u8 p0[0x228];
    Fl f228;
} G;
typedef struct {
    u8 p0[0xfc];
    u8 ffc;
    u8 ffd;
    u8 fe;
    u8 ff0 : 1;
    u8 ff1 : 1;
    u8 p100[0];
} R;
typedef struct {
    u8 p0[0x10];
    R *f10;
    u8 p14[0x14];
    u32 f28;
    u8 p2c[0x1cc];
    u8 c[4];
    V4 v1;
    V4 v2;
} O;
extern s32 data_0211dbec;
extern G *data_021289dc;
extern u32 func_ov000_01fff668(void *p, u32 v);
extern void func_ov000_01fff130(V4 *out, void *p, u32 v);
extern void func_ov000_01ffd048(s32 a, s32 b);
extern void func_0208fdc4(s32 a, s32 b);
extern void func_0208fd7c(s32 a, s32 b);
extern void func_0208fea4(s32 a, s32 b);
extern s32 func_02026ed0(void);
extern void func_0208ffa4(s32 a, s32 b);
extern void func_0208fc84(s32 a, s32 b, s32 c);
extern void func_0208fd1c(s32 a, s32 b);
extern void func_0206fbdc(s32 a, s32 b);
extern void func_0206fc10(s32 a);
extern void func_020a0800(s32 a, s32 b);
extern void func_020a0810(s32 a);

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

void func_020d66dc(O *o)
{
    R *r;
    V4 b1;
    V4 b2;
    volatile u32 sv;
    u32 col;
    u32 t;
    u32 c5;

    r = o->f10;
    if (r->ff0 == 0) {
        col = func_ov000_01fff668((u8 *)r + 0x50, o->f28);
        *(u32 *)o->c = col;
        sv = col;
        o->c[0] <<= 1;
        if (o->c[0] > 0x1f) {
            o->c[0] = 0x1f;
        }
        o->c[1] <<= 1;
        if (o->c[1] > 0x1f) {
            o->c[1] = 0x1f;
        }
        o->c[2] <<= 1;
        if (o->c[2] > 0x1f) {
            o->c[2] = 0x1f;
        }
        c5 = (u16)(o->c[0] | (o->c[1] << 5) | (o->c[2] << 10));
        o->c[3] <<= 1;
        if (o->c[3] == 0) {
            o->c[3] = 1;
        } else if (o->c[3] > 0x1f) {
            o->c[3] = 0x1f;
        }
        if (r->ffd == 0) {
            if (r->ffc & 1) {
                func_0208fdc4(0, c5);
            }
            if (r->ffc & 2) {
                func_0208fdc4(2, c5);
            }
            if (r->ffc & 4) {
                func_0208fdc4(1, c5);
                if (func_02026ed0() == 0) {
                    func_0208ffa4(1, o->c[3]);
                }
            }
        } else if (r->ffd == 1) {
            func_ov000_01ffd048(0x1f, c5);
            if (r->ffc & 1) {
                func_0208fd7c(0, 2);
                func_0208fea4(0, 0x1f);
                func_0208fdc4(0, 0x1f);
            }
            if (r->ffc & 4) {
                func_0208fd7c(1, 2);
                func_0208fea4(1, 0x1f);
                func_0208fdc4(1, 0x1f);
            }
        }
    }
    if (r->ff1 != 0) {
        return;
    }
    func_ov000_01fff130(&b1, (u8 *)r + 0x94, o->f28);
    o->v1 = b1;
    if (data_021289dc != 0) {
        if (data_021289dc->f228.f5 == 1 || data_021289dc->f228.f6 == 1) {
            if (data_021289dc->f228.f5 == 1 && data_021289dc->f228.f6 == 1) {
                o->v1.v[0] *= -1;
                o->v1.v[1] *= -1;
            } else if (data_021289dc->f228.f5 == 1) {
                o->v1.v[0] *= -1;
            } else if (data_021289dc->f228.f6 == 1) {
                o->v1.v[1] *= -1;
            }
        }
    }
    func_ov000_01fff130(&b2, (u8 *)r + 0xc8, o->f28);
    o->v2 = b2;
    {
        s64 x64 = (s64)(s32)o->v1.v[1] * data_0211dbec + 0x800;
        s64 y64 = (s64)(s32)o->v1.v[0] * data_0211dbec + 0x800;
        s32 x = (s32)(x64 >> 12);
        s32 y = (s32)(y64 >> 12);
        func_0208fc84(0, (s16)(y >> 12), (s16)(-x >> 12));
    }
    func_0208fd1c(0, (u16)o->v2.v[2]);
    if (*((u8 *)r + 0x102) != 0) {
        s32 x = fxm(o->v1.v[1], data_0211dbec);
        s32 y = fxm(o->v1.v[0], data_0211dbec);
        func_0208fc84(1, (s16)(y >> 12), (s16)(-x >> 12));
        func_0208fd1c(1, (u16)o->v2.v[2]);
    }
    if (*((u8 *)r + 0x100) != 0) {
        s32 x = fxm(o->v1.v[1], data_0211dbec);
        s32 y = fxm(o->v1.v[0], data_0211dbec);
        func_0206fbdc((s16)(y >> 12), (s16)(-x >> 12));
        func_0206fc10((u16)o->v2.v[2]);
    }
    if (*((u8 *)r + 0x101) == 0) {
        return;
    }
    {
        s32 x = fxm(o->v1.v[1], data_0211dbec);
        s32 y = fxm(o->v1.v[0], data_0211dbec);
        func_020a0800(y >> 12, -x >> 12);
    }
    func_020a0810((u16)o->v2.v[2]);
}
