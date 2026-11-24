#include "types.h"
extern u32 gOsVAlarmState[];
extern void OS_DisableIrqMask(u32);
void OS_InitVAlarm(void) {
    if (*(u16 *)gOsVAlarmState != 0) return;
    *(u16 *)gOsVAlarmState = 1;
    gOsVAlarmState[3] = 0;
    gOsVAlarmState[4] = 0;
    OS_DisableIrqMask(0x4);
    gOsVAlarmState[2] = 0;
    gOsVAlarmState[1] = 0;
}
