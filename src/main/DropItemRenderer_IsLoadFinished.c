#include "types.h"
typedef struct { u8 pad[0xe0]; s32 frameRuntime; } O;
BOOL DropItemRenderer_IsLoadFinished(O *renderer)
{
    return renderer->frameRuntime != 0;
}
