#include "types.h"

typedef struct { u8 tileX, tileY; } AiFootprintCollectedTilePairView;
typedef struct { u32 actingUnit; u8 pad[0x10004]; u8 t[1]; } AiFootprintTileCollectorContextPrefixView;

extern u16 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern s32 Unit_GetFootprintTiles(u8 *tilePairsOut, u32 unit, u32 anchorTileX, u32 anchorTileY);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 actingUnit, u16 weaponId, u16 abilityId, u32 flags, u32 sourceTileX, u32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern u32 Dir_AppendUniquePosition(u32 tilePairsAddress, u32 tileX, u32 tileY, u32 tileCount, u32 tileCapacity);

#pragma opt_strength_reduction off
u32 Battle_CollectAiAbilityTilesForUnitFootprint(AiFootprintTileCollectorContextPrefixView *aiContext, u32 tilePairsOutAddress, u32 tileCapacity, u32 footprintUnit, u16 abilityId, u8 anchorTileX, u8 anchorTileY)
{
    u8 footprintTiles[0x14];
    s32 footprintTileCount;
    u16 weaponId;
    s32 footprintTileIndex;
    u32 uniqueTileCount;
    s32 generatedTileCount;
    s32 generatedTileIndex;
    u8 *generatedTileScratch;
    weaponId = Unit_GetNthWeapon(aiContext->actingUnit, 0);
    generatedTileScratch = (u8 *)aiContext + 8 + 0x10000 + tileCapacity * 2;
    footprintTileCount = Unit_GetFootprintTiles(footprintTiles, footprintUnit, anchorTileX, anchorTileY);
    uniqueTileCount = 0;
    footprintTileIndex = 0;
    goto kc;
kb:
    {
        u8 footprintTileY = ((AiFootprintCollectedTilePairView *)(footprintTiles + 1))[footprintTileIndex].tileX;
        u8 footprintTileX = ((AiFootprintCollectedTilePairView *)footprintTiles)[footprintTileIndex].tileX;
        generatedTileCount = Battle_BuildAbilityTileList(generatedTileScratch, aiContext->actingUnit, weaponId, abilityId, 0x11, footprintTileX, footprintTileY, (s8)footprintTileX, (s8)footprintTileY);
    }
    generatedTileIndex = 0;
    goto mc;
mb:
    uniqueTileCount = Dir_AppendUniquePosition(tilePairsOutAddress, ((AiFootprintCollectedTilePairView *)generatedTileScratch)[generatedTileIndex].tileX, ((AiFootprintCollectedTilePairView *)generatedTileScratch)[generatedTileIndex].tileY, uniqueTileCount, tileCapacity);
    generatedTileIndex++;
mc:
    if (generatedTileIndex < generatedTileCount) goto mb;
    footprintTileIndex++;
kc:
    if (footprintTileIndex < footprintTileCount) goto kb;
    return uniqueTileCount;
}
