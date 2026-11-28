#include "types.h"

extern struct { u32 pad[2]; u32 f8; } gTextPaletteAndSharedMessageUnloadStateStorage;

void Scene_SetSharedUiMessageUnloadGate(u32 sharedUiMessageUnloadGate)
{
    gTextPaletteAndSharedMessageUnloadStateStorage.f8 = sharedUiMessageUnloadGate;
}
