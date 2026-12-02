#include "types.h"
extern struct { u8 pad[0x20]; u32 f20, battleEffectPlayer, f28, f2c; } gUiMenuColorCount;
extern void SndPlayer_Start(u32, u32);
void Sound_PlayBattleEffect(u32 soundId) {
    if (gUiMenuColorCount.battleEffectPlayer != 0) {
        SndPlayer_Start(gUiMenuColorCount.battleEffectPlayer, soundId);
    }
}
