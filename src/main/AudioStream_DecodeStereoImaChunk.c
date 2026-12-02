#include "types.h"

extern void AudioStream_DecodeImaSamples(u8 *src, s16 *dst, s32 n, s32 *decoderState);

void AudioStream_DecodeStereoImaChunk(u8 *compressedData, s16 *firstPcmOut, s16 *secondPcmOut, s32 *firstDecoderState, s32 *secondDecoderState)
{
    s32 blockIndex = 3;
    goto cond;
body:
    AudioStream_DecodeImaSamples(compressedData, firstPcmOut, 0x100, firstDecoderState);
    firstPcmOut += 0x100;
    AudioStream_DecodeImaSamples(compressedData + 0x80, secondPcmOut, 0x100, secondDecoderState);
    compressedData += 0x100;
    secondPcmOut += 0x100;
    blockIndex--;
cond:
    if (blockIndex >= 0) goto body;
}
