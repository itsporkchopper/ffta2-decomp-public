#include "types.h"
#include "script_vm.h"
extern s32 ClanPub_GetSelectedEntryIndicatorCount(void);
s32 ScriptBuiltin_GetClanPubSelectedEntryIndicatorCount(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = ClanPub_GetSelectedEntryIndicatorCount();
    return 2;
}
