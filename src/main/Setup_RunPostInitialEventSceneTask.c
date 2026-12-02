#include "types.h"

extern char abs_0000000c[];
extern void Overlay_LoadSlot(s32);
extern void Overlay_UnloadCurrent(void);
extern void Scene_RequestChange(u32 sceneId);
extern void Setup_StepPostInitialEventScene(u32 *task);

void Setup_RunPostInitialEventSceneTask(u8 *task)
{
    switch (*(s32 *)(task + 8)) {
    case 0:
        *(s32 *)(task + 8) = 3;
        Overlay_LoadSlot((s32)abs_0000000c);
        break;
    case 1:
        *(s32 *)(task + 8) = 2;
        Overlay_UnloadCurrent();
        Scene_RequestChange(2);
        break;
    default:
        Setup_StepPostInitialEventScene((u32 *)task);
        break;
    }
}
