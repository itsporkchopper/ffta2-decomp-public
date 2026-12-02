#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptSetCurveRangeArgumentFormat[];
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart; } CurveContextAccess;
s32 BattleScriptNative_SetCurveRange(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 start, count;
    CurveContextAccess *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptSetCurveRangeArgumentFormat, &start, &count);
    context->curveStart = start;
    context->curveEnd = count + start;
    return 2;
}
