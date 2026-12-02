#include "os_alarm.h"
extern u8 gOsIrqHandlerTable[];
extern u64 OS_GetTick(void);
extern void OS_DisableIrqMask(u32);
void OSi_ArrangeTimer(void) {
    OsAlarm *alarm;
    OsAlarm *nextAlarm;
    OsAlarmHandler handler;
    u64 now;
    *(vu16 *)0x04000106 = 0;
    OS_DisableIrqMask(0x10);
    ((u32 *)gOsIrqHandlerTable)[0xffe] |= 0x10;
    now = OS_GetTick();
    alarm = gOsAlarmState.head;
    if (alarm == 0) return;
    if (now < alarm->fireTick) {
        OSi_SetTimer(alarm);
        return;
    }
    nextAlarm = alarm->next;
    gOsAlarmState.head = nextAlarm;
    if (nextAlarm == 0) {
        gOsAlarmState.tail = 0;
    } else {
        nextAlarm->prev = 0;
    }
    handler = alarm->handler;
    if (alarm->period == 0) {
        alarm->handler = 0;
    }
    if (handler != 0) {
        handler(alarm->argument);
    }
    if (alarm->period != 0) {
        alarm->handler = handler;
        OSi_InsertAlarm(alarm, 0);
    }
    if (gOsAlarmState.head != 0) {
        OSi_SetTimer(gOsAlarmState.head);
    }
}
