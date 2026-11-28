#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinGetSceneUnitNameSourceCodeArgumentFormat[];
extern s32 EventScript_SelectSceneUnitNameSourceCode(s32);
s32 ScriptBuiltin_GetSceneUnitNameSourceCode(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetSceneUnitNameSourceCodeArgumentFormat, &a);
    vmView->f208 = EventScript_SelectSceneUnitNameSourceCode((u8)a);
    return 2;
}
