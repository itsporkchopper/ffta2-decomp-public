#include "os_alarm.h"
extern void OSi_SetTimerReserved(u32);
extern void OS_DisableIrqMask(u32);
void OS_InitAlarm(void) {
    if (gOsAlarmState.initialized != 0) return;
    gOsAlarmState.initialized = 1;
    OSi_SetTimerReserved(1);
    gOsAlarmState.head = 0;
    gOsAlarmState.tail = 0;
    OS_DisableIrqMask(0x10);
}
