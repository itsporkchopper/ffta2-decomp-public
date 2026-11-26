#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptPlayUnitActorAnimationArgumentFormat[];
extern void UnitActor_QueueAnimationByUnit(s32, u16, u8, s32, s32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
typedef struct { u8 pad[0xc]; void (*f)(s32); } V;
typedef struct { u8 pad[0x2d0]; struct { V *v; } *f2d0; } S;
s32 BattleScriptNative_PlayUnitActorAnimation(S *s)
{
    s32 a, b, c;
    void *q = s->f2d0;
    ScriptVm_ReadArguments(s, gBattleScriptPlayUnitActorAnimationArgumentFormat, &a, &b, &c);
    UnitActor_QueueAnimationByUnit(a, b, c, 0, 0);
    do {
        ((struct { V *v; } *)q)->v->f(1);
    } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0);
    return 2;
}
