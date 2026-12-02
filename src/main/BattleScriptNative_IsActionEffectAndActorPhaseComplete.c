#include "types.h"
typedef struct { u8 pad[0xe]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 actionEffectAndActorPhaseComplete : 1; u8 b6 : 1; u8 b7 : 1; } BattleScriptContextAccess;
#include "script_vm.h"
s32 BattleScriptNative_IsActionEffectAndActorPhaseComplete(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = ((BattleScriptContextAccess *)vmView->clientContext)->actionEffectAndActorPhaseComplete;
    return 2;
}
