#include "types.h"
typedef struct { u8 pad[0xe8]; void *h; } O;
BOOL DropItemRenderer_HasInstances(O *o)
{
    return o->h != 0;
}
