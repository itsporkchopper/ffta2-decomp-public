#include "os_alarm.h"

typedef struct { u8 pad[0xb0]; OsAlarm *alarmForSleep; } T;

extern void OS_WakeupThreadDirect(T *);

void OSi_SleepAlarmCallback(void *argument)
{
    T **threadPtr = argument;
    T *thread = *threadPtr;

    *threadPtr = 0;
    thread->alarmForSleep = 0;
    OS_WakeupThreadDirect(thread);
}
