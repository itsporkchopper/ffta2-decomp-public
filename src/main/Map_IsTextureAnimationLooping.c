#include "types.h"
typedef struct { u32 pad[3]; u32 f0c; } S;
typedef struct { S *s; } H;
extern H *func_0208c3f0();
BOOL Map_IsTextureAnimationLooping(u32 a)
{
    H *h = func_0208c3f0(a);
    if (h == 0) return 0;
    return (h->s->f0c & 2) != 0;
}
