#include "types.h"
extern struct { u16 f0; u16 f2; } gTextFontPaletteBlockCount;
u16 Text_GetEncodedGlyphLimit(void)
{
    return gTextFontPaletteBlockCount.f2;
}
