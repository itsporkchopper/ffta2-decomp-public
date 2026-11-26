#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptTurnUnitActorArgumentFormat[];
extern void UnitActor_QueueTurnByUnit(s32, u32, u32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *vt; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_TurnUnitActor(S *s)
{
    s32 a, b, c;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, gBattleScriptTurnUnitActorArgumentFormat, &a, &b, &c);
    UnitActor_QueueTurnByUnit(a, b & 0xff, (u16)c);
    goto cond;
body:
    w->vt->f(1);
cond:
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) == 0) goto body;
    return 2;
}
