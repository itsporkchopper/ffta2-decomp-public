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
extern D gBattleEffectActorPaletteRefreshRequestStorage;
extern struct {
    u8 pad[0x1ef];
    u8 n;
} *gEfxCurrentInstance;

extern s32 Battle_GetContext(void);
extern C *BattleEffect_FindActorPaletteRecord(S *, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern u32 Curve_EvaluateColorChannels(void *, u32);
extern void Curve_EvaluateVector(void *, void *, u32);
extern s32 Efx_GetAttachmentBattleSlot(s32);
extern s32 func_02029dd8(s32);
extern s32 Unit_GetByBattleSlot(s32);
extern u32 UnitActor_FindByUnit(void *, u32);
extern void BattleEffect_ApplyActorColorRotationAndScale(O *, S *, u32, s32);
extern void BattleEffect_ApplyPaletteOffsetsAndActorTransforms(O *, S *, C *, u32, u32, u32);

#pragma opt_strength_reduction off
void BattleEffect_UpdateActorPaletteAndTransforms(S *s)
{
    volatile u32 dead;
    u32 ib0;
    u32 ib4;
    u32 ib5;
    u32 ib6;
    u32 va;
    u32 zb;
    u32 vb;
    O *o;
    u32 cg;
    u32 yb;
    u32 ic;
    s32 col;
    u8 *g;
    u32 za;
    C *e;
    C *eb;
    u32 cb;
    u32 ya;
    Q t1, t2;
    Q *qp;
    u32 cr;
    u32 v;
    u32 xb;
    u32 xa_0;
    u32 xa_1;
    u32 xa_2;
    u32 xa_3;
    u32 lp_4;
    void *pn;
    u32 ia_5;
    u32 xa_5;
    u32 ia_6;
    u32 xa_6;
    u32 z7;
    u32 z8;
    u32 xa_7;
    u32 xa_8;
    g = (u8 *)Battle_GetContext();
    o = s->f10;
    if (gBattleEffectActorPaletteRefreshRequestStorage.f0 != 0) {
        if (o->f_fd == 1 && o->f_fc == 2) {
            e = BattleEffect_FindActorPaletteRecord(s, gBattleEffectActorPaletteRefreshRequestStorage.f8);
            if (e != 0) MI_CpuCopy8((void *)gBattleEffectActorPaletteRefreshRequestStorage.fc, e->f4, gBattleEffectActorPaletteRefreshRequestStorage.f10);
            gBattleEffectActorPaletteRefreshRequestStorage.f0 = 0;
        }
    }
    if (o->b1 == 0) {
        v = Curve_EvaluateColorChannels((u8 *)o + 0xb8, s->f28);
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
    Curve_EvaluateVector(&t1, (u8 *)o + 0x50, s->f28);
    qp = &s->q1f8;
    *qp = t1;
    s->q1f8.c = (u16)s->q1f8.c;
    Curve_EvaluateVector(&t2, (u8 *)o + 0x84, s->f28);
    qp = &s->q208;
    *qp = t2;

    if (o->f_fd == 0) {
        switch (o->f_fc) {
        case 0:
            xa_0 = *(u32 *)(g + 0xc358);
            goto c0;
        b0:
            BattleEffect_ApplyActorColorRotationAndScale(o, s, xa_0, col);
            xa_0 = *(u32 *)xa_0;
        c0:
            if (xa_0 != 0) goto b0;
            return;
        case 1:
            xa_1 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
            if (xa_1 == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(o, s, xa_1, col);
            return;
        case 2:
            xa_2 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
            if (xa_2 == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(o, s, xa_2, col);
            return;
        case 3:
            xa_3 = Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b));
            ya = func_02029dd8(*(s8 *)(s->f4 + 0x10b));
            xa_3 = Unit_GetByBattleSlot(xa_3);
            ya = Unit_GetByBattleSlot(ya);
            xa_3 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, xa_3);
            ya = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, ya);
            if (xa_3 == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(o, s, xa_3, col);
            if (ya == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(o, s, ya, col);
            return;
        case 4:
            za = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
            lp_4 = *(u32 *)(g + 0xc358);
            goto c4;
        b4:
            if (lp_4 == za) {
                lp_4 = *(u32 *)lp_4;
                goto c4;
            }
            pn = &gEfxCurrentInstance;
            ic = 0;
            goto ci4;
        bi4:
            va = Unit_GetByBattleSlot(func_02029dd8(ic));
            if (va == 0) {
                ic = (*(struct { u8 pad[0x1ef]; u8 n; } **)pn)->n;
                goto ei4;
            }
            if (lp_4 == UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, va)) goto ei4;
            ic++;
        ci4:
            if (ic < (*(struct { u8 pad[0x1ef]; u8 n; } **)pn)->n) goto bi4;
        ei4:
            if (ic < (*(struct { u8 pad[0x1ef]; u8 n; } **)pn)->n) {
                lp_4 = *(u32 *)lp_4;
                goto c4;
            }
            BattleEffect_ApplyActorColorRotationAndScale(o, s, lp_4, col);
            lp_4 = *(u32 *)lp_4;
        c4:
            if (lp_4 != 0) goto b4;
            return;
        case 5:
            ia_5 = 0;
            goto c5;
        b5:
            xa_5 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(func_02029dd8(ia_5)));
            if (xa_5 == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(o, s, xa_5, col);
            ia_5++;
        c5:
            if (ia_5 < gEfxCurrentInstance->n) goto b5;
            return;
        case 6:
            xa_6 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
            if (xa_6 == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(o, s, xa_6, col);
            ia_6 = 0;
            goto c6;
        b6:
            xa_6 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(func_02029dd8(ia_6)));
            if (xa_6 == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(o, s, xa_6, col);
            ia_6++;
        c6:
            if (ia_6 < gEfxCurrentInstance->n) goto b6;
            return;
        case 7:
            z7 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
            xa_7 = *(u32 *)(g + 0xc358);
            goto c7;
        b7:
            BattleEffect_FindActorPaletteRecord(s, xa_7);
            if (xa_7 != z7) BattleEffect_ApplyActorColorRotationAndScale(o, s, xa_7, col);
            xa_7 = *(u32 *)xa_7;
        c7:
            if (xa_7 != 0) goto b7;
            return;
        case 8:
            z8 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
            xa_8 = *(u32 *)(g + 0xc358);
            goto c8;
        b8:
            BattleEffect_FindActorPaletteRecord(s, xa_8);
            if (xa_8 != z8) BattleEffect_ApplyActorColorRotationAndScale(o, s, xa_8, col);
            xa_8 = *(u32 *)xa_8;
        c8:
            if (xa_8 != 0) goto b8;
            return;
        }
    } else {
    if (o->f_fd != 1) return;
    cb = col & 0x1f;
    cg = (u8)((col & 0x3e0) >> 5);
    cr = (u8)((col & 0x7c00) >> 10);
    switch (o->f_fc) {
    case 0:
        ib0 = 0;
        goto d0c;
    d0b:
        eb = &s->e[ib0];
        if (eb->f0 == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
        ib0++;
    d0c:
        if (ib0 < 0x12) goto d0b;
        return;
    case 1:
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
        if (xb == 0) return;
        eb = BattleEffect_FindActorPaletteRecord(s, xb);
        if (eb == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
        return;
    case 2:
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
        if (xb == 0) return;
        eb = BattleEffect_FindActorPaletteRecord(s, xb);
        if (eb == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
        return;
    case 3:
        xb = Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b));
        yb = func_02029dd8(*(s8 *)(s->f4 + 0x10b));
        xb = Unit_GetByBattleSlot(xb);
        yb = Unit_GetByBattleSlot(yb);
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, xb);
        yb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, yb);
        if (xb == 0) return;
        eb = BattleEffect_FindActorPaletteRecord(s, xb);
        if (eb == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
        if (yb == 0) return;
        eb = BattleEffect_FindActorPaletteRecord(s, yb);
        if (eb == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
        return;
    case 4:
        zb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
        xb = *(u32 *)(g + 0xc358);
        goto e4c;
    e4b:
        if (xb == zb) {
            xb = *(u32 *)xb;
            goto e4c;
        }
        ib4 = 0;
        goto e4ic;
    e4ib:
        vb = Unit_GetByBattleSlot(func_02029dd8(ib4));
        if (xb == UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, vb)) goto e4ie;
        ib4++;
    e4ic:
        if (ib4 < gEfxCurrentInstance->n) goto e4ib;
    e4ie:
        if (ib4 < gEfxCurrentInstance->n) {
            xb = *(u32 *)xb;
            goto e4c;
        }
        eb = BattleEffect_FindActorPaletteRecord(s, xb);
        if (eb == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
        xb = *(u32 *)xb;
    e4c:
        if (xb != 0) goto e4b;
        return;
    case 5:
        ib5 = 0;
        goto e5c;
    e5b:
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(func_02029dd8(ib5)));
        if (xb == 0) return;
        eb = BattleEffect_FindActorPaletteRecord(s, xb);
        if (eb == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
        ib5++;
    e5c:
        if (ib5 < gEfxCurrentInstance->n) goto e5b;
        return;
    case 6:
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
        if (xb == 0) return;
        eb = BattleEffect_FindActorPaletteRecord(s, xb);
        if (eb == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
        ib6 = 0;
        goto e6c;
    e6b:
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(func_02029dd8(ib6)));
        if (xb == 0) return;
        eb = BattleEffect_FindActorPaletteRecord(s, xb);
        if (eb == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
        ib6++;
    e6c:
        if (ib6 < gEfxCurrentInstance->n) goto e6b;
        return;
    case 7:
        zb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(s->f4 + 0x10b))));
        xb = *(u32 *)(g + 0xc358);
        g = (u8 *)zb;
        goto e7c;
    e7b:
        if (xb == (u32)g) goto e7n;
        eb = BattleEffect_FindActorPaletteRecord(s, xb);
        if (eb == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
    e7n:
        xb = *(u32 *)xb;
    e7c:
        if (xb != 0) goto e7b;
        return;
    case 8:
        zb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(func_02029dd8(*(s8 *)(s->f4 + 0x10b))));
        xb = *(u32 *)(g + 0xc358);
        g = (u8 *)zb;
        goto e8c;
    e8b:
        if (xb == (u32)g) goto e8n;
        eb = BattleEffect_FindActorPaletteRecord(s, xb);
        if (eb == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(o, s, eb, cb, cg, cr);
    e8n:
        xb = *(u32 *)xb;
    e8c:
        if (xb != 0) goto e8b;
        return;
    }
    }
}
