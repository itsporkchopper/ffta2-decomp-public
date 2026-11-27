#include "types.h"
typedef struct { s32 a, b, c; } V3;
extern const V3 gUiObjOrthographicCameraTarget;
extern const V3 gUiObjOrthographicCameraUpVector;
extern void G3i_OrthoW_(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern void G3i_LookAt_(void *a, void *b, void *c, s32 d, void *e);
extern void UiObj_RenderMatchingRootTrees(s32 a);
void UiObj_RenderOrthographicRootTreesTask(void)
{
    V3 z; V3 v20; V3 v14;
    G3i_OrthoW_(0, 0xc0, 0, 0x100, 0, 0x80000, 0x1000, 1, 0);
    v20 = gUiObjOrthographicCameraTarget;
    { s32 *p = (s32 *)&z; p[0] = 0; p[1] = 0; p[2] = 0; }
    v14 = gUiObjOrthographicCameraUpVector;
    G3i_LookAt_(&z, &v14, &v20, 1, 0);
    UiObj_RenderMatchingRootTrees(1);
}
