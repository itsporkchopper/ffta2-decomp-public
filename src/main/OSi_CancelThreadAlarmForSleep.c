#include "types.h"

typedef struct { u8 pad[0xb0]; u32 alarmForSleep; } T;

extern void OS_CancelAlarm();

void OSi_CancelThreadAlarmForSleep(T *thread)
{
    if (thread->alarmForSleep == 0) {
        return;
    }
    OS_CancelAlarm();
}
