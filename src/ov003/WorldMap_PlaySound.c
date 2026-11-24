#include "types.h"
extern void Sound_PlayMenuExtEffect(u32 a);
extern void Sound_PlayMenuEffect(u32 a);
void WorldMap_PlaySound(u32 a)
{
    if (a & 0x8000) {
        Sound_PlayMenuExtEffect(a & 0x7fff);
    } else {
        Sound_PlayMenuEffect(a);
    }
}
