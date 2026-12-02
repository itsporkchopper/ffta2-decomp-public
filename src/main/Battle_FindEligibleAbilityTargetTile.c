#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
extern s32 Unit_IsTileOutsidePositiveYDirection(u32 unit, u32 tileX, u32 tileY);
extern u32 Unit_FindAtTile(u32 tileX, u32 tileY);
extern s32 Battle_GetAbilityTargetResultClass(u32 battleContext, u32 abilityId, u32 sourceUnit, u32 targetUnit);
s32 Battle_FindEligibleAbilityTargetTile(u32 actingUnit, u8 *foundTileOut, u8 *targetTiles, s32 targetTileCount, u32 battleContext, u16 abilityId)
{
    s32 i = 0;
    u32 targetUnit;
    goto cond;
body:
    if (Unit_IsTileOutsidePositiveYDirection(actingUnit, targetTiles[0], targetTiles[1]) != 0) {
        targetUnit = Unit_FindAtTile(targetTiles[0], targetTiles[1]);
        if (targetUnit != 0) {
            if (Battle_GetAbilityTargetResultClass(battleContext, abilityId, actingUnit, targetUnit) != 0) {
                foundTileOut[0] = targetTiles[0];
                foundTileOut[1] = targetTiles[1];
                return 1;
            }
        }
    }
    i++;
    targetTiles += 2;
cond:
    if (i < targetTileCount) goto body;
    return 0;
}
