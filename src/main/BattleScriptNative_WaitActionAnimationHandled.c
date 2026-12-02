#include "script_vm.h"
typedef struct BattleScriptTaskAccess { u8 pad[0xc]; void (*yield)(s32); } BattleScriptTaskAccess;
typedef struct BattleScriptContextAccess { BattleScriptTaskAccess *task; u8 pad[0xa]; u8 b0 : 6; u8 actionAnimationHandled : 1; u8 b7 : 1; } BattleScriptContextAccess;
s32 BattleScriptNative_WaitActionAnimationHandled(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    BattleScriptContextAccess *context = (BattleScriptContextAccess *)vmView->clientContext;
    goto c;
b:
    context->task->yield(1);
c:
    if (context->actionAnimationHandled == 0) goto b;
    return 2;
}
