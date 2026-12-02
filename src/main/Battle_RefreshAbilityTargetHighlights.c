#include "ability_data.h"
extern void Map_ClearAllTileHighlightCodes(void);
extern void UnitActor_ResetLinkedListColors(void *actorManager);
extern s32 Ability_UsesMapObjectPlacementTargeting(s32 abilityId);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 unit);
extern s32 Ability_HasOperation0FWithTargetModeNineteen(s32 abilityId);
extern s32 Battle_BuildAbilityTileList(void *tilePairsOut, s32 unit, s32 weaponId, s32 abilityId, s32 flags, u8 sourceTileX, u8 sourceTileY, s8 targetTileX, s8 targetTileY);
extern void *Mem_AllocHeap5(s32 n);
extern s32 Battle_GetUnitTileHighlightCode(s32 unit);
extern void Map_SetTileHighlightCode(u32 tileX, u32 tileY, u32 highlightCode);
extern void Battle_DimInvalidAbilityTargetActors(void *abilityTilePairs, s32 n, s32 abilityId, s32 actingUnit, void *battleContext);
extern void Mem_Free(void *ptr);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_common_subs off
extern void Map_SetTileHighlightDrawingEnabled(s32 enabled);
s32 Battle_RefreshAbilityTargetHighlights(u8 *battleContext, s32 actingUnit, s32 weaponId, s32 abilityId, u8 sourceTileX, u8 sourceTileY, s8 targetTileX, s8 targetTileY, s32 tileListFlags)
{
    s32 actingUnitCopy = actingUnit;
    u8 *battleContextCopy = battleContext;
    AbilityDataRecord *abilityRecord;
    s32 tileListFlagsCopy;
    s32 targetTileCount;
    s32 abilityIdCopy = abilityId;
    s32 weaponIdCopy = weaponId;
    s32 i;
    u8 *targetTiles;
    abilityRecord = AbilityData_GetRecord(abilityIdCopy);
    Map_ClearAllTileHighlightCodes();
    UnitActor_ResetLinkedListColors(battleContextCopy + 0x1b8 + 0x9c00);
    if (Ability_UsesMapObjectPlacementTargeting(abilityIdCopy) != 0) {
        if (Battle_UsesAutomaticUnitCommandInput(actingUnitCopy) != 0) return 1;
    }
    if (abilityRecord->areaKind == ABILITY_AREA_05) return 1;
    if (abilityRecord->areaKind == ABILITY_AREA_12) return 1;
    if (Ability_HasOperation0FWithTargetModeNineteen(abilityIdCopy) != 0) {
        if (Battle_UsesAutomaticUnitCommandInput(actingUnitCopy) != 0) return 1;
    }
    tileListFlagsCopy = tileListFlags;
    targetTileCount = Battle_BuildAbilityTileList(0, actingUnitCopy, weaponIdCopy, abilityIdCopy, tileListFlagsCopy, sourceTileX, sourceTileY, targetTileX, targetTileY);
    if (targetTileCount == 0) return 1;
    targetTiles = Mem_AllocHeap5(targetTileCount * 2);
    Battle_BuildAbilityTileList(targetTiles, actingUnitCopy, weaponIdCopy, abilityIdCopy, tileListFlagsCopy, sourceTileX, sourceTileY, targetTileX, targetTileY);
    i = 0;
    goto cond;
body:
    Map_SetTileHighlightCode(targetTiles[i * 2], targetTiles[i * 2 + 1], Battle_GetUnitTileHighlightCode(actingUnitCopy) & 0xff);
    i++;
cond:
    if (i < targetTileCount) goto body;
    Battle_DimInvalidAbilityTargetActors(targetTiles, targetTileCount, abilityIdCopy, actingUnitCopy, battleContextCopy);
    Mem_Free(targetTiles);
    Map_SetTileHighlightDrawingEnabled(1);
    return 1;
}
