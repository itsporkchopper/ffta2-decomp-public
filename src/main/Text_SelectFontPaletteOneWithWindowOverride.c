#include "types.h"
extern struct { u8 pad[4]; s8 f4; } gTextPaletteAndSharedMessageUnloadStateStorage;
extern void Text_SelectAndUploadPrimaryFontPalette(s32);
void Text_SelectFontPaletteOneWithWindowOverride(void)
{
    Text_SelectAndUploadPrimaryFontPalette(1);
    gTextPaletteAndSharedMessageUnloadStateStorage.f4 = 1;
}
