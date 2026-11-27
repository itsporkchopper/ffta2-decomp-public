#include "types.h"
extern s32 AudioStream_IsActive(void);
extern void AudioStream_Resume(void);
extern s32 Wireless_IsCommunicationActive(void);
extern void func_020574a4(void);
extern struct { u32 a; u32 b; } data_02132e60;
void Sleep_ResumeAudioAfterWake(void)
{
    if (AudioStream_IsActive() != 0) AudioStream_Resume();
    if (Wireless_IsCommunicationActive() != 0) func_020574a4();
    data_02132e60.b = 0;
}
