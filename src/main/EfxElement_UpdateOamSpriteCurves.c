#include "types.h"

typedef struct { s32 x, y, z, w; } V;

typedef struct {
    u8 pad[0x14];
    u32 f14;
} Q;

typedef struct {
    u8 pad[0x49];
    u8 : 2;
    u8 b2 : 1;
    u8 b3 : 1;
} Fl;

typedef struct {
    u8 pad0[0x152 - 0x0];
    u8 f152;
    u8 pad1[0x154 - 0x153];
    u8 *f154;
    Q *f158;
} P;

typedef struct {
    u8 pad[0x8];
    u32 f8;
    u8 padc[4];
    P *f10;
} S;

typedef struct {
    u32 w;
    V c;
    V b;
    V a;
} L;

extern void Curve_EvaluateVector(V *out, void *k, s32 n);
extern void Vec3_AddTo(void *a, void *b);
extern void Vec3_MultiplyComponentsFx32InPlace(void *a, void *b);
extern void Mtx_SetCurrent(u32 a);
extern void Mtx_TransformPoint(void *a, void *b);
extern s32 Curve_EvaluateLinearIntegerChannel(void *a, s32 n);
extern u32 Curve_EvaluateColorChannels(void *a, s32 n);
extern void Color_MultiplyRgbaBytes(void *a, void *b, void *c);
extern void Color_ModulateBgr555AndQueueTransfer(u8 *a, void *b);
extern void EfxNode_ProcessActivationSlots(s32 a, void *b, u32 c);

void EfxElement_UpdateOamSpriteCurves(S *o)
{
    P *p;
    L l;
    u8 *ob = (u8 *)o;
    p = o->f10;
    Curve_EvaluateVector(&l.a, (u8 *)p + 0x94, *(s32 *)(ob + 0x28));
    *(V *)(ob + 0x1f8) = l.a;
    Vec3_AddTo(ob + 0x1f8, ob + 0x40);
    if (o->f8 != 0) {
        Mtx_SetCurrent(o->f8);
        Mtx_TransformPoint(ob + 0x1f8, ob + 0x1f8);
    }
    *(V *)(ob + 0x60) = *(V *)(ob + 0x50);
    *(V *)(ob + 0x50) = *(V *)(ob + 0x1f8);
    Curve_EvaluateVector(&l.b, (u8 *)p + 0xc8, *(s32 *)(ob + 0x28));
    *(V *)(ob + 0xf0) = l.b;
    if (((Fl *)p)->b3) {
        Vec3_AddTo(ob + 0xf0, ob + 0xc0);
    }
    Curve_EvaluateVector(&l.c, (u8 *)p + 0xfc, *(s32 *)(ob + 0x28));
    *(V *)(ob + 0x100) = l.c;
    if (((Fl *)p)->b2) {
        Vec3_MultiplyComponentsFx32InPlace(ob + 0x100, ob + 0xe0);
    }
    {
        s32 x = Curve_EvaluateLinearIntegerChannel((u8 *)p + 0x130, *(s32 *)(ob + 0x28));
        *(s32 *)(ob + 0x210) = x;
        if (x < 0) {
            *(s32 *)(ob + 0x210) = 0;
        } else if (x > 0x10) {
            *(s32 *)(ob + 0x210) = 0x10;
        }
    }
    {
        s32 x = Curve_EvaluateLinearIntegerChannel((u8 *)p + 0x140, *(s32 *)(ob + 0x28));
        *(s32 *)(ob + 0x214) = x;
        if (x < 0) {
            *(s32 *)(ob + 0x214) = 0;
        } else if (x > 0x10) {
            *(s32 *)(ob + 0x214) = 0x10;
        }
    }
    {
        u32 r = Curve_EvaluateColorChannels((u8 *)p + 0x50, *(s32 *)(ob + 0x28));
        u32 k;
        *(u32 *)(ob + 0x1d4) = r;
        k = *(u32 *)(ob + 0x1d0);
        l.w = r;
        if (k != 0x10101010) {
        Color_MultiplyRgbaBytes(ob + 0x1d4, ob + 0x1d4, ob + 0x1d0);
    }
    }
    Color_ModulateBgr555AndQueueTransfer(p->f154, ob + 0x1d4);
    *(u32 *)(ob + 0x208) = p->f158->f14 + (p->f152 - 1) * 8;
    EfxNode_ProcessActivationSlots(2, o, *(u32 *)(ob + 0x208));
}
