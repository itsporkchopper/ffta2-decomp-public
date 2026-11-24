#include "types.h"
extern u32 EventAudio_GetPlayer(u32);
extern void SndPlayer_FadeVolume(u32, u32, u32);
extern void SndPlayer_Start(u32, u32);
s32 EventScript_OpStartMidi(void *o, void *p)
{
    u32 r = EventAudio_GetPlayer(0);
    if (r != 0) {
        SndPlayer_FadeVolume(r, 0, 0x64);
        SndPlayer_Start(r, 0);
    }
    return 0x10;
}
