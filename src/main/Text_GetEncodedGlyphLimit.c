#include "types.h"
extern struct { u16 f0; u16 encodedGlyphLimit; } gTextFontPaletteBlockCount;
u16 Text_GetEncodedGlyphLimit(void)
{
    return gTextFontPaletteBlockCount.encodedGlyphLimit;
}
