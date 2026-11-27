#include "types.h"

typedef struct {
    u8 b0, b1, b2, b3;
    u8 pad4[0xa];
    u16 he;
    u8 pad10[0xc];
    u8 b1c, b1d, b1e, b1f;
    u8 pad20[4];
} L;
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 b3;
    u8 pad4[0x1a - 4];
    u8 b1a;
    u8 pad1b[0x3a - 0x1b];
    u8 f0 : 1;
    u8 f1 : 1;
    u8 pad3b[0x3c - 0x3b];
} Q;
typedef struct { u8 pad[0x1a]; u8 b1a; } T;

extern Q *ResourceLoad_GetEntryTemplateData(void);
extern void MI_CpuFill8(void *d, s32 v, u32 n);
extern void Unit_BuildPlacementConfigFromEventTemplate(L *l, Q *q);
extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);
extern u32 UnitRoster_CalculateBiasedGrowthAverage(u32 a);
extern u32 Unit_AdjustGeneratedGrowthStage(u32 a, u32 b);
extern s32 Unit_FindOrCreateAndPlaceFromConfig(L *l);
extern void Unit_LearnTemplateAbilities(s32 p, Q *q);
extern void Unit_ApplyEventTemplateBattleState(s32 p, Q *q, s32 n);
extern u8 *Unit_GetProperty(s32 p, s32 k);
extern u8 *Battle_GetContext(void);
extern void UnitActor_GetOrCreateDefault(u8 *a, s32 p);
extern void UnitActor_SetAlphaByUnit(s32 p, s32 k);
extern s32 UnitRoster_CreateUnit(L *l);

static inline BOOL chk(s32 p, u32 m)
{
    return ((u32)Unit_GetProperty(p, 8) & m) != 0;
}

s32 Unit_FindOrCreateFromEventTemplate(s32 a, u32 b, u32 c, u32 d, u8 e)
{
    Q *base;
    Q *q;
    L l;
    L *lp;
    s32 fl;
    s32 g;
    s32 p;
    u32 h;
    T *t;

    base = ResourceLoad_GetEntryTemplateData();
    fl = 0;
    if (base == 0) {
        return fl;
    }
    q = base + a;
    if ((b & 0xc0) != 0) {
        fl = 1;
    }
    b &= 0x3f;
    MI_CpuFill8(&l, 0, 0x24);
    lp = &l;
    Unit_BuildPlacementConfigFromEventTemplate(lp, q);
    if (b == 0) {
    l.b1c = c;
    l.b1d = d;
    l.b1e = e;
    l.b1f = q->f1 ? 2 : 1;
    if (UnitData_GetProperty(0, lp->b1, 0x8c) != 0) {
        l.b1f = 4;
    }
    lp->he = q->f0 ? 2 : 0;
    switch (l.b1f) {
    case 1:
        lp->he |= 1;
        break;
    case 2:
        lp->he |= 4;
        break;
    case 4:
        lp->he |= 0x20;
        break;
    }
    lp->b3 = UnitRoster_CalculateBiasedGrowthAverage(lp->he);
    if (lp->b3 < q->b2) lp->b3 = q->b2;
    if (lp->b3 > q->b3) lp->b3 = q->b3;
    if (q->b2 != q->b3) {
        lp->b3 = Unit_AdjustGeneratedGrowthStage(lp->b3, lp->he);
    }
    p = Unit_FindOrCreateAndPlaceFromConfig(&l);
    Unit_LearnTemplateAbilities(p, q);
    Unit_ApplyEventTemplateBattleState(p, q, a);
    g = 0;
    if (chk(p, 0x20)) {
        if (chk(p, 0x80)) {
            g = 1;
        }
    }
    if (g == 0) {
        UnitActor_GetOrCreateDefault(Battle_GetContext() + 0x1b8 + 0x9c00, p);
    }
    if (fl != 0) {
        UnitActor_SetAlphaByUnit(p, 0);
        t = (T *)Unit_GetProperty(p, 1);
        if ((b & 0x40) != 0 && t != 0) {
            t->b1a |= 1;
        }
    }
    } else {
        lp->b3 = UnitRoster_CalculateBiasedGrowthAverage(0);
        if (lp->b3 < q->b2) lp->b3 = q->b2;
        if (lp->b3 > q->b3) lp->b3 = q->b3;
        p = UnitRoster_CreateUnit(lp);
        Unit_LearnTemplateAbilities(p, q);
    }
    return p;
}
