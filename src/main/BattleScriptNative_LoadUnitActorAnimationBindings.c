#include "types.h"
extern const char data_0211dc0c[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void UnitActor_LoadAnimationBindingsInCurrentDirectionByUnit(s32, u16, s32);
s32 BattleScriptNative_LoadUnitActorAnimationBindings(void *self)
{
    s32 a, b, c;
    ScriptVm_ReadArguments(self, data_0211dc0c, &a, &b, &c);
    UnitActor_LoadAnimationBindingsInCurrentDirectionByUnit(a, b, c);
    return 2;
}
