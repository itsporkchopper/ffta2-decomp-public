#include "os_alarm.h"
extern u64 OS_GetTick(void);
extern u64 _ll_udiv(u64, u64);
void OSi_InsertAlarm(OsAlarm *alarm, u64 fireTick) {
    OsAlarm *queuedAlarm;
    if (alarm->period != 0) {
        u64 now = OS_GetTick();
        fireTick = alarm->startTick;
        if (fireTick < now) {
            u64 period = alarm->period;
            u64 elapsedPeriods = _ll_udiv(now - fireTick, period);
            fireTick += period * (elapsedPeriods + 1);
        }
    }
    alarm->fireTick = fireTick;
    queuedAlarm = gOsAlarmState.head;
    if (queuedAlarm != 0) {
        do {
            s64 tickDifference = fireTick - queuedAlarm->fireTick;
            if (tickDifference < 0) {
                alarm->prev = queuedAlarm->prev;
                queuedAlarm->prev = alarm;
                alarm->next = queuedAlarm;
                if (alarm->prev != 0) {
                    alarm->prev->next = alarm;
                    return;
                }
                gOsAlarmState.head = alarm;
                OSi_SetTimer(alarm);
                return;
            }
            queuedAlarm = queuedAlarm->next;
        } while (queuedAlarm != 0);
    }
    alarm->next = 0;
    queuedAlarm = gOsAlarmState.tail;
    gOsAlarmState.tail = alarm;
    alarm->prev = queuedAlarm;
    if (alarm->prev != 0) {
        alarm->prev->next = alarm;
        return;
    }
    gOsAlarmState.tail = alarm;
    gOsAlarmState.head = alarm;
    OSi_SetTimer(alarm);
}
