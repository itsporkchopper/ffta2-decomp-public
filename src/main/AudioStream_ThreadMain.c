#include "types.h"

extern s32 gAudioStreamAlarmBufferIndex;
extern s32 gAudioStreamRefillBufferIndex;
extern s8 gAudioStreamPauseState;

extern void AudioStream_RefillBuffer(s32 a);
extern void AudioStream_ProcessPause(void);
extern void AudioStream_UpdateVolumeFade(void);
extern void CallbackQueue_YieldToInitializingThread(void);

void AudioStream_ThreadMain(void)
{
    s32 bufferHalf;
    for (;;) {
        bufferHalf = gAudioStreamRefillBufferIndex;
        if (gAudioStreamAlarmBufferIndex != bufferHalf) {
            AudioStream_RefillBuffer(bufferHalf);
            gAudioStreamRefillBufferIndex = gAudioStreamAlarmBufferIndex;
            if (gAudioStreamPauseState == 1) {
                AudioStream_ProcessPause();
            }
        }
        AudioStream_UpdateVolumeFade();
        CallbackQueue_YieldToInitializingThread();
    }
}
