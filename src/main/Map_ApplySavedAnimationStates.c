#include "types.h"
typedef struct { s32 firstFrameIndex : 8; s32 lastFrameIndex : 8; u32 animationCommand : 2; s32 loopEnabled : 1; s32 quadGroupVisible : 1; s32 isSaved : 1; } SavedAnimationStateView;
extern SavedAnimationStateView *Map_GetSavedAnimationStateByIndex(s32 i);
extern void Map_SetQuadGroupVisible(u32 quadGroupIndex, s32 visible);
extern void Map_ResetAndStopTextureAnimation(u32 animationId);
extern void Map_SetTextureAnimationLoopEnabled(u32 animationId, s32 loopEnabled);
extern void Map_StartTextureAnimationRange(u32 animationId, s16 firstFrameIndex, s16 lastFrameIndex);
void Map_ApplySavedAnimationStates(void) {
    SavedAnimationStateView *savedState;
    s32 i;
    u32 animationId;
    u32 animationCommand;
    i = 0;
    goto cond;
body:
    savedState = Map_GetSavedAnimationStateByIndex(i);
    if (!savedState->isSaved) goto next;
    animationId = (u8)i;
    Map_SetQuadGroupVisible(animationId, savedState->quadGroupVisible ? 1 : 0);
    animationCommand = savedState->animationCommand;
    if (animationCommand == 0) {
        Map_ResetAndStopTextureAnimation(animationId);
        goto next;
    }
    if (animationCommand != 1) goto next;
    Map_SetTextureAnimationLoopEnabled(animationId, savedState->loopEnabled ? 1 : 0);
    Map_StartTextureAnimationRange(animationId, savedState->firstFrameIndex, savedState->lastFrameIndex);
next:
    i++;
cond:
    if (i < 0x40) goto body;
}
