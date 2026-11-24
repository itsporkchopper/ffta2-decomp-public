#include "types.h"

u32 PM_GetLCDPower(void)
{
    return (*(vu16 *)0x4000304 & 1) != 0;
}
