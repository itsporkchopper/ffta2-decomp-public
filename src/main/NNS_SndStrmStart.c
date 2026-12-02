#include "types.h"
typedef struct SndStreamView { u8 pad[0x24]; s32 f24_0 : 1; s32 sleepCallbacksRegistered : 1; u8 pad2[0x18]; s32 alarmIndex; u32 channelMask; } SndStreamView;
extern void SND_StartTimer(u32 channels, u32 captures, u32 alarms, u32 flags);
extern void PM_PrependPreSleepCallback(void *callback);
extern void PM_AppendPostSleepCallback(void *callback);
void NNS_SndStrmStart(SndStreamView *stream)
{
    SND_StartTimer(stream->channelMask, 0, 1 << stream->alarmIndex, 0);
    if (stream->sleepCallbacksRegistered) return;
    PM_PrependPreSleepCallback((u8 *)stream + 8);
    PM_AppendPostSleepCallback((u8 *)stream + 0x14);
    stream->sleepCallbacksRegistered = 1;
}
