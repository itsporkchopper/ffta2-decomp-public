#include "os_alarm.h"

typedef struct { u8 pad[0xb0]; OsAlarm *alarmForSleep; } ThreadAlarmView;

void OSi_CancelThreadAlarmForSleep(ThreadAlarmView *thread)
{
    OsAlarm *alarm = thread->alarmForSleep;
    if (alarm == 0) {
        return;
    }
    OS_CancelAlarm(alarm);
}
