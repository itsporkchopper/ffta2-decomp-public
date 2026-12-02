#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptMovementTileInteractionQueryArgumentFormat[];
extern s32 Battle_HasMovementTileInteractionResult(void);
s32 ScriptBuiltin_QueryMovementTileInteractionStatus(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptMovementTileInteractionQueryArgumentFormat, &a, &b);
    switch (b) {
    case 0:
        vmView->intResult = Battle_HasMovementTileInteractionResult();
        break;
    case 1:
        vmView->intResult = 1;
        break;
    case 2:
        vmView->intResult = 1;
        break;
    }
    return 2;
}
