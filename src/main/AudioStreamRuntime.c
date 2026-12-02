#include "types.h"

typedef union {
    s32 words[2];
    struct {
        u32 predictorFx8;
        u32 stepIndex;
    } state;
} AudioStreamImaDecoder;

typedef struct {
    u16 id;
    u16 reserved;
    u32 sampleOffset;
} AudioStreamMarker;

typedef struct {
    u16 loopStartMarkerId;
    u16 loopEndMarkerId;
    u8 reserved[4];
    s8 kind;
    u8 reserved9;
    s16 markerCount;
    AudioStreamMarker markers[1];
} AudioStreamHeader;

typedef struct {
    u32 formatTag;
    s32 dataSize;
    u32 compressionTag;
    u32 sampleRate;
} AudioStreamFileHeader;

typedef struct {
    u8 reserved[0xc];
    u32 status;
    u8 reserved10[0x14];
    s32 fileStartOffset;
    u32 reserved28;
    s32 filePosition;
    u8 reserved30[0x18];
} AudioStreamFile;

u32 gAudioStreamThread[0x4c0 / sizeof(u32)];
AudioStreamFile gAudioStreamFile;
s32 gAudioStreamRefillBufferIndex;
s32 gAudioStreamAlarmBufferIndex;
s8 gAudioStreamActive;
s8 gAudioStreamDrainCountdown;
s8 gAudioStreamPauseState;
u8 gAudioStreamInitZeroedByte;
s32 gAudioStreamLoopFileOffset;
s32 gAudioStreamLoopStartSample;
s32 gAudioStreamLoopEndSample;
s32 gAudioStreamCompressedChunkSize;
AudioStreamHeader *gAudioStreamHeader;
AudioStreamFileHeader gAudioStreamFileHeader;
s32 gAudioStreamRemainingBytes;
s32 gAudioStreamLoopRemainingBytes;
s32 gAudioStreamVolume;
s32 gAudioStreamAppliedVolume;
s32 gAudioStreamFadeStepsRemaining;
s32 gAudioStreamFadeStartVolume;
s32 gAudioStreamFadeTargetVolume;
s32 gAudioStreamFadeStepCount;
s32 gAudioStreamCarrySampleOffset;
s32 gAudioStreamDeferredLoopStartSampleOffset;
s32 gAudioStreamCarrySampleCount;
u8 *gAudioStreamBuffer;
s32 gAudioStreamDecodedSamplePosition;
s32 gAudioStreamLoopBlockStartSample;
AudioStreamImaDecoder gAudioStreamImaDecoder0;
AudioStreamImaDecoder gAudioStreamImaDecoder1;
AudioStreamImaDecoder gAudioStreamLoopImaDecoder0;
AudioStreamImaDecoder gAudioStreamLoopImaDecoder1;
u32 gAudioStreamInitialized;

extern u8 gAudioStreamThreadStackTop[];

extern void AudioStream_DecodeStereoImaChunk(u8 *compressedData, s16 *firstPcmOut, s16 *secondPcmOut, s32 *firstDecoderState, s32 *secondDecoderState);
extern void AudioStream_ProcessPause(void);
extern void AudioStream_UpdateVolumeFade(void);
extern void AudioStream_FadeVolumePercent(s32 stepCount, s32 targetPercent);
extern s32 FS_ReadFile(void *file, void *buffer, s32 count);
extern BOOL FS_CloseFile(void *file);
extern BOOL FS_OpenFile(u32 file, u32 pathAddress);
extern void FS_InitFile(void *file);
extern s32 FS_SeekFile(void *file, u32 position, u32 origin);
extern u32 Mem_AllocFromHeap(u32 heapId, s32 size, u32 unusedParameter, s32 fromFront);
extern void SND_StartTimer(u32 channels, u32 captures, u32 alarms, u32 flags);
extern void SND_StopTimer(u32 channels, u32 captures, u32 alarms, u32 flags);

void AudioStream_ResetImaStates(void)
{
    gAudioStreamImaDecoder0.words[0] = 0;
    gAudioStreamImaDecoder0.words[1] = 0;
    gAudioStreamImaDecoder1.words[0] = 0;
    gAudioStreamImaDecoder1.words[1] = 0;
}

extern void OS_Terminate(void);

