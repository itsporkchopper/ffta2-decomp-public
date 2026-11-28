#include "types.h"

typedef struct { u8 tileX, tileY; } AiOriginCandidateTilePairView;
typedef struct { u32 actingUnit; u8 pad4[4]; u8 mapWidthTiles; } AiOriginTileContextPrefixView;
typedef struct { u16 tileIndices[0x400]; u16 tileCount; } AiAbilityOriginTileIndexListView;

extern AiAbilityOriginTileIndexListView *Battle_GetAiTargetTileIndexList(AiOriginTileContextPrefixView *aiContext);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern u16 Unit_GetNthWeapon(u32 unit, u32 weaponIndex);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 actingUnit, u16 weaponId, u16 abilityId, u32 flags, u32 sourceTileX, u32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 BattleSlot_GetProperty(u32 battleSlotAddress, u32 propertyId);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *unitActor, u32 tileX, u32 tileY, u32 searchCostLimit);
extern s32 Array_ContainsBytePair(u8 *tilePairs, s32 tileCount, u32 tileX, u32 tileY);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
BOOL Battle_BuildAiAbilityOriginTileList(AiOriginTileContextPrefixView *aiContext, u16 abilityId, u8 targetTileX, u8 targetTileY, u32 useUnitSearchCostLimit)
{
    u8 *affectedTileScratch;
    u32 lim;
    s32 originCandidateCount;
    u8 *actingUnitActor;
    s32 signedTargetTileY;
    u16 weaponId;
    s32 originCandidateIndex;
    u8 *originCandidateTiles;
    AiAbilityOriginTileIndexListView *originTileIndexList;
    s32 signedTargetTileX;
    originTileIndexList = Battle_GetAiTargetTileIndexList(aiContext);
    actingUnitActor = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, aiContext->actingUnit);
    weaponId = Unit_GetNthWeapon(aiContext->actingUnit, 0);
    signedTargetTileY = (s8)targetTileY;
    signedTargetTileX = (s8)targetTileX;
    originCandidateTiles = (u8 *)aiContext + 0x10008;
    affectedTileScratch = (u8 *)aiContext + 0x10808;
    originCandidateCount = Battle_BuildAbilityTileList(originCandidateTiles, aiContext->actingUnit, weaponId, abilityId, 0x10, targetTileX, targetTileY, signedTargetTileX, signedTargetTileY);
    originTileIndexList->tileCount = 0;
    lim = Unit_GetProperty(aiContext->actingUnit, 1);
    if (useUnitSearchCostLimit == 0) {
        lim = 0xff;
    } else {
        lim = BattleSlot_GetProperty(lim, 0x34);
    }
    lim &= 0xffff;
    originCandidateIndex = 0;
    goto cond;
body:
    if (Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, ((AiOriginCandidateTilePairView *)originCandidateTiles)[originCandidateIndex].tileX, ((AiOriginCandidateTilePairView *)originCandidateTiles)[originCandidateIndex].tileY, lim) != 0) {
        s32 affectedTileCount = Battle_BuildAbilityTileList(affectedTileScratch, aiContext->actingUnit, weaponId, abilityId, 1, ((AiOriginCandidateTilePairView *)originCandidateTiles)[originCandidateIndex].tileX, ((AiOriginCandidateTilePairView *)originCandidateTiles)[originCandidateIndex].tileY, signedTargetTileX, signedTargetTileY);
        if (affectedTileCount != 0 && Array_ContainsBytePair(affectedTileScratch, affectedTileCount, ((AiOriginCandidateTilePairView *)originCandidateTiles)[originCandidateIndex].tileX, ((AiOriginCandidateTilePairView *)originCandidateTiles)[originCandidateIndex].tileY) == 0) {
            originTileIndexList->tileIndices[originTileIndexList->tileCount++] = aiContext->mapWidthTiles * ((AiOriginCandidateTilePairView *)originCandidateTiles)[originCandidateIndex].tileY + ((AiOriginCandidateTilePairView *)originCandidateTiles)[originCandidateIndex].tileX;
        }
    }
    originCandidateIndex++;
cond:
    if (originCandidateIndex < originCandidateCount) goto body;
    return originTileIndexList->tileCount != 0;
}
