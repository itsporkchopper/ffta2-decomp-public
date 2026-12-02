#include "script_vm.h"
#include "battle_action.h"
typedef struct A { u8 pad[8]; BattleActionResult *actionContext; } A;
s32 BattleScriptNative_GetActionSelectionArgument(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = ((A *)vmView->clientContext)->actionContext->descriptor.selectionArgument;
    return 2;
}
