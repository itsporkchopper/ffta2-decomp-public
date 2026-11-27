#include "types.h"
extern s32 AudioStream_IsActive(void);
extern void AudioStream_Resume(void);
extern s32 Wireless_IsCommunicationActive(void);
extern void Wireless_MarkSleepResume(void);
extern struct { u32 a; u32 b; } gSleepEnableAndPauseRequestState;
void Sleep_ResumeAudioAfterWake(void)
{
    if (AudioStream_IsActive() != 0) AudioStream_Resume();
    if (Wireless_IsCommunicationActive() != 0) Wireless_MarkSleepResume();
    gSleepEnableAndPauseRequestState.b = 0;
}
