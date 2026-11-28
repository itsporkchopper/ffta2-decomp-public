#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeQueueUnitActorPaletteTintArgumentFormatStorage[];
extern void UnitActor_QueuePaletteTintByUnit(s32, s32, u32, u32);
s32 BattleScriptNative_QueueUnitActorPaletteTint(void *vm, u32 functionId)
{
    s32 a, b, c, d;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeQueueUnitActorPaletteTintArgumentFormatStorage, &a, &b, &c, &d);
    UnitActor_QueuePaletteTintByUnit(a, b, c & 0xff, (u16)d);
    return 2;
}
