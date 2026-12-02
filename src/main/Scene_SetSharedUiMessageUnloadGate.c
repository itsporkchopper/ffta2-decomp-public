#include "types.h"

extern struct { u32 pad[2]; u32 sharedUiMessageUnloadGate; } gTextPaletteAndSharedMessageUnloadStateStorage;

void Scene_SetSharedUiMessageUnloadGate(u32 sharedUiMessageUnloadGate)
{
    gTextPaletteAndSharedMessageUnloadStateStorage.sharedUiMessageUnloadGate = sharedUiMessageUnloadGate;
}
