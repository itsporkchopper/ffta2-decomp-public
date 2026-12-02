#include "types.h"
extern struct { u8 pad[0x20]; u32 f20, f24, menuExtEffectPlayer, f2c; } gUiMenuColorCount;
extern void SndPlayer_Start(u32, u32);
void Sound_PlayMenuExtEffect(u32 effectId) {
    if (gUiMenuColorCount.menuExtEffectPlayer != 0) {
        SndPlayer_Start(gUiMenuColorCount.menuExtEffectPlayer, effectId);
    }
}
