#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinFindAdjacentGeneratedReplacementTargetArgumentFormatStorage[];
extern s32 Unit_FindAdjacentGeneratedReplacementTarget(s32);
s32 ScriptBuiltin_FindAdjacentGeneratedReplacementTarget(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindAdjacentGeneratedReplacementTargetArgumentFormatStorage, &a);
    vmView->f208 = Unit_FindAdjacentGeneratedReplacementTarget(a);
    return 2;
}