void AudioStream_ReadDecodeChunk(void)
{
    s32 bytesRead;
    s32 readSize;
    s32 chunkSize = gAudioStreamCompressedChunkSize;
    readSize = gAudioStreamRemainingBytes;
    if (readSize >= chunkSize) {
        readSize = chunkSize;
    }
    bytesRead = FS_ReadFile(&gAudioStreamFile, gAudioStreamBuffer, readSize);
    if (bytesRead == -1) {
        OS_Terminate();
        return;
    }
    AudioStream_DecodeStereoImaChunk(gAudioStreamBuffer, (s16 *)(*(u32 *)&gAudioStreamBuffer + 0x2c80), (s16 *)(*(u32 *)&gAudioStreamBuffer + 0x2480), gAudioStreamImaDecoder0.words, gAudioStreamImaDecoder1.words);
    gAudioStreamRemainingBytes -= bytesRead;
}

#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_propagation off

extern void MI_CpuFill8(void *p, s32 v, s32 n);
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
        m = gAudioStreamFileHeader.dataSize - 0x10;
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
                gAudioStreamLoopImaDecoder0.state.predictorFx8 = gAudioStreamImaDecoder0.state.predictorFx8;
                gAudioStreamLoopImaDecoder0.state.stepIndex = gAudioStreamImaDecoder0.state.stepIndex;
                gAudioStreamLoopImaDecoder1.state.predictorFx8 = gAudioStreamImaDecoder1.state.predictorFx8;
                gAudioStreamLoopImaDecoder1.state.stepIndex = gAudioStreamImaDecoder1.state.stepIndex;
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
        gAudioStreamImaDecoder0.state.predictorFx8 = gAudioStreamLoopImaDecoder0.state.predictorFx8;
        gAudioStreamImaDecoder0.state.stepIndex = gAudioStreamLoopImaDecoder0.state.stepIndex;
        gAudioStreamImaDecoder1.state.predictorFx8 = gAudioStreamLoopImaDecoder1.state.predictorFx8;
        gAudioStreamImaDecoder1.state.stepIndex = gAudioStreamLoopImaDecoder1.state.stepIndex;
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
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset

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

void AudioStream_OnBufferAlarm(void)
{
    gAudioStreamAlarmBufferIndex = (gAudioStreamAlarmBufferIndex + 1) & 1;
}

void AudioStream_AllocBuffers(void)
{
    gAudioStreamBuffer = (u8 *)Mem_AllocFromHeap(1, 0x3480, 3, 0);
    gAudioStreamHeader = (AudioStreamHeader *)Mem_AllocFromHeap(1, 0x4c, 3, 0);
}

extern void OS_CreateThread(u8 *thread, void (*entryFunc)(void), u32 arg, u8 *stack, u32 stackSize, u32 priority);
extern void OS_WakeupThreadDirect(u8 *p);

void AudioStream_Init(void)
{
    gAudioStreamPauseState = 0;
    gAudioStreamActive = 0;
    FS_InitFile(&gAudioStreamFile);
    AudioStream_AllocBuffers();
    gAudioStreamInitZeroedByte = 0;
    OS_CreateThread((u8 *)gAudioStreamThread, AudioStream_ThreadMain, 0, gAudioStreamThreadStackTop, 0x400, 0xf);
    OS_WakeupThreadDirect((u8 *)gAudioStreamThread);
    gAudioStreamVolume = 0x1360f0;
    gAudioStreamAppliedVolume = 0x1360f0;
    gAudioStreamFadeStepsRemaining = 0;
    gAudioStreamInitialized = 1;
}

void AudioStream_WakeThread(void)
{
    if (gAudioStreamInitialized == 0) {
        return;
    }
    OS_WakeupThreadDirect((u8 *)gAudioStreamThread);
}

extern void Thread_YieldToThread(u8 *thread);

void AudioStream_YieldToThread(void)
{
    if (gAudioStreamInitialized == 0) {
        return;
    }
    Thread_YieldToThread((u8 *)gAudioStreamThread);
}

extern void SND_UnlockChannel(u32 a, u32 b);

void AudioStream_StopAndCloseFile(void)
{
    u32 b;
    SND_StopTimer(3, 0, 1, 0);
    SND_UnlockChannel(3, 0);
    b = 0;
    gAudioStreamActive = b;
    if (gAudioStreamFile.status & 0x10) b = 1;
    if (b != 0) {
        FS_CloseFile(&gAudioStreamFile);
    }
}

#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

