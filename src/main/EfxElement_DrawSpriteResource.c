#include "types.h"
#pragma opt_propagation off
typedef struct { u32 w[4]; } V16;
typedef struct { s32 f0, f4, f8, fc; } G;
typedef struct { u8 pad[0x214]; s32 f214, f218; } D;
extern G data_02128b8c;
extern D *gEfxCurrentInstance;
extern void EfxElement_ReleaseThunk(void *o, void *x);
extern u16 FX_Atan2Idx(s32 a, s32 b);
extern void EfxElement_InitColorModulation(void *o, void *a, void *b);
extern void Color_MultiplyRgbaBytes(void *a, void *b, void *c);
extern s32 Curve_EvaluateLinearIntegerChannel(void *a, s32 b);
extern s32 Efx_DrawSpriteResourceFrame(void *a, void *b, s32 c);
extern u8 *Efx_GetSpriteSequenceEntryForPlaybackState(void *a, void *b);

typedef struct {
    u8 pad0[0x12c];
    u16 pa : 2; u16 f2 : 1; u16 f3 : 1; u16 pb : 1; u16 f5 : 1; u16 pc : 5; u16 f11 : 1; u16 pd : 1; u16 f13 : 1;
} Qf;

typedef struct {
    u8 pad0[0x48];
    u8 f48;
    u8 pe : 5; u8 f49a : 3;
    u8 pf : 2; u8 f4ag : 3; u8 pg : 3;
    u8 pad4b[0x12c - 0x4b];
    u16 flags;
    u8 pad12e[2];
    u8 b130, b131;
    u8 pad132[2];
    void *f134;
    void *f138;
    u8 pad13c[0x170 - 0x13c];
    u8 f170;
} Q;

typedef struct {
    u8 pad0[0x10];
    V16 v10;
    V16 v20;
    s32 f30, f34;
    u8 *f38;
    u8 col[4];
    u16 f40;
    u8 f42;
    u8 pad43;
    s32 f44;
    u16 b0 : 1; u16 a : 3; u16 b4 : 1; u16 b5 : 1; u16 b6 : 1; u16 b7 : 1; u16 b8 : 1;
    u16 pad4a;
    s32 f4c, f50;
} S;

typedef struct {
    u8 col[4];
    S s;
} W;

typedef struct {
    u8 b0;
    u8 pad1[0xf];
    Q *q;
    u8 pad14[0x28 - 0x14];
    s32 f28;
    u8 pad2c[0x90 - 0x2c];
    s32 f90, f94, f98;
    u8 pad9c[0xf8 - 0x9c];
    s32 ff8;
    u8 pad0fc[0x24c - 0xfc];
    s32 f24c;
    u8 pad250x[0x256 - 0x250];
    u8 b256, b257, b258;
} O;

void EfxElement_DrawSpriteResource(O *o, void *arg)
{
    W w;
    Q *q;
    s32 x, y, c;
    s32 delta;
    if (o->b0 == 0) return;
    q = o->q;
    if (q->b130 == 0) return;
    if ((((Qf *)q)->f5)) {
        s32 ta, tb;
        tb = (s32)(((s64)o->f98 * 0x800 + 0x800) >> 12);
        ta = (s32)(((s64)o->f94 * 0xddb + 0x800) >> 12);
        delta = ta - tb;
        if (delta < 0) x = -delta; else x = delta;
        c = o->f90;
        if (c < 0) x -= c; else x += c;
        if (x < 5) {
            *(s32 *)((u8 *)o + 0xf8) = *(s32 *)((u8 *)o + 0x250);
        } else {
            y = FX_Atan2Idx(c, delta);
            y = -y; y += (s32)0xffffc001;
            *(s32 *)((u8 *)o + 0xf8) = y;
            *(s32 *)((u8 *)o + 0x250) = y;
        }
    }
    EfxElement_InitColorModulation(o, (u8 *)o + 0x238, w.col);
    Color_MultiplyRgbaBytes(w.s.col, (u8 *)o + 0x248, w.col);
    if (w.col[3] == 0) return;
    w.s.f38 = (u8 *)o + 0x1f8;
    w.s.a = q->f49a;
    w.s.v20 = *(V16 *)((u8 *)o + 0xf0);
    w.s.v10 = *(V16 *)((u8 *)o + 0x100);
    w.s.b0 = q->f4ag;
    w.s.b4 = o->b256;
    w.s.b5 = o->b257;
    w.s.f42 = q->f48;
    c = Curve_EvaluateLinearIntegerChannel((u8 *)q + 0x30, o->f28);
    y = c >> 31;
    data_02128b8c.f0 = q->f49a;
    data_02128b8c.f8 = c;
    data_02128b8c.fc = y;
    if (q->b131 == 0) {
        if (((Qf *)q)->f11) {
            w.s.f40 = (u32)o->f28 >> 1;
        } else {
            w.s.f40 = 0;
        }
        if (o->b258 != 0xff) {
            w.s.f40 = w.s.f40 + o->b258;
        }
        w.s.f30 = 0;
        w.s.f34 = 0;
        w.s.f44 = o->f24c;
        w.s.b6 = q->f170 & 1;
        w.s.b7 = ((u8 *)o)[0x25d] & 1;
        w.s.b8 = (u8)((Qf *)q)->f13 & 1;
        w.s.f4c = gEfxCurrentInstance->f214;
        w.s.f50 = gEfxCurrentInstance->f218;
        c = Efx_DrawSpriteResourceFrame(q->f134, &w.s, ((Qf *)q)->f3);
        if (((Qf *)q)->f3) return;
        if (!((Qf *)q)->f2) return;
        if (c != 0) return;
        EfxElement_ReleaseThunk(o, arg);
    } else {
        u8 *r = Efx_GetSpriteSequenceEntryForPlaybackState(q->f138, (u8 *)o + 0x259);
        if (r == 0) {
            EfxElement_ReleaseThunk(o, arg);
            return;
        }
        w.s.f40 = *(s16 *)(r + 0xa);
        w.s.f30 = *(s32 *)r;
        w.s.f34 = *(s32 *)(r + 4);
        w.s.f44 = o->f24c;
        w.s.b6 = q->f170 & 1;
        w.s.b7 = ((u8 *)o)[0x25d] & 1;
        w.s.b8 = (u8)((Qf *)q)->f13 & 1;
        w.s.f4c = gEfxCurrentInstance->f214;
        w.s.f50 = gEfxCurrentInstance->f218;
        Efx_DrawSpriteResourceFrame(q->f134, &w.s, 0);
    }
}
