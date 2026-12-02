#include "os_alarm.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern u64 OS_GetTick(void);
extern void OS_Terminate(void);
void OS_SetAlarm(OsAlarm *alarm, u64 delayTicks, OsAlarmHandler handler, void *argument) {
    u32 savedInterrupts;
    if (alarm == 0 || alarm->handler != 0) {
        OS_Terminate();
    }
    savedInterrupts = OS_DisableInterrupts();
    alarm->periodLo = 0;
    alarm->periodHi = 0;
    alarm->handler = handler;
    alarm->argument = argument;
    OSi_InsertAlarm(alarm, delayTicks + OS_GetTick());
    OS_RestoreInterrupts(savedInterrupts);
}
