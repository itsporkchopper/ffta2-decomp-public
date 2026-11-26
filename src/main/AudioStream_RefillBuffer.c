#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 predictorFx8, stepIndex;
} P8;
typedef struct {
    u16 a;
    u16 b;
    u8 pad4[4];
    s8 kind;
    u8 pad9;
    s16 markerCount;
} Hdr;
typedef struct {
    u8 pad[0x24];
    s32 fileStartOffset;
    u32 pad28;
    s32 filePosition;
} Rd;

extern s8 gAudioStreamActive;
extern u8 *gAudioStreamBuffer;
extern s8 gAudioStreamDrainCountdown;
extern s32 gAudioStreamRemainingBytes;
extern Hdr *gAudioStreamHeader;
extern Rd gAudioStreamFile;
extern s32 gAudioStreamFileHeader[];
extern s32 gAudioStreamDecodedSamplePosition;
extern s32 gAudioStreamLoopBlockStartSample;
extern s32 gAudioStreamLoopFileOffset;
extern s32 gAudioStreamLoopStartSample;
extern P8 gAudioStreamImaDecoder0;
extern P8 gAudioStreamLoopImaDecoder0;
extern P8 gAudioStreamImaDecoder1;
extern P8 gAudioStreamLoopImaDecoder1;
extern s32 gAudioStreamLoopRemainingBytes;
extern s32 gAudioStreamCarrySampleCount;
extern s32 gAudioStreamCarrySampleOffset;
extern s32 gAudioStreamLoopEndSample;
extern s32 gAudioStreamDeferredLoopStartSampleOffset;

extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 FS_SeekFile(void *p, u32 a, u32 b);
extern void AudioStream_ResetImaStates(void);
extern void AudioStream_ReadDecodeChunk(void);
extern void MIi_CpuCopy16(void *dst, void *src, u32 n);
extern void MIi_CpuCopyFast(void *dst, void *src, u32 n);

