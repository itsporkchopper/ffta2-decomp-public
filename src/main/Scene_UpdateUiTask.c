#include "types.h"
extern void MsgGroup_PollAllPendingLoads(void);
extern s32 Scene_GetCurrentId(void);
extern s32 Scene_GetSubmode(void);
extern void UiObj_UpdateRootTrees();
extern void Obj_UpdateAllAndCollectBounds(void);
extern void TextObject_UpdateListRevealTimers(void);
extern void MenuGraphics_UpdateSubDisplayTransitionState(void);
extern void UnitActor_UpdateStatusIconState(void);
void Scene_UpdateUiTask(void)
{
    MsgGroup_PollAllPendingLoads();
    switch (Scene_GetCurrentId()) {
    default:
        UiObj_UpdateRootTrees(0);
        Obj_UpdateAllAndCollectBounds();
        TextObject_UpdateListRevealTimers();
        break;
    case 3:
        UiObj_UpdateRootTrees(0);
        Obj_UpdateAllAndCollectBounds();
        TextObject_UpdateListRevealTimers();
        break;
    case 2:
        UiObj_UpdateRootTrees(0);
        Obj_UpdateAllAndCollectBounds();
        TextObject_UpdateListRevealTimers();
        switch (Scene_GetSubmode()) {
        case 0:
            MenuGraphics_UpdateSubDisplayTransitionState();
            UnitActor_UpdateStatusIconState();
            break;
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            break;
        }
        break;
    case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        UiObj_UpdateRootTrees(0);
        Obj_UpdateAllAndCollectBounds();
        TextObject_UpdateListRevealTimers();
        break;
    }
}
