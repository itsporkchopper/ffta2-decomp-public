#include "types.h"

extern void Sound_PlayMenuEffect(s32 soundId);

void UiList_PlayActionSound(u8 *list, u32 actionCode)
{
    s32 soundId = -1;
    if (((s32)(*(u32 *)(list + 0xc4) << 25)) >> 31 != 0) {
        return;
    }
    switch (actionCode) {
    case 0:
        soundId = *(s8 *)(list + 0xb9);
        break;
    case 1:
        soundId = *(s8 *)(list + 0xb8);
        break;
    case 2:
        soundId = *(s8 *)(list + 0xba);
        break;
    case 3:
        soundId = *(s8 *)(list + 0xbb);
        break;
    case 4:
        soundId = 9;
        break;
    }
    if (soundId == -1) {
        return;
    }
    Sound_PlayMenuEffect(soundId);
}
