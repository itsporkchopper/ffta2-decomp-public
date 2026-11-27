#include "types.h"
extern u8 func_02066f84(u32 a, u32 b);
BOOL Unit_HasRecordedZeroHitChance(u32 a)
{
    return (func_02066f84(a, 3) & 0x40) != 0;
}
