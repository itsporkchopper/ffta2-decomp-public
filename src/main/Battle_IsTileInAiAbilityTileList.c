#include "battle_action.h"
extern u32 Unit_GetNthWeapon(u32 unit, s32 n);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 unit, u32 weaponId, s32 abilityId, s32 flags, s32 sourceTileX, s32 sourceTileY, s32 targetTileX, s32 targetTileY);
s32 Battle_IsTileInAiAbilityTileList(UnitAiRuntime *aiContext, s32 abilityId, s32 sourceTileX, s32 sourceTileY, u8 targetTileX, u8 targetTileY)
{
    u8 *abilityTiles = aiContext->tileWorkspace;
    u32 weaponId;
    s32 abilityTileCount;
    s32 i;
    weaponId = Unit_GetNthWeapon(aiContext->actingUnit, 0);
    abilityTileCount = Battle_BuildAbilityTileList(abilityTiles, aiContext->actingUnit, weaponId, abilityId, 0x10, sourceTileX, sourceTileY, (s8)targetTileX, (s8)targetTileY);
    i = 0;
    goto cd;
bd:
    if (targetTileX == ((u8 (*)[2])abilityTiles)[i][0] && targetTileY == ((u8 (*)[2])abilityTiles)[i][1]) return 1;
    i++;
cd:
    if (i < abilityTileCount) goto bd;
    return 0;
}
