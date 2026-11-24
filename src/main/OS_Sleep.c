#include "types.h"

typedef struct T {
    u8 pad0[0xb0];
    void *alarmForSleep;
} T;

extern struct { u8 pad[8]; T **currentThreadPtr; } gOsThreadState;

extern void OS_CreateAlarm(void *);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SetAlarm(void *, u64, void *, void *);
extern void OS_SleepThread(void *);
extern void OSi_SleepAlarmCallback();

void OS_Sleep(u32 msec)
{
    T *currentThread;
    u8 alarm[0x2c];
    u32 savedInterrupts;

    OS_CreateAlarm(alarm);
    currentThread = *gOsThreadState.currentThreadPtr;
    savedInterrupts = OS_DisableInterrupts();
    currentThread->alarmForSleep = alarm;
    OS_SetAlarm(alarm, ((u64)msec * 0x82ea) >> 6, OSi_SleepAlarmCallback, &currentThread);
    while (currentThread != 0) {
        OS_SleepThread(0);
    }
    OS_RestoreInterrupts(savedInterrupts);
}
