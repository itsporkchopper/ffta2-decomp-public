#include "types.h"
typedef struct { u8 p0[2]; u16 h2; u8 p4[8]; u32 fc; } H;
typedef struct { H *h; u8 b4, b5, b6, b7; u16 h8, ha; s32 f : 1; } S;
extern void Map_ApplyTextureAnimationFrame(S *, u32, u32);
void Map_StepTextureAnimation(S *s, u32 x)
{
    u32 n;
    s32 skip;
    if (s->f != 0) return;
    if (s->ha != 0) {
        s->ha--;
        return;
    }
    if (s->h8 == 0) return;
    s->h8--;
    if (s->h8 != 0) return;
    skip = 0;
    if (s->b4 == s->b6) {
        if (s->h->fc & 2) n = s->b5;
        else skip = 1;
    } else {
        n = (u8)(s->b4 + 1);
    }
    if (skip != 0) return;
    Map_ApplyTextureAnimationFrame(s, n, x);
    s->h8 = s->h->h2;
}
