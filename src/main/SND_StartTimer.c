#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
void SND_StartTimer(u32 channels, u32 captures, u32 alarms, u32 flags) {
    PushCommand_impl(0xc, channels, captures, alarms, flags);
}
