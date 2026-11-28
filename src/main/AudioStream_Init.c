#include "types.h"

extern u8 gAudioStreamPauseState;
extern u8 gAudioStreamActive;
extern u8 gAudioStreamFile[];
extern u8 gAudioStreamInitZeroedByte;
extern u8 gAudioStreamThread[];
extern u8 gAudioStreamThreadStackTop[];
extern u32 gAudioStreamVolume;
extern u32 gAudioStreamAppliedVolume;
extern u32 gAudioStreamFadeStepsRemaining;
extern u32 gAudioStreamInitialized;

extern void FS_InitFile(u8 *p);
extern void AudioStream_AllocBuffers(void);
extern void AudioStream_ThreadMain(void);
extern void OS_CreateThread(u8 *a, void (*f)(void), u32 c, u8 *d, u32 e, u32 g);
extern void OS_WakeupThreadDirect(u8 *p);

void AudioStream_Init(void)
{
    gAudioStreamPauseState = 0;
    gAudioStreamActive = 0;
    FS_InitFile(gAudioStreamFile);
    AudioStream_AllocBuffers();
    gAudioStreamInitZeroedByte = 0;
    OS_CreateThread(gAudioStreamThread, AudioStream_ThreadMain, 0, gAudioStreamThreadStackTop, 0x400, 0xf);
    OS_WakeupThreadDirect(gAudioStreamThread);
    gAudioStreamVolume = 0x1360f0;
    gAudioStreamAppliedVolume = 0x1360f0;
    gAudioStreamFadeStepsRemaining = 0;
    gAudioStreamInitialized = 1;
}
