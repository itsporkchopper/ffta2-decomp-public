#include "types.h"

extern void Graphics_RequestBlackModeFadeIn(s32, u32);
extern void Graphics_FadeToBlack(s32, u32);
extern void Graphics_RequestWhiteModeFadeIn(s32, u32);
extern void Graphics_FadeToWhite(s32, u32);
extern u8 gGraphicsLastRequestedFadeModeStorage;
extern s32 gGraphicsLastRequestedFadeScreen;

void Graphics_RequestScreenFade(s32 a, s32 b, u32 c)
{
    s32 t = b;
    if ((a & 0x30) == 0x30) {
        t = 3;
    } else if ((a & 0x20) == 0x20) {
        t = 1;
    } else if ((a & 0x10) == 0x10) {
        t = 2;
    }
    a &= 0xf;
    switch (a) {
    case 0: Graphics_RequestBlackModeFadeIn(t, (u16)c); break;
    case 1: Graphics_FadeToBlack(t, (u16)c); break;
    case 2: Graphics_RequestWhiteModeFadeIn(t, (u16)c); break;
    case 3: Graphics_FadeToWhite(t, (u16)c); break;
    }
    gGraphicsLastRequestedFadeModeStorage = a;
    gGraphicsLastRequestedFadeScreen = t;
}
