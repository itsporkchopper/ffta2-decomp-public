#include "types.h"
typedef struct { s32 x, y, z, w; } V;
typedef struct { s32 a[12]; s32 x, y, z, w; } Mt;
typedef struct { u8 pad[0x3c]; u8 type; u8 sub; } A;
typedef struct { u8 pad[0xa7]; u8 a7; u8 pad2; s8 a9; s8 aa; s8 ab; } P;
typedef struct { u8 pad[0xe0]; P *resource; u8 pad1[0xc]; s32 positionWhole; u8 pad2[2]; s8 contextIndex; u8 f0f7; u8 f0f8; } S;
typedef struct {
    u8 pad[0x1ef]; u8 f1ef; u8 pad2[0x2c]; u8 f21c; u8 f21d;
    s16 s21e, s220, s222; u32 p224;
    u32 pad228 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1;
} G;
typedef struct { s16 a, b; } SP;
extern G *gEfxCurrentInstance;
extern SP gFxSinCosSecondQuadrantView;
extern SP gFxSinCosThirdQuadrantPrefixView;
extern s16 gFxSinCosThirdQuadrantTailAndFourthQuadrantView[];
extern s16 gFxSinCosFirstQuadrantView[];
extern V Curve_EvaluateVector(A *a, s32 b);
extern s32 Map_IsLoaded(void);
extern void Map_ProjectTileSurfacePosition(s16 *a, s16 *b, s16 *c, u8 d, u8 e);
extern s32 Map_GetTileSurfaceWorldPosition(s16 *a, s16 *b, s16 *c, s32 d, u8 e);
extern void Map_ProjectWorldPosition(s16 *a, s16 *b, s16 *c, s16 d, s16 e, s16 f);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 Map_GetViewPosition(s16 *a, s16 *b);
extern Mt *DualScreen3D_GetRenderState(void);
extern s32 Efx_GetAttachmentBattleSlot(s32 a);
extern s32 func_02029dd8(s32 a);
extern s32 Unit_GetByBattleSlot(s32 a);
extern u32 Battle_GetContext(void);
extern double _dflt(s32 a);
extern s32 _dfix(double d);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 Unit_GetDirection(s32 a);
extern void UnitActor_GetEffectAttachmentPosition(s32 a, s16 *v);
extern void UnitActor_GetEffectiveRenderPositionByUnit(s32 a, s16 *v);
extern s32 Unit_GetDataProperty(s32 a, s32 b);
extern void UnitActor_GetEffectiveTilePosition(u8 *h, u8 *a, u8 *b);
extern void Curve_GetSharedAttachmentOffset(s32 i, s8 *a, s8 *b);
extern void Efx_GetAttachmentTilePosition(s32 a, u8 *b, u8 *c);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MTX_Identity44_(void *p);
extern void MTX_Scale44_(void *p, s32 a, s32 b, s32 c);
extern void MTX_RotY44_(void *p, s16 a, s16 b);
extern void MTX_RotX44_(void *p, s16 a, s16 b);
extern void MTX_Concat44(void *a, void *b, void *c);

