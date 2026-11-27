#include "types.h"
s32 Math_SubtractAndClampMinimum(s32 *p, s32 d, s32 mn)
{
    s32 v = *p - d;
    *p = v;
    if (v < mn) {
        *p = mn;
        return 1;
    }
    return 0;
}
