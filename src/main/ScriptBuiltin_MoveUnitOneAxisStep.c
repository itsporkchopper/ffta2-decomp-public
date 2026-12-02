#include "battle_context.h"
#include "script_vm.h"
#include "unit_actor_movement.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
extern void Dir_DecodeAxisStep(u32, s8 *, s8 *);
extern void UnitActor_GetBattleSlotPosition(u8 *, u8 *, u8 *);
extern void UnitActor_AnnotateMovementPath(u8 *, u8 *, u8, u8, u32);
extern void UnitActor_RunMovementWithCameraTracking(u8 *, u8 *, u8 *, u32, u32);
extern void UnitActor_SyncTilePlacementFromWorldPosition(u8 *);
extern const u8 gScriptBuiltinMoveUnitOneAxisStepArgumentFormat[];
s32 ScriptBuiltin_MoveUnitOneAxisStep(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    struct {
        u8 currentTileY, currentTileX;
        s8 stepDeltaY, stepDeltaX;
        UnitActorMovementCommand movementCommands[2];
        u32 movementStepIncrement, stepDirection, unit;
    } L;
    u8 *unitActor;
    u32 destinationTileX, destinationTileY, z;
    ScriptVm_ReadArguments(self, gScriptBuiltinMoveUnitOneAxisStepArgumentFormat, &L.unit, &L.stepDirection, &L.movementStepIncrement);
    unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, L.unit);
    self->intResult = 0;
    if (unitActor != 0) {
        Dir_DecodeAxisStep(L.stepDirection, &L.stepDeltaX, &L.stepDeltaY);
        UnitActor_GetBattleSlotPosition(unitActor, &L.currentTileX, &L.currentTileY);
        z = 0;
        L.movementCommands[0].opcode = z;
        destinationTileX = L.currentTileX + L.stepDeltaX;
        destinationTileY = L.currentTileY + L.stepDeltaY;
        L.movementCommands[1].destinationTileX = destinationTileX & 0xff;
        L.movementCommands[1].destinationTileX = destinationTileX & 0xff;
        L.movementCommands[0].destinationTileY = destinationTileY;
        L.movementCommands[1].destinationTileY = destinationTileY & 0xff;
        L.movementCommands[1].destinationTileY = destinationTileY & 0xff;
        L.movementCommands[0].destinationTileX = destinationTileX;
        L.movementCommands[1].opcode = 0xff;
        UnitActor_AnnotateMovementPath(unitActor, (u8 *)&L.movementCommands, L.currentTileX, L.currentTileY, z);
        {
            BattleContext *actorManagerContext = Battle_GetContext();
            BattleContext *taskContext = Battle_GetContext();
            UnitActor_RunMovementWithCameraTracking((u8 *)&actorManagerContext->actorManager, unitActor, (u8 *)&L.movementCommands, L.movementStepIncrement, (u32)taskContext->task);
        }
        self->intResult = 1;
        UnitActor_SyncTilePlacementFromWorldPosition(unitActor);
    }
    return 2;
}
