#include "types.h"
#pragma opt_propagation off
typedef struct { s32 x, y, z; } SceneUiVector;
const SceneUiVector gSceneUiCameraTarget = {0x0, 0x0, -0x1000};
const SceneUiVector gSceneUiCameraUpVector = {0x0, 0x1000, 0x0};
extern u32 Graphics_GetProjectionMatrixStorage(void);
extern void G3i_OrthoW_();
extern void G3i_LookAt_();
extern void Graphics_DrawFullscreenOverlay(void);
extern s32 Scene_GetCurrentId(void);
extern s32 Scene_GetSubmode(void);
extern void UiObj_RenderMatchingRootTrees();
extern void Obj_DrawAll(void);
extern void TextObject_DrawListWithInlineGraphics(void);
extern void Graphics_DrawFadeOverlay();
extern void MenuGraphics_DrawSharedSubDisplay(void);
extern void UnitActor_DrawStatusIcons(void);
void Scene_DrawUiTask(void)
{
    u8 viewMatrix[0x30];
    SceneUiVector eyePosition;
    SceneUiVector targetPosition;
    SceneUiVector upVector;
    SceneUiVector *eyePositionPtr;
    G3i_OrthoW_(0, 0xc0, 0, 0x100, 0, 0x80000, 0x1000, 1, Graphics_GetProjectionMatrixStorage());
    eyePositionPtr = &eyePosition;
    targetPosition = gSceneUiCameraTarget;
    eyePositionPtr->x = 0;
    eyePositionPtr->y = 0;
    eyePositionPtr->z = 0;
    upVector = gSceneUiCameraUpVector;
    G3i_LookAt_(eyePositionPtr, &upVector, &targetPosition, 1, viewMatrix);
    Graphics_DrawFullscreenOverlay();
    switch (Scene_GetCurrentId()) {
    default:
        UiObj_RenderMatchingRootTrees(0);
        Obj_DrawAll();
        TextObject_DrawListWithInlineGraphics();
        break;
    case 3:
        Graphics_DrawFadeOverlay(viewMatrix);
        UiObj_RenderMatchingRootTrees(0);
        Obj_DrawAll();
        TextObject_DrawListWithInlineGraphics();
        break;
    case 2:
        Graphics_DrawFadeOverlay(viewMatrix);
        UiObj_RenderMatchingRootTrees(0);
        Obj_DrawAll();
        TextObject_DrawListWithInlineGraphics();
        switch (Scene_GetSubmode()) {
        case 0:
            MenuGraphics_DrawSharedSubDisplay();
            UnitActor_DrawStatusIcons();
            break;
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            break;
        }
        break;
    case 4: case 5: case 6: case 7: case 8: case 10:
        UiObj_RenderMatchingRootTrees(0);
        Obj_DrawAll();
        TextObject_DrawListWithInlineGraphics();
        break;
    case 9:
        Graphics_DrawFadeOverlay(viewMatrix);
        UiObj_RenderMatchingRootTrees(0);
        Obj_DrawAll();
        TextObject_DrawListWithInlineGraphics();
        break;
    }
}
