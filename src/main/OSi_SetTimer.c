#include "os_alarm.h"
extern u64 OS_GetTick(void);
extern void OSi_EnterTimerCallback(u32, void *, u32);
extern void OS_EnableIrqMask(u32);
extern void OSi_AlarmHandler(void);
void OSi_SetTimer(OsAlarm *alarm) {
    s64 d;
    u16 v;
    u64 now = OS_GetTick();
    *(vu16 *)0x04000106 = 0;
    d = alarm->fireTick - now;
    OSi_EnterTimerCallback(1, OSi_AlarmHandler, 0);
    if (d < 0) {
        v = 0xfffe;
    } else if (d < 0x10000) {
        v = ~d;
    } else {
        v = 0;
    }
    *(vu16 *)0x04000104 = v;
    *(vu16 *)0x04000106 = 0xc1;
    OS_EnableIrqMask(0x10);
}
