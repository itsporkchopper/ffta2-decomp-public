#include "types.h"
#pragma opt_propagation off
typedef struct { u32 a, b, c; } V3;
extern V3 gSceneUiCameraTarget;
extern V3 gSceneUiCameraUpVector;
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
    u8 d[0x30];
    V3 c;
    V3 b;
    V3 a;
    V3 *q;
    G3i_OrthoW_(0, 0xc0, 0, 0x100, 0, 0x80000, 0x1000, 1, Graphics_GetProjectionMatrixStorage());
    q = &c;
    b = gSceneUiCameraTarget;
    q->a = 0;
    q->b = 0;
    q->c = 0;
    a = gSceneUiCameraUpVector;
    G3i_LookAt_(q, &a, &b, 1, d);
    Graphics_DrawFullscreenOverlay();
    switch (Scene_GetCurrentId()) {
    default:
        UiObj_RenderMatchingRootTrees(0);
        Obj_DrawAll();
        TextObject_DrawListWithInlineGraphics();
        break;
    case 3:
        Graphics_DrawFadeOverlay(d);
        UiObj_RenderMatchingRootTrees(0);
        Obj_DrawAll();
        TextObject_DrawListWithInlineGraphics();
        break;
    case 2:
        Graphics_DrawFadeOverlay(d);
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
        Graphics_DrawFadeOverlay(d);
        UiObj_RenderMatchingRootTrees(0);
        Obj_DrawAll();
        TextObject_DrawListWithInlineGraphics();
        break;
    }
}
