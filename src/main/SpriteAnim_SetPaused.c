#include "types.h"

typedef struct { u8 pad[0x144]; u32 flags; } S;

void SpriteAnim_SetPaused(S *s, s32 v)
{
    s->flags = s->flags & ~0x200;
    if (v != 0) {
        s->flags = s->flags | 0x200;
    }
}
