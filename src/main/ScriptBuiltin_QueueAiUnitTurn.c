#include "types.h"
#include "script_vm.h"
extern u8 gScriptBuiltinQueueAiUnitTurnArgumentFormat[];
#include "battle_action.h"
extern void Battle_QueueAiUnitTurn(UnitAiRuntime *aiContext, u32 direction);
s32 ScriptBuiltin_QueueAiUnitTurn(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 x;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinQueueAiUnitTurnArgumentFormat, &x);
    Battle_QueueAiUnitTurn(gBattleCurrentUnitAiRuntime[0], (u8)x);
    return 2;
}
