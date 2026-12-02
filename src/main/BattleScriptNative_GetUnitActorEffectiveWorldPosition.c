#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
typedef struct { u8 pad[0x14]; u16 worldX, worldHeight, worldZ; } PositionSourceView;
extern const char gBattleScriptNativeGetUnitActorEffectiveWorldPositionArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern UnitActor *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_GetWorldPosition(UnitActor *, s16 *, s16 *, s16 *);
#pragma opt_propagation off
s32 BattleScriptNative_GetUnitActorEffectiveWorldPosition(void *vmContext, u32 functionId)
{
    s32 unit, *worldXOut, *worldHeightOut, *worldZOut;
    s16 worldPosition[3];
    UnitActor *actor;
    PositionSourceView *positionSource;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeGetUnitActorEffectiveWorldPositionArgumentFormat, &unit, &worldXOut, &worldHeightOut, &worldZOut);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unit);
    positionSource = actor->positionSource;
    if (positionSource == 0) {
        UnitActor_GetWorldPosition(actor, &worldPosition[0], &worldPosition[1], &worldPosition[2]);
    } else {
        u16 worldX = positionSource->worldX;
        u16 worldHeight = positionSource->worldHeight;
        worldPosition[0] = worldX;
        worldPosition[1] = worldHeight;
        worldPosition[2] = positionSource->worldZ;
    }
    *worldXOut = worldPosition[0];
    *worldHeightOut = worldPosition[1];
    *worldZOut = worldPosition[2];
    return 2;
}
