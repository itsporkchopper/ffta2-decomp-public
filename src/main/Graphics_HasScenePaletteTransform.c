#include "types.h"

extern struct { u8 pad[0x2b7]; u8 f2b7; } gGraphicsCurrentScreenFadeValues;

s32 Graphics_HasScenePaletteTransform(void)
{
    return gGraphicsCurrentScreenFadeValues.f2b7 == 1;
}
