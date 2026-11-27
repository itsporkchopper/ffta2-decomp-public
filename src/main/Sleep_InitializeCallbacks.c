#include "types.h"
extern void Sleep_NoOpPreSleepCallback(void);
extern void Sleep_ResumeAudioAfterWake(void);
extern void PM_AppendPreSleepCallback(void *a);
extern void PM_AppendPostSleepCallback(void *a);
extern char data_02132e68[];
extern char data_02132e74[];
extern struct { u32 a, b, c, d, e, f, g, h; } data_02132e60;
void Sleep_InitializeCallbacks(void)
{
    data_02132e60.c = (u32)Sleep_NoOpPreSleepCallback;
    data_02132e60.d = 0;
    PM_AppendPreSleepCallback(data_02132e68);
    data_02132e60.f = (u32)Sleep_ResumeAudioAfterWake;
    data_02132e60.g = 0;
    PM_AppendPostSleepCallback(data_02132e74);
    data_02132e60.a = 1;
}
