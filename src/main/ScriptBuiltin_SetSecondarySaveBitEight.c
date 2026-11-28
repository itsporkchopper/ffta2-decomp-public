#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x2d8]; u8 f2d8; } S;
typedef struct { u32 pad : 8; u32 f : 1; } B;
extern const char gScriptBuiltinSetSecondarySaveBitEightArgumentFormatStorage[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern B *SaveData_GetSecondaryBlockThunk(void);
s32 ScriptBuiltin_SetSecondarySaveBitEight(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    B *b = SaveData_GetSecondaryBlockThunk();
    if (vmView->f2d8 != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSetSecondarySaveBitEightArgumentFormatStorage, &a);
    b->f = a;
    return 2;
}
