#include "types.h"
typedef struct {
    void *f0;
    void *f4;
    void *f8;
    u16 fc;
    u16 fe;
    u8 f10, f11, f12, f13;
    s32 f14;
    u32 a : 1;
    u32 b : 1;
    u32 c : 1;
    u32 d : 1;
    u32 e : 1;
} P;
extern s32 Unit_GetBattleSlotProperty(void *, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Battle_CalculateAbilityEffectResults(void *, void *);
extern s32 BattleResult_HasSecondaryPresentationPhase(void *, s32);
extern s32 BattleResult_HasKindFourNotificationRequest(void *, s32);
s32 Battle_GetAbilityTargetResultClass(void *a, u16 b, void *c, void *d)
{
    P p;
    u8 buf[0xb0];
    s32 n;
    u8 q6, q5, q4, q11;
    q6 = Unit_GetBattleSlotProperty(d, 0x2f);
    q5 = Unit_GetBattleSlotProperty(d, 0x2e);
    q4 = Unit_GetBattleSlotProperty(c, 0x2f);
    q11 = Unit_GetBattleSlotProperty(c, 0x2e);
    MI_CpuFill8(&p, 0, 0x1c);
    p.f14 = 0x1000;
    p.a = 1;
    p.b = 1;
    p.c = 0;
    p.d = 0;
    p.e = 0;
    p.f0 = a;
    p.f4 = c;
    p.f8 = d;
    p.f10 = q11;
    p.f11 = q4;
    p.f12 = q5;
    p.f13 = q6;
    p.fc = b;
    p.fe = b;
    n = Battle_CalculateAbilityEffectResults(buf, &p);
    if (n == 0) return 0;
    if (BattleResult_HasSecondaryPresentationPhase(buf, n) != 0) return 2;
    if (BattleResult_HasKindFourNotificationRequest(buf, n) != 0) return 3;
    return 1;
}
