#include "types.h"

extern struct { u32 pad[2]; u32 f8; } data_0211c9a8;

void Scene_SetSharedUiMessageUnloadGate(u32 v)
{
    data_0211c9a8.f8 = v;
}
