#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

typedef struct { u16 pad0[5]; u16 pad : 3; u16 f3 : 1; } X;
extern const char gScriptBuiltinSetAiReferenceComparisonCommandModeEnabledArgumentFormat[];
extern X *gBattleCurrentUnitAiRuntime;
s32 ScriptBuiltin_SetAiReferenceComparisonCommandModeEnabled(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSetAiReferenceComparisonCommandModeEnabledArgumentFormat, &a);
    if (a != 0) {
        gBattleCurrentUnitAiRuntime->f3 = 1;
    } else {
        gBattleCurrentUnitAiRuntime->f3 = 0;
    }
    return 2;
}
