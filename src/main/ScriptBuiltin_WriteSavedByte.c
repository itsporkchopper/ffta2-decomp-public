#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc8]; s32 f2d4; u8 f2d8; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinWriteSavedByteArgumentFormat[];
extern void SaveData_SetByteVariable(u32, u32);
s32 ScriptBuiltin_WriteSavedByte(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    if (vmView->f2d8 != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinWriteSavedByteArgumentFormat, &a, &b);
    SaveData_SetByteVariable((u16)a, (u8)b);
    return 2;
}
