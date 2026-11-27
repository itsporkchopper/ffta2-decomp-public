#include "types.h"

extern struct { u8 pad[0x2b7]; u8 f2b7; } data_0212eb3c;

s32 Graphics_HasScenePaletteTransform(void)
{
    return data_0212eb3c.f2b7 == 1;
}
