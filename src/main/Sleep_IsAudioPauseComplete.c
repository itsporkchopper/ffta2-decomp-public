#include "types.h"
extern s32 AudioStream_IsActive(void);
extern s32 AudioStream_IsPaused(void);
extern s32 Wireless_IsCommunicationActive(void);
extern s32 Wireless_IsSleepDisconnectAcknowledged(void);
extern struct { u32 a; u32 b; } gSleepEnableAndPauseRequestState;
u32 Sleep_IsAudioPauseComplete(void)
{
    if (AudioStream_IsActive() != 0) {
        if (AudioStream_IsPaused() == 0) return 0;
    }
    if (Wireless_IsCommunicationActive() != 0) {
        if (Wireless_IsSleepDisconnectAcknowledged() == 0) return 0;
    }
    return gSleepEnableAndPauseRequestState.b;
}
