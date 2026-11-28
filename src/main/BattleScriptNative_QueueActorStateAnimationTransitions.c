#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptNativeQueueActorStateAnimationTransitionsArgumentFormat[];
extern void UnitActorManager_QueueStateAnimationTransitions(void *, s32, s32);
s32 BattleScriptNative_QueueActorStateAnimationTransitions(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeQueueActorStateAnimationTransitionsArgumentFormat, &a);
    UnitActorManager_QueueStateAnimationTransitions(Battle_GetContext() + 0x1b8 + 0x9c00, a, 0);
    return 2;
}
