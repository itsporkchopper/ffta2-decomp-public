#include "types.h"

extern u32 gAudioStreamImaDecoder0[2];
extern u32 gAudioStreamImaDecoder1[2];

void AudioStream_ResetImaStates(void)
{
    gAudioStreamImaDecoder0[0] = 0;
    gAudioStreamImaDecoder0[1] = 0;
    gAudioStreamImaDecoder1[0] = 0;
    gAudioStreamImaDecoder1[1] = 0;
}
