#include "types.h"
extern void Sleep_RequestAudioPause(void);
extern s32 Sleep_IsAudioPauseComplete(void);
extern void PM_GoSleepMode(s32 a, s32 b, s32 c);
extern struct { u32 a; u32 b; } data_02132e60;
void Sleep_ProcessPendingRequest(void)
{
    if (((*(u16 *)0x027fffa8 & 0x8000) >> 15) != 0 && data_02132e60.a != 0) Sleep_RequestAudioPause();
    if (Sleep_IsAudioPauseComplete() != 1) return;
    PM_GoSleepMode(0xc, 0x8000, 0x100);
}