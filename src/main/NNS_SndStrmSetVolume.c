#include "nns_sound_stream_channels.h"

typedef struct SndStreamView { u8 pad[0x3c]; s32 volume; s32 f40; s32 f44; s32 channelCount; u8 channelIndices[1]; } SndStreamView;
extern u16 SND_CalcChannelVolume(s32 channelDecibels);
extern void SND_SetChannelVolume(u32 a, u32 b, u32 c);
void NNS_SndStrmSetVolume(SndStreamView *stream, s32 volume)
{
    u32 channelIndex;
    s32 i;
    stream->volume = volume;
    for (i = 0; i < stream->channelCount; i++) {
        s32 channelVolume;
        channelIndex = stream->channelIndices[i];
        channelVolume = SND_CalcChannelVolume(stream->volume + gNnsStreamChannels[channelIndex].volumeOffset);
        SND_SetChannelVolume(1 << channelIndex, channelVolume & 0xff, channelVolume >> 8);
    }
}
