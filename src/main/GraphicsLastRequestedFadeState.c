#include "types.h"

u8 gGraphicsLastRequestedFadeModeStorage;

extern void Graphics_RequestBlackModeFadeIn(s32, u32);
extern void Graphics_FadeToBlack(s32, u32);
extern void Graphics_RequestWhiteModeFadeIn(s32, u32);
extern void Graphics_FadeToWhite(s32, u32);
extern s32 gGraphicsLastRequestedFadeScreen;

void Graphics_RequestScreenFade(s32 fadeFlags, s32 defaultScreenSelection, u32 fadeDuration, s32 unusedParameter)
{
    s32 screenSelection = defaultScreenSelection;
    if ((fadeFlags & 0x30) == 0x30) {
        screenSelection = 3;
    } else if ((fadeFlags & 0x20) == 0x20) {
        screenSelection = 1;
    } else if ((fadeFlags & 0x10) == 0x10) {
        screenSelection = 2;
    }
    fadeFlags &= 0xf;
    switch (fadeFlags) {
    case 0: Graphics_RequestBlackModeFadeIn(screenSelection, (u16)fadeDuration); break;
    case 1: Graphics_FadeToBlack(screenSelection, (u16)fadeDuration); break;
    case 2: Graphics_RequestWhiteModeFadeIn(screenSelection, (u16)fadeDuration); break;
    case 3: Graphics_FadeToWhite(screenSelection, (u16)fadeDuration); break;
    }
    gGraphicsLastRequestedFadeModeStorage = fadeFlags;
    gGraphicsLastRequestedFadeScreen = screenSelection;
}

void Graphics_RequestScreenFadeFromFlags(s32 fadeFlags, s32 fadeDuration, s32 unusedParameter)
{
    s32 screenSelection = 3;
    if ((fadeFlags & 0x30) != 0x30) {
        if ((fadeFlags & 0x20) == 0x20) {
            screenSelection = 1;
        } else if ((fadeFlags & 0x10) == 0x10) {
            screenSelection = 2;
        }
    }
    Graphics_RequestScreenFade((u8)(fadeFlags & 0xf), screenSelection, fadeDuration, unusedParameter);
}

extern s32 Graphics_IsScreenFadeComplete(s32 screenSelection);

s32 Graphics_QueryScreenFadeComplete(s32 screenSelection)
{
    return Graphics_IsScreenFadeComplete(screenSelection) != 0;
}

s32 Graphics_IsLastRequestedScreenFadeComplete(void)
{
    return Graphics_QueryScreenFadeComplete(gGraphicsLastRequestedFadeScreen);
}

u8 Graphics_GetLastRequestedFadeMode(void)
{
    return gGraphicsLastRequestedFadeModeStorage;
}

s32 gGraphicsLastRequestedFadeScreen = 3;
