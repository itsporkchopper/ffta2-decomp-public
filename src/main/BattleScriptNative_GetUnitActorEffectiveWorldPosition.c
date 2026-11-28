#include "types.h"
typedef struct { u8 pad[0x14]; u16 worldX, worldHeight, worldZ; } L;
typedef struct { u8 pad[0x70]; L *positionSource; } O;
extern const char gBattleScriptNativeGetUnitActorEffectiveWorldPositionArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern O *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_GetWorldPosition(O *, s16 *, s16 *, s16 *);
#pragma opt_propagation off
s32 BattleScriptNative_GetUnitActorEffectiveWorldPosition(void *vm, u32 functionId)
{
    s32 unit, *worldXOut, *worldHeightOut, *worldZOut;
    s16 worldPosition[3];
    O *actor;
    L *positionSource;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeGetUnitActorEffectiveWorldPositionArgumentFormat, &unit, &worldXOut, &worldHeightOut, &worldZOut);
    actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit);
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
