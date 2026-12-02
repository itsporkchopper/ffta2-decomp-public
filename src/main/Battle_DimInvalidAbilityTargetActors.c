#include "battle_context.h"
#pragma opt_strength_reduction off
extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32 mode);
extern void *UnitActorManager_FindActorCoveringTile(void *actorManager, u32 x, u32 y);
extern void *UnitActor_GetUnit(void *unitActor);
extern s32 Battle_GetAbilityTargetResultClass(void *battleContext, s32 abilityId, s32 sourceUnit, void *targetUnit);
extern void UnitActor_SetColor(void *actor, s32 color);
void Battle_DimInvalidAbilityTargetActors(u8 *abilityTilePairs, s32 n, s32 abilityId, s32 actingUnit, BattleContext *battleContext)
{
    s32 cursorMode;
    s32 i;
    s32 actorsSinceYield;
    void *unitActor;
    void *targetUnit;
    s32 abilityIdArg, actingUnitArg;
    volatile s32 savedCursorMode;
    volatile s32 actingUnitCopy;
    volatile s32 abilityIdCopy;
    abilityIdCopy = abilityId;
    actingUnitCopy = actingUnit;
    cursorMode = MapCursor_GetMode();
    savedCursorMode = cursorMode;
    if (cursorMode == 1 || savedCursorMode == 4) {
        MapCursor_SetMode(4);
    } else {
        MapCursor_SetMode(0);
    }
    actorsSinceYield = 0;
    i = actorsSinceYield;
    goto cond;
body:
    unitActor = UnitActorManager_FindActorCoveringTile(&battleContext->actorManager, abilityTilePairs[i * 2], abilityTilePairs[i * 2 + 1]);
    if (unitActor == 0) goto next;
    targetUnit = UnitActor_GetUnit(unitActor);
    abilityIdArg = abilityIdCopy;
    actingUnitArg = actingUnitCopy;
    if (Battle_GetAbilityTargetResultClass(battleContext, abilityIdArg, actingUnitArg, targetUnit) == 0) {
        UnitActor_SetColor(unitActor, 0x4210);
    }
    actorsSinceYield++;
    if (actorsSinceYield < 3) goto next;
    actorsSinceYield = 0;
    battleContext->task->yield(1);
next:
    i++;
cond:
    if (i < n) goto body;
    MapCursor_SetMode(savedCursorMode);
}
