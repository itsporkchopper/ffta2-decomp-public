#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char data_0211dd6c[];
extern void UnitActorManager_QueueStateAnimationTransitions(void *, s32, s32);
s32 BattleScriptNative_QueueActorStateAnimationTransitions(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211dd6c, &a);
    UnitActorManager_QueueStateAnimationTransitions(Battle_GetContext() + 0x1b8 + 0x9c00, a, 0);
    return 2;
}
