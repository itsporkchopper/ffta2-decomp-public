#include "types.h"

extern u32 PMi_SetLCDPower(u32, u32, u32, u32);

u32 PM_SetLCDPower(u32 a)
{
    if (a != 1) {
        a = 0;
    }
    return PMi_SetLCDPower(a, 0, 0, 1);
}
