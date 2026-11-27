#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct Ent {
    struct Ent *next; u8 pad4[0xc]; u32 f10; u32 pad14; u32 f18; u32 f1c; u32 f20;
    u16 f24; s16 f26; s16 f28; s16 f2a; s16 f2c; s16 f2e; u8 pad30[0x18];
} Ent;
typedef struct { Ent *head; s16 f4; s16 cnt; Ent ent[1]; } L;
typedef struct Nd { struct Nd *next; u8 pad[0xc]; u16 f10; } Nd;
typedef struct { Nd *head; } H;
typedef struct { u32 f0; u8 f4; u8 f5; u8 p6[4]; u16 fa; } A;
typedef struct {
    u32 f0; u32 f4; u32 f8; u16 fc; u16 fe; u8 f10; u8 f11; u8 f12; u8 f13; u32 f14;
    u32 a : 1; u32 b : 1; u32 c : 1; u32 d : 1; u32 e : 1; u32 pad : 4; u32 f : 1;
} T;

extern L *Battle_GetCurrentAiActionList(A *a);
extern H *Battle_GetCurrentAiAbilityList(A *a);
extern s32 Unit_GetMaximumListedAbilityCost(u32 a, H *h);
extern Ent *List_Remove(Ent *h, Ent *e);
extern s32 Unit_TestFlag(u32 o, u32 n);
extern s32 func_020670c8(u32 o);
extern s32 func_020670e4(u32 o);
extern u32 *Battle_GetUnitTable(void);
extern u32 Unit_GetProperty(u32 o, u32 n);
extern u32 Unit_GetBattleSlotProperty(u32 o, u32 n);
extern u32 func_02062228(u32 e, u32 o);
extern u32 Rand_NextU32(u32 a);
extern u32 Unit_GetSecondBattleRelationPartner(u32 o);
extern Ent *Battle_FindAiAbilityUnitRecordInList(L *l, u32 id, u32 o);
extern s32 List_ContainsNode(Ent *h, Ent *e);
extern Ent *List_Prepend(Ent *h, Ent *e);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 Battle_GetContext(void);
extern u32 Battle_CalculateAbilityEffectResults(void *buf, T *t);
extern u32 BattleResult_CalculateOutcomeFlags(void *buf, u32 n, u32 f);
extern s32 func_020c66d8(void *buf, u32 n);
extern s32 Unit_HasRecordedZeroHitChance(u32 o);
extern u16 BattleResult_CalculateAverageHitChance(void *buf, u32 n);
extern void Battle_ExcludeAiReflectedAbilityTarget(A *a, Ent *e, u32 r);
extern void Battle_ApplyAiReactionAbilityFlags(A *a, Ent *e, u32 r, void *buf, u32 n);
extern s32 Ability_IsKindTen(u32 id);
extern void Battle_AccumulateAiEvaluationMasks(Ent *e, void *buf, u32 n);
extern void BattleResult_SumTargetValueChanges(void *buf, u32 n, s16 *x, s16 *y);
extern void func_020c6660(A *a, Ent *e, u32 r, u32 f);
extern s32 abs(s32 v);
extern u32 _u32_div_f(u32 numerator, u32 denominator);

extern s32 Ability_UsesNegatedTargetValueForAiSelfEvaluation(u32 id);
extern void BattleResult_SumSelfValueChanges(void *buf, u32 n, s16 *x, s16 *y);
extern s32 Ability_UsesDiamondTargetingExceptAdjacentCase(u32 id);
extern s32 Battle_TestAiAbilityTargetPositions(A *a, u32 o, u32 x, u32 y, u32 id);
extern u32 Battle_GetAiAbilityEvaluationFlags(A *a);
extern s32 func_02046e88(u32 id);
extern s16 List_Count(Ent *h);
extern s32 BattleResult_AreOutcomeFlagsAllowedForAiTarget(u32 v);
extern void func_02067100(u32 o, u32 v);

