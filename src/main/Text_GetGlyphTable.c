#include "types.h"
extern struct { u8 pad[0x1c]; u32 glyphTableAddress; } gTextFontPaletteBlockCount;
u32 Text_GetGlyphTable(void)
{
    return gTextFontPaletteBlockCount.glyphTableAddress;
}
