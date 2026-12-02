#include "types.h"
extern struct { u8 pad[0x20]; u32 f20, f24, f28, menuHenseiEffectPlayer; } gUiMenuColorCount;
extern void SndPlayer_Start(u32, u32);
void Sound_PlayMenuHenseiEffect(u32 effectId) {
    if (gUiMenuColorCount.menuHenseiEffectPlayer != 0) {
        SndPlayer_Start(gUiMenuColorCount.menuHenseiEffectPlayer, effectId);
    }
}
