#include "types.h"
typedef struct { s32 a : 8; s32 b : 8; u32 c : 2; s32 d : 1; s32 e : 1; s32 f : 1; } W;
extern W *Map_GetSavedAnimationStateByIndex(s32 i);
extern void Map_SetQuadGroupVisible(u32 id, s32 v);
extern void Map_ResetAndStopTextureAnimation(u32 id);
extern void Map_SetTextureAnimationLoopEnabled(u32 id, s32 v);
extern void Map_StartTextureAnimationRange(u32 id, s16 a, s16 b);
void Map_ApplySavedAnimationStates(void) {
    W *w;
    s32 i;
    u32 id;
    u32 c;
    i = 0;
    goto cond;
body:
    w = Map_GetSavedAnimationStateByIndex(i);
    if (!w->f) goto next;
    id = (u8)i;
    Map_SetQuadGroupVisible(id, w->e ? 1 : 0);
    c = w->c;
    if (c == 0) {
        Map_ResetAndStopTextureAnimation(id);
        goto next;
    }
    if (c != 1) goto next;
    Map_SetTextureAnimationLoopEnabled(id, w->d ? 1 : 0);
    Map_StartTextureAnimationRange(id, w->a, w->b);
next:
    i++;
cond:
    if (i < 0x40) goto body;
}
