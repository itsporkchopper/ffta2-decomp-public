#include "types.h"
typedef struct { u8 p0[5]; u8 f5; u8 p1[5]; u8 b; u8 c; u8 d; } S;
extern S *AbilityData_GetRecord(s32 c);
extern S *ItemData_GetRecord(s32 b);
extern BOOL Ability_UsesAdjacentDiamondTargeting(s32 c);
extern BOOL ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(s32 b);
extern s32 Battle_HasWeaponAttackAreaExpansion(s32 a, s32 c, s32 b);
extern void Ability_GetDiamondAreaRadiusAndCenterPolicy(s32 c, s32 *out);
s32 Battle_CalculateAiAbilityRangeEstimate(s32 a, s32 b, s32 c, s32 d) {
    S *s = AbilityData_GetRecord(c);
    s32 v;
    s32 r;
    if (Ability_UsesAdjacentDiamondTargeting(c) != 0) return d + 1;
    switch (s->b) {
    case 5: case 11: case 12: case 18:
        return 0xff;
    case 8:
        return d + 1;
    case 0:
        Ability_GetDiamondAreaRadiusAndCenterPolicy(c, &v);
        r = s->c;
        if (r == 0) r = 1;
        v += r;
        return v + d;
    case 1:
        return 0xff;
    case 2:
        return s->c + d;
    case 4:
        return d + 1;
    case 6:
        return d + 3;
    case 7:
        s = ItemData_GetRecord(b);
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(b) != 0) {
            return (s->f5 + d + Battle_HasWeaponAttackAreaExpansion(a, c, b)) != 0;
        }
        return s->f5 + d;
    case 10: case 16: case 17:
        return s->d + d;
    case 9:
        return 0xff;
    case 13: case 14:
        return 4;
    case 15:
        return 5;
    case 19:
        return 0xff;
    default:
        return 0;
    }
}
