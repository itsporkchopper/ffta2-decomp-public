#pragma opt_lifetimes off
#include "types.h"

const s32 gAudioStreamImaIndexTable[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8,
};

const s32 gAudioStreamImaStepTable[89] = {
    7 * 256, 8 * 256, 9 * 256, 10 * 256, 11 * 256, 12 * 256, 13 * 256,
    14 * 256, 16 * 256, 17 * 256, 19 * 256, 21 * 256, 23 * 256, 25 * 256,
    28 * 256, 31 * 256, 34 * 256, 37 * 256, 41 * 256, 45 * 256, 50 * 256,
    55 * 256, 60 * 256, 66 * 256, 73 * 256, 80 * 256, 88 * 256, 97 * 256,
    107 * 256, 118 * 256, 130 * 256, 143 * 256, 157 * 256, 173 * 256, 190 * 256,
    209 * 256, 230 * 256, 253 * 256, 279 * 256, 307 * 256, 337 * 256, 371 * 256,
    408 * 256, 449 * 256, 494 * 256, 544 * 256, 598 * 256, 658 * 256, 724 * 256,
    796 * 256, 876 * 256, 963 * 256, 1060 * 256, 1166 * 256, 1282 * 256, 1411 * 256,
    1552 * 256, 1707 * 256, 1878 * 256, 2066 * 256, 2272 * 256, 2499 * 256, 2749 * 256,
    3024 * 256, 3327 * 256, 3660 * 256, 4026 * 256, 4428 * 256, 4871 * 256, 5358 * 256,
    5894 * 256, 6484 * 256, 7132 * 256, 7845 * 256, 8630 * 256, 9493 * 256, 10442 * 256,
    11487 * 256, 12635 * 256, 13899 * 256, 15289 * 256, 16818 * 256, 18500 * 256, 20350 * 256,
    22385 * 256, 24623 * 256, 27086 * 256, 29794 * 256, 32767 * 256,
};

void AudioStream_DecodeImaSamples(u8 *compressedData, s16 *pcmOut, s32 samplesRemaining, s32 *decoderState)
{
    s32 stepFx8;
    s32 predictorFx8;
    s32 stepIndex;
    u32 packedSampleByte;
    s32 sampleNibble;
    const s32 *indexDeltas;
    s32 useLowNibble;
    s32 deltaFx8;
    predictorFx8 = decoderState[0];
    stepIndex = decoderState[1];
    useLowNibble = 0;
    packedSampleByte = 0;
    indexDeltas = gAudioStreamImaIndexTable;
    stepFx8 = gAudioStreamImaStepTable[stepIndex];
    goto cond;
body:
    if (useLowNibble != 0) {
        sampleNibble = packedSampleByte;
    } else {
        packedSampleByte = *compressedData++;
        sampleNibble = packedSampleByte >> 4;
        packedSampleByte &= 0xf;
    }
    samplesRemaining--;
    useLowNibble = useLowNibble == 0;
    stepIndex += indexDeltas[sampleNibble];
    if (stepIndex < 0) {
        stepIndex = 0;
    }
    if (stepIndex > 0x58) {
        stepIndex = 0x58;
    }
    deltaFx8 = stepFx8 >> 3;
    if (sampleNibble & 4) {
        deltaFx8 += stepFx8;
    }
    if (sampleNibble & 2) {
        deltaFx8 += stepFx8 >> 1;
    }
    if (sampleNibble & 1) {
        deltaFx8 += stepFx8 >> 2;
    }
    if (sampleNibble & 8) {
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
    if (samplesRemaining > 0) goto body;
    decoderState[0] = predictorFx8;
    decoderState[1] = stepIndex;
}
