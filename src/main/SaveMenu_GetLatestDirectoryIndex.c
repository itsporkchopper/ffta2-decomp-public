#include "types.h"

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad1[0xe0 - 8];
    u32 fe0;
} O;

s32 SaveMenu_GetLatestDirectoryIndex(O *o)
{
    return o->f4 <= o->fe0;
}
