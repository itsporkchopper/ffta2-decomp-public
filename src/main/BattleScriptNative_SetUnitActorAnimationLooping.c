#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorAnimationLoopingArgumentFormat[];
extern void UnitActorManager_SetAnimationLooping(void *, void *, s32);
s32 BattleScriptNative_SetUnitActorAnimationLooping(void *s)
{
    s32 a, b;
    void *p;
    ScriptVm_ReadArguments(s, gBattleScriptSetUnitActorAnimationLoopingArgumentFormat, &a, &b);
    p = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    UnitActorManager_SetAnimationLooping(Battle_GetContext() + 0x1b8 + 0x9c00, p, b);
    return 2;
}
