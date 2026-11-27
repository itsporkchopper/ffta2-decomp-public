#include "types.h"

extern char abs_0000000c[];
extern void Overlay_LoadSlot(s32);
extern void Overlay_UnloadCurrent(void);
extern void Scene_RequestChange(s32);
extern void Setup_StepPostInitialEventScene(void);

void Setup_RunPostInitialEventSceneTask(u8 *o)
{
    switch (*(s32 *)(o + 8)) {
    case 0:
        *(s32 *)(o + 8) = 3;
        Overlay_LoadSlot((s32)abs_0000000c);
        break;
    case 1:
        *(s32 *)(o + 8) = 2;
        Overlay_UnloadCurrent();
        Scene_RequestChange(2);
        break;
    default:
        Setup_StepPostInitialEventScene();
        break;
    }
}
