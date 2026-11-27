#include "types.h"
extern u32 gTextPaletteAndSharedMessageUnloadStateStorage;
u32 Text_GetGlyphPaletteAddress(void)
{
    return gTextPaletteAndSharedMessageUnloadStateStorage;
}
