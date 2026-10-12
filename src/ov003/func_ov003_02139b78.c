#include "types.h"

typedef struct { float f0, f4, f8, fc; } T;
extern double func_02016b34(double a);
extern s32 func_02017f20(double a);

float func_ov003_02139b78(float a, s32 n, T *tbl)
{
    s32 m = n - 1;
    s32 idx = func_02017f20(func_02016b34(a));
    float t;
    if (idx < 0) {
        idx = 0;
    } else if (idx >= m) {
        idx = m - 1;
    }
    t = a - (float)idx;
    return tbl[idx].f0 + t * (tbl[idx].f4 + t * (tbl[idx].f8 + t * tbl[idx].fc));
}
