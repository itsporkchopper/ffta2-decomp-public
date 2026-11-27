#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de64[];
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_FindByUnit(u8 *, s32);
extern void UnitActorManager_SetDoubleAnimationStepEnabled(u8 *, s32, s32);
extern void func_0205934c(u8 *, s32, s32);
s32 BattleScriptNative_SetUnitActorAnimationStepMode(void *s)
{
    s32 a, b;
    s32 e;
    ScriptVm_ReadArguments(s, data_0211de64, &a, &b);
    e = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (e != 0) {
        UnitActorManager_SetDoubleAnimationStepEnabled(Battle_GetContext() + 0x1b8 + 0x9c00, e, 0);
        func_0205934c(Battle_GetContext() + 0x1b8 + 0x9c00, e, 0);
        switch (b) {
        case 1: UnitActorManager_SetDoubleAnimationStepEnabled(Battle_GetContext() + 0x1b8 + 0x9c00, e, 1); break;
        case 2: func_0205934c(Battle_GetContext() + 0x1b8 + 0x9c00, e, 1); break;
        }
    }
    return 2;
}
