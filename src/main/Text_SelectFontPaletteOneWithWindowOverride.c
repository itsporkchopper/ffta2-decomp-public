#include "types.h"
extern struct { u8 pad[4]; s8 windowPaletteOverride; } gTextPaletteAndSharedMessageUnloadStateStorage;
extern void Text_SelectAndUploadPrimaryFontPalette(s32);
void Text_SelectFontPaletteOneWithWindowOverride(void)
{
    Text_SelectAndUploadPrimaryFontPalette(1);
    gTextPaletteAndSharedMessageUnloadStateStorage.windowPaletteOverride = 1;
}
