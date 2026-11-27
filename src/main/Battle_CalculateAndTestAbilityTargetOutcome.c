#include "types.h"
typedef struct {
    u32 a, b, c;
    u16 h0, h1;
    u8 b0, b1, b2, b3;
    u32 w14;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
} S;
typedef struct { S s; u8 buf[0xb0]; } L;
extern void MI_CpuFill8(void *, u32, u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern u32 Battle_GetContext(void);
extern u32 Battle_CalculateAbilityEffectResults(void *, S *);
extern void BattleResult_IsAiTargetOutcomeAllowed(void *, u32);
void Battle_CalculateAndTestAbilityTargetOutcome(u32 a, u32 b, u16 c)
{
    L l;
    u32 r7, r6, r5, r4, r;
    MI_CpuFill8(l.buf, 0, 0xb0);
    r7 = Unit_GetBattleSlotProperty(a, 0x2f);
    r6 = Unit_GetBattleSlotProperty(a, 0x2e);
    r5 = Unit_GetBattleSlotProperty(b, 0x2f);
    r4 = Unit_GetBattleSlotProperty(b, 0x2e);
    r = Battle_GetContext();
    MI_CpuFill8(&l.s, 0, 0x1c);
    l.s.w14 = 0x1000;
    l.s.f0 = 1;
    l.s.f1 = 0;
    l.s.f2 = 0;
    l.s.f3 = 0;
    l.s.f4 = 0;
    l.s.a = r;
    l.s.b = b;
    l.s.c = a;
    l.s.b0 = r4;
    l.s.b1 = r5;
    l.s.b2 = r6;
    l.s.b3 = r7;
    l.s.h0 = c;
    l.s.h1 = c;
    BattleResult_IsAiTargetOutcomeAllowed(l.buf, Battle_CalculateAbilityEffectResults(l.buf, &l.s));
}
