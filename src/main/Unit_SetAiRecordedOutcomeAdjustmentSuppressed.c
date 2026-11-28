#include "types.h"
extern u8 *Unit_GetProperty(u32 a, u32 b);
void Unit_SetAiRecordedOutcomeAdjustmentSuppressed(u32 a, s32 v)
{
    u8 *r = Unit_GetProperty(a, 1);
    if (r == 0)
        return;
    r[0x3f] &= ~0x20;
    if (v != 0)
        r[0x3f] |= 0x20;
}
