#include "os_alarm.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
void OS_CancelAlarm(OsAlarm *alarm) {
    u32 savedInterrupts;
    OsAlarm *nextAlarm;
    savedInterrupts = OS_DisableInterrupts();
    if (alarm->handler == 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return;
    }
    nextAlarm = alarm->next;
    if (nextAlarm == 0) {
        gOsAlarmState.tail = alarm->prev;
    } else {
        nextAlarm->prev = alarm->prev;
    }
    if (alarm->prev != 0) {
        alarm->prev->next = nextAlarm;
    } else {
        gOsAlarmState.head = nextAlarm;
        if (nextAlarm != 0) {
            OSi_SetTimer(nextAlarm);
        }
    }
    alarm->handler = 0;
    alarm->periodLo = 0;
    alarm->periodHi = 0;
    OS_RestoreInterrupts(savedInterrupts);
}
