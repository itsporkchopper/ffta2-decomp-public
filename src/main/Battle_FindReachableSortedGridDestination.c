#include "battle_context.h"
#include "battle_action.h"
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern u32 Array_SortGridIndicesByMode(UnitAiRuntime *aiContext, s32 sortMode, u32 rebuildIndexList);
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern u32 Array_GetSortedGridCoordinates(UnitAiRuntime *aiContext, s32 i, u8 *tileXOut, u8 *tileYOut);
extern u32 Battle_IsActorTileAllowedBySearchAndObjects(u8 *unitActor, u32 tileX, u32 tileY, u32 searchNodeValueLimit);
extern u32 Battle_FindUnitReachableDestinationTowardTile(UnitAiRuntime *aiRuntime, u32 targetTileX, u32 targetTileY, u8 *destinationXOut, u8 *destinationYOut);
s32 Battle_FindReachableSortedGridDestination(UnitAiRuntime *aiContext, s32 sortMode, s32 searchNodeValueCap, u8 *destinationTileOut)
{
    u8 *h;
    u32 searchNodeValueLimit;
    s32 sortedTileCount;
    s32 i;
    u32 currentTileX;
    u32 currentTileY;
    u8 tileX, tileY, destinationX, destinationY;
    currentTileX = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2e) & 0xff;
    currentTileY = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x2f) & 0xff;
    sortedTileCount = Array_SortGridIndicesByMode(aiContext, sortMode, 1);
    searchNodeValueLimit = Unit_GetBattleSlotProperty(aiContext->actingUnit, 0x34) & 0xff;
    if (searchNodeValueCap < 0) searchNodeValueLimit = 0xff;
    else if ((s32)searchNodeValueLimit > searchNodeValueCap) searchNodeValueLimit = searchNodeValueCap & 0xff;
    h = (u8 *)Battle_GetContext();
    h = UnitActor_FindByUnit((u8 *)&((BattleContext *)h)->actorManager, aiContext->actingUnit);
    i = 0;
    goto cd;
bd:
    if (Array_GetSortedGridCoordinates(aiContext, i, &tileX, &tileY) == 0) goto nx;
    if (searchNodeValueCap >= 0) {
        if (Battle_IsActorTileAllowedBySearchAndObjects(h, tileX, tileY, searchNodeValueLimit) == 0) goto nx;
        if (currentTileX == tileX && currentTileY == tileY) return 0;
        destinationTileOut[0] = tileX;
        destinationTileOut[1] = tileY;
        return 1;
    } else {
        if (Battle_FindUnitReachableDestinationTowardTile(aiContext, tileX, tileY, &destinationX, &destinationY) == 0) goto nx;
        if (currentTileX == destinationX && currentTileY == destinationY) return 0;
        destinationTileOut[0] = destinationX;
        destinationTileOut[1] = destinationY;
        return 1;
    }
nx:
    i++;
cd:
    if (i < sortedTileCount) goto bd;
    return 0;
}
