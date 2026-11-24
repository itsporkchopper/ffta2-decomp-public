#pragma opt_lifetimes off
#include "types.h"

extern const s32 gAudioStreamImaStepTable[];
extern const s32 gAudioStreamImaIndexTable[];

void AudioStream_DecodeImaSamples(u8 *compressedData, s16 *pcmOut, s32 sampleCount, s32 *decoderState)
{
    s32 stepFx8;
    s32 predictorFx8;
    s32 stepIndex;
    u32 packedNibble;
    s32 nibble;
    const s32 *indexDeltas;
    s32 useLowNibble;
    s32 deltaFx8;
    predictorFx8 = decoderState[0];
    stepIndex = decoderState[1];
    useLowNibble = 0;
    packedNibble = 0;
    indexDeltas = gAudioStreamImaIndexTable;
    stepFx8 = gAudioStreamImaStepTable[stepIndex];
    goto cond;
body:
    if (useLowNibble != 0) {
        nibble = packedNibble;
    } else {
        packedNibble = *compressedData++;
        nibble = packedNibble >> 4;
        packedNibble &= 0xf;
    }
    sampleCount--;
    useLowNibble = useLowNibble == 0;
    stepIndex += indexDeltas[nibble];
    if (stepIndex < 0) {
        stepIndex = 0;
    }
    if (stepIndex > 0x58) {
        stepIndex = 0x58;
    }
    deltaFx8 = stepFx8 >> 3;
    if (nibble & 4) {
        deltaFx8 += stepFx8;
    }
    if (nibble & 2) {
        deltaFx8 += stepFx8 >> 1;
    }
    if (nibble & 1) {
        deltaFx8 += stepFx8 >> 2;
    }
    if (nibble & 8) {
        predictorFx8 -= deltaFx8;
    } else {
        predictorFx8 += deltaFx8;
    }
    if (predictorFx8 < -0x800000) {
        predictorFx8 = -0x800000;
    }
    if (predictorFx8 > 0x7fff00) {
        predictorFx8 = 0x7fff00;
    }
    stepFx8 = gAudioStreamImaStepTable[stepIndex];
    *pcmOut++ = (predictorFx8 + 0x80) / 256;
cond:
    if (sampleCount > 0) goto body;
    decoderState[0] = predictorFx8;
    decoderState[1] = stepIndex;
}
