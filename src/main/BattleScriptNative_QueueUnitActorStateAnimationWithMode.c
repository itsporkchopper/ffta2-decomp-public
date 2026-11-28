#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptQueueUnitActorStateAnimationWithModeArgumentFormat[];
extern void UnitActor_QueueStateAnimationByUnit(void *, s32, s32);
s32 BattleScriptNative_QueueUnitActorStateAnimationWithMode(void *vm, u32 functionId)
{
    s32 unitKey, b;
    ScriptVm_ReadArguments(vm, gBattleScriptQueueUnitActorStateAnimationWithModeArgumentFormat, &unitKey, &b);
    UnitActor_QueueStateAnimationByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey, b);
    return 2;
}
