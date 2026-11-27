#include "types.h"

typedef struct { u16 f0; u16 fl : 1; u16 x : 2; u16 y : 5; u16 z : 8; u8 pad4[8]; u32 fc; } A;
typedef struct { u8 pad[0x34]; u16 f34; u16 p36; u16 f38_; } Ent;
typedef struct { u8 pad[0x38]; Ent *f38; } B;

extern s32 Unit_GetProperty(Ent *e, s32 b);
extern s32 SaveData_GetByteVariable(s32 v);
extern s32 Unit_CalculateAbilityCost(Ent *e, u32 v);
extern s32 Unit_UsesAlternateAbilityCostResource(Ent *e);
extern void BattleCalc_CallFunction(void *q, s32 n, s32 x, const char *fmt, ...);
extern const char gBattleAbilityResourceCostArgumentFormat[];

s32 Battle_ApplyAbilityResourceCost(u8 *self, A *a, B *b, s32 c, s32 d)
{
    s32 r = Unit_GetProperty(b->f38, 0x1f);
    if (*(u16 *)(self + 0xc400 + 0xb0) & 4) {

        s32 v;
        if (SaveData_GetByteVariable(0x171) == 0x22) v = b->f38->f38_ - 5;
        else v = b->f38->f38_ - 10;
        if (v < 0) v = 0;
        b->f38->f38_ = v;
        *(s32 *)(self + 0xc000 + 0x4a0) = 10;
    } else if (c == 0 && a->y == 0 && a->fl && b->f38) {
        s32 n = Unit_CalculateAbilityCost(b->f38, (u16)a->fc);
        if (n != 0) {
            if (Unit_UsesAlternateAbilityCostResource(b->f38) != 0) {
                if (b->f38->f34 - n <= 0) return -1;
                BattleCalc_CallFunction(self + 0x6c + 0xc400, 0, 0x4002, gBattleAbilityResourceCostArgumentFormat, b->f38, n, d);
            } else {
                s32 w = b->f38->f38_ - n;
                if (w < 0) w = 0;
                b->f38->f38_ = w;
            }
        }
        *(s32 *)(self + 0xc000 + 0x4a0) = n;
    }
    return r;
}
