#include "types.h"

void GXx_SetMasterBrightness_(u16 *brightnessRegister, s32 brightness)
{
    if (brightness == 0) {
        *brightnessRegister = 0;
    } else if (brightness > 0) {
        *brightnessRegister = brightness | 0x4000;
    } else {
        *brightnessRegister = -brightness | 0x8000;
    }
}
