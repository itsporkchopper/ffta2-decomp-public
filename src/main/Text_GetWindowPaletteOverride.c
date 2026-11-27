#include "types.h"
extern struct { u8 pad[4]; s8 f4; } gTextPaletteAndSharedMessageUnloadStateStorage;
s32 Text_GetWindowPaletteOverride(void)
{
    return gTextPaletteAndSharedMessageUnloadStateStorage.f4;
}
