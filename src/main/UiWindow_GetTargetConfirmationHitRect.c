#include "types.h"

s32 UiWindow_GetTargetConfirmationHitRect(s32 *p)
{
    if (p == 0) return 0;
    p[0] = 0;
    p[1] = 0x8c;
    p[2] = 0x100;
    p[3] = 0xc0;
    return 1;
}
