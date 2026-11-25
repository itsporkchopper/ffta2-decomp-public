#include "types.h"

extern void Sound_PlayMenuEffect(s32 a);

void UiList_PlayActionSound(u8 *o, u32 k)
{
    s32 v = -1;
    if (((s32)(*(u32 *)(o + 0xc4) << 25)) >> 31 != 0) {
        return;
    }
    switch (k) {
    case 0:
        v = *(s8 *)(o + 0xb9);
        break;
    case 1:
        v = *(s8 *)(o + 0xb8);
        break;
    case 2:
        v = *(s8 *)(o + 0xba);
        break;
    case 3:
        v = *(s8 *)(o + 0xbb);
        break;
    case 4:
        v = 9;
        break;
    }
    if (v == -1) {
        return;
    }
    Sound_PlayMenuEffect(v);
}
