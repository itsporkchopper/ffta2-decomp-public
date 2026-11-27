#include "types.h"
#define MINIT m->a[0] = 0x1000; m->a[1] = 0; m->a[2] = 0; m->a[3] = 0; m->a[4] = 0; m->a[5] = 0x1000; m->a[6] = 0; m->a[7] = 0; m->a[8] = 0; m->a[9] = 0; m->a[10] = 0x1000; m->a[11] = 0;
typedef struct { s32 x, y, z, w; } V;
typedef struct { s32 c[4]; } Row;
typedef struct { s32 a[12]; s32 x, y, z, w; s32 p0, p1; u8 cacheValid : 1; } M;
typedef struct { u8 pad[0x3c]; u8 type; u8 sub; u8 f3e : 1; } A;
typedef struct { u8 pad[0xf0]; s32 positionWhole; u8 pad2[2]; s8 contextIndex; u8 f0f7; u8 f0f8; } S;
typedef struct {
    u8 pad[0x1ef]; u8 f1ef; u8 pad2[0x2c]; u8 f21c; u8 f21d;
    s16 s21e, s220, s222; u32 p224;
    u32 pad228 : 3; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1;
} G;
extern G *gEfxCurrentInstance;
extern V Curve_EvaluateVector(A *a, s32 b);
extern s32 Map_IsLoaded(void);
extern void Map_ProjectTileSurfacePosition(s16 *a, s16 *b, s16 *c, u8 d, u8 e);
extern void Map_GetTileSurfaceWorldPosition(s16 *a, s16 *b, s16 *c, u8 d, u8 e);
extern void Map_ProjectWorldPosition(s16 *a, s16 *b, s16 *c, s32 d, s32 e, s32 f);
extern s32 DualScreen3D_IsEnabled(void);
extern void Map_GetViewPosition(s16 *a, s16 *b);
extern M *DualScreen3D_GetRenderState(void);
extern s32 Efx_GetAttachmentBattleSlot(s32 a);
extern s32 func_02029dd8(s32 a);
extern s32 Unit_GetByBattleSlot(s32 a);
extern s32 Battle_GetContext(void);
extern double _dflt(s32 a);
extern s32 _dfix(double d);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 Unit_GetDirection(s32 a);
extern void UnitActor_GetEffectAttachmentPosition(s32 a, s16 *v);
extern void UnitActor_GetEffectiveRenderPositionByUnit(s32 a, s16 *v);
extern s8 Unit_GetDataProperty(s32 a, s32 b);
extern void UnitActor_GetEffectiveTilePosition(u8 *h, u8 *a, u8 *b);
extern void Curve_GetSharedAttachmentOffset(s32 i, s8 *a, s8 *b);
extern void Efx_GetAttachmentTilePosition(s32 a, u8 *b, u8 *c);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void MTX_Identity44_(void *p);

