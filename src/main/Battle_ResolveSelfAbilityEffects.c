#include "types.h"

typedef struct { u8 pad[0x1c]; u32 f1c; u8 pad2[0xc]; u16 h2c; u8 pad4[6]; u8 f34; u8 p35; u16 f36; u32 f38; } X;
typedef struct { u8 pad[0x1c]; } Dummy;
typedef struct { u8 pad[0x10]; u32 f10; u16 h14; u16 q0 : 1; u16 q1 : 1; u16 q2 : 1; } R;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u16 h0;
    u16 h1;
    u8 b0, b1, b2, b3;
    u32 k;
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
} L;

typedef struct { u16 h0; u16 lo : 8; u16 bt : 1; } P3;

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u8 pad14[4];
    u16 h18;
    u8 b1a : 4;
    u8 b1a_hi : 4;
    u8 b1b_lo : 4;
    u8 b1b_hi : 4;
} O;

extern s32 func_020621f8(u32 e);
extern s32 Unit_TestFlagSafe(u32 e, s32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Battle_CalculateAbilityEffectResults(void *self, void *s);
extern s32 BattleResult_HasSelfEffectRecords(void *self, s32 bit);
extern O *Battle_AppendUnitResultNode(void *x, s32 a, s32 b);
extern s32 BattleResult_ShouldUseSelfEffectAnimationNineteen(void *self, s32 bit);
extern void BattleResult_BuildUnitPresentation(u32 a, void *b, void *c, s32 d, ...);
extern void Battle_AppendResultNotifications(u32 a, void *self, s32 bit, u32 e, u32 e2);
extern s32 BattleResult_HasFadeOutRequest(void *self, s32 bit);
extern R *Battle_ReserveStateChangeOrTileInteractionRecord(u32 a);
extern u32 func_02076354(void *self, s32 bit);
extern u32 func_0207631c(void *self, s32 bit);

#pragma opt_lifetimes off
R *Battle_ResolveSelfAbilityEffects(void *self_, u32 a1, u32 a2_, P3 *a3, X *a4_, u8 a5, u8 a6, u8 a7, u8 a8, u32 a9, u32 a10, u32 a11)
{
    L s;
    u32 a2 = a2_;
    void *self = self_;
    X *a4 = a4_;
    s32 r8;
    R *ret = 0;
    u16 h;
    s32 rv0;
    u32 rv1;
    u32 ent;
    O * o;
    s32 bit;
    s32 s2;
    r8 = func_020621f8(a4->f38);
    s2 = Unit_TestFlagSafe(a4->f38, 2);
    rv1 = a3->bt;
    ent = a4->f38;
    h = a4->f1c;
    MI_CpuFill8(&s, 0, 0x1c);
    s.b0 = a5;
    s.b1 = a6;
    s.b2 = a7;
    s.b3 = a8;
    s.k = 0x1000;
    s.f0 = a9;
    s.f1 = 0;
    s.f2 = 1;
    s.f3 = a10;
    s.a = a2;
    s.f4 = rv1;
    s.b = ent;
    s.h0 = h;
    s.c = ent;
    s.h1 = h;
    bit = Battle_CalculateAbilityEffectResults(self, &s);
    if (r8 == 0 && func_020621f8(a4->f38) != 0) ent = 1; else ent = 0;
    if (s2 == 0 && Unit_TestFlagSafe(a4->f38, 2) != 0) s2 = 1; else s2 = 0;
    if (BattleResult_HasSelfEffectRecords(self, bit) != 0) {
        o = Battle_AppendUnitResultNode(a4, 1, 0);
        o->f10 = a4->f38;
        o->h18 = 0xfffe;
        o->b1b_lo = a4->f34;
        BattleResult_BuildUnitPresentation(a2, (u8 *)o + 0x60, self, bit,
                      BattleResult_ShouldUseSelfEffectAnimationNineteen(self, bit) ? 0x13 : 0xfffe, 0xfffe, 1, 0, 0, o->f10, 0, 0, 0, a11, 1);
        Battle_AppendResultNotifications(a1, self, bit, a4->f38, a4->f38);
        a4->h2c |= 8;
        o->b1a = 1;
        rv0 = BattleResult_HasFadeOutRequest(self, bit);
        if (ent != 0 || s2 != 0 || rv0 != 0) {
            ret = Battle_ReserveStateChangeOrTileInteractionRecord(a11);
            ret->f10 = a4->f38;
            if (rv0 != 0) ret->h14 = 2;
            else if (s2 != 0) ret->h14 = 1;
            else ret->h14 = 0;
            ret->q0 = (u16)func_02076354(self, bit);
            ret->q1 = (u16)func_0207631c(self, bit);
            ret->q2 = 1;
        }
    }
    return ret;
}
