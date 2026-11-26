#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptQueueUnitActorStateAnimationArgumentFormat[];
extern void UnitActor_QueueStateAnimation(void *, void *, s32);
s32 BattleScriptNative_QueueUnitActorStateAnimation(void *s)
{
    s32 a;
    void *p;
    ScriptVm_ReadArguments(s, gBattleScriptQueueUnitActorStateAnimationArgumentFormat, &a);
    p = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (p != 0) UnitActor_QueueStateAnimation(Battle_GetContext() + 0x1b8 + 0x9c00, p, 0);
    return 2;
}
