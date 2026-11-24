#include "types.h"
typedef struct {
    u8 pad[0x40];
    float f40;
    float f44;
    float f48;
} O;
extern void Curve_EvaluatePointF32(float *out, O *o, s32 a, float b);
extern double func_02016930(double x);
extern void Map_SetViewPosition(s32 a, s32 b);
BOOL CameraCurve_Update(O *o) {
    float v[4];
    o->f40 = o->f40 + o->f48;
    Curve_EvaluatePointF32(v, o, (s32)o->f44, o->f40);
    v[0] *= 10.0f; v[0] = (float)func_02016930((double)v[0]); v[1] *= 10.0f; v[1] = (float)func_02016930((double)v[1]);
    Map_SetViewPosition((s32)v[0], (s32)v[1]);
    return o->f40 >= o->f44;
}
