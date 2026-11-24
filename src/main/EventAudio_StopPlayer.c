#include "types.h"

extern s32 EventAudio_GetPlayer(s32);
extern void SndPlayer_Stop(void);

s32 EventAudio_StopPlayer(s32 a)
{
    if (EventAudio_GetPlayer(a) == 0) return 0;
    SndPlayer_Stop();
    return 1;
}
