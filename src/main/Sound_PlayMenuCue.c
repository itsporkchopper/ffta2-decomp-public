#include "types.h"
extern void Sound_PlayMenuEffect(s32);
void Sound_PlayMenuCue(u32 n)
{
    switch (n) {
    case 0: Sound_PlayMenuEffect(1); break;
    case 1: Sound_PlayMenuEffect(10); break;
    case 2: Sound_PlayMenuEffect(4); break;
    case 3: Sound_PlayMenuEffect(11); break;
    case 4: Sound_PlayMenuEffect(6); break;
    case 5: Sound_PlayMenuEffect(0x16); break;
    case 6: Sound_PlayMenuEffect(12); break;
    }
}
