#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptEvaluateCurvePointArgumentFormat[];
extern s32 _ffix(u32);
typedef struct { u32 x, y, z, w; } E;
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart, p[2]; E points[1]; } W;
typedef struct { u8 pad[0x2d0]; W *context; } S;
typedef struct { u32 x, y, z, w; } R;
extern R Curve_EvaluatePointF32(E *, s32, s32);
s32 BattleScriptNative_EvaluateCurvePoint(S *vm)
{
    s32 parameterBits;
    s32 *xOut, *yOut, *zOut;
    R point;
    W *context = vm->context;
    ScriptVm_ReadArguments(vm, gBattleScriptEvaluateCurvePointArgumentFormat, &parameterBits, &xOut, &yOut, &zOut);
    point = Curve_EvaluatePointF32(&context->points[context->curveStart], context->curveEnd - context->curveStart, parameterBits);
    *xOut = _ffix(point.x);
    *yOut = _ffix(point.y);
    *zOut = _ffix(point.z);
    return 2;
}
