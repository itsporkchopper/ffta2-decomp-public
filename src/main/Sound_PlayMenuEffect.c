#include "types.h"
extern struct { u8 pad[0x20]; u32 menuEffectPlayer, f24, f28, f2c; } gUiMenuColorCount;
extern void SndPlayer_Start(u32, u32);
void Sound_PlayMenuEffect(u32 effectId) {
    if (gUiMenuColorCount.menuEffectPlayer != 0) {
        SndPlayer_Start(gUiMenuColorCount.menuEffectPlayer, effectId);
    }
}
