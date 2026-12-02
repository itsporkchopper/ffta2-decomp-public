#include "snd_alarm_callbacks.h"
void SNDi_IncAlarmId(u32 alarmIndex) {
    SndAlarmCallback *callback = &gSndAlarmCallbacks[alarmIndex];
    callback->alarmId++;
}
