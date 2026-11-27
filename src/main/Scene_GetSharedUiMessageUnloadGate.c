#include "types.h"

extern struct { u32 pad[2]; u32 f8; } gTextPaletteAndSharedMessageUnloadStateStorage;

u32 Scene_GetSharedUiMessageUnloadGate(void)
{
    return gTextPaletteAndSharedMessageUnloadStateStorage.f8;
}
