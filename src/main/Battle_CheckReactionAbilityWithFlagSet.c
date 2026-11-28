#include "types.h"
typedef struct {
    u8 pad[0xb];
    u8 b0b;
    u8 pad2[0x14];
    u32 : 3;
    u32 b3 : 1;
    u32 : 2;
    u32 b6 : 1;
    u32 : 5;
    u32 b12 : 1;
    u32 b13 : 1;
    u32 b14 : 1;
    u32 : 3;
    u32 b18 : 1;
    u32 : 10;
    u32 b29 : 1;
} Obj;
typedef struct {
    u8 w0, w1;
    s8 x0, x1;
    s8 y0, y1;
    u8 z0, z1;
} Loc;
extern u32 Unit_GetNthWeapon(u32, u32);
extern u32 Unit_GetProperty(u32, u32);
extern u32 BitArray_Test(u32, u32);
extern u32 SaveData_GetByteVariable(u32);
extern u32 Unit_AreFlagsAllowedForAbility(u32, u32);
extern Obj *AbilityData_GetRecord(u32);
extern u32 Unit_TestStateFlagOne(u32);
extern u32 Unit_CalculateAbilityCost(u32, u32);
extern u32 Unit_UsesAlternateAbilityCostResource(u32);
extern u32 ItemData_IsTypeFifteenOrSixteen(u32);
extern u32 ItemData_IsTypeNineteenOrTwenty(u32);
extern u32 ItemData_IsTypeSeventeen(u32);
extern u32 ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(u32);
extern u32 Battle_UsesItemArcTargetResolution(u32, u32);
extern u32 ItemData_IsTypeTwentyFour(u32);
extern void Unit_GetNearestFootprintTiles(u32, u32, u8 *, u8 *, u8 *, u8 *);
extern u32 Battle_IsTileInBothAbilityTileSets(u32, u32, u32, u32, u32, s32, s32);
u32 Battle_CheckReactionAbilityWithFlagSet(u32 a, u32 b, u32 c, u8 d, s8 e, s8 f, u16 g, u16 *h, u32 i)
{
    Loc l;
    Obj *o;
    u32 v14, v10, r10, r4;
    *h = 0;
    if (a == b) return 0;
    if (b == 0) return 0;
    v14 = Unit_GetNthWeapon(b, 0);
    *h = Unit_GetProperty(b, 0x28);
    if (BitArray_Test(i, 0x3a) != 0) *h = 0x33d;
    if (*h == 0) {
        v10 = 0;
        r10 = 1;
        r4 = 0;
        if (((Unit_GetProperty(b, 8) & 1) != 0 ? 1 : 0) == 0) {
            if (((Unit_GetProperty(b, 8) & 4) != 0 ? 1 : 0) == 0) r4 = 1;
        }
        if (r4 != 0) {
            if (((Unit_GetProperty(b, 8) & 0x20) != 0 ? 1 : 0) == 0) v10 = 1;
        }
        if (v10 == 0) {
            if (Unit_GetProperty(b, 4) != 2) r10 = 0;
        }
        if (r10 == 0 || SaveData_GetByteVariable(0x171) != 0x40) return 0;
        *h = 0x33d;
    }
    if (BitArray_Test(i, 1) != 0) return 0;
    if (Unit_AreFlagsAllowedForAbility(i, *h) == 0) return 0;
    o = AbilityData_GetRecord(g);
    if (o->b6 != 0) return 0;
    l.z0 = c;
    l.z1 = d;
    l.y0 = e;
    l.y1 = f;
    switch (*h) {
    case 0x342:
        if (Unit_GetProperty(b, 0x1f) == 0) return 0;
        break;
    case 0x341:
        if (o->b3 != 0) return 0;
        if (*(u32 *)(Unit_GetProperty(b, 1) + 0x14) & 0x2000) return 0;
        break;
    case 0x340:
        if (o->b12 == 0) return 0;
        {
            u32 q = Unit_CalculateAbilityCost(b, g);
            if (Unit_UsesAlternateAbilityCostResource(b) != 0) {
                if (!(Unit_GetProperty(b, 0x1d) > q)) return 0;
            } else {
                if (Unit_GetProperty(b, 0x1f) < q) return 0;
            }
        }
        break;
    case 0x339:
        if (Unit_TestStateFlagOne(a) != 0) return 0;
        if (o->b13 == 0) return 0;
        break;
    case 0x344:
        if (o->b14 == 0) return 0;
        break;
    case 0x347:
        if (o->b3 == 0) return 0;
        break;
    case 0x33b:
        if (g != 0x31f) return 0;
        if (o->b0b != 7) return 0;
        if (ItemData_IsTypeFifteenOrSixteen(Unit_GetNthWeapon(a, 0)) == 0) return 0;
        break;
    case 0x345:
        if (g != 0x31f) return 0;
        if (o->b3 != 0) return 0;
        if (o->b0b != 7) return 0;
        {
            u32 q = Unit_GetNthWeapon(a, 0);
            if (ItemData_IsTypeNineteenOrTwenty(q) == 0 && ItemData_IsTypeSeventeen(q) == 0) return 0;
        }
        break;
    case 0x33c:
    case 0x33f:
        if (g != 0x31f) return 0;
    case 0x33d:
    case 0x349:
        if (Unit_TestStateFlagOne(a) != 0) return 0;
        if (o->b29 == 0) return 0;
        if (o->b18 != 0) return 0;
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(v14) != 0) v14 = 0;
        if (c != 0xff) {
            Unit_GetNearestFootprintTiles(a, b, &l.z0, &l.y0, &l.x0, &l.w0);
            if (Battle_IsTileInBothAbilityTileSets(b, v14, 0x31f, l.w0, l.w1, l.x0, l.x1) == 0) return 0;
        }
        break;
    case 0x33e:
        if (Unit_TestStateFlagOne(a) != 0) return 0;
        if (g != 0x31f) return 0;
        if (Battle_UsesItemArcTargetResolution(Unit_GetNthWeapon(a, 0), g) == 0) return 0;
        break;
    case 0x33a:
        if (g != 0x31f) return 0;
        if (o->b0b != 7) break;
        {
            u32 q = Unit_GetNthWeapon(a, 0);
            if (ItemData_IsTypeTwentyFour(q) != 0) break;
            if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(q) == 0) break;
            return 0;
        }
    case 0x348:
        if (BitArray_Test(i, 0x39) != 0) return 0;
        break;
    case 0x34a:
        if (g != 0x31f) return 0;
        break;
    }
    return 1;
}
