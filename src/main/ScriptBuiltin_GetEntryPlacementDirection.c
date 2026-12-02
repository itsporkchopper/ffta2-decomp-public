#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern s32 EventScript_GetEntryDataHeaderValue(s32);
s32 ScriptBuiltin_GetEntryPlacementDirection(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = (u8)EventScript_GetEntryDataHeaderValue(0);
    return 2;
}
