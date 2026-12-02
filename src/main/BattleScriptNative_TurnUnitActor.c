#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gBattleScriptTurnUnitActorArgumentFormat[];
extern void UnitActor_QueueTurnByUnit(s32, u32, u32);
extern s32 UnitActor_IsQueueEmptyByUnit(void *, s32);
typedef struct { struct { u8 pad[0xc]; void (*yield)(s32); } *task; } BattleScriptContextAccess;
s32 BattleScriptNative_TurnUnitActor(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unitKey, directionCode, c;
    BattleScriptContextAccess *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptTurnUnitActorArgumentFormat, &unitKey, &directionCode, &c);
    UnitActor_QueueTurnByUnit(unitKey, directionCode & 0xff, (u16)c);
    goto cond;
body:
    context->task->yield(1);
cond:
    if (UnitActor_IsQueueEmptyByUnit(&Battle_GetContext()->actorManager, unitKey) == 0) goto body;
    return 2;
}
