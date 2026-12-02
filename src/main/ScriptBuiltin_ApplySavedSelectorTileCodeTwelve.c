#include "types.h"
#include "script_vm.h"
extern s32 Battle_ApplySavedSelectorTileCodeTwelve(void);
s32 ScriptBuiltin_ApplySavedSelectorTileCodeTwelve(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = Battle_ApplySavedSelectorTileCodeTwelve();
    return 2;
}
