#include "types.h"
extern s32 AudioStream_IsActive(void);
extern void AudioStream_RequestPause(void);
extern s32 Wireless_IsCommunicationActive(void);
extern void func_02057488(void);
extern struct { u32 a; u32 b; } data_02132e60;
void Sleep_RequestAudioPause(void)
{
    if (AudioStream_IsActive() != 0) AudioStream_RequestPause();
    if (Wireless_IsCommunicationActive() != 0) func_02057488();
    data_02132e60.b = 1;
}
