#include "types.h"
typedef struct { u32 pad[3]; u32 f0c; } S;
typedef struct { S *s; } H;
extern H *Map_FindTextureAnimationById();
BOOL Map_IsTextureAnimationLooping(u32 a)
{
    H *h = Map_FindTextureAnimationById(a);
    if (h == 0) return 0;
    return (h->s->f0c & 2) != 0;
}
