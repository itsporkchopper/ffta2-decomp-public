#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptPlayUnitActorAnimationArgumentFormat[];
extern void UnitActor_QueueAnimationByUnit(s32, u16, u8, s32, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
typedef struct { u8 pad[0xc]; void (*yield)(s32); } ScriptTaskCallbacksAccess;
s32 BattleScriptNative_PlayUnitActorAnimation(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unitKey, animationId, directionCode;
    void *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptPlayUnitActorAnimationArgumentFormat, &unitKey, &animationId, &directionCode);
    UnitActor_QueueAnimationByUnit(unitKey, animationId, directionCode, 0, 0);
    do {
        ((struct { ScriptTaskCallbacksAccess *v; } *)context)->v->yield(1);
    } while (UnitActor_IsQueueEmptyByUnit(&Battle_GetContext()->actorManager, unitKey) == 0);
    return 2;
}
