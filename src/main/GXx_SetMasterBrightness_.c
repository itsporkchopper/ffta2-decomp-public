#include "types.h"

void GXx_SetMasterBrightness_(u16 *p, s32 v)
{
    if (v == 0) {
        *p = 0;
    } else if (v > 0) {
        *p = v | 0x4000;
    } else {
        *p = -v | 0x8000;
    }
}
