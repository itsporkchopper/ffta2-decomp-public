#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd48[];
extern void UnitActor_QueueCommand0BByUnit(s32, s32);
s32 BattleScriptNative_QueueUnitActorCommand0B(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211dd48, &a, &b);
    UnitActor_QueueCommand0BByUnit(a, b);
    return 2;
}
