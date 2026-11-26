#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptSetCurveRangeArgumentFormat[];
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart; } W;
typedef struct { u8 pad[0x2d0]; W *context; } S;
s32 BattleScriptNative_SetCurveRange(S *vm)
{
    s32 start, count;
    W *context = vm->context;
    ScriptVm_ReadArguments(vm, gBattleScriptSetCurveRangeArgumentFormat, &start, &count);
    context->curveStart = start;
    context->curveEnd = count + start;
    return 2;
}
