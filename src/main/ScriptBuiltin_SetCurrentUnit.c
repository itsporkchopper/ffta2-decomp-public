#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetCurrentUnitArgumentFormatStorage[];
s32 ScriptBuiltin_SetCurrentUnit(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSetCurrentUnitArgumentFormatStorage, Battle_GetContext() + 0xc918);
    return 2;
}
