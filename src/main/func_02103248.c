#include "types.h"
typedef struct { u8 pad[0xe0]; s32 h; } O;
BOOL func_02103248(O *o)
{
    return o->h != 0;
}
