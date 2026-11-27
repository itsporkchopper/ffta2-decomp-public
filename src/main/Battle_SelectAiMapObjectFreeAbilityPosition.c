#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off
typedef struct N { struct N *next; u8 p0[0xc]; u16 abilityId; } N;
typedef struct { u16 abilityId; u16 shuffleKey; } AiPlacementAbilityShuffleRecord;
typedef struct { u8 tileX, tileY; } TileCoordinateBytePair;
extern void BattleMapObject_CountActiveEntriesByGroup(u8 *groupOneCountOut, u8 *groupTwoCountOut, u8 *c);
extern s32 Unit_GetProperty(u32 unit, s32 propertyId);
extern N **Battle_GetCurrentAiAbilityList(u8 *aiContext);
extern s32 Ability_UsesMapObjectPlacementTargeting(u32 abilityId);
extern s32 Rand_NextU16(void);
extern void Array_SortRecordsWithWorkspace(void *sortWorkspace, void *records, s32 recordSize, s32 recordCount, void *compare);
extern s32 Battle_CompareAiAbilityShuffleKeys(void *leftRecord, void *rightRecord);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 Array_SortGridIndicesByMode(u8 *aiContext, s32 sortMode, u32 initializeFullGrid);
extern void Array_GetSortedGridCoordinates(u8 *aiContext, s32 sortedTileIndex, u8 *tileXOut, u8 *tileYOut);
extern s32 Battle_IsTileAllowedForMapObjectPlacement(u32 tileX, u32 tileY);
extern u32 Unit_FindAtTile(u32 tileX, u32 tileY);
extern s32 BattleMapObject_FindFirstEntryAtTile(u8 *mapObjectContext, u32 tileX, u32 tileY);
extern u32 Unit_GetNthWeapon(u32 unit, s32 weaponIndex);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 actingUnit, u32 weaponId, s32 abilityId, s32 flags, s32 sourceTileX, s32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern void Battle_PushAiTileListLevel(u8 *aiContext);
extern void Battle_PopAiTileListLevel(u8 *aiContext);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *unitActor, u32 tileX, u32 tileY, u32 searchNodeValueLimit);
static inline BOOL chk(u32 unit) { return (Unit_GetProperty(unit, 8) & 1) != 0; }
s32 Battle_SelectAiMapObjectFreeAbilityPosition(u8 *aiContext, u16 *selectedAbilityIdOut, s32 placementTileSortMode, s32 sourceTileSortMode, u8 *placementTileOut, u8 *sourceTileOut, s32 minimumPlacementScanCount)
{
    AiPlacementAbilityShuffleRecord abilityShuffleRecords[0x20];
    u8 sortWorkspace[0x65];
    TileCoordinateBytePair fallbackSourceTile;
    u8 placementTileX;
    u8 placementTileY;
    u8 sourceTileX;
    u8 sourceTileY;
    u8 groupOneActiveEntryCount;
    u8 groupTwoActiveEntryCount;
    u8 v3c;
    s32 placementTileCount;
    s32 placementTileIndex;
    s32 abilityCount;
    s32 abilityIndex;
    u32 searchNodeValueLimit;
    u16 abilityId;
    u32 occupyingUnit;
    s32 tileIndex;
    u8 *abilityTilePairs;
    u8 *tileListCursor;
    u8 *actingUnitActor;
    s32 abilityTileCount;
    N *abilityNode;
    u8 *abilityTilePair;
    fallbackSourceTile.tileY = 0xff;
    fallbackSourceTile.tileX = 0xff;
    BattleMapObject_CountActiveEntriesByGroup(&groupOneActiveEntryCount, &groupTwoActiveEntryCount, &v3c);
    if (chk(*(u32 *)aiContext)) {
        if (groupTwoActiveEntryCount >= 8) return 0;
    } else if (!chk(*(u32 *)aiContext)) {
        if (groupOneActiveEntryCount >= 8) return 0;
    }
    if (sourceTileOut == 0 || (*(u32 *)(aiContext + 0x11008) & 2) == 0) {
        if (placementTileOut == 0 || (*(u32 *)(aiContext + 0x11008) & 1) == 0) return 0;
    }
    abilityCount = 0;
    abilityNode = *Battle_GetCurrentAiAbilityList(aiContext);
    goto cn;
bn:
    if (Ability_UsesMapObjectPlacementTargeting(abilityNode->abilityId) != 0) {
        abilityShuffleRecords[abilityCount].abilityId = abilityNode->abilityId;
        abilityShuffleRecords[abilityCount].shuffleKey = Rand_NextU16();
        abilityCount++;
    }
    abilityNode = abilityNode->next;
cn:
    if (abilityNode != 0) goto bn;
    if (abilityCount == 0) return 0;
    Array_SortRecordsWithWorkspace(sortWorkspace, abilityShuffleRecords, 4, abilityCount, Battle_CompareAiAbilityShuffleKeys);
    actingUnitActor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, *(u32 *)aiContext);
    searchNodeValueLimit = Unit_GetBattleSlotProperty(*(u32 *)aiContext, 0x34);
    placementTileCount = Array_SortGridIndicesByMode(aiContext, placementTileSortMode, 1);
    abilityTilePairs = aiContext + 8 + 0x10000;
    placementTileIndex = 0;
    goto cm;
