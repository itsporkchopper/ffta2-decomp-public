#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinHasRecordedNonzeroBattleScriptReturnArgumentFormat[];
s32 ScriptBuiltin_HasRecordedNonzeroBattleScriptReturn(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinHasRecordedNonzeroBattleScriptReturnArgumentFormat, &a);
    vmView->f208 = (*(u32 *)(Battle_GetContext() + 0xc930) & 8) ? 1 : 0;
    return 2;
}
