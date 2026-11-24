#include "types.h"
extern u32 gOsAlarmState[];
extern void OSi_SetTimerReserved(u32);
extern void OS_DisableIrqMask(u32);
void OS_InitAlarm(void) {
    if (*(u16 *)gOsAlarmState != 0) return;
    *(u16 *)gOsAlarmState = 1;
    OSi_SetTimerReserved(1);
    gOsAlarmState[1] = 0;
    gOsAlarmState[2] = 0;
    OS_DisableIrqMask(0x10);
}