void AudioStream_ReadHeader(void)
{
    s32 markerIndex;
    s32 loopStartMarkerIndex;
    s32 loopEndMarkerIndex;
    u32 markerId;
    AudioStreamHeader *header;
    s32 t, t2;
    FS_ReadFile(&gAudioStreamFile, &gAudioStreamFileHeader, 0x10);
    FS_ReadFile(&gAudioStreamFile, gAudioStreamHeader, 0xc);
    FS_ReadFile(&gAudioStreamFile, &gAudioStreamHeader->markers[0], gAudioStreamHeader->markerCount * 8);
    header = gAudioStreamHeader;
    t = gAudioStreamFileHeader.dataSize - 0x10;
    t2 = t - 0x14;
    gAudioStreamRemainingBytes = t2 - ((header->markerCount - 1) << 3);
    if (gAudioStreamFileHeader.compressionTag == 0x20414d49) {
        gAudioStreamCompressedChunkSize = 0x400;
    }
    loopStartMarkerIndex = loopEndMarkerIndex = -1;
    markerIndex = 0;
    goto cond;
body:
    {
        u8 *firstMarkerSampleOffset = (u8 *)header + 0x10;
        *(u32 *)(firstMarkerSampleOffset + markerIndex * 8) = *(u32 *)(firstMarkerSampleOffset + markerIndex * 8) << 1;
    }
    header = gAudioStreamHeader;
    markerId = header->markers[markerIndex].id;
    if (header->loopStartMarkerId == markerId) {
        loopStartMarkerIndex = markerIndex;
    }
    if (header->loopEndMarkerId == markerId) {
        loopEndMarkerIndex = markerIndex;
    }
    markerIndex++;
cond:
    if (markerIndex < header->markerCount) goto body;
    gAudioStreamLoopStartSample = 0;
    gAudioStreamLoopEndSample = 0x7ffffffe;
    if (loopStartMarkerIndex >= 0) {
        gAudioStreamLoopStartSample = (s32)(header->markers[loopStartMarkerIndex].sampleOffset & ~0x80000001) / 2;
    }
    if (loopEndMarkerIndex >= 0) {
        gAudioStreamLoopEndSample = (s32)(header->markers[loopEndMarkerIndex].sampleOffset & ~0x80000001) / 2;
    }
}
#pragma opt_propagation reset
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset

BOOL AudioStream_IsDrainComplete(void)
{
    return gAudioStreamDrainCountdown == 1;
}

void AudioStream_RequestDrain(void)
{
    gAudioStreamDrainCountdown = 3;
}

extern s32 SND_RecvCommandReply(s32);
extern u32 SND_GetCurrentCommandTag(void);
extern u32 SND_FlushCommand(u32);
extern void SND_WaitForCommandProc(u32);

void AudioStream_Stop(void)
{
    u32 commandTag;
    s32 i;

    if (gAudioStreamActive == 0) {
        return;
    }
    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    AudioStream_StopAndCloseFile();
    commandTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(2);
    SND_WaitForCommandProc(commandTag);
    SND_FlushCommand(0);
}

#pragma opt_propagation off

extern s32 _s32_div_f(s32, s32);
extern void SND_LockChannel(u32, u32);
extern void SND_SetupChannelPcm(u32, u32, u8 *, u32, u32, u32, u32, u32, u32, u32);
extern void SND_SetupAlarm(u32, u32, u32, void (*)(void), u32);

