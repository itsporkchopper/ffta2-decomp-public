#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_common_subs off

extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 Unit_GetNthWeapon(u32 a, u32 b);
extern s32 Ability_HasEffectOperation0F(u32 a);
extern s32 Battle_HasWeaponAttackAreaExpansion(u32 a, u32 b, u32 c);
extern u32 EventScript_ResolvePlacementTemplateIndex(u32 a);
extern u32 AbilityData_GetRecord(u32 a);
extern s32 Battle_CheckReactionAbilityFromUnitFlags(u32 a, u32 b, u32 c, u32 d, s32 e, s32 f, u32 g, void *h);
extern s32 Unit_TestFlagSafe(u32 w, u32 v);
extern s32 Unit_TestFlag(u32 o, s32 k);
extern void Unit_SetFlag(u32 a, u32 b, u32 c);
extern s32 Ability_HasBeyondUnitRelocationOperation(u32 a);
extern u32 BattleCalc_CallFunction(void *q, s32 n, s32 x, const void *tab, ...);
extern void Unit_RecordZeroHitChance(u32 a);
extern void func_020670a8(u32 a);
extern s32 UnitActor_TestPercentChance(u32 a, s32 probability);
extern void Unit_RecordReactionAbilityActivation(u32 a);
extern void func_0205d62c(void *a, u32 b);
extern void BitArray_Set(void *p, s32 i, s32 v);
extern u32 Unit_IsFlagFiveSet(u32 o);
extern s32 func_02063524(u32 o);
extern void func_02063574(u32 o);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern s32 BattleScript_CallEntryFunctionWithArguments(void *p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
extern s32 func_02062228(u32 a, u32 b);
extern u32 BattleResult_GetOutcomeFlags(void *a, s32 n);
extern void func_02066fd4(u32 a);
extern s32 BattleScript_CallUnitOutcomeHook(void *o, u32 id);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

extern const char gBattleEffectEligibilityArgumentFormat[];
extern const char gBattleEffectRetryEligibilityArgumentFormat[];
extern const char gBattleEffectHitChanceArgumentFormat[];
extern const char gBattleEffectValueArgumentFormat[];
extern const char gBattleEffectPreviewOperationArgumentFormat[];
extern const char gBattleEffectUnsuccessfulOperationArgumentFormat[];
extern const char gBattleEffectPrimaryOperationArgumentFormat[];
extern const char gBattleEffectRemainderOperationArgumentFormat[];
extern const char gBattleEffectUnitPairHookArgumentFormat[];
extern const char gBattleEffectCompletionHookArgumentFormat[];

typedef struct {
    u32 f0 : 1; u32 f1 : 1; u32 f2 : 1; u32 f3 : 1; u32 f4 : 1;
    u32 f5 : 1; u32 f6 : 1; u32 f7 : 1; u32 f8 : 1; u32 f9 : 1;
} Fb;
typedef struct {
    u8 *g;
    u32 o1;
    u32 o2;
    u16 id;
    u16 h0e;
    u8 b10;
    u8 b11;
    s8 s12;
    s8 s13;
    s32 scale;
    Fb fl;
} B;
typedef struct {
    u32 f0, f4, f8, fc;
    u32 p10[6];
    u32 f28;
} E;
typedef struct { u8 pad[0x20]; union { u32 f20; struct { u32 lo : 24; u32 b24 : 1; } s; } u; } V40;
typedef struct { u32 a, b, c; } Bf;

static inline s32 chk(u32 id)
{
    return (Unit_GetProperty(id, 8) & 0x20) != 0;
}

#define G32(off) (*(u32 *)(b->g + (off)))

s32 Battle_CalculateAbilityEffectResults(u8 *a, B *b)
{
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    E *r8;
    u32 r10;
    u8 *r11;
    Bf buf;
    u16 h;
    u32 o94;
    s32 mn;
    u8 *p8c;
    s32 n;
    s32 i;
    u32 v80;
    u32 v7c;
    s32 v78;
    u32 v74;
    u32 v70;
    u32 v6c;
    u32 v68;
    u32 v64;
    u32 v60;
    u32 v5c;
    u32 v58;
    u32 v54;
    u32 v50;
    u32 v4c;
    u32 v48;
    u32 v44;
    u32 v40p;
    u32 v3c;
    u32 v38;
    u32 v34;
    u32 v30;
    u32 ok;
    u8 *g;
    u32 v2c;
    u32 v28;
    u32 *p24;
    u32 v20;
    E *e1;
    u32 v18;
    s32 t;
    u32 mc;
    u32 hv;
    u32 m4;

    r5 = b->fl.f0;
    if (b->o1 != 0) {
        v54 = (u8)Unit_GetBattleSlotProperty(b->o1, 0x2e);
        v50 = (u8)Unit_GetBattleSlotProperty(b->o1, 0x2f);
    }
    if (b->o2 != 0) {
        v4c = (u8)Unit_GetBattleSlotProperty(b->o2, 0x2e);
        v48 = (u8)Unit_GetBattleSlotProperty(b->o2, 0x2f);
    }
    v38 = Unit_GetNthWeapon(b->o1, 0);
    h = n = 0;
    if (b->fl.f2 == 0) {
        *(u16 *)(b->g + 0xc400 + 0xae) = n;
        *(u32 *)(b->g + 0xc000 + 0x4a8) = (u32)a;
        *(u16 *)(b->g + 0xc400 + 0xac) = n;
    }
    if (chk(b->o2)) return 0;
    if (Ability_HasEffectOperation0F(b->id) != 0) {
        if (EventScript_ResolvePlacementTemplateIndex(0x7f) == 0xff) return 0;
    }
    v40p = AbilityData_GetRecord(b->id);
    v74 = 0;
    if (b->fl.f2 != 0) {
        v60 = v74;
    } else {
        r6 = b->o2;
        v60 = Battle_CheckReactionAbilityFromUnitFlags(b->o1, r6, b->b10, b->b11, b->s12, b->s13, b->h0e, &h);
    }
    v6c = 0;
    if (b->o2 != 0) v6c = Unit_TestFlagSafe(b->o2, 1);
    if (b->o1 != 0) Unit_TestFlagSafe(b->o1, 1);
    if (b->fl.f4) v18 = 1; else v18 = 0;
    v58 = Unit_TestFlag(r6, 0xe);
    i = 0;
    p8c = a + 4;
    r11 = a + 8;
    { s32 K = 999; mn = -K; }
    goto lcond;
lbody:
    v68 = v6c;
    r6 = b->o2;
    v70 = 0;
    *(u8 *)(b->g + 0xc000 + 0x4b3) = i;
    v64 = 0;
    v5c = 0;
    switch (i) {
    case 0:
        r10 = *(u8 *)(v40p + 0x10);
        r4 = *(u8 *)(v40p + 0x11);
        v80 = *(u8 *)(v40p + 0x12);
        v7c = *(u8 *)(v40p + 0x13);
        break;
    case 1:
        r10 = *(u8 *)(v40p + 0x14);
        r4 = *(u8 *)(v40p + 0x15);
        v80 = *(u8 *)(v40p + 0x16);
        v7c = *(u8 *)(v40p + 0x17);
        break;
    case 2:
        r10 = *(u8 *)(v40p + 0x18);
        r4 = *(u8 *)(v40p + 0x19);
        v80 = *(u8 *)(v40p + 0x1a);
        v7c = *(u8 *)(v40p + 0x1b);
        break;
    case 3:
        r10 = *(u8 *)(v40p + 0x1c);
        r4 = *(u8 *)(v40p + 0x1d);
        v80 = *(u8 *)(v40p + 0x1e);
        v7c = *(u8 *)(v40p + 0x1f);
        break;
    }
    if (r10 == 0) goto lexit;
    if (Battle_HasWeaponAttackAreaExpansion(b->o1, b->id, v38) != 0) r10 = 0xf;
    if (G32(0xc930) & 0x40000000) r10 = 0xf;
    if (r10 == 2) {
        if (r6 != 0) goto lnext;
    }
    if (r10 == 0xa) {
        if (b->fl.f2 == 0) goto lnext;
        r7 = n * 0x2c;
        r6 = b->o1;
        r8 = (E *)(a + r7);
        r8->f28 |= 0x10;
        v68 = 0;
    } else {
        if (b->fl.f2 != 0) goto lnext;
        r7 = n * 0x2c;
        r8 = (E *)(a + r7);
        r8->f28 &= ~0x10;
    }
    if (Ability_HasBeyondUnitRelocationOperation(b->id) != 0) Unit_SetFlag(r6, 0xe, 0);
    v78 = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 2, r10, gBattleEffectEligibilityArgumentFormat, b->o1, r6, b->id, r5);
    if (r5 != 0) {
        if (Ability_HasBeyondUnitRelocationOperation(b->id) != 0) Unit_SetFlag(r6, 0xe, v58);
    }
    if (r10 == 0x12 || r10 == 0x14 || r10 - 0x16 <= 1) {
        if (v18 != 0) v78 = 1;
    } else if (b->fl.f3 != 0) {
        if (v78 == 0 && r5 == 0) {
            v2c = Unit_TestFlagSafe(r6, 1);
            v44 = Unit_TestFlagSafe(r6, 2);
            if (v2c != 0 || v44 != 0) {
                Unit_SetFlag(r6, 1, 0);
                Unit_SetFlag(r6, 2, 0);
                v78 = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 2, r10, gBattleEffectRetryEligibilityArgumentFormat, b->o1, r6, b->id, 1);
                if (v78 != 0) v70 = 1;
                Unit_SetFlag(r6, 1, v2c);
                Unit_SetFlag(r6, 2, v44);
            }
        }
    }
    if (b->fl.f6 == 0 && v70 == 0 && v78 == 0) goto lnext;
    ((E *)(a + n * 0x2c))->fc = r4;
    r8->f0 = 0;
    if (v80 == 0) {
        *(u32 *)(p8c + r7) = 0;
        p24 = (u32 *)(p8c + r7);
    } else {
        if (v70 != 0) {
            v2c = Unit_TestFlagSafe(r6, 1);
            v44 = Unit_TestFlagSafe(r6, 2);
            Unit_SetFlag(r6, 1, 0);
            Unit_SetFlag(r6, 2, 0);
        }
        p24 = (u32 *)(p8c + r7);
        *(u32 *)(p8c + r7) = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 1, v80, gBattleEffectHitChanceArgumentFormat, b->o1, r6, b->id, r5);
        if (v70 != 0) {
            Unit_SetFlag(r6, 1, v2c);
            Unit_SetFlag(r6, 2, v44);
        }
        if (r5 == 0 && *p24 == 0) {
            Unit_RecordZeroHitChance(r6);
            func_020670a8(b->o1);
        }
    }
    if (*p24 != 0) {
        if (v70 == 0 && v18 == 0) {} else *p24 = 0x64;
    }
    *(u32 *)(r11 + r7) = 0;
    if (b->fl.f7) v7c = 2;
    if (v7c != 0) {
        *(u32 *)(r11 + r7) = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 4, v7c, gBattleEffectValueArgumentFormat, b->o1, r6, b->id, r5);
        if (v70 != 0 && (s32)*(u32 *)(r11 + r7) < 0) *(u32 *)(r11 + r7) = 0;
    }
    v20 = ((E *)r11)[n].f0;
    v3c = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, r4, gBattleEffectPreviewOperationArgumentFormat, b->o1, r6, b->id, 1, v20);
    mc = v3c & 0xc;
    if (mc != 0) {
        s32 *e = (s32 *)(r11 + n * 0x2c);
        s32 x;
        *e = (s32)((s64)((s64)(*e << 12) * b->scale + 0x800) >> 12) >> 12;
        x = *e;
        x = (-999 > x) ? mn : (x > 999) ? 999 : x;
        *(s32 *)(r11 + r7) = x;
    }
    if (b->fl.f1 != 0 && r10 != 0xa) {
        r8->f28 &= ~0x400;
        if (v60 != 0) {
            hv = h;
            switch (hv) {
            case 825: case 826: case 828:
                goto l1358;
            case 827: case 830: case 837:
                if (b->fl.f8 != 0) goto l14ac;
l1358:
                if (*p24 == 0x64) goto l14ac;
                v74 = 1;
                *p24 = 0;
                if (r5 == 0) {
                    Unit_RecordReactionAbilityActivation(r6);
                    func_020670a8(b->o1);
                }
                goto l14ac;
            case 834: case 839:
                if (r4 != 0 && mc != 0) {
                    if (!(((v3c & 1) && (s32)*(u32 *)(r11 + r7) > 0) || ((v3c & 2) && (s32)*(u32 *)(r11 + r7) < 0))) goto l14ac;
                    m4 = v3c & 4;
                    if (m4 && (v3c & 8)) goto l14ac;
                    switch (hv) {
                    case 834:
                        if (r4 != 1) goto l14ac;
                        if (m4 == 0) goto l14ac;
                        if (r5 == 0) v64 = 1;
                        r8->f28 |= 0x400;
                        v74 = 1;
                        v5c = 1;
                        goto l14ac;
                    case 839:
                        if (m4 == 0) goto l14ac;
                        ((E *)(a + n * 0x2c))->f28 |= 0x400;
                        *p24 = 0;
                        ((E *)(a + n * 0x2c))->f28 |= 0x800;
                        if (r5 == 0) {
                            Unit_RecordReactionAbilityActivation(r6);
                            func_020670a8(b->o1);
                        }
                        if (r5 != 0) r8->f0 = v3c;
                        v74 = 1;
                        goto l14ac;
                    }
                }
                goto l14ac;
            }
        }
    }
