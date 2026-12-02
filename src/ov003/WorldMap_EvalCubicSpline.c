#include "types.h"

typedef struct { float f0, f4, f8, fc; } T;
extern double floor(double x);
extern s32 _dfix(double a);

float WorldMap_EvalCubicSpline(float splineParameter, s32 n, T *tbl)
{
    s32 m = n - 1;
    s32 idx = _dfix(floor(splineParameter));
    float t;
    if (idx < 0) {
        idx = 0;
    } else if (idx >= m) {
        idx = m - 1;
    }
    t = splineParameter - (float)idx;
    return tbl[idx].f0 + t * (tbl[idx].f4 + t * (tbl[idx].f8 + t * tbl[idx].fc));
}
