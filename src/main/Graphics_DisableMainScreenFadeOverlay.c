#include "types.h"

extern struct { u8 pad[0x2d0]; u32 b0 : 1; } gGraphicsCurrentScreenFadeValues;

void Graphics_DisableMainScreenFadeOverlay(void)
{
    gGraphicsCurrentScreenFadeValues.b0 = 0;
}
