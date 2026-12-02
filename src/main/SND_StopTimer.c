#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
extern void SNDi_IncAlarmId(u32);
void SND_StopTimer(u32 channels, u32 captures, u32 alarms, u32 flags) {
    s32 i;
    u32 t = alarms;
    for (i = 0; i < 8 && t != 0; i++, t >>= 1) {
        if (t & 1) SNDi_IncAlarmId(i);
    }
    PushCommand_impl(0xd, channels, captures, alarms, flags);
}
