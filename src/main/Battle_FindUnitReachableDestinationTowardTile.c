#include "battle_context.h"
#include "unit_actor.h"
#include "battle_action.h"

extern BattleContext *Battle_GetContext(void);
extern UnitActor *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 BattleSlot_GetProperty(u32 battleSlot, u32 propertyId);
extern void UnitActor_GetBattleSlotPosition(UnitActor *unitActor, u8 *tileXOut, u8 *tileYOut);
extern s32 Battle_FindTileSearchDestinationAlongPath(void *tileSearchRequest, u32 x, u32 y, u8 *destinationXOut, u8 *destinationYOut, u16 searchNodeValueLimit);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(UnitActor *unitActor, u32 tileX, u32 tileY, u16 searchNodeValueLimit);

s32 Battle_FindUnitReachableDestinationTowardTile(UnitAiRuntime *aiRuntime, u32 targetTileX, u32 targetTileY, u8 *destinationXOut, u8 *destinationYOut)
{
    s32 destinationFound;
    UnitActor *unitActor;
    s32 searchNodeValueLimit;
    unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, aiRuntime->actingUnit);
    searchNodeValueLimit = BattleSlot_GetProperty(Unit_GetProperty(aiRuntime->actingUnit, 1), 0x34);
    destinationFound = 0;
    if (unitActor->tileSearchRequest == 0) {
        UnitActor_GetBattleSlotPosition(unitActor, destinationXOut, destinationYOut);
        destinationFound = 1;
        goto done;
    }
    goto cond;
body:
    destinationFound = Battle_FindTileSearchDestinationAlongPath(unitActor->tileSearchRequest, targetTileX, targetTileY, destinationXOut, destinationYOut, searchNodeValueLimit);
    if (destinationFound != 0 && Battle_IsActorTileAllowedBySearchAndObjects(unitActor, destinationXOut[0], destinationYOut[0], searchNodeValueLimit) != 0) {
        goto done;
    }
    searchNodeValueLimit--;
cond:
    if (searchNodeValueLimit >= 0) goto body;
done:
    return destinationFound;
}
