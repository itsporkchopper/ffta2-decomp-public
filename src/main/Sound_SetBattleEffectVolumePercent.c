#include "types.h"
extern struct { u8 pad[0x20]; u32 f20, battleEffectPlayer, f28, f2c; } gUiMenuColorCount;
extern void SndPlayer_FadeVolume(u32, u32, u32);
void Sound_SetBattleEffectVolumePercent(u32 percent) {
    if (gUiMenuColorCount.battleEffectPlayer != 0) {
        SndPlayer_FadeVolume(gUiMenuColorCount.battleEffectPlayer, 0, percent);
    }
}
