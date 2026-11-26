#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptAddCurvePointArgumentFormat[];
extern u32 _fflt(s32);
typedef struct { u32 x, y, z, w; } E;
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart, p[2]; E points[1]; } W;
typedef struct { u8 pad[0x208]; s32 result; u8 pad2[0xc4]; W *context; } S;
s32 BattleScriptNative_AddCurvePoint(S *vm)
{
    s32 x, y, z;
    W *context = vm->context;
    ScriptVm_ReadArguments(vm, gBattleScriptAddCurvePointArgumentFormat, &x, &y, &z);
    context->points[context->curveEnd].x = _fflt(x);
    context->points[context->curveEnd].y = _fflt(y);
    context->points[context->curveEnd].z = _fflt(z);
    context->curveEnd++;
    vm->result = context->curveEnd;
    return 2;
}
