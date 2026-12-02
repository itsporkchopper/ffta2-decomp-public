#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptQueueUnitActorStateAnimationArgumentFormat[];
extern void UnitActor_QueueStateAnimation(void *, void *, s32);
s32 BattleScriptNative_QueueUnitActorStateAnimation(void *vmContext, u32 functionId)
{
    s32 unitKey;
    void *actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptQueueUnitActorStateAnimationArgumentFormat, &unitKey);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
    if (actor != 0) UnitActor_QueueStateAnimation(&Battle_GetContext()->actorManager, actor, 0);
    return 2;
}
