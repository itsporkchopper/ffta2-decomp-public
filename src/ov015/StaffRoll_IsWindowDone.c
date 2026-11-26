#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 windowId; } StaffRollContextAccess;
extern StaffRollContextAccess gStaffRoll;
extern s32 UiObj_TestRegistryAbsence(u32 a);

s32 StaffRoll_IsWindowDone(void)
{
    StaffRollContextAccess *context = &gStaffRoll;
    if (context->windowId != 0) {
        if (UiObj_TestRegistryAbsence(context->windowId) == 0) return 0;
        context->windowId = 0;
    }
    return 1;
}
