#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptTurnUnitActorArgumentFormat[];
extern void UnitActor_QueueTurnByUnit(s32, u32, u32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *vt; } BattleScriptContextAccess;
typedef struct { u8 pad[0x2d0]; BattleScriptContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_TurnUnitActor(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vm = vmContext;
    s32 unitKey, directionCode, c;
    BattleScriptContextAccess *context = vm->context;
    ScriptVm_ReadArguments(vm, gBattleScriptTurnUnitActorArgumentFormat, &unitKey, &directionCode, &c);
    UnitActor_QueueTurnByUnit(unitKey, directionCode & 0xff, (u16)c);
    goto cond;
body:
    context->vt->f(1);
cond:
    if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey) == 0) goto body;
    return 2;
}
