#include "types.h"

extern u32 data_02128fa4;

void Color_RequestZeroAddressAllocationFallback(void)
{
    data_02128fa4 = 1;
}
