#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptSetCurveRangeArgumentFormat[];
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart; } CurveContextAccess;
typedef struct { u8 pad[0x2d0]; CurveContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_SetCurveRange(BattleScriptVmAccess *vm)
{
    s32 start, count;
    CurveContextAccess *context = vm->context;
    ScriptVm_ReadArguments(vm, gBattleScriptSetCurveRangeArgumentFormat, &start, &count);
    context->curveStart = start;
    context->curveEnd = count + start;
    return 2;
}
