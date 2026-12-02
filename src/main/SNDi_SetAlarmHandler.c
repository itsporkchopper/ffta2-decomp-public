#include "snd_alarm_callbacks.h"
u8 SNDi_SetAlarmHandler(u32 alarmIndex, u32 handler, u32 handlerArgument) {
    SndAlarmCallback *callback;
    gSndAlarmCallbacks[alarmIndex].handler = (SndAlarmHandler)handler;
    callback = &gSndAlarmCallbacks[alarmIndex];
    callback->handlerArgument = handlerArgument;
    return ++callback->alarmId;
}
