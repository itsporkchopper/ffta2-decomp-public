#include "types.h"

extern void Sound_PlayMenuExtEffect(u32);
extern void Sound_PlayMenuHenseiEffect(u32);
extern void Sound_PlayMenuEffect(u32 effectId);

void AuctionSub_PlayMenuSound(u32 encodedSoundId)
{
    if (encodedSoundId & 0x8000) {
        Sound_PlayMenuExtEffect(encodedSoundId & 0x7fff);
    } else if (encodedSoundId & 0x4000) {
        Sound_PlayMenuHenseiEffect(encodedSoundId & 0x3fff);
    } else {
        Sound_PlayMenuEffect(encodedSoundId);
    }
}
