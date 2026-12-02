#include "battle_context.h"
#include "unit_actor.h"
#include "script_vm.h"
typedef struct { s32 x, y, z; } FxVector3;
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptNativeMoveUnitActorToTileArgumentFormat[];
extern UnitActor *UnitActor_FindByUnit(s32, s32);
extern s32 VEC_Distance(FxVector3 *, FxVector3 *);
extern s32 _s32_div_f(s32, s32);
extern void UnitActor_QueuePositionMove(s32, UnitActor *, s16, s16, s16, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(s32, s32);
s32 BattleScriptNative_MoveUnitActorToTile(void *vmContext, u32 functionId)
{
    s32 unit, targetTileX, targetTileY, distanceDivisor;
    FxVector3 startPosition, destinationPosition;
    UnitActor *actor;
    s32 moveDuration;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeMoveUnitActorToTileArgumentFormat, &unit, &targetTileX, &targetTileY, &distanceDivisor);
    actor = UnitActor_FindByUnit((s32)&Battle_GetContext()->actorManager, unit);
    if (actor != 0) {
        startPosition.x = actor->worldX << 12;
        startPosition.z = actor->worldZ << 12;
        destinationPosition.x = (targetTileX * 32 + 16) << 12;
        destinationPosition.z = (targetTileY * 32 + 16) << 12;
        destinationPosition.y = 0;
        startPosition.y = 0;
        moveDuration = VEC_Distance(&startPosition, &destinationPosition);
        moveDuration = _s32_div_f(moveDuration, distanceDivisor);
        UnitActor_QueuePositionMove((s32)&Battle_GetContext()->actorManager, actor, targetTileX * 32 + 16, targetTileY * 32 + 16, (s16)(moveDuration >> 12), 1);
        for (;;) {
            if (UnitActor_IsQueueEmptyByUnit((s32)&Battle_GetContext()->actorManager, unit) != 0) break;
            Battle_GetContext()->task->yield(1);
        }
    }
    return 2;
}
