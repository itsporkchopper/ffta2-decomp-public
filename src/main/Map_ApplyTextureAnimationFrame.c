#include "types.h"
typedef struct { u8 p0[6]; u16 n6; u8 sz; u8 p9[7]; u16 off; } H;
typedef struct { H *h; u8 b4; } S;
extern void Map_ApplyTextureAnimationCoordinates(void *, u32, void *);
void Map_ApplyTextureAnimationFrame(S *s, u32 i, void *m)
{
    s32 k = 0;
    u8 *p = (u8 *)s->h + s->h->off;
    goto cond;
body:
    Map_ApplyTextureAnimationCoordinates(p, i, m);
    s = s;
    k++;
    p += s->h->sz;
cond:
    if (k < s->h->n6) goto body;
    s->b4 = i;
}
