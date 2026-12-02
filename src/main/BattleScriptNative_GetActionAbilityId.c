#include "battle_action.h"
typedef struct { u8 pad[8]; BattleActionResult *actionContext; } W;
#include "script_vm.h"
s32 BattleScriptNative_GetActionAbilityId(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = ((W *)vmView->clientContext)->actionContext->descriptor.abilityId;
    return 2;
}
