#include "ability_data.h"
#include "battle_context.h"

#include "battle_action.h"
typedef u8 TilePair[2];

extern void *Unit_GetNthWeapon(u32, s32);
extern s32 Unit_GetFootprintTiles(void *, s32, s32, s32);
extern s32 Battle_CollectAiAbilityTilesForUnitFootprint(UnitAiRuntime *, void *, s32, s32, s32, s32, s32);
extern u32 Unit_GetBattleSlotProperty(u32, s32);
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, u32);
extern s32 Battle_BuildAbilityTileList(void *, u32, void *, s32, s32, s32, s32, s32, s32);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(void *, u32, u32, u32);

#pragma opt_lifetimes off
s32 Battle_TestAiAbilityTargetPositions(UnitAiRuntime *aiContext, s32 targetUnit, s32 targetTileX, s32 targetTileY, s32 abilityId)
{
    s32 candidateTileCount;
    s32 j;
    AbilityDataRecord *abilityData;
    void *weaponItemId;
    TilePair *targetTiles;
    s32 targetTileCount;
    u32 searchNodeValueLimit;
    s32 i;
    TilePair *candidateActorTiles;
    void *actingUnitActor;
    u32 x;
    u32 y;
    abilityData = AbilityData_GetRecord(abilityId);
    targetTiles = (TilePair *)aiContext->tileWorkspace;
    weaponItemId = Unit_GetNthWeapon(aiContext->actingUnit, 0);
    if (((abilityData->flags.word << 30) >> 31) != 0) {
        targetTileCount = Unit_GetFootprintTiles(targetTiles, targetUnit, targetTileX, targetTileY);
    } else {
        targetTileCount = Battle_CollectAiAbilityTilesForUnitFootprint(aiContext, targetTiles, 0x200, targetUnit, abilityId, targetTileX, targetTileY);
    }
    if (targetTileCount == 0) return 0;
    candidateActorTiles = targetTiles + targetTileCount;
    searchNodeValueLimit = (u16)Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x34);
    actingUnitActor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, aiContext->actingUnit);
    i = 0;
    goto icond;
ibody:
    y = targetTiles[i][1];
    x = targetTiles[i][0];
    candidateTileCount = Battle_BuildAbilityTileList(candidateActorTiles, aiContext->actingUnit, weaponItemId, abilityId, 0x10, x, y, (s8)x, (s8)y);
    j = 0;
    goto jcond;
jbody:
    if (Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, candidateActorTiles[i][0], candidateActorTiles[i][1], searchNodeValueLimit) != 0) return 1;
    j++;
jcond:
    if (j < candidateTileCount) goto jbody;
    i++;
icond:
    if (i < targetTileCount) goto ibody;
    return 0;
}
