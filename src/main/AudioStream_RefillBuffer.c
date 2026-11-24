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
extern s32 data_021277bc;
extern Hdr *gAudioStreamHeader;
extern Rd gAudioStreamFile;
extern s32 data_021277c0[];
extern s32 data_0212778c;
extern s32 data_02127788;
extern s32 data_021277e0;
extern s32 data_021277dc;
extern P8 data_02127780;
extern P8 data_02127770;
extern P8 data_02127778;
extern P8 data_02127768;
extern s32 data_021277b8;
extern s32 data_02127794;
extern s32 data_0212779c;
extern s32 data_021277d8;
extern s32 data_02127798;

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
    remainingBytes = data_021277bc;
    secondDecodedBlock = (u16 *)(gAudioStreamBuffer + 0x2c80);
    if (remainingBytes <= 0) {
        FS_SeekFile(&gAudioStreamFile, (gAudioStreamHeader->markerCount - 1) * 8 + 0x24, 0);
        m = data_021277c0[1] - 0x10;
        u = m - 0x14;
        data_021277bc = u - ((gAudioStreamHeader->markerCount - 1) << 3);
        AudioStream_ResetImaStates();
        data_0212778c = 0;
        data_02127788 = 0;
        return;
    }
    writtenSamples = 0;
    switch (gAudioStreamHeader->kind) {
    case 0:
        break;
    case 1:
        if (data_021277e0 == 0) {
            k = data_021277dc;
            m = data_0212778c;
            if (m <= k && k < m + 0x400) {
                data_02127770.predictorFx8 = data_02127780.predictorFx8;
                data_02127770.stepIndex = data_02127780.stepIndex;
                data_02127768.predictorFx8 = data_02127778.predictorFx8;
                data_02127768.stepIndex = data_02127778.stepIndex;
                data_021277b8 = remainingBytes;
                data_021277e0 = gAudioStreamFile.filePosition - gAudioStreamFile.fileStartOffset;
                data_02127788 = m;
            }
        }
        if (data_02127794 > 0) {
            k = data_02127794 * 2;
            MIi_CpuCopy16(secondDecodedBlock + data_0212779c, secondRingOut, k);
            MIi_CpuCopy16(firstDecodedBlock + data_0212779c, firstRingOut, k);
            writtenSamples += data_02127794;
        }
        break;
    case 2:
        break;
    }
    AudioStream_ReadDecodeChunk();
    data_0212778c += 0x400;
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
    if (data_021277d8 <= data_0212778c) {
        t = data_021277d8 & 0x3ff;
        data_0212778c = data_02127788;
        j = 0;
        do {
            firstRingOut[writtenSamples] = firstDecodedBlock[j];
            secondRingOut[writtenSamples] = secondDecodedBlock[j];
            j++;
            writtenSamples++;
        } while (j != t && writtenSamples != 0x400);
        data_02127780.predictorFx8 = data_02127770.predictorFx8;
        data_02127780.stepIndex = data_02127770.stepIndex;
        data_02127778.predictorFx8 = data_02127768.predictorFx8;
        data_02127778.stepIndex = data_02127768.stepIndex;
        data_021277bc = data_021277b8;
        FS_SeekFile(&gAudioStreamFile, data_021277e0, 0);
        k = data_021277dc & 0x3ff;
        if (j == t) {
            goto cond;
        body:
            AudioStream_ReadDecodeChunk();
            data_0212778c += 0x400;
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
            data_02127794 = 0x400 - j;
        } else {
            data_02127794 = t - j;
            data_02127798 = k;
        }
        data_0212779c = j & 0x3ff;
        return;
    }
        j = data_02127798;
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
        data_0212779c = k;
        data_02127794 = 0x400 - u;
        data_02127798 = 0;
        if (writtenSamples >= 0x400) {
            return;
        }
        AudioStream_ReadDecodeChunk();
        k = 0x400 - writtenSamples;
        j = k * 2;
        t = data_0212778c + 0x400;
        data_0212778c = t;
        MIi_CpuCopy16(secondDecodedBlock, secondRingOut + writtenSamples, j);
        MIi_CpuCopy16(firstDecodedBlock, firstRingOut + writtenSamples, j);
        data_0212779c = k & 0x3ff;
        data_02127794 = 0x400 - k;
        return;
}