static inline BOOL fl(u32 o, u32 n, u32 m) { return (Unit_GetProperty(o, n) & m) != 0; }
s16 Battle_BuildAiActionCandidatesForUnits(A *a, u32 b, u32 c, u32 d, u32 e)
{
    s32 m;
    H *h;
    s32 sv;
    u16 id;
    u32 a0;
    u8 c4;
    long k;
    s16 rv;
    s32 rv2;
    s32 fx;
    s32 w;
    s32 w2;
    s32 sb;
    Ent *en;
    Nd *nd;
    u8 buf[0xb0];
    L *l;
    T t;
    u32 r7;
    u32 o;
    u32 r9;
    u32 r4;
    s32 t1;
    u32 v4c;
    u32 x48;
    u8 c5;
    u32 x44;

    l = Battle_GetCurrentAiActionList(a);
    h = Battle_GetCurrentAiAbilityList(a);
    m = Unit_GetMaximumListedAbilityCost(a->f0, h);
    goto c0;
b0:
    { Ent *hh = ((volatile L *)l)->head; l->head = List_Remove(hh, hh); }
c0:
    if (l->head != 0) goto b0;
    if (Unit_TestFlag(a->f0, 0x1d) == 0 && Unit_TestFlag(a->f0, 0xa) == 0) fx = 1; else fx = 0;
    if (fx != 0) {
        fx = func_020670c8(a->f0);
        if (func_020670e4(a->f0) != 0) fx = 0;
    }
    k = 0;
    goto ck;
bk:
    if (Battle_GetUnitTable()[k] == 0) goto nk;
    if (fl(Battle_GetUnitTable()[k], 8, 0x20)) goto nk;
    o = Battle_GetUnitTable()[k];
    r4 = 0;
    r9 = func_02062228(*(volatile u32 *)&e, o);
    if (c != 0) r9 ^= 1;
    if (d != 0) {
        if (Rand_NextU32(0) % 100 > 0x32) r9 = 1; else r9 = 0;
    }
    if ((b & 2) && r9 != 0) r4 = 1;
    if (b & 1) { if (r9 == 0) r4 = 1; }
    if (b & 0x10) { if (fl(o, 8, 4)) r4 = 0; }
    if (b & 0x20) { u32 q = Unit_GetSecondBattleRelationPartner(a->f0); if (q != o) r4 = 0; }
    if (r4 == 0) goto nk;
    nd = h->head;
    goto cnd;
bnd:
    en = Battle_FindAiAbilityUnitRecordInList(l, nd->f10, o);
    if (en != 0) {
        if (en->f20 & 8) goto nnd;
        if (List_ContainsNode(l->head, en) != 0) goto nnd;
        if (en->f18 == 0) goto nnd;
        l->head = List_Prepend(l->head, en);
        goto nnd;
    }
    en = &l->ent[l->cnt];
    MI_CpuFill8(en, 0, 0x48);
    MI_CpuFill8(&t, 0, 0x1c);
    x44 = Unit_GetBattleSlotProperty(o, 0x2f);
    x48 = Unit_GetBattleSlotProperty(o, 0x2e);
    c5 = a->f5;
    c4 = a->f4;
    a0 = a->f0;
    id = nd->f10;
    v4c = Battle_GetContext();
    MI_CpuFill8(&t, 0, 0x1c);
    t.f0 = v4c;
    t.f4 = a0;
    t.f8 = o;
    t.fc = id;
    t.fe = id;
    t.f10 = c4;
    t.f11 = c5;
    t.f12 = x48;
    t.f13 = x44;
    t.f14 = 0x1000;
    t.a = 1;
    t.b = 0;
    t.c = 0;
    t.d = 0;
    t.e = 0;
    t.f = 1;
    r7 = Battle_CalculateAbilityEffectResults(buf, &t);
    en->f10 = o;
    en->f24 = nd->f10;
    en->f20 = (r9 != 0) ? 1 : 0;
    if (r7 == 0) {
        en->f20 |= 0x208;
        en->f18 = 0;
        goto inc;
    }
    en->f1c = BattleResult_CalculateOutcomeFlags(buf, r7, 1);
    sv = func_020c66d8(buf, r7);
    if (fx == 0) {
        en->f18 = en->f1c;
    } else {
        en->f18 = BattleResult_CalculateOutcomeFlags(buf, r7, (Unit_HasRecordedZeroHitChance(o) != 0 && r9 != 0) ? 0 : 1);
    }
    en->f26 = BattleResult_CalculateAverageHitChance(buf, r7);
    if (en->f26 == 0) {
        if (Unit_HasRecordedZeroHitChance(o) != 0) en->f20 |= 0x100;
    }
    if (fx != 0 || r9 == 0) {
        Battle_ExcludeAiReflectedAbilityTarget(a, en, r9);
        Battle_ApplyAiReactionAbilityFlags(a, en, r9, buf, r7);
    }
    if (Ability_IsKindTen(en->f24) == 0 && en->f18 == 0) en->f20 |= 0x100;
    if (en->f18 == 0 && Ability_IsKindTen(en->f24) == 0) goto inc;
    Battle_AccumulateAiEvaluationMasks(en, buf, r7);
    BattleResult_SumTargetValueChanges(buf, r7, &en->f28, &en->f2a);
    func_020c6660(a, en, r9, fx);
    rv = en->f28;
    if (rv < 0) {
        sb = Unit_GetProperty(o, 0x1d);
        w = sb + abs(rv);
        if (w < 0) {
            w = 0;
        } else if ((u32)w > Unit_GetProperty(o, 0x1e)) {
            w = Unit_GetProperty(o, 0x1e);
        }
        en->f28 = -(w - (s32)Unit_GetProperty(o, 0x1d));
        if (en->f28 < 0) {
            en->f28 >>= 1;
            if (en->f28 == 0) en->f28 = -1;
        }
        t1 = _u32_div_f(100 * Unit_GetProperty(o, 0x1d), Unit_GetProperty(o, 0x1e));
        if (t1 > 0x37 && !(en->f18 & 0x80)) en->f20 |= 0x100;
    } else {
        sb = abs(rv);
        t1 = Unit_GetProperty(o, 0x1d) - (sb + sb / 2);
        if (t1 <= 0) en->f20 |= 0x80;
    }
    rv2 = en->f2a;
    if (rv2 < 0) {
        if (en->f10 == a->f0) {
            if (t1 < 0) t1 = 0;
            else if (t1 > m) t1 = m;
            en->f2a = -(t1 - m);
        } else {
            sb = Unit_GetProperty(o, 0x1f);
            w2 = sb + abs(rv2);
            if (w2 < 0) {
                w2 = 0;
            } else if ((u32)w2 > Unit_GetProperty(o, 0x20)) {
                w2 = Unit_GetProperty(o, 0x20);
            }
            en->f2a = -(w2 - m);
        }
        if (en->f2a < 0) {
            en->f2a >>= 1;
            if (en->f2a == 0) en->f2a = -1;
        }
    }
    if (en->f2a > 0) {
        if (Unit_GetProperty(o, 0x1f) == 0) en->f2a = 0;
    }
    if (en->f28 == 0 && en->f2a == 0) {
        if (!(en->f18 & 0xd0)) {
            if (en->f18 & 0x300) { en->f18 &= ~7; en->f18 &= ~0x300; }
        }
    }
    if (en->f26 == 0) {
        if (sv != 0 || r9 == 0) en->f20 |= 0x100;
    }
    if (Ability_UsesNegatedTargetValueForAiSelfEvaluation(en->f24) == 0) {
        BattleResult_SumSelfValueChanges(buf, r7, &en->f2c, &en->f2e);
    } else {
        en->f2c = -en->f28;
    }
    if (en->f2c > 0) {
        if ((s32)Unit_GetProperty(o, 0x1d) <= en->f2c) en->f20 |= 8;
    }
    if (a->f0 != o && Ability_UsesDiamondTargetingExceptAdjacentCase(en->f24) != 0) {
        u32 xx = Unit_GetBattleSlotProperty(o, 0x2e);
        u32 yy = Unit_GetBattleSlotProperty(o, 0x2f);
        if (Battle_TestAiAbilityTargetPositions(a, o, (u8)xx, (u8)yy, en->f24) == 0) en->f20 |= 0x40;
    }
    l->head = List_Prepend(l->head, en);
inc:
    l->cnt++;
nnd:
    nd = nd->next;
cnd:
    if (nd != 0) goto bnd;
nk:
    k++;
ck:
    if (k < 0x12) goto bk;
    if (Battle_GetAiAbilityEvaluationFlags(a) & 0x40) {
        Ent *x;
        x = l->head;
        goto cx;
    bx:
        if (x->f20 & 4) goto nx;
        if (func_02046e88(x->f24) == 0) goto nx;
        {
            Ent *f;
            s32 i;
            f = 0;
            i = 0;
            goto ci;
        bi:
            {
                Ent *y = &l->ent[i];
                i++;
                if (y->f24 == 0x31f && y->f10 == x->f10) f = y;
            }
        ci:
            if (i < l->cnt) goto bi;
            if (f != 0) {
                switch (x->f18 & 7) {
                case 1:
                    if ((f->f18 & 7) != 1) goto nx;
                    break;
                case 2:
                    if ((f->f18 & 7) != 2) goto nx;
                    break;
                default:
                    goto nx;
                }
            }
        }
        x->f20 |= 4;
    nx:
        x = x->next;
    cx:
        if (x != 0) goto bx;
    }
    l->f4 = List_Count(l->head);
    if ((*(u32 *)((u8 *)a + 0x11008) & 1) && !(a->fa & 0x10) && func_020670c8(a->f0) != 0) {
        func_02067100(a->f0, 1);
        if (l->cnt != 0) {
            k = 0;
            goto cy;
        by:
            {
                en = &l->ent[k];
                if (!(en->f20 & 8) && (en->f20 & 1)) {
                    if (BattleResult_AreOutcomeFlagsAllowedForAiTarget(en->f1c) == 0 && en->f1c == en->f18) {
                        func_02067100(a->f0, 0);
                        goto out;
                    }
                }
            }
            k++;
        cy:
            if (k < l->cnt) goto by;
        }
    }
out:
    return l->f4;
}
