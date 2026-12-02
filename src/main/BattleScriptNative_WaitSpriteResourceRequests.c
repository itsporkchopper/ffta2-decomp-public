#include "battle_context.h"
typedef struct { struct { u8 pad[0xc]; void (*yield)(s32); } *task; } BattleScriptContextAccess;
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
s32 BattleScriptNative_WaitSpriteResourceRequests(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    BattleScriptContextAccess *context = vmView->clientContext;
    for (;;) {
        if (Battle_GetContext()->spriteResourceCache.pendingLoads == 0) break;
        context->task->yield(1);
    }
    return 2;
}
