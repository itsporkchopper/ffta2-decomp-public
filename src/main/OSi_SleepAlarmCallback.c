#include "types.h"

typedef struct { u8 pad[0xb0]; u32 alarmForSleep; } T;

extern void OS_WakeupThreadDirect(T *);

void OSi_SleepAlarmCallback(T **threadPtr)
{
    T *thread = *threadPtr;

    *threadPtr = 0;
    thread->alarmForSleep = 0;
    OS_WakeupThreadDirect(thread);
}
