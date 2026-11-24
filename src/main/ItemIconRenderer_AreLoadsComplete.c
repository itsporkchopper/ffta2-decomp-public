#include "types.h"
typedef struct { u8 pad[0x100]; s32 f100; u32 pad2; s32 pad3; s32 h; } S;
BOOL ItemIconRenderer_AreLoadsComplete(S *s)
{
    if (s->h != -1) {
        if (s->f100 == 0) return 1;
    }
    return 0;
}
