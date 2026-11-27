#include "types.h"
extern u8 *func_020bd270(void);
s32 SaveData_AdjustBoundedIntCounter(s32 d)
{
    u8 *b = func_020bd270();
    s32 v = *(s32 *)(b + 0x25dc) + d;
    s32 over = 0;
    if (v > 99999999) {
        over = v - 99999999;
        v = 99999999;
    } else if (v < 0) {
        over = v;
        v = 0;
    }
    *(s32 *)(b + 0x25dc) = v;
    return over;
}
