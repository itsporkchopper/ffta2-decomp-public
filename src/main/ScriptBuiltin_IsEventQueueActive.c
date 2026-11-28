#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc8]; s32 f2d4; u8 f2d8; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 EventScript_IsQueueActive(void);
s32 ScriptBuiltin_IsEventQueueActive(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = EventScript_IsQueueActive();
    return 2;
}