l14ac:
    if (r5 != 0) { ok = 1; goto lok; }
    t = *p24;
    if (t >= 0x64) { ok = 1; goto lok; }
    if (t != 0) { if (UnitActor_TestPercentChance(r6, t) != 0) goto lone; }
    ok = 0;
    goto lok;
lone:
    ok = 1;
lok:
    if (b->fl.f9 == 0) {
        t = *p24;
        if (t == 0) ok = 0;
        if (t >= 0x64) ok = 1;
    }
    if (ok == 0 && v5c != 0) {
        v74 = 0;
        r8->f28 &= ~0x400;
        v64 = 0;
    }
    if (r4 == 0) goto l197c;
    if (ok == 0) {
        if (r5 != 0) goto l197c;
        MI_CpuFill8(b->g + 0x4c0 + 0xc000, 0, 0xc);
        MI_CpuFill8(b->g + 0xb4 + 0xc400, 0, 0xc);
        if (BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, r4, gBattleEffectUnsuccessfulOperationArgumentFormat, b->o1, r6, b->id, 1, *(u32 *)(r11 + r7)) & 0x2000)
            r8->f0 |= 0x2000;
        goto l197c;
    } else if (ok != 0) {
        *(u16 *)(b->g + 0xc400 + 0xae) = 1 << i;
    }
    r8->f0 = 0;
    v30 = Unit_TestFlag(r6, 1);
    MI_CpuFill8(b->g + 0x4c0 + 0xc000, 0, 0xc);
    MI_CpuFill8(b->g + 0xb4 + 0xc400, 0, 0xc);
    func_0205d62c(&buf, r6);
    if (v64 != 0 && r4 == 1) {
        s32 d;
        r4 = 3;
        d = Unit_GetProperty(r6, 0x1f) - v20;
        if (d >= 0) {
            v28 = 0;
        } else {
            v20 += d;
            v28 = -d;
        }
    }
    if (r4 == 0xa7) r8->f28 |= 0x20;
    if (r4 == 0xa9) {
        r8->f28 |= 0x200;
    } else if (v58 != 0 && r5 == 0 && Ability_HasBeyondUnitRelocationOperation(b->id) != 0) {
        v58 = 0;
        BitArray_Set(b->g + 0xb4 + 0xc400, 0xe, 1);
        r8->f0 |= 0x10;
    }
    if (r4 == 0xa8) r8->f28 |= 0x100;
    v34 = 0;
    if (v68 == 0) v34 = Unit_IsFlagFiveSet(r6);
    r8->f0 |= BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, r4, gBattleEffectPrimaryOperationArgumentFormat, b->o1, r6, b->id, r5, v20);
    if (v64 != 0) {
        if ((s32)v28 > 0) {
            u32 x;
            o94 = n * 0x2c;
            x = BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, 1, gBattleEffectRemainderOperationArgumentFormat, b->o1, r6, b->id, r5, v28);
            *(u32 *)(a + o94) |= x;
            *(u32 *)(a + o94) &= ~8;
        }
    }
    if (r8->f0 != 0) v18 = 0;
    if (r5 == 0 && v30 == 0) {
        if (v34 == 0) {
            if (func_02063524(r6) == 0) goto l18ac;
            if (v68 != 0) goto l18ac;
        }
        if (Unit_TestFlag(r6, 1) != 0) {
            u32 t28 = r8->f28;
            if (((t28 << 25) >> 31) == 0) {
                r8->f28 = t28 | 0x40;
                if (v34 == 0) {
                    if (func_02063524(r6) != 0) {
                        func_02063574(r6);
                        r8->f28 |= 0x80;
                    }
                }
            }
        }
    }
