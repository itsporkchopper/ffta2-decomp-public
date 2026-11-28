#include "types.h"

extern u32 gStaffRollReturnToTitleStorage;
extern char abs_0000000f[];
extern void Overlay_LoadSlot(s32);
extern void Overlay_UnloadCurrent(void);
extern void Scene_RequestChange(s32);
extern void StaffRoll_StateStep();
void StaffRoll_RunScene(u8 *o)
{
    switch (*(u32 *)(o + 8)) {
    case 0:
        *(u32 *)(o + 8) = 3;
        Overlay_LoadSlot((s32)abs_0000000f);
        return;
    case 1:
        *(u32 *)(o + 8) = 2;
        Overlay_UnloadCurrent();
        if (gStaffRollReturnToTitleStorage == 0) Scene_RequestChange(8);
        else Scene_RequestChange(9);
        gStaffRollReturnToTitleStorage = 0;
        return;
    default:
        StaffRoll_StateStep();
        return;
    }
}

void StaffRoll_SetReturnToTitle(u32 returnToTitle)
{
    gStaffRollReturnToTitleStorage = returnToTitle;
}