void AudioStream_PlayFile(const char *path)
{
    u32 commandTag;
    s32 i;
    u32 fileStatus;
    s32 fileOpen;
    s32 initialVolume;
    s32 pcmTimer;
    u32 alarmPeriod;

    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    if (gAudioStreamActive != 0) {
        AudioStream_StopAndCloseFile();
        commandTag = SND_GetCurrentCommandTag();
        SND_FlushCommand(2);
        SND_WaitForCommandProc(commandTag);
    }
    initialVolume = 0x1360f0;
    fileStatus = gAudioStreamFile.status;
    fileOpen = 0;
    gAudioStreamDrainCountdown = 0;
    gAudioStreamVolume = initialVolume;
    gAudioStreamFadeStepsRemaining = 0;
    gAudioStreamAppliedVolume = 0;
    gAudioStreamCarrySampleOffset = 0;
    gAudioStreamDeferredLoopStartSampleOffset = 0;
    gAudioStreamCarrySampleCount = 0;
    gAudioStreamLoopFileOffset = 0;
    gAudioStreamDecodedSamplePosition = 0;
    if (fileStatus & 0x10) {
        fileOpen = 1;
    }
    if (fileOpen != 0) {
        FS_CloseFile(&gAudioStreamFile);
    }
    FS_OpenFile((u32)&gAudioStreamFile, (u32)path);
    AudioStream_ReadHeader();
    AudioStream_ResetImaStates();
    gAudioStreamRefillBufferIndex = 0;
    gAudioStreamAlarmBufferIndex = 0;
    pcmTimer = _s32_div_f(0xffb0ff, gAudioStreamFileHeader.sampleRate);
    alarmPeriod = ((u32)pcmTimer << 11) >> 6;
    gAudioStreamActive = 1;
    AudioStream_RefillBuffer(0);
    AudioStream_RefillBuffer(1);
    SND_LockChannel(3, 0);
    SND_SetupChannelPcm(1, 1, gAudioStreamBuffer + 0x480, 1, 0, 0x400, 0x7f, 0, pcmTimer, 0);
    SND_SetupChannelPcm(0, 1, gAudioStreamBuffer + 0x1480, 1, 0, 0x400, 0x7f, 0, pcmTimer, 0x7f);
    gAudioStreamPauseState = 0;
    SND_SetupAlarm(0, alarmPeriod, alarmPeriod, AudioStream_OnBufferAlarm, 0);
    SND_StartTimer(3, 0, 1, 0);
    SND_FlushCommand(0);
}
#pragma opt_propagation reset

extern void SND_SetChannelVolume(s32, s32, s32);

void AudioStream_UpdateVolumeFade(void)
{
    s32 stepsRemaining;
    s32 i;

    if (gAudioStreamActive == 0) {
        return;
    }
    stepsRemaining = gAudioStreamFadeStepsRemaining;
    if (stepsRemaining > 0) {
        stepsRemaining = stepsRemaining - 1;
        gAudioStreamFadeStepsRemaining = stepsRemaining;
        if (stepsRemaining > 0) {
            s32 startVolume = gAudioStreamFadeStartVolume;
            gAudioStreamVolume = startVolume + ((gAudioStreamFadeStepCount - stepsRemaining) * (gAudioStreamFadeTargetVolume - startVolume)) / gAudioStreamFadeStepCount;
        } else {
            gAudioStreamVolume = gAudioStreamFadeTargetVolume;
        }
    }
    if (gAudioStreamAppliedVolume == gAudioStreamVolume) {
        return;
    }
    gAudioStreamAppliedVolume = gAudioStreamVolume;
    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    SND_SetChannelVolume(3, gAudioStreamVolume / 10000, 0);
    SND_FlushCommand(0);
}

s32 AudioStream_GetVolumePercent(void)
{
    return (gAudioStreamVolume * 100 / 127) / 10000;
}

void AudioStream_SetVolumePercent(s32 targetPercent)
{
    AudioStream_FadeVolumePercent(0, targetPercent);
}

void AudioStream_FadeVolumePercent(s32 stepCount, s32 targetPercent)
{
    s32 targetVolume = targetPercent * 0x1360f0 / 100;

    if (targetVolume > 0x1360f0) {
        targetVolume = 0x1360f0;
    }
    if (targetVolume < 0) {
        targetVolume = 0;
    }
    gAudioStreamFadeStepsRemaining = stepCount;
    if (stepCount > 0) {
        gAudioStreamFadeStepCount = stepCount;
        gAudioStreamFadeStartVolume = gAudioStreamVolume;
        gAudioStreamFadeTargetVolume = targetVolume;
    } else {
        gAudioStreamVolume = targetVolume;
    }
}

BOOL AudioStream_IsActive(void)
{
    if (gAudioStreamActive != 0) {
        return 1;
    }
    return 0;
}

void AudioStream_RequestPause(void)
{
    if (gAudioStreamPauseState == 0) {
        gAudioStreamPauseState = 1;
    }
}

void AudioStream_ProcessPause(void)
{
    u32 commandTag;
    s32 i;

    if (gAudioStreamRefillBufferIndex != 0) {
        return;
    }
    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    SND_StopTimer(3, 0, 1, 0);
    commandTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(commandTag);
    gAudioStreamPauseState = 2;
}

BOOL AudioStream_IsPaused(void)
{
    if (gAudioStreamPauseState == 2) {
        return 1;
    }
    return 0;
}

void AudioStream_Resume(void)
{
    s32 i = 0;

    while (SND_RecvCommandReply(i) != 0) {
    }
    SND_StartTimer(3, 0, 1, 0);
    SND_FlushCommand(0);
    gAudioStreamPauseState = 0;
}
