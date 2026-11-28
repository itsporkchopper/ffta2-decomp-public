#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinBButtonQueryArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Pad_GetHeld(void);
extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetReleased(void);
s32 ScriptBuiltin_TestBButton(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinBButtonQueryArgumentFormat, &a);
    switch (a) {
    case 0:
        vmView->f208 = (Pad_GetPressed() & 2) != 0;
        break;
    case 1:
        vmView->f208 = (Pad_GetHeld() & 2) != 0;
        break;
    case 2:
        vmView->f208 = (Pad_GetRepeat() & 2) != 0;
        break;
    default:
        vmView->f208 = (Pad_GetReleased() & 2) != 0;
        break;
    }
    return 2;
}
