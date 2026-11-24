#include "types.h"
typedef struct { u8 pad[0xe8]; void *instances; } O;
BOOL DropItemRenderer_HasInstances(O *renderer)
{
    return renderer->instances != 0;
}
