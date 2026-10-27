#include "types.h"

typedef struct { float f0, f4, f8, fc; } T;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void func_ov003_021399a4(s16 *in, s32 n, float *z, T *a)
{
    s32 i;
    s32 m = n - 1;
    float x;
    i = 0;
    goto t1;
b1:
    a[i].f0 = in[i];
    i++;
t1:
    if (i <= m) goto b1;
    a[m].f8 = 0;
    a[0].f8 = 0;
    i = 1;
    goto t2;
b2:
    a[i].f8 = 3.0f * (a[i + 1].f0 + (a[i - 1].f0 - 2.0f * a[i].f0));
    i++;
t2:
    if (i < m) goto b2;
    z[0] = 0;
    i = 1;
    goto t3;
b3:
    {
        s32 prev = i - 1;
        x = 4.0f - z[prev];
        a[i].f8 = (a[i].f8 - a[prev].f8) / x;
        z[i] = 1.0f / x;
        i++;
    }
t3:
    if (i < m) goto b3;
    i = m - 1;
    goto t4;
b4:
    a[i].f8 = a[i].f8 - a[i + 1].f8 * z[i];
    i--;
t4:
    if (i > 0) goto b4;
    a[m].fc = 0;
    a[m].f4 = 0;
    i = 0;
    goto t5;
b5:
    {
        s32 next = i + 1;
        a[i].fc = (a[next].f8 - a[i].f8) / 3.0f;
        a[i].f4 = ((a[next].f0 - a[i].f0) - a[i].f8) - a[i].fc;
        i++;
    }
t5:
    if (i < m) goto b5;
}