#pragma opt_lifetimes off
#define TAIL out->x += m->x; out->y += m->y; out->z += m->z; return 1
s32 Curve_EvaluateAttachedPositionCore(A *descriptor, S *transform, M *m, V *out)
{
    s16 vv[4];
    s32 r7;
    s32 contextIndex;
    s32 curvePosition;
    curvePosition = transform->positionWhole;
    contextIndex = transform->contextIndex;
    *out = Curve_EvaluateVector(descriptor, curvePosition);
    switch (descriptor->type) {
    default:
        if (Map_IsLoaded()) {
            s16 sx, sy, sz;
            Map_ProjectTileSurfacePosition(&sx, &sy, &sz, 7, 7);
            out->x += (sx << 12) / 100;
            out->y -= (sy << 12) / 100;
            out->z = _dfix(_dflt(out->z) + 128.0 * (0.2 * _dflt(sz)));
        }
        return 1;
    case 4:
        return 1;
    case 10:
        return 1;
    case 6:
    L_6:
        if (DualScreen3D_IsEnabled() == 0) {
            s16 sx, sy;
            Map_GetViewPosition(&sx, &sy);
            out->x += ((sx + 0x80) << 12) / 100;
            out->y -= ((sy + 0x60) << 12) / 100;
            out->z = 0x14000;
        }
        return 1;
    case 7:
        if (DualScreen3D_IsEnabled() == 0) goto L_6;
        out->y += 0x1eb8;
        return 1;
    case 8:
        if (DualScreen3D_IsEnabled() == 0) goto L_6;
        {
            M *src = DualScreen3D_GetRenderState();
            s32 j;
            s32 i = 0;
            s32 z = 0;
            goto C1;
        B1:
            j = z;
            goto C2;
        B2:
            ((Row *)m)[i].c[j] = ((Row *)src)[i].c[j];
            j++;
        C2:
            if (j < 4) goto B2;
            i++;
        C1:
            if (i < 4) goto B1;
            TAIL;
        }
    case 5:
    L_5:
        if (m->cacheValid == 0 || gEfxCurrentInstance->b3 == 1) {
            if (Map_IsLoaded()) {
                u32 p = transform->f0f7, q;
                s16 vx, vy, vz, tx, ty, tz;
                if (p == 0 && transform->f0f8 == 0) {
                    p = gEfxCurrentInstance->f21c;
                    q = gEfxCurrentInstance->f21d;
                } else {
                    q = transform->f0f8;
                }
                if (gEfxCurrentInstance->b3 || gEfxCurrentInstance->b4) {
                    Map_GetTileSurfaceWorldPosition(&tx, &ty, &tz, p, q);
                    tx += gEfxCurrentInstance->s21e;
                    ty += gEfxCurrentInstance->s220;
                    tz += gEfxCurrentInstance->s222;
                    Map_ProjectWorldPosition(&vx, &vy, &vz, tx, ty, tz);
                } else {
                    Map_ProjectTileSurfacePosition(&vx, &vy, &vz, p, q);
                }
                MINIT;
                m->x = (vx << 12) / 100;
                m->y = ((-vy) << 12) / 100;
                m->z = _dfix(0.2 * _dflt(vz << 7));
                m->w = 0x1000;
                m->cacheValid = 1;
            }
        }
        TAIL;
    case 9:
        if (m->cacheValid == 0 || gEfxCurrentInstance->b3 == 1) {
            u8 n = descriptor->sub + 1;
            if (Map_IsLoaded()) {
                u8 p, q;
                s16 vx, vy, vz, tx, ty, tz;
                Efx_GetAttachmentTilePosition(n, &p, &q);
                if (gEfxCurrentInstance->b3 || gEfxCurrentInstance->b4) {
                    Map_GetTileSurfaceWorldPosition(&tx, &ty, &tz, p, q);
                    tx += gEfxCurrentInstance->s21e;
                    ty += gEfxCurrentInstance->s220;
                    tz += gEfxCurrentInstance->s222;
                    Map_ProjectWorldPosition(&vx, &vy, &vz, tx, ty, tz);
                } else {
                    Map_ProjectTileSurfacePosition(&vx, &vy, &vz, p, q);
                }
                MINIT;
                m->x = (vx << 12) / 100;
                m->y = ((-vy) << 12) / 100;
                m->z = _dfix(0.2 * _dflt(vz << 7));
                m->w = 0x1000;
                m->cacheValid = 1;
            }
        }
        TAIL;
    case 1: {
        s32 r = Efx_GetAttachmentBattleSlot(contextIndex);
        if (r == -1) goto L_bd8;
        r7 = Unit_GetByBattleSlot(r);
    }
    L_5a8:
        if (m->cacheValid == 0 || gEfxCurrentInstance->b3 == 1 || descriptor->f3e == 1) {
            if (Map_IsLoaded()) {
                u8 *h = UnitActor_FindByUnit((u8 *)(Battle_GetContext() + 0x1b8 + 0x9c00), r7);
                u8 p, q;
                s8 q1 = 0, q0 = 0;
                s32 neg = -1;
                s32 k = Unit_GetDirection(r7);
                if (h == 0) goto L_5;
                switch (descriptor->sub) {
                case 0:
                    UnitActor_GetEffectAttachmentPosition(r7, vv);
                    q1 = Unit_GetDataProperty(r7, 0x83);
                    if ((u8)(k + 0xfe) <= 1) q1 = -q1;
                    q0 = Unit_GetDataProperty(r7, 0x84);
                    break;
                case 1: {
                    UnitActor_GetEffectiveTilePosition(h, &p, &q);
                    Map_ProjectTileSurfacePosition(&vv[0], &vv[1], &vv[2], p, q);
                    break;
                }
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
                    G *g = gEfxCurrentInstance;
                    if (g->b5 == 1) q1 = -q1;
                    vv[0] = x - q1;
                    vv[1] = vv[1] - q0;
                    if (g->b3 || g->b4) {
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
                MINIT;
                m->x = (vv[0] << 12) / 100;
                m->y = ((-vv[1]) << 12) / 100;
                m->z = _dfix(128.0 * (0.2 * _dflt(vv[2])));
                m->w = 0x1000;
            }
            m->cacheValid = 1;
        }
        TAIL;
    case 2: {
        s32 r = func_02029dd8(contextIndex);
        if (r == -1) goto L_bd8;
        r7 = Unit_GetByBattleSlot(r);
        goto L_5a8;
    }
    case 3:
        if (m->cacheValid == 0) {
            u8 cnt = 0;
            s32 i;
            s32 base;
            s32 minx; s16 maxx; s32 miny, maxy, maxz;
            s16 sx, sy, sz;
            base = Battle_GetContext();
            base += 0x1b8;
            i = 0;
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
            MINIT;
            m->x = (sx << 12) / 100;
            m->y = ((-sy) << 12) / 100;
            m->z = _dfix(0.2 * _dflt(maxz << 7));
            m->w = 0x1000;
            m->cacheValid = 1;
        }
        TAIL;
    case 11:
        return 0;
    }
L_bd8:
    if (curvePosition != 0) {
        TAIL;
    }
    MI_CpuFill8(m, 0, 0x40);
    return 0;
}
