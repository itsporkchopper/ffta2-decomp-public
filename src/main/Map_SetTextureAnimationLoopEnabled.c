#include "types.h"
typedef struct { u32 pad[3]; u32 f0c; } S;
typedef struct { S *s; } H;
extern H *Map_FindTextureAnimationById();
BOOL Map_SetTextureAnimationLoopEnabled(u32 a, s32 on)
{
    H *h = Map_FindTextureAnimationById(a);
    if (h == 0) return 0;
    if (on != 0) h->s->f0c |= 2; else h->s->f0c &= ~2;
    return 1;
}
