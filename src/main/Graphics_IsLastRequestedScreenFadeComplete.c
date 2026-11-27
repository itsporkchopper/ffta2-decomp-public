#include "types.h"

extern s32 gGraphicsLastRequestedFadeScreen;
extern s32 Graphics_QueryScreenFadeComplete(s32);

s32 Graphics_IsLastRequestedScreenFadeComplete(void)
{
    return Graphics_QueryScreenFadeComplete(gGraphicsLastRequestedFadeScreen);
}
