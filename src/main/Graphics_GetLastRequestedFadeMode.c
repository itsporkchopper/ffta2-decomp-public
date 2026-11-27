#include "types.h"

extern u8 gGraphicsLastRequestedFadeModeStorage;

u8 Graphics_GetLastRequestedFadeMode(void)
{
    return gGraphicsLastRequestedFadeModeStorage;
}
