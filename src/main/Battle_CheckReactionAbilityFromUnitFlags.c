#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern u32 Battle_CheckReactionAbilityWithFlagSet(u32, u32, u32, u32, s32, s32, u32, u32, u32);
u32 Battle_CheckReactionAbilityFromUnitFlags(u32 actingUnit, u32 reactingUnit, u32 sourceTileX, u32 sourceTileY, s8 targetTileX, s8 targetTileY, u16 abilityId, u32 reactionAbilityIdOut)
{
    return Battle_CheckReactionAbilityWithFlagSet(actingUnit, reactingUnit, sourceTileX, sourceTileY, targetTileX, targetTileY, abilityId, reactionAbilityIdOut, Unit_GetProperty(reactingUnit, 0x27));
}
