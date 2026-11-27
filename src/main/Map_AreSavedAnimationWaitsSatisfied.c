#include "types.h"
typedef struct { s32 a : 8; s32 b : 8; u32 c : 2; s32 d : 1; s32 e : 1; s32 f : 1; } W;
extern W *Map_GetSavedAnimationStateByIndex(s32 i);
extern s32 Map_IsTextureAnimationLooping(u32 id);
extern s32 Map_IsTextureAnimationDoneOrMissing(u32 id);
s32 Map_AreSavedAnimationWaitsSatisfied(void) {
    s32 i = 0;
    u32 id;
    W *w;
    goto cond;
body:
    w = Map_GetSavedAnimationStateByIndex(i);
    if (!w->f) goto next;
    id = (u8)i;
    if (w->c != 1) goto next;
    if (Map_IsTextureAnimationLooping(id) != 0) goto next;
    if (Map_IsTextureAnimationDoneOrMissing(id) != 0) goto next;
    if (Map_IsTextureAnimationDoneOrMissing(id) == 0) return 0;
next:
    i++;
cond:
    if (i < 0x40) goto body;
    return 1;
}
