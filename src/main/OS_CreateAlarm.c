#include "os_alarm.h"
void OS_CreateAlarm(OsAlarm *alarm) {
    alarm->handler = 0;
    alarm->tag = 0;
}
