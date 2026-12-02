#include "types.h"

typedef struct { u16 f0; u16 n; s32 *h4; } S;
extern void SpriteFrame_FreeRuntime(s32 *frameSet);

void BattleVisual_ReleaseArrowFrame(S *s)
{
    s->h4[2] = -1;
    SpriteFrame_FreeRuntime(s->h4);
    s->h4 = 0;
    s->f0 = 0;
}
