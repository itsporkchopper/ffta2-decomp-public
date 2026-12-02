#include "types.h"
typedef struct { s32 a : 8; s32 b : 8; u32 animationCommand : 2; s32 d : 1; s32 e : 1; s32 isSaved : 1; } SavedAnimationStateView;
extern SavedAnimationStateView *Map_GetSavedAnimationStateByIndex(s32 i);
extern s32 Map_IsTextureAnimationLooping(u32 animationId);
extern s32 Map_IsTextureAnimationDoneOrMissing(u32 animationId);
s32 Map_AreSavedAnimationWaitsSatisfied(void) {
    s32 i = 0;
    u32 animationId;
    SavedAnimationStateView *savedState;
    goto cond;
body:
    savedState = Map_GetSavedAnimationStateByIndex(i);
    if (!savedState->isSaved) goto next;
    animationId = (u8)i;
    if (savedState->animationCommand != 1) goto next;
    if (Map_IsTextureAnimationLooping(animationId) != 0) goto next;
    if (Map_IsTextureAnimationDoneOrMissing(animationId) != 0) goto next;
    if (Map_IsTextureAnimationDoneOrMissing(animationId) == 0) return 0;
next:
    i++;
cond:
    if (i < 0x40) goto body;
    return 1;
}
