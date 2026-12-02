#include "types.h"
typedef struct { u8 id; u8 p[0xb]; } EnvironmentBoundsGroup;
typedef struct { u8 p0[0x3e]; u8 boundsGroupCount; u8 p1[0x3d]; EnvironmentBoundsGroup *boundsGroups; } EnvironmentContextView;
EnvironmentBoundsGroup *Scene3D_FindEnvironmentBoundsGroup(EnvironmentContextView *environmentContext, u32 boundsGroupId)
{
    s32 i;
    EnvironmentBoundsGroup *boundsGroup;
    i = 0;
    boundsGroup = environmentContext->boundsGroups;
    goto c;
b:
    if (boundsGroup->id == boundsGroupId) {
        return boundsGroup;
    }
    i++;
    boundsGroup++;
c:
    if (i < ((volatile EnvironmentContextView *)environmentContext)->boundsGroupCount) goto b;
    return 0;
}
