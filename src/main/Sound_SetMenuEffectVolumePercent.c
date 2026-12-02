#include "types.h"
extern struct { u8 pad[0x20]; u32 menuEffectPlayer, f24, f28, f2c; } gUiMenuColorCount;
extern void SndPlayer_FadeVolume(u32, u32, u32);
void Sound_SetMenuEffectVolumePercent(u32 percent) {
    if (gUiMenuColorCount.menuEffectPlayer != 0) {
        SndPlayer_FadeVolume(gUiMenuColorCount.menuEffectPlayer, 0, percent);
    }
}
