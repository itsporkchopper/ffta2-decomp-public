#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptEvaluateCurvePointArgumentFormat[];
extern s32 _ffix(u32);
typedef struct { u32 x, y, z, w; } CurvePointWordsAccess;
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart, p[2]; CurvePointWordsAccess points[1]; } CurveContextAccess;
typedef struct { u8 pad[0x2d0]; CurveContextAccess *context; } BattleScriptVmAccess;
typedef struct { u32 x, y, z, w; } CurveResultWordsAccess;
extern CurveResultWordsAccess Curve_EvaluatePointF32(CurvePointWordsAccess *, s32, s32);
s32 BattleScriptNative_EvaluateCurvePoint(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 parameterBits;
    s32 *xOut, *yOut, *zOut;
    CurveResultWordsAccess point;
    CurveContextAccess *context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptEvaluateCurvePointArgumentFormat, &parameterBits, &xOut, &yOut, &zOut);
    point = Curve_EvaluatePointF32(&context->points[context->curveStart], context->curveEnd - context->curveStart, parameterBits);
    *xOut = _ffix(point.x);
    *yOut = _ffix(point.y);
    *zOut = _ffix(point.z);
    return 2;
}
