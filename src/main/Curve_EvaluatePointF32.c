#include "types.h"
typedef struct { float a, b, c, d; } F4;
extern const float gPointCurveStartBasis[];
extern const float gPointCurveEndBasis[];
extern const float gPointCurveInteriorBasis[];
extern void Math_TransformVec4F32(float *out, const float *m, const float *v);
void Curve_EvaluatePointF32(F4 *out, F4 *p, s32 n, float t) {
    F4 m[4];
    float u[4];
    float v[4];
    s32 i;
    const float *basis;
    if (n <= 2) {
        ((float *)out)[0] = ((float *)p)[0] + t * (((float *)p)[4] - ((float *)p)[0]);
        ((float *)out)[1] = ((float *)p)[1] + t * (((float *)p)[5] - ((float *)p)[1]);
        ((float *)out)[2] = ((float *)p)[2] + t * (((float *)p)[6] - ((float *)p)[2]);
        return;
    }
    i = (s32)t;
    t = t - (float)i;
    v[3] = 1.0f;
    v[2] = t;
    v[1] = t * t;
    v[0] = t * v[1];
    if (i >= n - 1) {
        *out = (p + n)[-1];
        return;
    }
    if (i < 1) {
        m[0].a = 0.0f;
        m[0].b = 0.0f;
        m[0].c = 0.0f;
        m[0].d = 0.0f;
        m[1].a = p[0].a;
        m[1].b = p[0].b;
        m[1].c = p[0].c;
        m[1].d = p[0].d;
        m[2].a = p[1].a;
        m[2].b = p[1].b;
        m[2].c = p[1].c;
        m[2].d = p[1].d;
        m[3].a = p[2].a;
        m[3].b = p[2].b;
        m[3].c = p[2].c;
        m[3].d = p[2].d;
        basis = gPointCurveStartBasis;
    } else if (i >= n - 2) {
        m[0].a = p[n - 3].a;
        m[0].b = p[n - 3].b;
        m[0].c = p[n - 3].c;
        m[0].d = p[n - 3].d;
        m[1].a = p[n - 2].a;
        m[1].b = p[n - 2].b;
        m[1].c = p[n - 2].c;
        m[1].d = p[n - 2].d;
        m[2].a = p[n - 1].a;
        m[2].b = p[n - 1].b;
        m[2].c = p[n - 1].c;
        m[2].d = p[n - 1].d;
        m[3].a = 0.0f;
        m[3].b = 0.0f;
        m[3].c = 0.0f;
        m[3].d = 0.0f;
        basis = gPointCurveEndBasis;
    } else {
        m[0].a = p[i - 1].a;
        m[0].b = p[i - 1].b;
        m[0].c = p[i - 1].c;
        m[0].d = p[i - 1].d;
        m[1].a = p[i].a;
        m[1].b = p[i].b;
        m[1].c = p[i].c;
        m[1].d = p[i].d;
        m[2].a = p[i + 1].a;
        m[2].b = p[i + 1].b;
        m[2].c = p[i + 1].c;
        m[2].d = p[i + 1].d;
        m[3].a = p[i + 2].a;
        m[3].b = p[i + 2].b;
        m[3].c = p[i + 2].c;
        m[3].d = p[i + 2].d;
        basis = gPointCurveInteriorBasis;
    }
    Math_TransformVec4F32(u, basis, v);
    Math_TransformVec4F32((float *)out, (float *)m, u);
    ((float *)out)[0] *= 0.5f;
    ((float *)out)[1] *= 0.5f;
    ((float *)out)[2] *= 0.5f;
    ((float *)out)[3] *= 0.5f;
}
