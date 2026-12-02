#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
s32 ScriptBuiltin_IsSpriteResourceRequestListEmpty(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = 0;
    if (Battle_GetContext()->spriteResourceCache.pendingLoads == 0) vmView->intResult = 1;
    return 2;
}
