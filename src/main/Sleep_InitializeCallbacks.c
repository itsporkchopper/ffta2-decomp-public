#include "types.h"
extern void Sleep_NoOpPreSleepCallback(void);
extern void Sleep_ResumeAudioAfterWake(void);
extern void PM_AppendPreSleepCallback(void *a);
extern void PM_AppendPostSleepCallback(void *a);
extern char gSleepPreSleepCallbackRecord[];
extern char gSleepPostSleepCallbackRecord[];
extern struct { u32 a, b, c, d, e, f, g, h; } gSleepEnableAndPauseRequestState;
void Sleep_InitializeCallbacks(void)
{
    gSleepEnableAndPauseRequestState.c = (u32)Sleep_NoOpPreSleepCallback;
    gSleepEnableAndPauseRequestState.d = 0;
    PM_AppendPreSleepCallback(gSleepPreSleepCallbackRecord);
    gSleepEnableAndPauseRequestState.f = (u32)Sleep_ResumeAudioAfterWake;
    gSleepEnableAndPauseRequestState.g = 0;
    PM_AppendPostSleepCallback(gSleepPostSleepCallbackRecord);
    gSleepEnableAndPauseRequestState.a = 1;
}
