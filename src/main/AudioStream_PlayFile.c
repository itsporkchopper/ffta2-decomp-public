#include "types.h"
#pragma opt_propagation off

extern s8 gAudioStreamActive;
extern s8 gAudioStreamDrainCountdown;
extern s8 gAudioStreamPauseState;
extern s32 gAudioStreamFadeStepsRemaining;
extern s32 gAudioStreamAppliedVolume;
extern s32 gAudioStreamVolume;
extern s32 gAudioStreamCarrySampleOffset;
extern s32 gAudioStreamDeferredLoopStartSampleOffset;
extern s32 gAudioStreamCarrySampleCount;
extern s32 gAudioStreamLoopFileOffset;
extern s32 gAudioStreamDecodedSamplePosition;
extern s32 gAudioStreamRefillBufferIndex;
extern s32 gAudioStreamAlarmBufferIndex;
extern struct {
    u8 pad[0xc];
    u32 f0c;
} gAudioStreamFile;
extern struct {
    u8 pad[0xc];
    u32 f0c;
} gAudioStreamFileHeader;
extern u8 *gAudioStreamBuffer;

extern s32 SND_RecvCommandReply(s32);
extern void AudioStream_StopAndCloseFile(void);
extern u32 SND_GetCurrentCommandTag(void);
extern u32 SND_FlushCommand(u32);
extern void SND_WaitForCommandProc(u32);
extern void FS_CloseFile(void *);
extern void FS_OpenFile(void *, u32);
extern void AudioStream_ReadHeader(void);
extern void AudioStream_ResetImaStates(void);
extern s32 _s32_div_f(s32, s32);
extern void AudioStream_RefillBuffer(u32);
extern void SND_LockChannel(u32, u32);
extern void SND_SetupChannelPcm(u32, u32, u8 *, u32, u32, u32, u32, u32, u32, u32);
extern void SND_SetupAlarm(u32, u32, u32, void (*)(void), u32);
extern void SND_StartTimer(u32, u32, u32, u32);
extern void AudioStream_OnBufferAlarm(void);

void AudioStream_PlayFile(u32 a)
{
    u32 s;
    s32 i;
    u32 v;
    s32 f;
    s32 k;
    s32 r4;
    u32 r5;

    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    if (gAudioStreamActive != 0) {
        AudioStream_StopAndCloseFile();
        s = SND_GetCurrentCommandTag();
        SND_FlushCommand(2);
        SND_WaitForCommandProc(s);
    }
    k = 0x1360f0;
    v = gAudioStreamFile.f0c;
    f = 0;
    gAudioStreamDrainCountdown = 0;
    gAudioStreamVolume = k;
    gAudioStreamFadeStepsRemaining = 0;
    gAudioStreamAppliedVolume = 0;
    gAudioStreamCarrySampleOffset = 0;
    gAudioStreamDeferredLoopStartSampleOffset = 0;
    gAudioStreamCarrySampleCount = 0;
    gAudioStreamLoopFileOffset = 0;
    gAudioStreamDecodedSamplePosition = 0;
    if (v & 0x10) {
        f = 1;
    }
    if (f != 0) {
        FS_CloseFile(&gAudioStreamFile);
    }
    FS_OpenFile(&gAudioStreamFile, a);
    AudioStream_ReadHeader();
    AudioStream_ResetImaStates();
    gAudioStreamRefillBufferIndex = 0;
    gAudioStreamAlarmBufferIndex = 0;
    r4 = _s32_div_f(0xffb0ff, gAudioStreamFileHeader.f0c);
    r5 = ((u32)r4 << 11) >> 6;
    gAudioStreamActive = 1;
    AudioStream_RefillBuffer(0);
    AudioStream_RefillBuffer(1);
    SND_LockChannel(3, 0);
    SND_SetupChannelPcm(1, 1, gAudioStreamBuffer + 0x480, 1, 0, 0x400, 0x7f, 0, r4, 0);
    SND_SetupChannelPcm(0, 1, gAudioStreamBuffer + 0x1480, 1, 0, 0x400, 0x7f, 0, r4, 0x7f);
    gAudioStreamPauseState = 0;
    SND_SetupAlarm(0, r5, r5, AudioStream_OnBufferAlarm, 0);
    SND_StartTimer(3, 0, 1, 0);
    SND_FlushCommand(0);
}