#pragma opt_lifetimes off
#define FIN out->x = loc.x; out->y = loc.y; out->z = loc.z; return 1
#define ADD out->x = (s32)((u32)out->x + (u32)loc.x); out->y = (s32)((u32)out->y + (u32)loc.y); out->z = (s32)((u32)out->z + (u32)loc.z); return 1
s32 Curve_EvaluateAttachedMatrix(A *descriptor, S *transform, Mt *attachmentMatrix, Mt *out)
{
    V loc;
    Mt mc, m8, m4;
    s16 vv[4];
    s32 r7;
    loc = Curve_EvaluateVector(descriptor, transform->positionWhole);
    switch (descriptor->type) {
    default:
        if (Map_IsLoaded()) {
            s16 sx, sy, sz;
            Map_ProjectTileSurfacePosition(&sx, &sy, &sz, 7, 7);
            loc.x = (s32)((u32)loc.x + (u32)((sx * 0x1000) / 100));
            loc.y = (s32)((u32)loc.y - (u32)((sy * 0x1000) / 100));
            loc.z = _dfix(_dflt(loc.z) + 128.0 * (0.2 * _dflt(sz)));
        }
        MTX_Identity44_(out);
        FIN;
    case 6:
    L_6:
        if (DualScreen3D_IsEnabled() == 0) {
            s16 sx, sy;
            Map_GetViewPosition(&sx, &sy);
            loc.x = (s32)((u32)loc.x + (u32)(((sx + 0x80) * 0x1000) / 100));
            loc.y = (s32)((u32)loc.y - (u32)(((sy + 0x60) * 0x1000) / 100));
            loc.z = 0x14000;
        }
        FIN;
    case 7: {
        s16 sx, sy;
        Map_GetViewPosition(&sx, &sy);
        if (DualScreen3D_IsEnabled() == 0) goto L_6;
        loc.y = (s32)((u32)loc.y + (u32)(0x1eb8));
        FIN;
    }
    case 8:
        if (DualScreen3D_IsEnabled() == 0) goto L_6;
        {
            Mt *src = DualScreen3D_GetRenderState();
            loc.x = src->x;
            loc.y = src->y;
            loc.z = src->z;
            return 1;
        }
    case 5:
    L_5:
        if (Map_IsLoaded()) {
            u32 p = transform->f0f7, q;
            s16 vx, vy, vz;
            if (p == 0 && transform->f0f8 == 0) {
                p = gEfxCurrentInstance->f21c;
                q = gEfxCurrentInstance->f21d;
            } else {
                q = transform->f0f8;
            }
            Map_ProjectTileSurfacePosition(&vx, &vy, &vz, p, q);
            loc.x = (s32)((u32)loc.x + (u32)((vx * 0x1000) / 100));
            loc.y = (s32)((u32)loc.y - (u32)((vy * 0x1000) / 100));
            loc.z = _dfix(_dflt(loc.z) + 0.2 * _dflt(vz));
        }
        *out = *attachmentMatrix;
        ADD;
    case 9: {
        u8 n = descriptor->sub + 1;
        if (Map_IsLoaded()) {
            u8 p, q;
            s16 vx, vy, vz;
            Efx_GetAttachmentTilePosition(n, &p, &q);
            Map_ProjectTileSurfacePosition(&vx, &vy, &vz, p, q);
            loc.x = (s32)((u32)loc.x + (u32)((vx * 0x1000) / 100));
            loc.y = (s32)((u32)loc.y - (u32)((vy * 0x1000) / 100));
            loc.z = _dfix(_dflt(loc.z) + 0.2 * _dflt(vz));
        }
        *out = *attachmentMatrix;
        ADD;
    }
    case 1: {
        s32 r = Efx_GetAttachmentBattleSlot(transform->contextIndex);
        if (r == -1) goto L_924;
        r7 = Unit_GetByBattleSlot(r);
    }
    L_15c:
        if (r7 == 0) goto L_924;
        if (Map_IsLoaded()) {
            u8 *h = UnitActor_FindByUnit((u8 *)(Battle_GetContext() + 0x1b8 + 0x9c00), r7);
            u8 p, q;
            s8 q1 = 0, q0 = 0;
            s32 k = Unit_GetDirection(r7);
            if (h == 0) goto L_5;
            switch (descriptor->sub) {
            case 0:
                UnitActor_GetEffectAttachmentPosition(r7, vv);
                q1 = Unit_GetDataProperty(r7, 0x83);
                if ((u8)(k + 0xfe) <= 1) q1 = -q1;
                q0 = Unit_GetDataProperty(r7, 0x84);
                break;
            case 1:
                UnitActor_GetEffectiveTilePosition(h, &p, &q);
                Map_ProjectTileSurfacePosition(&vv[0], &vv[1], &vv[2], p, q);
                break;
            case 2:
                UnitActor_GetEffectiveRenderPositionByUnit(r7, vv);
                q1 = Unit_GetDataProperty(r7, 0x85);
                if ((u8)(k + 0xfe) <= 1) q1 = -q1;
                q0 = Unit_GetDataProperty(r7, 0x86);
                break;
            case 3:
                UnitActor_GetEffectiveRenderPositionByUnit(r7, vv);
                q1 = Unit_GetDataProperty(r7, 0x81);
                if ((u8)(k + 0xfe) <= 1) q1 = -q1;
                q0 = Unit_GetDataProperty(r7, 0x82);
                if (k == 1 || k == 3) q0 += 8;
                break;
            case 4:
                UnitActor_GetEffectiveRenderPositionByUnit(r7, vv);
                Curve_GetSharedAttachmentOffset(0, &q1, &q0);
                q1 *= -1;
                break;
            }
            {
                s16 x = vv[0];
                vv[0] = x - q1;
                vv[1] = vv[1] - q0;
                if (gEfxCurrentInstance->b3 || gEfxCurrentInstance->b4) {
                    s16 s30, s2e, s2c, s2a, s28, s26;
                    Map_ProjectWorldPosition(&s30, &s2e, &s2c, gEfxCurrentInstance->s21e, gEfxCurrentInstance->s220, gEfxCurrentInstance->s222);
                    Map_ProjectWorldPosition(&s2a, &s28, &s26, 0, 0, 0);
                    s30 -= s2a;
                    s2e -= s28;
                    s2c -= s26;
                    vv[0] += s30;
                    vv[1] += s2e;
                    vv[2] += s2c;
                }
            }
            loc.x = (s32)((u32)loc.x + (u32)((vv[0] * 0x1000) / 100));
            loc.y = (s32)((u32)loc.y - (u32)((vv[1] * 0x1000) / 100));
            loc.z = _dfix(_dflt(loc.z) + 128.0 * (0.2 * _dflt(vv[2])));
        }
        *out = *attachmentMatrix;
        if (descriptor->type == 1) {
            u32 t = 0;
            G *g = gEfxCurrentInstance;
            u32 b1 = g->b1;
            if (b1 == 0 && g->b2 == 0) {
                MTX_Identity44_(&mc);
            } else if (b1 != 0 && gEfxCurrentInstance->b2 == 0) {
                if (transform->resource->a7 == 1) {
                    MTX_Scale44_(&mc, -0x1000, 0x1000, 0x1000);
                } else {
                    { volatile SP *p = &gFxSinCosSecondQuadrantView; s32 v1 = p->b; s32 v0 = p->a; MTX_RotY44_(&mc, v0, v1); }
                    t = (u16)(transform->resource->a9 * 0xffff / 360);
                }
            } else if (b1 != 0 && gEfxCurrentInstance->b2 != 0) {
                if (transform->resource->a7 == 1) {
                    MTX_Scale44_(&mc, -0x1000, 0x1000, 0x1000);
                    { volatile s16 *p = gFxSinCosThirdQuadrantTailAndFourthQuadrantView; s32 v1 = p[0x7d]; s32 v0 = p[0x7c]; MTX_RotY44_(&m4, v0, v1); }
                    MTX_Concat44(&m4, &mc, &mc);
                    t = (u16)(transform->resource->ab * 0xffff / 360);
                } else {
                    { volatile SP *p = &gFxSinCosThirdQuadrantPrefixView; s32 v1 = p->b; s32 v0 = p->a; MTX_RotY44_(&mc, v0, v1); }
                    t = (u16)(transform->resource->aa * 0xffff / 360);
                }
            } else {
                { volatile s16 *p = gFxSinCosThirdQuadrantTailAndFourthQuadrantView; s32 v1 = p[0x7d]; s32 v0 = p[0x7c]; MTX_RotY44_(&mc, v0, v1); }
                t = (u16)(transform->resource->ab * 0xffff / 360);
            }
            {
                s32 k = ((u16)t >> 4) * 2;
                { volatile s16 *p = gFxSinCosFirstQuadrantView; s32 v1 = p[k + 1]; s32 v0 = p[k]; MTX_RotX44_(&m8, v0, v1); }
                MTX_Concat44(&mc, &m8, &mc);
                MTX_Concat44(out, &mc, out);
            }
        }
        ADD;
    case 2: {
        s32 r = func_02029dd8(transform->contextIndex);
        if (r == -1) goto L_924;
        r7 = Unit_GetByBattleSlot(r);
        goto L_15c;
    }
    case 3: {
        u8 cnt = 0;
        s32 i;
        u32 base;
        s32 minx;
        s16 maxx;
        s32 miny, maxy, maxz;
        s16 sx, sy, sz;
        base = Battle_GetContext();
        base += 0x1b8;
        i = cnt;
        goto L3c;
    L3b:
        {
            u8 *h = UnitActor_FindByUnit((u8 *)(base + 0x9c00), Unit_GetByBattleSlot(func_02029dd8(i)));
            if (h != 0) {
                u8 p, q;
                UnitActor_GetEffectiveTilePosition(h, &p, &q);
                Map_ProjectTileSurfacePosition(&sx, &sy, &sz, p, q);
                if (cnt++ == 0) {
                    minx = maxx = sx;
                    miny = maxy = sy;
                    maxz = sz;
                } else {
                    if (sx < minx) minx = sx;
                    else if (sx > maxx) maxx = sx;
                    if (sy < miny) miny = sy;
                    else if (sy > maxy) maxy = sy;
                    if (sz > maxz) maxz = sz;
                }
            }
        }
        i++;
    L3c:
        if ((u32)i < gEfxCurrentInstance->f1ef) goto L3b;
        sx = minx + (maxx - minx) / 2;
        sy = miny + (maxy - miny) / 2;
        sz = maxz;
        loc.x = (s32)((u32)loc.x + (u32)((sx * 0x1000) / 100));
        loc.y = (s32)((u32)loc.y + (u32)(((-sy) * 0x1000) / 100));
        loc.z = (s32)((u32)loc.z + (u32)(_dfix(0.2 * _dflt((s32)((u32)maxz << 7)))));
        *out = *attachmentMatrix;
        ADD;
    }
    case 11:
    case 12:
    case 14:
    case 18:
        goto L_924;
    }
L_924:
    if (transform->positionWhole != 0) {
        *out = *attachmentMatrix;
        ADD;
    }
    MI_CpuFill8(attachmentMatrix, 0, 0x40);
    MI_CpuFill8(out, 0, 0x40);
    return 0;
}
