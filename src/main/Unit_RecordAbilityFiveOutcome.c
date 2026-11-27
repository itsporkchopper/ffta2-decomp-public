#include "types.h"
extern u8 *Unit_GetProperty(u32 a, u32 b);
void Unit_RecordAbilityFiveOutcome(u32 a, u32 b)
{
    u8 *r = Unit_GetProperty(a, 1);
    if (b != 5)
        return;
    if (r != 0)
        r[0x3f] |= 1;
}
