#ifndef FFTA2_OS_ALARM_H
#define FFTA2_OS_ALARM_H

#include "assert_size.h"
#include "types.h"

typedef void (*OsAlarmHandler)(void *argument);

typedef struct OsAlarm {
    OsAlarmHandler handler;
    void *argument;
    u32 tag;
    /* The DS alarm aligns its 64-bit ticks on four-byte boundaries. */
    u64 fireTick;
    struct OsAlarm *prev;
    struct OsAlarm *next;
    union {
        u64 period;
        struct {
            u32 periodLo;
            u32 periodHi;
        };
    };
    u64 startTick;
} OsAlarm;
SYSTEM_DATA_ASSERT_SIZE(OsAlarm, 0x2c);

typedef struct {
    u16 initialized;
    u16 reserved;
    OsAlarm *head;
    OsAlarm *tail;
} OsAlarmState;
SYSTEM_DATA_ASSERT_SIZE(OsAlarmState, 0xc);

extern OsAlarmState gOsAlarmState;

void OS_CreateAlarm(OsAlarm *alarm);
void OS_SetAlarm(OsAlarm *alarm, u64 delayTicks, OsAlarmHandler handler, void *argument);
void OS_CancelAlarm(OsAlarm *alarm);
void OSi_InsertAlarm(OsAlarm *alarm, u64 fireTick);
void OSi_SetTimer(OsAlarm *alarm);
void OSi_SleepAlarmCallback(void *argument);

#endif
