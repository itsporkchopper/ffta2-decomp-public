#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptSetCurveRangeArgumentFormat[];
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart; } CurveContextAccess;
typedef struct { u8 pad[0x2d0]; CurveContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_SetCurveRange(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 start, count;
    CurveContextAccess *context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptSetCurveRangeArgumentFormat, &start, &count);
    context->curveStart = start;
    context->curveEnd = count + start;
    return 2;
}
