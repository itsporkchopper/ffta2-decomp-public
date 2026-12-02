#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
extern u8 SNDi_SetAlarmHandler(u32, u32, u32);
void SND_SetupAlarm(u32 alarmIndex, u32 b, u32 c, u32 handler, u32 handlerArgument) {
    u32 alarmId = SNDi_SetAlarmHandler(alarmIndex, handler, handlerArgument);
    PushCommand_impl(0x12, alarmIndex, b, c, alarmId);
}
