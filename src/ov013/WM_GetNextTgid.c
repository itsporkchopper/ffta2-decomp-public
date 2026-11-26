#include "types.h"

extern u32 gWirelessTgidCounter;
extern void RTC_Init(void);
extern s32 RTC_GetTime(u32 *p);

u16 WM_GetNextTgid(void)
{
    u32 t[3];

    if (gWirelessTgidCounter == 0x10000) {
        RTC_Init();
        if (RTC_GetTime(t) == 0) {
            gWirelessTgidCounter = (u16)(t[2] + (t[1] << 8));
        }
    }
    gWirelessTgidCounter = (u16)(gWirelessTgidCounter + 1);
    return gWirelessTgidCounter;
}