bm:
    Array_GetSortedGridCoordinates(aiContext, placementTileIndex, &placementTileX, &placementTileY);
    if (Battle_IsTileAllowedForMapObjectPlacement(placementTileX, placementTileY) == 0) goto nm;
    occupyingUnit = Unit_FindAtTile(placementTileX, placementTileY);
    if (placementTileOut != 0) {
        placementTileOut[0] = placementTileX;
        placementTileOut[1] = placementTileY;
    }
    if (BattleMapObject_FindFirstEntryAtTile(Battle_GetContext() + 0x328 + 0xc400, placementTileX, placementTileY) != 0) goto nm;
    if (*(u32 *)aiContext == occupyingUnit) {
        if ((*(u32 *)(aiContext + 0x11008) & 2) == 0) goto nm;
    } else if (occupyingUnit != 0) goto nm;
    abilityIndex = 0;
    goto ck;
bk:
    abilityId = abilityShuffleRecords[abilityIndex].abilityId;
    abilityTileCount = Battle_BuildAbilityTileList(abilityTilePairs, *(u32 *)aiContext, Unit_GetNthWeapon(*(u32 *)aiContext, 0), abilityId, 0x10, placementTileX, placementTileY, (s8)placementTileX, (s8)placementTileY);
    if (abilityTileCount == 0) goto nk;
    Battle_PushAiTileListLevel(aiContext);
    tileListCursor = aiContext + 0x80 + *(s32 *)(aiContext + 0x74) * 0x802;
    tileIndex = 0;
    *(u16 *)(tileListCursor + 0x800) = tileIndex;
    goto cj;
bj:
    abilityTilePair = abilityTilePairs + tileIndex * 2;
    if (sourceTileOut == 0 || (*(u32 *)(aiContext + 0x11008) & 2) == 0) {
        if (abilityTilePair[0] != aiContext[4] || abilityTilePair[1] != aiContext[5]) goto nj;
    }
    ((u16 *)tileListCursor)[(*(u16 *)(tileListCursor + 0x800))++] = aiContext[8] * abilityTilePair[1] + abilityTilePair[0];
nj:
    tileIndex++;
cj:
    if (tileIndex < abilityTileCount) goto bj;
    if (*(u16 *)(tileListCursor + 0x800) == 0) {
        Battle_PopAiTileListLevel(aiContext);
        goto nk;
    }
    Array_SortGridIndicesByMode(aiContext, sourceTileSortMode, 0);
    tileIndex = 0;
    tileListCursor += 0x800;
    goto cj2;
bj2:
    Array_GetSortedGridCoordinates(aiContext, tileIndex, &sourceTileX, &sourceTileY);
    if (Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, sourceTileX, sourceTileY, (u16)searchNodeValueLimit) != 0) {
        if (sourceTileOut != 0 && (*(u32 *)(aiContext + 0x11008) & 2)) {
            sourceTileOut[0] = sourceTileX;
            sourceTileOut[1] = sourceTileY;
            if (placementTileOut == 0 || (*(u32 *)(aiContext + 0x11008) & 1) == 0) {
                if (sourceTileX == aiContext[4] && sourceTileY == aiContext[5]) {
                    Battle_PopAiTileListLevel(aiContext);
                    return 0;
                }
                Battle_PopAiTileListLevel(aiContext);
                return 3;
            }
            if (sourceTileX == aiContext[4] && sourceTileY == aiContext[5]) {
                *selectedAbilityIdOut = abilityId;
                Battle_PopAiTileListLevel(aiContext);
                return 2;
            }
            *selectedAbilityIdOut = abilityId;
            Battle_PopAiTileListLevel(aiContext);
            return 1;
        }
        if (sourceTileX == aiContext[4] && sourceTileY == aiContext[5]) {
            *selectedAbilityIdOut = abilityId;
            Battle_PopAiTileListLevel(aiContext);
            return 2;
        }
    } else {
        if (fallbackSourceTile.tileX == 0xff && Battle_IsActorTileAllowedBySearchAndObjects(actingUnitActor, sourceTileX, sourceTileY, 0xff) != 0) {
            fallbackSourceTile.tileX = sourceTileX;
            fallbackSourceTile.tileY = sourceTileY;
        }
    }
nj2:
    tileIndex++;
cj2:
    if (tileIndex < *(u16 *)tileListCursor) goto bj2;
    Battle_PopAiTileListLevel(aiContext);
nk:
    abilityIndex++;
ck:
    if (abilityIndex < abilityCount) goto bk;
nm:
    placementTileIndex++;
cm:
    if (placementTileIndex < placementTileCount || placementTileIndex < minimumPlacementScanCount) goto bm;
    if (fallbackSourceTile.tileX != 0xff && sourceTileOut != 0 && (*(u32 *)(aiContext + 0x11008) & 2)) {
        *(TileCoordinateBytePair *)sourceTileOut = fallbackSourceTile;
        return 3;
    }
    return 0;
}
