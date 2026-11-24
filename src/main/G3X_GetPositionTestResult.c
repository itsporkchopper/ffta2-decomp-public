#include "types.h"

s32 G3X_GetPositionTestResult(u32 *a, u32 *b)
{
    vu32 *r = (vu32 *)0x4000600;
    if (r[0] & 1) {
        return -1;
    }
    a[0] = r[8];
    a[1] = r[9];
    a[2] = r[10];
    *b = r[11];
    return 0;
}
