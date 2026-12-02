#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptEvaluateCurvePointArgumentFormat[];
extern s32 _ffix(u32);
typedef struct { u32 x, y, z, w; } CurvePointWordsAccess;
typedef struct { u8 pad[0xc]; s8 curveEnd, curveStart, p[2]; CurvePointWordsAccess points[1]; } CurveContextAccess;
typedef struct { u32 x, y, z, w; } CurveResultWordsAccess;
extern void Curve_EvaluatePointF32(CurveResultWordsAccess *out, CurvePointWordsAccess *controlPoints, s32 pointCount, float parameter);
s32 BattleScriptNative_EvaluateCurvePoint(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 parameterBits;
    s32 *xOut, *yOut, *zOut;
    CurveResultWordsAccess point;
    CurveContextAccess *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptEvaluateCurvePointArgumentFormat, &parameterBits, &xOut, &yOut, &zOut);
    Curve_EvaluatePointF32(&point, &context->points[context->curveStart], context->curveEnd - context->curveStart, *(float *)&parameterBits);
    *xOut = _ffix(point.x);
    *yOut = _ffix(point.y);
    *zOut = _ffix(point.z);
    return 2;
}
