#include "types.h"
extern struct { u8 pad[4]; s8 f4; } data_0211c9a8;
extern void Text_SelectAndUploadPrimaryFontPalette(s32);
void Text_SelectFontPaletteZeroAndClearWindowOverride(void)
{
    Text_SelectAndUploadPrimaryFontPalette(0);
    data_0211c9a8.f4 = -1;
}
