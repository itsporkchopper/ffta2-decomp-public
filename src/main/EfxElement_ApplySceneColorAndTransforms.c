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
extern s32 gEfxElementSceneOffsetAndCaptureControl;
extern G *gEfxCurrentInstance;
extern u32 Curve_EvaluateColorChannels(void *p, u32 v);
extern void Curve_EvaluateVector(V4 *out, void *p, u32 v);
extern void Graphics_SetToonTableEntry(s32 a, s32 b);
extern void Map_SetLayerColor(s32 a, s32 b);
extern void Map_SetLayerColorMode(s32 a, s32 b);
extern void Map_SetLayerColorIntensity(s32 a, s32 b);
extern s32 Efx_GetSceneRuntimeState(void);
extern void Map_SetEnvironmentLayerAlpha(s32 a, s32 b);
extern void Map_SetLayerOffsets(s32 a, s32 b, s32 c);
extern void Map_SetLayerRotation(s32 a, s32 b);
extern void Battle_SetDrawViewOffset(s32 a, s32 b);
extern void Battle_SetDrawViewRoll(s32 a);
extern void Scene3D_SetProjectionOffsets(s32 a, s32 b);
extern void Scene3D_SetProjectionRoll(s32 a);

#define fxm(a, b) ((s32)(((s64)(s32)(a) * (b) + 0x800) >> 12))

void EfxElement_ApplySceneColorAndTransforms(O *o)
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
        col = Curve_EvaluateColorChannels((u8 *)r + 0x50, o->f28);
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
                Map_SetLayerColor(0, c5);
            }
            if (r->ffc & 2) {
                Map_SetLayerColor(2, c5);
            }
            if (r->ffc & 4) {
                Map_SetLayerColor(1, c5);
                if (Efx_GetSceneRuntimeState() == 0) {
                    Map_SetEnvironmentLayerAlpha(1, o->c[3]);
                }
            }
        } else if (r->ffd == 1) {
            Graphics_SetToonTableEntry(0x1f, c5);
            if (r->ffc & 1) {
                Map_SetLayerColorMode(0, 2);
                Map_SetLayerColorIntensity(0, 0x1f);
                Map_SetLayerColor(0, 0x1f);
            }
            if (r->ffc & 4) {
                Map_SetLayerColorMode(1, 2);
                Map_SetLayerColorIntensity(1, 0x1f);
                Map_SetLayerColor(1, 0x1f);
            }
        }
    }
    if (r->ff1 != 0) {
        return;
    }
    Curve_EvaluateVector(&b1, (u8 *)r + 0x94, o->f28);
    o->v1 = b1;
    if (gEfxCurrentInstance != 0) {
        if (gEfxCurrentInstance->f228.f5 == 1 || gEfxCurrentInstance->f228.f6 == 1) {
            if (gEfxCurrentInstance->f228.f5 == 1 && gEfxCurrentInstance->f228.f6 == 1) {
                o->v1.v[0] *= -1;
                o->v1.v[1] *= -1;
            } else if (gEfxCurrentInstance->f228.f5 == 1) {
                o->v1.v[0] *= -1;
            } else if (gEfxCurrentInstance->f228.f6 == 1) {
                o->v1.v[1] *= -1;
            }
        }
    }
    Curve_EvaluateVector(&b2, (u8 *)r + 0xc8, o->f28);
    o->v2 = b2;
    {
        s32 x = fxm(o->v1.v[1], gEfxElementSceneOffsetAndCaptureControl);
        s32 y = fxm(o->v1.v[0], gEfxElementSceneOffsetAndCaptureControl);
        Map_SetLayerOffsets(0, (s16)(y >> 12), (s16)(-x >> 12));
    }
    Map_SetLayerRotation(0, (u16)o->v2.v[2]);
    if (*((u8 *)r + 0x102) != 0) {
        s32 x = fxm(o->v1.v[1], gEfxElementSceneOffsetAndCaptureControl);
        s32 y = fxm(o->v1.v[0], gEfxElementSceneOffsetAndCaptureControl);
        Map_SetLayerOffsets(1, (s16)(y >> 12), (s16)(-x >> 12));
        Map_SetLayerRotation(1, (u16)o->v2.v[2]);
    }
    if (*((u8 *)r + 0x100) != 0) {
        s32 x = fxm(o->v1.v[1], gEfxElementSceneOffsetAndCaptureControl);
        s32 y = fxm(o->v1.v[0], gEfxElementSceneOffsetAndCaptureControl);
        Battle_SetDrawViewOffset((s16)(y >> 12), (s16)(-x >> 12));
        Battle_SetDrawViewRoll((u16)o->v2.v[2]);
    }
    if (*((u8 *)r + 0x101) == 0) {
        return;
    }
    {
        s32 x = fxm(o->v1.v[1], gEfxElementSceneOffsetAndCaptureControl);
        s32 y = fxm(o->v1.v[0], gEfxElementSceneOffsetAndCaptureControl);
        Scene3D_SetProjectionOffsets(y >> 12, -x >> 12);
    }
    Scene3D_SetProjectionRoll((u16)o->v2.v[2]);
}
