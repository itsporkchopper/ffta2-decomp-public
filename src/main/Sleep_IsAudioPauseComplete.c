#include "types.h"
extern s32 AudioStream_IsActive(void);
extern s32 AudioStream_IsPaused(void);
extern s32 Wireless_IsCommunicationActive(void);
extern s32 func_020574b4(void);
extern struct { u32 a; u32 b; } data_02132e60;
u32 Sleep_IsAudioPauseComplete(void)
{
    if (AudioStream_IsActive() != 0) {
        if (AudioStream_IsPaused() == 0) return 0;
    }
    if (Wireless_IsCommunicationActive() != 0) {
        if (func_020574b4() == 0) return 0;
    }
    return data_02132e60.b;
}
