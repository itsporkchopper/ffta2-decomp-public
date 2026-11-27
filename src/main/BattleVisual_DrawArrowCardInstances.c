#include "types.h"

typedef struct { u8 b0, b1; u16 h2; s16 a, b, c; } E;
typedef struct { u16 f0; u16 n; s32 *h4; E e[1]; } S;
extern void SpriteFrame_DrawUnscaled(s32 *h, u32 b0, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, u32 g, s32 h2, s32 i, u32 j, s32 k);

void BattleVisual_DrawArrowCardInstances(S *s)
{
    u16 i;
    s32 r = 0x3f;

    if (s->h4 == 0) return;
    i = 0;
    goto cond;
body:
    {
        E *e = &s->e[i];
        SpriteFrame_DrawUnscaled(s->h4, e->b0, e->a, e->b, e->c, 1, 0, r, e->b1, 0, 0, e->h2, 0);
        r--;
        if (r < 0x20) r = 0x3f;
        i++;
    }
cond:
    if (i < s->n) goto body;
}
