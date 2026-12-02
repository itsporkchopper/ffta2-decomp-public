#include "snd_alarm_callbacks.h"

SndAlarmCallback gSndAlarmCallbacks[SND_ALARM_CALLBACK_COUNT];
void SND_AlarmInit(void) {
    s32 alarmIndex;
    for (alarmIndex = 0; alarmIndex < SND_ALARM_CALLBACK_COUNT; alarmIndex++) {
        gSndAlarmCallbacks[alarmIndex].handler = 0;
        gSndAlarmCallbacks[alarmIndex].handlerArgument = 0;
        gSndAlarmCallbacks[alarmIndex].alarmId = 0;
    }
}
