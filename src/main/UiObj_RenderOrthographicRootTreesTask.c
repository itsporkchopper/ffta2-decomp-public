#include "types.h"
typedef struct { s32 a, b, c; } V3;
extern const V3 gUiObjOrthographicCameraTarget;
extern const V3 gUiObjOrthographicCameraUpVector;
extern void G3i_OrthoW_(s32 topPlane, s32 bottomPlane, s32 leftPlane, s32 rightPlane, s32 nearPlane, s32 farPlane, s32 wScale, s32 loadToGeometry, s32 i);
extern void G3i_LookAt_(void *eyePosition, void *upVector, void *targetPosition, s32 loadToGeometry, void *viewMatrixOut);
extern void UiObj_RenderMatchingRootTrees(s32 selector);
void UiObj_RenderOrthographicRootTreesTask(void)
{
    V3 eyePosition; V3 targetPosition; V3 upVector;
    G3i_OrthoW_(0, 0xc0, 0, 0x100, 0, 0x80000, 0x1000, 1, 0);
    targetPosition = gUiObjOrthographicCameraTarget;
    { s32 *p = (s32 *)&eyePosition; p[0] = 0; p[1] = 0; p[2] = 0; }
    upVector = gUiObjOrthographicCameraUpVector;
    G3i_LookAt_(&eyePosition, &upVector, &targetPosition, 1, 0);
    UiObj_RenderMatchingRootTrees(1);
}

const V3 gUiObjOrthographicCameraTarget = { 0, 0, -4096 };
const V3 gUiObjOrthographicCameraUpVector = { 0, 4096, 0 };
