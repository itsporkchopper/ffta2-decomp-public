#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern s32 ResourceLoad_GetEntryPlacementTileCount(void);
s32 ScriptBuiltin_GetEntryPlacementTileCount(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = ResourceLoad_GetEntryPlacementTileCount();
    return 2;
}
