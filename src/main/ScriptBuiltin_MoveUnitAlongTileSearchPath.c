#include "battle_context.h"
#include "unit_actor.h"
#include "unit_actor_movement.h"
#include "script_vm.h"
extern const char gScriptBuiltinMoveUnitAlongTileSearchPathArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern UnitActor *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern s32 ScriptBuiltin_EnsureUnitTileSearchRequest(void *, u32);
extern s32 Battle_IsTileSearchRequestQueued(void *request);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Unit_GetBattleSlotProperty(s32 unit, s32 propertyId);
extern void UnitActor_AnnotateMovementPath(UnitActor *actor, u8 *movementCommands, s32 currentTileX, s32 currentTileY, s32 useUnitDataMovementMode);
extern void UnitActor_RunMovementWithCameraTracking(u8 *actorManager, UnitActor *actor, u8 *movementCommands, s32 movementStepIncrement, void *waitContext);
s32 ScriptBuiltin_MoveUnitAlongTileSearchPath(void *vm, u32 functionId)
{
    s32 unit, destinationTileX, destinationTileY, movementStepIncrement;
    UnitActorMovementCommand movementCommands[64];
    UnitActor *unitActor;
    s32 t;
    BattleContext *battleContext;
    ScriptVm_ReadArguments(vm, gScriptBuiltinMoveUnitAlongTileSearchPathArgumentFormat, &unit, &destinationTileX, &destinationTileY, &movementStepIncrement);
    unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor != 0) {
        if (unitActor->tileSearchRequest == 0) {
            ScriptBuiltin_EnsureUnitTileSearchRequest(vm, 0x108);
            t = 1;
        w:
            if (Battle_IsTileSearchRequestQueued(unitActor->tileSearchRequest) != 0) {
                Battle_GetContext()->task->yield(t);
                goto w;
            }
        }
        MI_CpuFill8(&movementCommands, 0, sizeof(movementCommands));
        Battle_BuildTileSearchPath(unitActor->tileSearchRequest, movementCommands, (u8)destinationTileX, (u8)destinationTileY);
        t = Unit_GetBattleSlotProperty(unit, 0x2e);
        UnitActor_AnnotateMovementPath(unitActor, (u8 *)&movementCommands, (u8)t, (u8)Unit_GetBattleSlotProperty(unit, 0x2f), 0);
        battleContext = Battle_GetContext();
        UnitActor_RunMovementWithCameraTracking((u8 *)&battleContext->actorManager, unitActor, (u8 *)&movementCommands, movementStepIncrement, (void *)Battle_GetContext()->task);
    }
    return 2;
}
