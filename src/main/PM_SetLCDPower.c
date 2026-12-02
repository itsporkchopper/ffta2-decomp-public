#include "types.h"

extern u32 PMi_SetLCDPower(u32, u32, u32, u32);

u32 PM_SetLCDPower(u32 lcdPower)
{
    if (lcdPower != 1) {
        lcdPower = 0;
    }
    return PMi_SetLCDPower(lcdPower, 0, 0, 1);
}
