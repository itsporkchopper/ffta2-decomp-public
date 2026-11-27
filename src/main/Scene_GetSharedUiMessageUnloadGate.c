#include "types.h"

extern struct { u32 pad[2]; u32 f8; } data_0211c9a8;

u32 Scene_GetSharedUiMessageUnloadGate(void)
{
    return data_0211c9a8.f8;
}
