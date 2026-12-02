#include "types.h"

s32 UiWindow_GetTargetConfirmationHitRect(s32 *hitRect)
{
    if (hitRect == 0) return 0;
    hitRect[0] = 0;
    hitRect[1] = 0x8c;
    hitRect[2] = 0x100;
    hitRect[3] = 0xc0;
    return 1;
}
