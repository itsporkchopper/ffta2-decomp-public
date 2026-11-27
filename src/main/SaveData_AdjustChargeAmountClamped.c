#include "types.h"
extern u8 *SaveData_GetUnitRosterBase(void);
s32 SaveData_AdjustChargeAmountClamped(s32 d)
{
    u8 *b = SaveData_GetUnitRosterBase();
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