l18ac:
    {
        e1 = (E *)(a + n * 0x2c);
        MI_CpuCopy8(b->g + 0x4c0 + 0xc000, (u8 *)e1 + 0x1c, 0xc);
        MI_CpuCopy8(b->g + 0xb4 + 0xc400, (u8 *)e1 + 0x10, 0xc);
    }
    g = b->g;
    if ((*(u32 *)(g + 0xc930) & 0x40000000) == 0) {
        if (b->fl.f5 == 0 && r5 == 0 && b->fl.f1 != 0) {
            if (BattleScript_CallEntryFunctionWithArguments(g + 0x94 + 0xc400, b->o1, r6, b->id, *(u32 *)(r11 + r7), r8->f0 & ~0x1000, h, r4) != 0)
                G32(0xc930) |= 8;
        }
    }
l197c:
    if (r5 != 0 && r10 == 0x25) {
        if (v7c == 0x60 || v7c == 0x17 || v7c == 0x13) r8->f28 |= 0x1000;
    }
    BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, 0x4005, gBattleEffectUnitPairHookArgumentFormat, b->o1, r6);
    if (r5 == 0 && ((V40 *)v40p)->u.s.b24 != 0 && r6 != 0) {
        if (func_02062228(b->o1, r6) != 0) {
            if ((BattleResult_GetOutcomeFlags(a + r7, 1) & 7) == 2) {
                func_02066fd4(r6);
                if (b->o1 != 0) func_020670a8(b->o1);
            }
        }
    }
    r8->f28 = (r8->f28 & ~0xf) | (i & 0xf);
    n++;
    if (b->fl.f2 == 0) {
        *(u16 *)(b->g + 0xc400 + 0xac) = n;
    } else {
        *(s16 *)(b->g + 0xc400 + 0xac) += 1;
    }
lnext:
    i++;
lcond:
    if (i < 4) goto lbody;
lexit:
    if (r5 == 0 && v74 != 0) {
        if (BattleScript_CallUnitOutcomeHook(b->g + 0x94 + 0xc400, r6) != 0) G32(0xc930) |= 8;
    }
    if (r5 == 0 && b->fl.f2 == 0) {
        BattleCalc_CallFunction(b->g + 0x6c + 0xc400, 0, 0x4006, gBattleEffectCompletionHookArgumentFormat, b->o1, r6, b->id);
    }
    if (b->o1 != 0) {
        u8 *p = (u8 *)Unit_GetProperty(b->o1, 1);
        p[8] = v54;
        p[9] = v50;
    }
    if (b->o2 != 0) {
        u8 *p = (u8 *)Unit_GetProperty(b->o2, 1);
        p[8] = v4c;
        p[9] = v48;
    }
    return n;
}
