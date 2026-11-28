#include "script_vm_native.h"
#include "pad.h"
typedef struct { u8 pad[0x208]; s32 intResult; } S;




s32 ScriptBuiltin_ReadPadState(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    switch (functionId) {
    case 7: vmView->intResult = Pad_GetHeld(); return 2;
    case 8: vmView->intResult = Pad_GetPressed(); return 2;
    case 9: vmView->intResult = Pad_GetRepeat(); return 2;
    case 10: vmView->intResult = Pad_GetReleased(); return 2;
    default: return -1;
    }
}
