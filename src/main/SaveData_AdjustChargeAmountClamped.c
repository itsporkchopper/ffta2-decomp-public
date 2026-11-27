#include "types.h"
extern u8 *func_020bd270(void);
s32 SaveData_AdjustChargeAmountClamped(s32 d)
{
    u8 *b = func_020bd270();
    s16 v = *(s16 *)(b + 0x25e0) + d;
    s32 over = 0;
    if (v > 9999) {
        over = (s16)(v - 9999);
        v = 9999;
    } else if (v < 0) {
        over = v;
        v = 0;
    }
    *(s16 *)(b + 0x25e0) = v;
    return over;
}
