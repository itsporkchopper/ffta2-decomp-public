#include "types.h"
typedef struct {
    u8 pad[0x40];
    float parameter;
    float curveEnd;
    float parameterStep;
} O;
extern void Curve_EvaluatePointF32(float *out, O *o, s32 a, float b);
extern double ceil(double x);
extern void Map_SetViewPosition(s32 a, s32 b);
BOOL CameraCurve_Update(O *curve) {
    float point[4];
    curve->parameter = curve->parameter + curve->parameterStep;
    Curve_EvaluatePointF32(point, curve, (s32)curve->curveEnd, curve->parameter);
    point[0] *= 10.0f; point[0] = (float)ceil((double)point[0]); point[1] *= 10.0f; point[1] = (float)ceil((double)point[1]);
    Map_SetViewPosition((s32)point[0], (s32)point[1]);
    return curve->parameter >= curve->curveEnd;
}
