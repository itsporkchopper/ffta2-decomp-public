#include "types.h"
extern void func_020a2b30(u32 a);
extern void Sound_PlayMenuEffect(u32 a);
void WorldMap_PlaySound(u32 a)
{
    if (a & 0x8000) {
        func_020a2b30(a & 0x7fff);
    } else {
        Sound_PlayMenuEffect(a);
    }
}
