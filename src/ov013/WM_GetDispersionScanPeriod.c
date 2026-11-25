#include "types.h"

extern void OS_GetMacAddress(u8 *p);

u16 WM_GetDispersionScanPeriod(void)
{
    u8 buf[6];
    u16 sum;
    s32 i;

    OS_GetMacAddress(buf);
    sum = i = 0;
    for (; i < 6; i++) {
        sum = sum + buf[i];
    }
    sum = sum + *(u32 *)0x27ffc3c;
    sum = sum * 13;
    return sum % 10 + 30;
}
