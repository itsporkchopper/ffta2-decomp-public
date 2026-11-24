#include "types.h"
typedef struct A {
    void (*handler)(u32);
    u32 arg;
    u32 pad[1];
    u32 fireLo, fireHi;
    struct A *prev;
    struct A *next;
    u32 periodLo, periodHi;
    u32 startLo, startHi;
} A;
extern struct { u32 pad; A *head; A *tail; } gOsAlarmState;
extern u64 OS_GetTick(void);
extern u64 _ll_udiv(u64, u64);
extern void OSi_SetTimer(A *);
#define P(alarm) (*(u64 *)&(alarm)->periodLo)
#define F(alarm) (*(u64 *)&(alarm)->fireLo)
#define S(alarm) (*(u64 *)&(alarm)->startLo)
void OSi_InsertAlarm(A *alarm, u64 fireTick) {
    A *queuedAlarm;
    if (P(alarm) != 0) {
        u64 now = OS_GetTick();
        fireTick = S(alarm);
        if (fireTick < now) {
            u64 period = P(alarm);
            u64 elapsedPeriods = _ll_udiv(now - fireTick, period);
            fireTick += period * (elapsedPeriods + 1);
        }
    }
    F(alarm) = fireTick;
    queuedAlarm = gOsAlarmState.head;
    if (queuedAlarm != 0) {
        do {
            s64 tickDifference = fireTick - F(queuedAlarm);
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
