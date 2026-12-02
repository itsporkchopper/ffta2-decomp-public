#include "types.h"
typedef struct { u8 id; u8 p; s16 depth; u8 r[8]; } EnvironmentBoundsGroup;
typedef struct { u8 p0[0x3e]; u8 boundsGroupCount; u8 boundsGroupCapacity; u8 p1[0x3c]; EnvironmentBoundsGroup *boundsGroups; } EnvironmentContextView;
EnvironmentBoundsGroup *Scene3D_AllocateEnvironmentBoundsGroup(EnvironmentContextView *environmentContext, u8 boundsGroupId)
{
    EnvironmentBoundsGroup *boundsGroup;
    if (environmentContext->boundsGroupCount >= environmentContext->boundsGroupCapacity) {
        return 0;
    }
    boundsGroup = &environmentContext->boundsGroups[environmentContext->boundsGroupCount];
    boundsGroup->id = boundsGroupId;
    boundsGroup->depth = 1;
    environmentContext->boundsGroupCount = environmentContext->boundsGroupCount + 1;
    return boundsGroup;
}
