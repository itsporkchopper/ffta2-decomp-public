#include "types.h"
s32 SaveData_AdjustBoundedByteCounter(u8 *p, s32 d)
{
    s32 over = 0;
    s16 v = *p + d;
    if (v > 99) {
        over = (s16)(v - 99);
        v = 99;
    } else if (v < 1) {
        over = v;
        v = 1;
    }
    *p = v;
    return over;
}
