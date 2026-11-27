#include "types.h"
extern struct { u8 pad[0x20]; u8 *buf; u32 used; } gTextFontPaletteBlockCount;
void *Text_AllocateFontResourceBytes(u32 n)
{
    u8 *b;
    u32 u;
    n = (n + 3) & ~3;
    b = gTextFontPaletteBlockCount.buf;
    if (b == 0 || (u = gTextFontPaletteBlockCount.used, u + n > 0x2400)) {
        return 0;
    }
    gTextFontPaletteBlockCount.used = u + n;
    return b + u;
}
