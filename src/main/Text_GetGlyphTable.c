#include "types.h"
extern struct { u8 pad[0x1c]; u32 glyphTableAddress; } data_0212e4b0;
u32 Text_GetGlyphTable(void)
{
    return data_0212e4b0.glyphTableAddress;
}
