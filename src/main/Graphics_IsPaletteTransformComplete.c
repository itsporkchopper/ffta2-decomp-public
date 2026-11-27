#include "types.h"

extern struct { u8 pad[0xb4]; u16 fb4; } data_0212ed3c;
extern struct { u8 pad[0x18]; u32 f18; } data_0212eb3c;

s32 Graphics_IsPaletteTransformComplete(void)
{
    return data_0212eb3c.f18 >= data_0212ed3c.fb4;
}
