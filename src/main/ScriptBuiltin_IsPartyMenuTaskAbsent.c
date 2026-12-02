#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern s32 PartyMenu_IsMenuTaskAbsent(void);
s32 ScriptBuiltin_IsPartyMenuTaskAbsent(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = PartyMenu_IsMenuTaskAbsent();
    return 2;
}
