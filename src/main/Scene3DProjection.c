#include "types.h"
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Scene3DProjectionVector3;
typedef struct {
    u16 rollAngleIndex;
    u16 unknown02;
    s32 offsetX;
    s32 offsetY;
} Scene3DProjectionState;
Scene3DProjectionState gScene3DProjectionRollAndOffsetsStorage;
extern const Scene3DProjectionVector3 gScene3DProjectionLookAtTarget;
extern const Scene3DProjectionVector3 gScene3DProjectionLookAtUp;

extern void Efx_UpdateSceneRuntime(void);
extern s32 Scene_GetCurrentId(void);
extern void Graphics_SetProjectionOffsetViewMatrix(s32 offsetX, s32 offsetY, u32 rollAngleIndex, void *viewMatrixOut);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 DualScreen3D_GetSwapParity(void);
extern u8 *Graphics_GetProjectionMatrixStorage(void);
extern void G3i_OrthoW_(s32 topPlane, s32 bottomPlane, s32 leftPlane, s32 rightPlane, s32 nearPlane, s32 farPlane, s32 wScale, s32 loadToGeometry, u32 *projectionMatrixOut);
extern void G3i_LookAt_(void *eyePosition, void *upVector, void *targetPosition, s32 loadToGeometry, void *viewMatrixOut);
extern void DualScreen3D_DrawRenderStateQuad(void);
extern void Graphics_StoreNormalizedViewColumns(s32 *viewMatrix);
extern void Efx_DrawSceneInstances(void);
extern void ObjBounds_Reset(void);

void Scene3D_SetProjectionOffsets(s32 offsetX, s32 offsetY)
{
    gScene3DProjectionRollAndOffsetsStorage.offsetX = offsetX;
    gScene3DProjectionRollAndOffsetsStorage.offsetY = offsetY;
}

void Scene3D_SetProjectionRoll(u16 rollAngleIndex)
{
    gScene3DProjectionRollAndOffsetsStorage.rollAngleIndex = rollAngleIndex;
}

void Efx_UpdateFrameTask(void)
{
    Efx_UpdateSceneRuntime();
}

void Scene3D_SetupProjection(void)
{
    s32 viewMatrix43[12];
    Scene3DProjectionVector3 eyePosition;
    Scene3DProjectionVector3 targetPosition;
    Scene3DProjectionVector3 upVector;
    vu32 *matrixCommandRegisters;
    *(vu32 *)0x4000444 = 0;
    switch (Scene_GetCurrentId()) {
    case 2:
    case 3:
        Graphics_SetProjectionOffsetViewMatrix(gScene3DProjectionRollAndOffsetsStorage.offsetX, gScene3DProjectionRollAndOffsetsStorage.offsetY, gScene3DProjectionRollAndOffsetsStorage.rollAngleIndex, viewMatrix43);
        if (DualScreen3D_IsEnabled() != 0) {
            if (DualScreen3D_GetSwapParity() != 0) {
                G3i_OrthoW_(0xc00, -0xc00, 0x1000, -0x1000, 0, 0x80000, 0x1000, 1, (u32 *)Graphics_GetProjectionMatrixStorage());
            } else {
                G3i_OrthoW_(0x2400, 0xc00, 0x1000, -0x1000, 0, 0x80000, 0x1000, 1, (u32 *)Graphics_GetProjectionMatrixStorage());
            }
        } else {
            G3i_OrthoW_(0xc00, -0xc00, 0x1000, -0x1000, 0, 0x80000, 0x1000, 1, (u32 *)Graphics_GetProjectionMatrixStorage());
        }
        matrixCommandRegisters = (vu32 *)0x4000440;
        matrixCommandRegisters[0] = 2;
        matrixCommandRegisters[0xb] = 0xc80;
        matrixCommandRegisters[0xb] = 0xc80 - 0x1900;
        matrixCommandRegisters[0xb] = 0x5000;
        DualScreen3D_DrawRenderStateQuad();
        break;
    case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        targetPosition = gScene3DProjectionLookAtTarget;
        upVector = gScene3DProjectionLookAtUp;
        { s32 *eyePositionWords = (s32 *)&eyePosition; eyePositionWords[0] = 0; eyePositionWords[1] = 0; eyePositionWords[2] = 0; }
        G3i_OrthoW_(0, -0x1800, 0, -0x2000, 0, 0x80000, 0x1000, 1, (u32 *)Graphics_GetProjectionMatrixStorage());
        G3i_LookAt_(&eyePosition, &upVector, &targetPosition, 1, viewMatrix43);
        matrixCommandRegisters = (vu32 *)0x4000440;
        matrixCommandRegisters[0] = 2;
        matrixCommandRegisters[0xb] = 0xc80;
        matrixCommandRegisters[0xb] = 0xc80 - 0x1900;
        matrixCommandRegisters[0xb] = 0x1000;
        break;
    default:
        break;
    }
    Graphics_StoreNormalizedViewColumns(viewMatrix43);
    Efx_DrawSceneInstances();
    *(vu32 *)0x4000448 = 1;
    ObjBounds_Reset();
}

const Scene3DProjectionVector3 gScene3DProjectionLookAtTarget = { 0, 0, -0x1000 };
const Scene3DProjectionVector3 gScene3DProjectionLookAtUp = { 0, -0x1000, 0 };
