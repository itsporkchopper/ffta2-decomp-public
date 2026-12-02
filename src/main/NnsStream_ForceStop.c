#include "types.h"
typedef struct S { u8 pad[0x24]; s32 f24_0 : 1; s32 f24_1 : 1; u8 pad2[0x18]; s32 f40; u32 f44; } S;
extern void SND_StopTimer(u32 channels, u32 captures, u32 alarms, u32 flags);
extern void PM_DeletePreSleepCallback(void *callback);
extern void PM_DeletePostSleepCallback(void *callback);
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32 flags);
extern void SND_WaitForCommandProc(u32 n);
extern void NnsStream_ReleaseState(S *s);
void NnsStream_ForceStop(S *s)
{
    if (s->f24_1) {
        u32 r;
        SND_StopTimer(s->f44, 0, 1 << s->f40, 0);
        PM_DeletePreSleepCallback((u8 *)s + 8);
        PM_DeletePostSleepCallback((u8 *)s + 0x14);
        s->f24_1 = 0;
        r = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(r);
    }
    NnsStream_ReleaseState(s);
}
