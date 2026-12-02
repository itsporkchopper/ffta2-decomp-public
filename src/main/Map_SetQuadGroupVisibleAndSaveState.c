#include "types.h"

typedef struct { u32 p0 : 16; u32 animationCommand : 2; u32 p18 : 1; u32 quadGroupVisible : 1; u32 isSaved : 1; } SavedAnimationStateView;

extern void Map_SetQuadGroupVisible(s32, s32 visible);
extern SavedAnimationStateView *Map_GetSavedAnimationStateByIndex(s32);

void Map_SetQuadGroupVisibleAndSaveState(s32 quadGroupIndex, s32 visible)
{
    SavedAnimationStateView *savedState;
    Map_SetQuadGroupVisible(quadGroupIndex, visible);
    savedState = Map_GetSavedAnimationStateByIndex(quadGroupIndex);
    savedState->quadGroupVisible = (visible != 0);
    savedState->animationCommand = 2;
    savedState->isSaved = 1;
}
