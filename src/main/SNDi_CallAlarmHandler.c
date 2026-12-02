#include "snd_alarm_callbacks.h"
void SNDi_CallAlarmHandler(u32 alarmHandle) {
    SndAlarmCallback *callback = &gSndAlarmCallbacks[(u8)alarmHandle];
    if ((u8)((s32)alarmHandle >> 8) != callback->alarmId) return;
    if (callback->handler == 0) return;
    callback->handler(callback->handlerArgument);
}
