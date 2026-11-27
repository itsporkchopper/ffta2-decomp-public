#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G data_02131b50;
u32 EventAudio_GetLoadedSoundEffectPlayer(void)
{
    return data_02131b50.f4;
}