void AudioStream_RefillBuffer(s32 bufferHalf)
{
    u16 *firstRingOut;
    u16 *secondRingOut;
    s32 k;
    s32 writtenSamples;
    u16 *firstDecodedBlock;
    u16 *secondDecodedBlock;
    s32 j;
    s32 t;
    s32 remainingBytes;
    s32 m;
    s32 u;

    if (gAudioStreamActive == 0) {
        return;
    }
    if (bufferHalf == 0) {
        firstRingOut = (u16 *)(gAudioStreamBuffer + 0x480);
        secondRingOut = (u16 *)(gAudioStreamBuffer + 0x1480);
    } else {
        firstRingOut = (u16 *)(gAudioStreamBuffer + 0xc80);
        secondRingOut = (u16 *)(gAudioStreamBuffer + 0x1c80);
    }
    if (gAudioStreamDrainCountdown != 0) {
        MI_CpuFill8(firstRingOut, 0, 0x800);
        MI_CpuFill8(secondRingOut, 0, 0x800);
        if (gAudioStreamDrainCountdown > 1) {
            gAudioStreamDrainCountdown--;
        }
        return;
    }
    firstDecodedBlock = (u16 *)(gAudioStreamBuffer + 0x2480);
    remainingBytes = gAudioStreamRemainingBytes;
    secondDecodedBlock = (u16 *)(gAudioStreamBuffer + 0x2c80);
    if (remainingBytes <= 0) {
        FS_SeekFile(&gAudioStreamFile, (gAudioStreamHeader->markerCount - 1) * 8 + 0x24, 0);
        m = gAudioStreamFileHeader[1] - 0x10;
        u = m - 0x14;
        gAudioStreamRemainingBytes = u - ((gAudioStreamHeader->markerCount - 1) << 3);
        AudioStream_ResetImaStates();
        gAudioStreamDecodedSamplePosition = 0;
        gAudioStreamLoopBlockStartSample = 0;
        return;
    }
    writtenSamples = 0;
    switch (gAudioStreamHeader->kind) {
    case 0:
        break;
    case 1:
        if (gAudioStreamLoopFileOffset == 0) {
            k = gAudioStreamLoopStartSample;
            m = gAudioStreamDecodedSamplePosition;
            if (m <= k && k < m + 0x400) {
                gAudioStreamLoopImaDecoder0.predictorFx8 = gAudioStreamImaDecoder0.predictorFx8;
                gAudioStreamLoopImaDecoder0.stepIndex = gAudioStreamImaDecoder0.stepIndex;
                gAudioStreamLoopImaDecoder1.predictorFx8 = gAudioStreamImaDecoder1.predictorFx8;
                gAudioStreamLoopImaDecoder1.stepIndex = gAudioStreamImaDecoder1.stepIndex;
                gAudioStreamLoopRemainingBytes = remainingBytes;
                gAudioStreamLoopFileOffset = gAudioStreamFile.filePosition - gAudioStreamFile.fileStartOffset;
                gAudioStreamLoopBlockStartSample = m;
            }
        }
        if (gAudioStreamCarrySampleCount > 0) {
            k = gAudioStreamCarrySampleCount * 2;
            MIi_CpuCopy16(secondDecodedBlock + gAudioStreamCarrySampleOffset, secondRingOut, k);
            MIi_CpuCopy16(firstDecodedBlock + gAudioStreamCarrySampleOffset, firstRingOut, k);
            writtenSamples += gAudioStreamCarrySampleCount;
        }
        break;
    case 2:
        break;
    }
    AudioStream_ReadDecodeChunk();
    gAudioStreamDecodedSamplePosition += 0x400;
    switch (gAudioStreamHeader->kind) {
    case 0:
        MIi_CpuCopyFast(firstDecodedBlock, firstRingOut, 0x800);
        MIi_CpuCopyFast(secondDecodedBlock, secondRingOut, 0x800);
        return;
    case 1:
        break;
    default:
        return;
    }
    if (gAudioStreamLoopEndSample <= gAudioStreamDecodedSamplePosition) {
        t = gAudioStreamLoopEndSample & 0x3ff;
        gAudioStreamDecodedSamplePosition = gAudioStreamLoopBlockStartSample;
        j = 0;
        do {
            firstRingOut[writtenSamples] = firstDecodedBlock[j];
            secondRingOut[writtenSamples] = secondDecodedBlock[j];
            j++;
            writtenSamples++;
        } while (j != t && writtenSamples != 0x400);
        gAudioStreamImaDecoder0.predictorFx8 = gAudioStreamLoopImaDecoder0.predictorFx8;
        gAudioStreamImaDecoder0.stepIndex = gAudioStreamLoopImaDecoder0.stepIndex;
        gAudioStreamImaDecoder1.predictorFx8 = gAudioStreamLoopImaDecoder1.predictorFx8;
        gAudioStreamImaDecoder1.stepIndex = gAudioStreamLoopImaDecoder1.stepIndex;
        gAudioStreamRemainingBytes = gAudioStreamLoopRemainingBytes;
        FS_SeekFile(&gAudioStreamFile, gAudioStreamLoopFileOffset, 0);
        k = gAudioStreamLoopStartSample & 0x3ff;
        if (j == t) {
            goto cond;
        body:
            AudioStream_ReadDecodeChunk();
            gAudioStreamDecodedSamplePosition += 0x400;
            j = k;
            do {
                firstRingOut[writtenSamples] = firstDecodedBlock[j];
                secondRingOut[writtenSamples] = secondDecodedBlock[j];
                writtenSamples++;
                j++;
            } while (writtenSamples != 0x400 && j != 0x400);
            k = 0;
        cond:
            if (writtenSamples < 0x400) goto body;
            gAudioStreamCarrySampleCount = 0x400 - j;
        } else {
            gAudioStreamCarrySampleCount = t - j;
            gAudioStreamDeferredLoopStartSampleOffset = k;
        }
        gAudioStreamCarrySampleOffset = j & 0x3ff;
        return;
    }
        j = gAudioStreamDeferredLoopStartSampleOffset;
        if (j < writtenSamples) {
            k = 0x400 - writtenSamples;
        } else {
            k = 0x400 - j;
        }
        t = k * 2;
        MIi_CpuCopy16(secondDecodedBlock + j, secondRingOut + writtenSamples, t);
        MIi_CpuCopy16(firstDecodedBlock + j, firstRingOut + writtenSamples, t);
        writtenSamples += k;
        u = j + k;
        k = u & 0x3ff;
        gAudioStreamCarrySampleOffset = k;
        gAudioStreamCarrySampleCount = 0x400 - u;
        gAudioStreamDeferredLoopStartSampleOffset = 0;
        if (writtenSamples >= 0x400) {
            return;
        }
        AudioStream_ReadDecodeChunk();
        k = 0x400 - writtenSamples;
        j = k * 2;
        t = gAudioStreamDecodedSamplePosition + 0x400;
        gAudioStreamDecodedSamplePosition = t;
        MIi_CpuCopy16(secondDecodedBlock, secondRingOut + writtenSamples, j);
        MIi_CpuCopy16(firstDecodedBlock, firstRingOut + writtenSamples, j);
        gAudioStreamCarrySampleOffset = k & 0x3ff;
        gAudioStreamCarrySampleCount = 0x400 - k;
        return;
}
