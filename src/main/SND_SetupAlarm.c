#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
extern u32 SNDi_SetAlarmHandler(u32, u32, u32);
void SND_SetupAlarm(u32 a, u32 b, u32 c, u32 d, u32 e) {
    u32 r = SNDi_SetAlarmHandler(a, d, e);
    PushCommand_impl(0x12, a, b, c, r);
}
