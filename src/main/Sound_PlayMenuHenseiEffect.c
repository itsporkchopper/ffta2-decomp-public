#include "types.h"
extern struct { u8 pad[0x20]; u32 f20, f24, f28, f2c; } gUiMenuColorCount;
extern void SndPlayer_Start(u32, u32);
void Sound_PlayMenuHenseiEffect(u32 a) {
    if (gUiMenuColorCount.f2c != 0) {
        SndPlayer_Start(gUiMenuColorCount.f2c, a);
    }
}
