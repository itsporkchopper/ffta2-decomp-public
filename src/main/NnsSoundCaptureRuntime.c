#include "types.h"

typedef struct {
    u32 active;
    u32 type;
    u32 format;
    u32 bufferAddressA;
    u32 bufferAddressB;
    u32 bufferSize;
    u32 blockSize;
    u32 currentBuffer;
    u32 allocatedChannels;
    u32 playbackChannels;
    s32 captureUnits;
    s32 alarmNo;
    u32 interval;
    void (*effectCallback)(void *);
    void *effectArgument;
    u32 fader[4];
    u32 fadeOut;
    s32 appliedVolume;
} NnsCaptureParameters;

typedef struct {
    NnsCaptureParameters *capture;
    u32 blockSize;
    u32 offset;
    void *bufferLeft;
    void *bufferRight;
} NnsCaptureEffectWork;

typedef struct {
    volatile u32 threadCreated;
    u32 currentEffect;
    u32 messageQueue[0x20 / sizeof(u32)];
    void *messages[8];
    NnsCaptureParameters capture;
    NnsCaptureEffectWork effectWork[8];
    u32 workerThreadStorage[0xc0 / sizeof(u32)];
    u64 workerStack[0x400 / sizeof(u64)];
} NnsCaptureRuntimeStorage;

#define NNS_CAPTURE_OFFSET(field) ((u32)&((NnsCaptureRuntimeStorage *)0)->field)
typedef char NnsCaptureParamsSize[(sizeof(NnsCaptureParameters) == 0x54) ? 1 : -1];
typedef char NnsCaptureEffectsStart[(NNS_CAPTURE_OFFSET(effectWork) == 0x9c) ? 1 : -1];
typedef char NnsCaptureWorkerThreadStart[(NNS_CAPTURE_OFFSET(workerThreadStorage) == 0x13c) ? 1 : -1];
typedef char NnsCaptureWorkerStackStart[(NNS_CAPTURE_OFFSET(workerStack) == 0x1fc) ? 1 : -1];

// linker-alias: gNnsSoundCaptureThreadCreatedFlagUnreferencedStorage gNnsSoundCaptureThreadCreatedFlag 0x4 .bss
// linker-alias: gNnsSoundCaptureStopMessageQueueBase gNnsSoundCaptureThreadCreatedFlag 0x8 .bss
// linker-alias: gNnsSoundCaptureActive gNnsSoundCaptureThreadCreatedFlag 0x48 .bss
// linker-alias: gNnsSoundCaptureType gNnsSoundCaptureThreadCreatedFlag 0x4c .bss
// linker-alias: gNnsSoundCaptureTypeUnreferencedStorage gNnsSoundCaptureThreadCreatedFlag 0x50 .bss
// linker-alias: gNnsSoundCaptureLeftBuffer gNnsSoundCaptureThreadCreatedFlag 0x54 .bss
// linker-alias: gNnsSoundCaptureRightBuffer gNnsSoundCaptureThreadCreatedFlag 0x58 .bss
// linker-alias: gNnsSoundCaptureBufferLengthBytes gNnsSoundCaptureThreadCreatedFlag 0x5c .bss
// linker-alias: gNnsSoundCaptureBufferLengthBytesUnreferencedStorage gNnsSoundCaptureThreadCreatedFlag 0x60 .bss
// linker-alias: gNnsSoundCaptureCurrentBufferIndex gNnsSoundCaptureThreadCreatedFlag 0x64 .bss
// linker-alias: gNnsSoundCaptureAllocatedChannelMask gNnsSoundCaptureThreadCreatedFlag 0x68 .bss
// linker-alias: gNnsSoundCapturePlaybackChannelMask gNnsSoundCaptureThreadCreatedFlag 0x6c .bss
// linker-alias: gNnsSoundCaptureUnitMask gNnsSoundCaptureThreadCreatedFlag 0x70 .bss
// linker-alias: gNnsSoundCaptureAlarmNumber gNnsSoundCaptureThreadCreatedFlag 0x74 .bss
// linker-alias: gNnsSoundCaptureAlarmNumberUnreferencedStorage gNnsSoundCaptureThreadCreatedFlag 0x78 .bss
// linker-alias: gNnsSoundCaptureFader gNnsSoundCaptureThreadCreatedFlag 0x84 .bss
// linker-alias: gNnsSoundCaptureFadeOutFlag gNnsSoundCaptureThreadCreatedFlag 0x94 .bss
// linker-alias: gNnsSoundCaptureCachedVolume gNnsSoundCaptureThreadCreatedFlag 0x98 .bss
// linker-alias: gNnsSoundCaptureCachedVolumeUnreferencedStorage gNnsSoundCaptureThreadCreatedFlag 0x9c .bss
NnsCaptureRuntimeStorage gNnsSoundCaptureThreadCreatedFlag;
extern NnsCaptureParameters gNnsSoundCaptureActive;


