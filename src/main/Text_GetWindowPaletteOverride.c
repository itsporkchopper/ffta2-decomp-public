#include "types.h"
extern struct { u8 pad[4]; s8 f4; } data_0211c9a8;
s32 Text_GetWindowPaletteOverride(void)
{
    return data_0211c9a8.f4;
}
