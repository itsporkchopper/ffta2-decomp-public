#include "types.h"

extern s32 data_021277e8;
extern s32 data_021277ec;
extern s8 gAudioStreamPauseState;

extern void AudioStream_RefillBuffer(s32 a);
extern void AudioStream_ProcessPause(void);
extern void AudioStream_UpdateVolumeFade(void);
extern void func_0201e204(void);

void AudioStream_ThreadMain(void)
{
    s32 bufferHalf;
    for (;;) {
        bufferHalf = data_021277ec;
        if (data_021277e8 != bufferHalf) {
            AudioStream_RefillBuffer(bufferHalf);
            data_021277ec = data_021277e8;
            if (gAudioStreamPauseState == 1) {
                AudioStream_ProcessPause();
            }
        }
        AudioStream_UpdateVolumeFade();
        func_0201e204();
    }
}
