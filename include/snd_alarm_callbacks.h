#ifndef FFTA2_SND_ALARM_CALLBACKS_H
#define FFTA2_SND_ALARM_CALLBACKS_H

#include "types.h"

typedef void (*SndAlarmHandler)(u32 argument);

typedef struct {
    SndAlarmHandler handler;
    u32 handlerArgument;
    u8 alarmId;
    u8 reserved[3];
} SndAlarmCallback;

enum { SND_ALARM_CALLBACK_COUNT = 8 };

extern SndAlarmCallback gSndAlarmCallbacks[SND_ALARM_CALLBACK_COUNT];

typedef char SndAlarmCallbackSizeCheck[(sizeof(SndAlarmCallback) == 12) ? 1 : -1];

#endif
