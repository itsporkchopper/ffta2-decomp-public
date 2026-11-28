#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptQueueUnitActorStateAnimationArgumentFormat[];
extern void UnitActor_QueueStateAnimation(void *, void *, s32);
s32 BattleScriptNative_QueueUnitActorStateAnimation(void *vm, u32 functionId)
{
    s32 unitKey;
    void *actor;
    ScriptVm_ReadArguments(vm, gBattleScriptQueueUnitActorStateAnimationArgumentFormat, &unitKey);
    actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey);
    if (actor != 0) UnitActor_QueueStateAnimation(Battle_GetContext() + 0x1b8 + 0x9c00, actor, 0);
    return 2;
}
