#include "ability_data.h"
#include "battle_slot.h"
#include "unit.h"
typedef struct {
    u8 reactingFootprintTileX, reactingFootprintTileY;
    s8 actingFootprintTileX, actingFootprintTileY;
    s8 targetTileX, targetTileY;
    u8 sourceTileX, sourceTileY;
} ReactionFootprintTilePairs;
extern u32 Unit_GetNthWeapon(u32, u32);
extern u32 Unit_GetProperty(u32, u32);
extern u32 BitArray_Test(u32, u32);
extern u32 SaveData_GetByteVariable(u32);
extern u32 Unit_AreFlagsAllowedForAbility(u32, u32);
extern u32 Unit_TestKoStatus(u32);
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
u32 Battle_CheckReactionAbilityWithFlagSet(u32 actingUnit, u32 reactingUnit, u32 sourceTileX, u8 sourceTileY, s8 targetTileX, s8 targetTileY, u16 abilityId, u16 *reactionAbilityIdOut, u32 unitFlagBits)
{
    ReactionFootprintTilePairs tilePairs;
    AbilityDataRecord *abilityData;
    u32 reactingWeaponId, unitFlagsBits0And2And5Clear, selectionBonusEligible, unitFlagsBits0And2Clear;
    *reactionAbilityIdOut = 0;
    if (actingUnit == reactingUnit) return 0;
    if (reactingUnit == 0) return 0;
    reactingWeaponId = Unit_GetNthWeapon(reactingUnit, 0);
    *reactionAbilityIdOut = Unit_GetProperty(reactingUnit, 0x28);
    if (BitArray_Test(unitFlagBits, 0x3a) != 0) *reactionAbilityIdOut = 0x33d;
    if (*reactionAbilityIdOut == 0) {
        unitFlagsBits0And2And5Clear = 0;
        selectionBonusEligible = 1;
        unitFlagsBits0And2Clear = 0;
        if (((Unit_GetProperty(reactingUnit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0 ? 1 : 0) == 0) {
            if (((Unit_GetProperty(reactingUnit, 8) & UNIT_FLAG_GUEST) != 0 ? 1 : 0) == 0) unitFlagsBits0And2Clear = 1;
        }
        if (unitFlagsBits0And2Clear != 0) {
            if (((Unit_GetProperty(reactingUnit, 8) & 0x20) != 0 ? 1 : 0) == 0) unitFlagsBits0And2And5Clear = 1;
        }
        if (unitFlagsBits0And2And5Clear == 0) {
            if (Unit_GetProperty(reactingUnit, 4) != 2) selectionBonusEligible = 0;
        }
        if (selectionBonusEligible == 0 || SaveData_GetByteVariable(0x171) != 0x40) return 0;
        *reactionAbilityIdOut = 0x33d;
    }
    if (BitArray_Test(unitFlagBits, 1) != 0) return 0;
    if (Unit_AreFlagsAllowedForAbility(unitFlagBits, *reactionAbilityIdOut) == 0) return 0;
    abilityData = AbilityData_GetRecord(abilityId);
    if (abilityData->flags.bits.flag06 != 0) return 0;
    tilePairs.sourceTileX = sourceTileX;
    tilePairs.sourceTileY = sourceTileY;
    tilePairs.targetTileX = targetTileX;
    tilePairs.targetTileY = targetTileY;
    switch (*reactionAbilityIdOut) {
    case 0x342:
        if (Unit_GetProperty(reactingUnit, 0x1f) == 0) return 0;
        break;
    case 0x341:
        if (abilityData->flags.bits.flag03 != 0) return 0;
        if (((BattleSlot *)Unit_GetProperty(reactingUnit, 1))->flags & 0x2000) return 0;
        break;
    case 0x340:
        if (abilityData->flags.bits.flag12 == 0) return 0;
        {
            u32 abilityCost = Unit_CalculateAbilityCost(reactingUnit, abilityId);
            if (Unit_UsesAlternateAbilityCostResource(reactingUnit) != 0) {
                if (!(Unit_GetProperty(reactingUnit, 0x1d) > abilityCost)) return 0;
            } else {
                if (Unit_GetProperty(reactingUnit, 0x1f) < abilityCost) return 0;
            }
        }
        break;
    case 0x339:
        if (Unit_TestKoStatus(actingUnit) != 0) return 0;
        if (abilityData->flags.bits.flag13 == 0) return 0;
        break;
    case 0x344:
        if (abilityData->flags.bits.flag14 == 0) return 0;
        break;
    case 0x347:
        if (abilityData->flags.bits.flag03 == 0) return 0;
        break;
    case 0x33b:
        if (abilityId != 0x31f) return 0;
        if (abilityData->areaKind != ABILITY_AREA_07) return 0;
        if (ItemData_IsTypeFifteenOrSixteen(Unit_GetNthWeapon(actingUnit, 0)) == 0) return 0;
        break;
    case 0x345:
        if (abilityId != 0x31f) return 0;
        if (abilityData->flags.bits.flag03 != 0) return 0;
        if (abilityData->areaKind != ABILITY_AREA_07) return 0;
        {
            u32 actingWeaponId = Unit_GetNthWeapon(actingUnit, 0);
            if (ItemData_IsTypeNineteenOrTwenty(actingWeaponId) == 0 && ItemData_IsTypeSeventeen(actingWeaponId) == 0) return 0;
        }
        break;
    case 0x33c:
    case 0x33f:
        if (abilityId != 0x31f) return 0;
    case 0x33d:
    case 0x349:
        if (Unit_TestKoStatus(actingUnit) != 0) return 0;
        if (abilityData->flags.bits.unk_29 == 0) return 0;
        if (abilityData->flags.bits.flag18 != 0) return 0;
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(reactingWeaponId) != 0) reactingWeaponId = 0;
        if (sourceTileX != 0xff) {
            Unit_GetNearestFootprintTiles(actingUnit, reactingUnit, &tilePairs.sourceTileX, &tilePairs.targetTileX, &tilePairs.actingFootprintTileX, &tilePairs.reactingFootprintTileX);
            if (Battle_IsTileInBothAbilityTileSets(reactingUnit, reactingWeaponId, 0x31f, tilePairs.reactingFootprintTileX, tilePairs.reactingFootprintTileY, tilePairs.actingFootprintTileX, tilePairs.actingFootprintTileY) == 0) return 0;
        }
        break;
    case 0x33e:
        if (Unit_TestKoStatus(actingUnit) != 0) return 0;
        if (abilityId != 0x31f) return 0;
        if (Battle_UsesItemArcTargetResolution(Unit_GetNthWeapon(actingUnit, 0), abilityId) == 0) return 0;
        break;
    case 0x33a:
        if (abilityId != 0x31f) return 0;
        if (abilityData->areaKind != ABILITY_AREA_07) break;
        {
            u32 actingWeaponId = Unit_GetNthWeapon(actingUnit, 0);
            if (ItemData_IsTypeTwentyFour(actingWeaponId) != 0) break;
            if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(actingWeaponId) == 0) break;
            return 0;
        }
    case 0x348:
        if (BitArray_Test(unitFlagBits, 0x39) != 0) return 0;
        break;
    case 0x34a:
        if (abilityId != 0x31f) return 0;
        break;
    }
    return 1;
}
