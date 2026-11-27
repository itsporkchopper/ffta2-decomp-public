#include "types.h"
typedef struct { u8 boundsGroupId; u8 p; s16 depth; u8 xyBoundsBytes[8]; } Scene3DSortBoundsGroupRecord;
typedef struct { u8 p0[0x3e]; u8 boundsGroupCount; u8 p1[0x3d]; Scene3DSortBoundsGroupRecord *boundsGroups; } Scene3DGroupSortContextView;
extern void MI_CpuCopy8(void *, void *, u32);
void Scene3D_SortEnvironmentGroups(Scene3DGroupSortContextView *environmentContext)
{
    Scene3DSortBoundsGroupRecord swappedGroup;
    s32 sortPassIndex;
    s32 adjacentPairIndex;
    Scene3DSortBoundsGroupRecord *currentGroup;
    Scene3DSortBoundsGroupRecord *nextGroup;
    sortPassIndex = 0;
    goto oc;
ob:
    currentGroup = environmentContext->boundsGroups;
    adjacentPairIndex = 0;
    nextGroup = currentGroup + 1;
    goto ic;
ib:
    if (currentGroup->depth > nextGroup->depth) {
        MI_CpuCopy8(currentGroup, &swappedGroup, 0xc);
        MI_CpuCopy8(nextGroup, currentGroup, 0xc);
        MI_CpuCopy8(&swappedGroup, nextGroup, 0xc);
    }
    adjacentPairIndex++;
    currentGroup++;
    nextGroup++;
ic:
    if (adjacentPairIndex < environmentContext->boundsGroupCount - sortPassIndex - 1) goto ib;
    sortPassIndex++;
oc:
    if (sortPassIndex < environmentContext->boundsGroupCount - 1) goto ob;
}
