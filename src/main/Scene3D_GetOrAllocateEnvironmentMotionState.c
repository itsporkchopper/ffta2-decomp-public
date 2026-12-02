#include "types.h"
typedef struct { u8 p[0x4c]; } EnvironmentMotionState;
typedef struct { u8 p0[0x3c]; u8 motionStateCount; u8 motionStateCapacity; u8 p1[0x3a]; EnvironmentMotionState *motionStates; } EnvironmentContextView;
typedef struct { u8 p[0x28]; EnvironmentMotionState *motionState; } EnvironmentTextureElementView;
EnvironmentMotionState *Scene3D_GetOrAllocateEnvironmentMotionState(EnvironmentContextView *environmentContext, EnvironmentTextureElementView *element)
{
    u32 motionStateIndex;
    EnvironmentMotionState *motionStates;
    if (element->motionState != 0) {
        return element->motionState;
    }
    motionStateIndex = environmentContext->motionStateCount;
    if (motionStateIndex >= environmentContext->motionStateCapacity) {
        return 0;
    }
    motionStates = environmentContext->motionStates;
    environmentContext->motionStateCount = motionStateIndex + 1;
    return &motionStates[motionStateIndex];
}
