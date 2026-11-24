#include "types.h"
extern void EventAudio_UnloadPlayer(u32);
s32 EventScript_OpUnloadSoundEffects(void *o, void *p)
{
    EventAudio_UnloadPlayer(1);
    return 0x10;
}
