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
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern u64 OS_GetTick(void);
extern void OSi_InsertAlarm(A *, u64);
extern void OS_Terminate(void);
void OS_SetAlarm(A *alarm, u64 delayTicks, void (*handler)(u32), u32 arg) {
    u32 savedInterrupts;
    if (alarm == 0 || alarm->handler != 0) {
        OS_Terminate();
    }
    savedInterrupts = OS_DisableInterrupts();
    alarm->periodLo = 0;
    alarm->periodHi = 0;
    alarm->handler = handler;
    alarm->arg = arg;
    OSi_InsertAlarm(alarm, delayTicks + OS_GetTick());
    OS_RestoreInterrupts(savedInterrupts);
}
