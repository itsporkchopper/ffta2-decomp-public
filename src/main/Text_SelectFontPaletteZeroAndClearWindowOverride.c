#include "types.h"
extern struct { u8 pad[4]; s8 f4; } gTextPaletteAndSharedMessageUnloadStateStorage;
extern void Text_SelectAndUploadPrimaryFontPalette(s32);
void Text_SelectFontPaletteZeroAndClearWindowOverride(void)
{
    Text_SelectAndUploadPrimaryFontPalette(0);
    gTextPaletteAndSharedMessageUnloadStateStorage.f4 = -1;
}
