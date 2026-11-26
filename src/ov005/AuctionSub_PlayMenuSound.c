#include "types.h"

extern void Sound_PlayMenuExtEffect(u32);
extern void Sound_PlayMenuHenseiEffect(u32);
extern void Sound_PlayMenuEffect(void);

void AuctionSub_PlayMenuSound(u32 a)
{
    if (a & 0x8000) {
        Sound_PlayMenuExtEffect(a & 0x7fff);
    } else if (a & 0x4000) {
        Sound_PlayMenuHenseiEffect(a & 0x3fff);
    } else {
        Sound_PlayMenuEffect();
    }
}
