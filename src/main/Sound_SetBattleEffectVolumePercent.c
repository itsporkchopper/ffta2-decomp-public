#include "types.h"
extern struct { u8 pad[0x20]; u32 f20, f24, f28, f2c; } gUiMenuColorCount;
extern void SndPlayer_FadeVolume(u32, u32, u32);
void Sound_SetBattleEffectVolumePercent(u32 a) {
    if (gUiMenuColorCount.f24 != 0) {
        SndPlayer_FadeVolume(gUiMenuColorCount.f24, 0, a);
    }
}
