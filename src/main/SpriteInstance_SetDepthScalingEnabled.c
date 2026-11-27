#include "types.h"

typedef struct { u8 pad[0x3f]; u8 f; } S;

void SpriteInstance_SetDepthScalingEnabled(S *s, s32 v)
{
    s->f = s->f & ~1;
    if (v == 0) {
        s->f = s->f | 1;
    }
}
