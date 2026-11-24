#include "types.h"
extern u32 gOsAlarmState[];
extern void func_02008528(u32);
extern void OS_DisableIrqMask(u32);
void OS_InitAlarm(void) {
    if (*(u16 *)gOsAlarmState != 0) return;
    *(u16 *)gOsAlarmState = 1;
    func_02008528(1);
    gOsAlarmState[1] = 0;
    gOsAlarmState[2] = 0;
    OS_DisableIrqMask(0x10);
}
