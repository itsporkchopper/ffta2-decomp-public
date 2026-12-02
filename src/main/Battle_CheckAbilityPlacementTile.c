#include "types.h"

extern s32 Unit_IsTileTraversable(s32 unit, s32 tileX, s8 tileY);
extern s32 Ability_CheckTileRequirement(s32 unused, s32 abilityId, s32 tileX, s32 tileY);

s32 Battle_CheckAbilityPlacementTile(s32 unit, s32 abilityId, s32 tileX, s32 tileY)
{
    if (Unit_IsTileTraversable(unit, (s8)tileX, (s8)tileY) == 0) {
        return 0;
    }
    return Ability_CheckTileRequirement(unit, abilityId, tileX, tileY) != 0;
}
