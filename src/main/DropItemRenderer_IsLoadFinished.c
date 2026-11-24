#include "types.h"
typedef struct { u8 pad[0xe0]; s32 h; } O;
BOOL DropItemRenderer_IsLoadFinished(O *o)
{
    return o->h != 0;
}
