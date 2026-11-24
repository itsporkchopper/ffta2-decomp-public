#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd10[];
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u32 d, u32 e);
s32 BattleScriptNative_QueueUnitActorAnimation(void *s)
{
    s32 a, b, c, d, e;
    ScriptVm_ReadArguments(s, data_0211dd10, &a, &b, &c, &d, &e);
    UnitActor_QueueAnimationByUnit(a, (u16)b, c & 0xff, ((d ? 2 : 0) | (e ? 4 : 0)) & 0xff, 0);
    return 2;
}
