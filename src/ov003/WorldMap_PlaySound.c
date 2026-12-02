#include "types.h"
extern void Sound_PlayMenuExtEffect(u32 a);
extern void Sound_PlayMenuEffect(u32 a);
void WorldMap_PlaySound(u32 soundId)
{
    if (soundId & 0x8000) {
        Sound_PlayMenuExtEffect(soundId & 0x7fff);
    } else {
        Sound_PlayMenuEffect(soundId);
    }
}
