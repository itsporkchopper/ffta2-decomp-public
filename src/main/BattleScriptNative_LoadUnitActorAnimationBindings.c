#include "types.h"
extern const char gBattleScriptNativeLoadUnitActorAnimationBindingsArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void UnitActor_LoadAnimationBindingsInCurrentDirectionByUnit(s32, u16, s32);
s32 BattleScriptNative_LoadUnitActorAnimationBindings(void *self, u32 functionId)
{
    s32 a, b, c;
    ScriptVm_ReadArguments(self, gBattleScriptNativeLoadUnitActorAnimationBindingsArgumentFormat, &a, &b, &c);
    UnitActor_LoadAnimationBindingsInCurrentDirectionByUnit(a, b, c);
    return 2;
}
