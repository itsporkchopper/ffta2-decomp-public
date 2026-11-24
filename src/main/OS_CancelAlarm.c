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
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OSi_SetTimer(A *);
void OS_CancelAlarm(A *alarm) {
    u32 savedInterrupts;
    A *nextAlarm;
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
