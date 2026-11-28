#include "types.h"

extern u32 Unit_GetProperty(void *unit, s32 propertyId);
extern u32 BitArray_Test(u32 bitsAddress, u32 bitIndex);

u32 Unit_TestFlagSafe(void *unit, u32 flagIndex)
{
    u32 flagBitsAddress = Unit_GetProperty(unit, 0x27);

    if (flagBitsAddress == 0) {
        return 0;
    }
    return BitArray_Test(flagBitsAddress, flagIndex);
}
