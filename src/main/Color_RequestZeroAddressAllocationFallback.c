#include "types.h"

extern u32 gColorZeroAddressAllocationFallbackRequestStorage;

void Color_RequestZeroAddressAllocationFallback(void)
{
    gColorZeroAddressAllocationFallbackRequestStorage = 1;
}
