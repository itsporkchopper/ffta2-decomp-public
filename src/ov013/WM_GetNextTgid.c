#include "types.h"

u32 gWirelessTgidCounter = 0x10000;
extern void RTC_Init(void);
extern s32 RTC_GetTime(u32 *p);

u16 WM_GetNextTgid(void)
{
    u32 rtcTime[3];

    if (gWirelessTgidCounter == 0x10000) {
        RTC_Init();
        if (RTC_GetTime(rtcTime) == 0) {
            gWirelessTgidCounter = (u16)(rtcTime[2] + (rtcTime[1] << 8));
        }
    }
    gWirelessTgidCounter = (u16)(gWirelessTgidCounter + 1);
    return gWirelessTgidCounter;
}
