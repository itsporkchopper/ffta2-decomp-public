#include "types.h"
extern struct { u8 pad[4]; s8 windowPaletteOverride; } gTextPaletteAndSharedMessageUnloadStateStorage;
extern void Text_SelectAndUploadPrimaryFontPalette(s32);
void Text_SelectFontPaletteTwoAndClearWindowOverride(void)
{
    Text_SelectAndUploadPrimaryFontPalette(2);
    gTextPaletteAndSharedMessageUnloadStateStorage.windowPaletteOverride = -1;
}
