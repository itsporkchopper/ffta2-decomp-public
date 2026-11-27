#include "types.h"

extern s32 gGraphicsLastRequestedFadeScreen;
extern s32 func_0208a5a4(s32);

s32 Graphics_IsLastRequestedScreenFadeComplete(void)
{
    return func_0208a5a4(gGraphicsLastRequestedFadeScreen);
}
