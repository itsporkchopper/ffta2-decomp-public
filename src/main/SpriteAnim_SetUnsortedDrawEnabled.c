#include "types.h"

typedef struct { u8 pad[0x5fa8]; u32 f; } S;

void SpriteAnim_SetUnsortedDrawEnabled(S *s, s32 v)
{
    s->f = s->f & ~8;
    if (v == 0) {
        s->f = s->f | 8;
    }
}
