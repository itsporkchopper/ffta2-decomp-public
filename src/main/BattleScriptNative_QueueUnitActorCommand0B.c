#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeQueueUnitActorCommand0BArgumentFormat[];
extern void UnitActor_QueueCommand0BByUnit(s32, s32);
s32 BattleScriptNative_QueueUnitActorCommand0B(void *vm, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeQueueUnitActorCommand0BArgumentFormat, &a, &b);
    UnitActor_QueueCommand0BByUnit(a, b);
    return 2;
}
