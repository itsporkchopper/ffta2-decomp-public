#include "types.h"

extern struct { u32 pad[2]; u32 sharedUiMessageUnloadGate; } gTextPaletteAndSharedMessageUnloadStateStorage;

u32 Scene_GetSharedUiMessageUnloadGate(void)
{
    return gTextPaletteAndSharedMessageUnloadStateStorage.sharedUiMessageUnloadGate;
}
