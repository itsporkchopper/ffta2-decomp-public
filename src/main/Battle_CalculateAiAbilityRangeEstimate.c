#include "types.h"
typedef struct { u8 p0[5]; u8 weaponAttackRangeTiles; u8 p1[5]; u8 areaKind; u8 rangeTiles; u8 wideRayRangeTiles; } AiRangeAbilityOrWeaponPrefixView;
extern AiRangeAbilityOrWeaponPrefixView *AbilityData_GetRecord(s32 abilityId);
extern AiRangeAbilityOrWeaponPrefixView *ItemData_GetRecord(s32 itemId);
extern BOOL Ability_UsesAdjacentDiamondTargeting(s32 abilityId);
extern BOOL ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(s32 itemId);
extern s32 Battle_HasWeaponAttackAreaExpansion(s32 unit, s32 abilityId, s32 weaponId);
extern void Ability_GetDiamondAreaRadiusAndCenterPolicy(s32 abilityId, s32 *radiusOut);
s32 Battle_CalculateAiAbilityRangeEstimate(s32 actingUnit, s32 weaponId, s32 abilityId, s32 rangeOffset) {
    AiRangeAbilityOrWeaponPrefixView *rangeRecord = AbilityData_GetRecord(abilityId);
    s32 diamondRangeEstimate;
    s32 baseRangeTiles;
    if (Ability_UsesAdjacentDiamondTargeting(abilityId) != 0) return rangeOffset + 1;
    switch (rangeRecord->areaKind) {
    case 5: case 11: case 12: case 18:
        return 0xff;
    case 8:
        return rangeOffset + 1;
    case 0:
        Ability_GetDiamondAreaRadiusAndCenterPolicy(abilityId, &diamondRangeEstimate);
        baseRangeTiles = rangeRecord->rangeTiles;
        if (baseRangeTiles == 0) baseRangeTiles = 1;
        diamondRangeEstimate += baseRangeTiles;
        return diamondRangeEstimate + rangeOffset;
    case 1:
        return 0xff;
    case 2:
        return rangeRecord->rangeTiles + rangeOffset;
    case 4:
        return rangeOffset + 1;
    case 6:
        return rangeOffset + 3;
    case 7:
        rangeRecord = ItemData_GetRecord(weaponId);
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(weaponId) != 0) {
            return (rangeRecord->weaponAttackRangeTiles + rangeOffset + Battle_HasWeaponAttackAreaExpansion(actingUnit, abilityId, weaponId)) != 0;
        }
        return rangeRecord->weaponAttackRangeTiles + rangeOffset;
    case 10: case 16: case 17:
        return rangeRecord->wideRayRangeTiles + rangeOffset;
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