void NNSi_SndCaptureInit(void)
{
    gNnsSoundCaptureThreadCreatedFlag.threadCreated = 0;
    gNnsSoundCaptureThreadCreatedFlag.capture.active = 0;
}

extern void NNSi_SndFaderUpdate(void *fader);
extern u32 NNSi_SndFaderIsFinished(void *fader);
extern s32 NNSi_SndFaderGet(void *fader);
extern void NNSi_SndCaptureStop(void);
extern void SND_SetChannelVolume(u32 a, u32 b, u32 c);
void NNSi_SndCaptureMain(void)
{
    register NnsCaptureParameters *capture = &gNnsSoundCaptureActive;
    s32 volume;
    if (gNnsSoundCaptureThreadCreatedFlag.capture.active == 0) return;
    if (capture->type != 0) return;
    NNSi_SndFaderUpdate(capture->fader);
    if (capture->fadeOut != 0 && NNSi_SndFaderIsFinished(capture->fader) != 0) {
        NNSi_SndCaptureStop();
        return;
    }
    volume = NNSi_SndFaderGet(capture->fader) >> 8;
    if (volume == capture->appliedVolume) return;
    SND_SetChannelVolume(capture->playbackChannels, volume, 0);
    capture->appliedVolume = volume;
}

extern u8 gNnsSoundCaptureStopMessageQueueBase[];
extern void SND_StopTimer(u32 channels, u32 captures, u32 alarms, u32 flags);
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32 flags);
extern void SND_WaitForCommandProc(u32 n);
extern s32 OS_ReceiveMessage(void *queue, u32 messageOut, u32 flags);
extern void NNS_SndUnlockCapture(s32 a);
extern void NNS_SndUnlockChannel(u32 channelMask);
extern void NNS_SndFreeAlarm(s32 n);
extern void SND_SetOutputSelector(u32 a, u32 b, u32 c, u32 d);
void NNSi_SndCaptureStop(void)
{
    NnsCaptureParameters *capture = &gNnsSoundCaptureActive;
    BOOL hasAlarm;
    u32 commandTag;
    if (gNnsSoundCaptureThreadCreatedFlag.capture.active == 0) return;
    hasAlarm = capture->alarmNo >= 0;
    SND_StopTimer(capture->playbackChannels, capture->captureUnits, hasAlarm ? 1 << capture->alarmNo : 0, 0);
    if (hasAlarm) {
        commandTag = SND_GetCurrentCommandTag();
        SND_FlushCommand(1);
        SND_WaitForCommandProc(commandTag);
        while (OS_ReceiveMessage(gNnsSoundCaptureStopMessageQueueBase, 0, 0) != 0) {
        }
    }
    if (capture->captureUnits != 0) NNS_SndUnlockCapture(capture->captureUnits);
    if (capture->allocatedChannels != 0) NNS_SndUnlockChannel(capture->allocatedChannels);
    if (hasAlarm) NNS_SndFreeAlarm(capture->alarmNo);
    if (capture->type == 1) SND_SetOutputSelector(0, 0, 0, 0);
    capture->active = 0;
}

extern void SND_StopTimer(u32 channels, u32 captures, u32 alarms, u32 flags);
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_FlushCommand(u32 flags);
extern void SND_WaitForCommandProc(u32 n);
void NNSi_SndCaptureBeginSleep(void)
{
    u32 commandTag;
    NnsCaptureParameters *capture = &gNnsSoundCaptureActive;
    if (gNnsSoundCaptureThreadCreatedFlag.capture.active == 0) return;
    SND_StopTimer(capture->playbackChannels, capture->captureUnits, capture->alarmNo >= 0 ? 1 << capture->alarmNo : 0, 0);
    commandTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(commandTag);
}

extern void MIi_CpuClear32(u32 a, u32 b, u32 c);
extern void DC_FlushRange(u32 a, u32 b);
extern void SND_StartTimer(u32 channels, u32 captures, u32 alarms, u32 flags);
void NNSi_SndCaptureEndSleep(void)
{
    NnsCaptureParameters *capture = &gNnsSoundCaptureActive;
    if (gNnsSoundCaptureThreadCreatedFlag.capture.active == 0) return;
    capture->currentBuffer = 0;
    MIi_CpuClear32(0, capture->bufferAddressA, capture->bufferSize);
    MIi_CpuClear32(0, capture->bufferAddressB, capture->bufferSize);
    DC_FlushRange(capture->bufferAddressA, capture->bufferSize);
    DC_FlushRange(capture->bufferAddressB, capture->bufferSize);
    SND_StartTimer(capture->playbackChannels, capture->captureUnits, capture->alarmNo >= 0 ? 1 << capture->alarmNo : 0, 0);
}
