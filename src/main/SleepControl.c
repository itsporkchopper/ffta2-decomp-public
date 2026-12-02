#include "types.h"

// linker-alias: gSleepPreSleepCallbackRecord gSleepEnableAndPauseRequestState 8 .bss
// linker-alias: gSleepPostSleepCallbackRecord gSleepEnableAndPauseRequestState 20 .bss
typedef struct SleepCallbackRecord {
    u32 callbackAddress;
    u32 argument;
    struct SleepCallbackRecord *next;
} SleepCallbackRecord;

struct {
    u32 enabled;
    u32 audioPauseRequested;
    SleepCallbackRecord preSleep;
    SleepCallbackRecord postSleep;
} gSleepEnableAndPauseRequestState;

extern s32 AudioStream_IsActive(void);
extern void AudioStream_Resume(void);
extern s32 Wireless_IsCommunicationActive(void);
extern void Wireless_MarkSleepResume(void);
void Sleep_ResumeAudioAfterWake(void)
{
    if (AudioStream_IsActive() != 0) AudioStream_Resume();
    if (Wireless_IsCommunicationActive() != 0) Wireless_MarkSleepResume();
    gSleepEnableAndPauseRequestState.audioPauseRequested = 0;
}

extern void AudioStream_RequestPause(void);
extern void Wireless_RequestSleepDisconnect(void);
void Sleep_RequestAudioPause(void)
{
    if (AudioStream_IsActive() != 0) AudioStream_RequestPause();
    if (Wireless_IsCommunicationActive() != 0) Wireless_RequestSleepDisconnect();
    gSleepEnableAndPauseRequestState.audioPauseRequested = 1;
}

extern s32 AudioStream_IsPaused(void);
extern s32 Wireless_IsSleepDisconnectAcknowledged(void);
u32 Sleep_IsAudioPauseComplete(void)
{
    if (AudioStream_IsActive() != 0) {
        if (AudioStream_IsPaused() == 0) return 0;
    }
    if (Wireless_IsCommunicationActive() != 0) {
        if (Wireless_IsSleepDisconnectAcknowledged() == 0) return 0;
    }
    return gSleepEnableAndPauseRequestState.audioPauseRequested;
}

extern void Sleep_NoOpPreSleepCallback(void);
extern void PM_AppendPreSleepCallback(void *callback);
extern void PM_AppendPostSleepCallback(void *callback);
extern char gSleepPreSleepCallbackRecord[];
extern char gSleepPostSleepCallbackRecord[];
void Sleep_InitializeCallbacks(void)
{
    gSleepEnableAndPauseRequestState.preSleep.callbackAddress = (u32)Sleep_NoOpPreSleepCallback;
    gSleepEnableAndPauseRequestState.preSleep.argument = 0;
    PM_AppendPreSleepCallback(gSleepPreSleepCallbackRecord);
    gSleepEnableAndPauseRequestState.postSleep.callbackAddress = (u32)Sleep_ResumeAudioAfterWake;
    gSleepEnableAndPauseRequestState.postSleep.argument = 0;
    PM_AppendPostSleepCallback(gSleepPostSleepCallbackRecord);
    gSleepEnableAndPauseRequestState.enabled = 1;
}

extern void Sleep_RequestAudioPause(void);
extern void PM_GoSleepMode(s32 a, s32 b, s32 c);
void Sleep_ProcessPendingRequest(void)
{
    if (((*(u16 *)0x027fffa8 & 0x8000) >> 15) != 0 && gSleepEnableAndPauseRequestState.enabled != 0) Sleep_RequestAudioPause();
    if (Sleep_IsAudioPauseComplete() != 1) return;
    PM_GoSleepMode(0xc, 0x8000, 0x100);
}

void Sleep_SetEnabled(u32 enabled)
{
    gSleepEnableAndPauseRequestState.enabled = enabled;
}
