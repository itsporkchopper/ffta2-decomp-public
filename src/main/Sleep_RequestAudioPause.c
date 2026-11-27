#include "types.h"
extern s32 AudioStream_IsActive(void);
extern void AudioStream_RequestPause(void);
extern s32 Wireless_IsCommunicationActive(void);
extern void Wireless_RequestSleepDisconnect(void);
extern struct { u32 a; u32 b; } data_02132e60;
void Sleep_RequestAudioPause(void)
{
    if (AudioStream_IsActive() != 0) AudioStream_RequestPause();
    if (Wireless_IsCommunicationActive() != 0) Wireless_RequestSleepDisconnect();
    data_02132e60.b = 1;
}
