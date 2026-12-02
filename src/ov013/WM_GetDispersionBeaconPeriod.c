#include "types.h"

extern void OS_GetMacAddress(u8 *p);

u16 WM_GetDispersionBeaconPeriod(void)
{
    u8 macAddress[6];
    u16 sum;
    s32 i;

    OS_GetMacAddress(macAddress);
    sum = i = 0;
    for (; i < 6; i++) {
        sum = sum + macAddress[i];
    }
    sum = sum + *(u32 *)0x27ffc3c;
    sum = sum * 7;
    return sum % 20 + 200;
}
