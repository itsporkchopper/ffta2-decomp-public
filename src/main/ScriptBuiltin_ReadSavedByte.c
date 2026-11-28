#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc8]; s32 f2d4; u8 f2d8; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinReadSavedByteArgumentFormat[];
extern s32 SaveData_GetByteVariable(u32);
s32 ScriptBuiltin_ReadSavedByte(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinReadSavedByteArgumentFormat, &a);
    vmView->f208 = SaveData_GetByteVariable((u16)a);
    return 2;
}
