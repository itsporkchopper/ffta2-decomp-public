#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 d; } G;
extern G gStaffRoll;
extern s32 UiObj_TestRegistryAbsence(u32 a);

s32 StaffRoll_IsWindowDone(void)
{
    G *g = &gStaffRoll;
    if (g->d != 0) {
        if (UiObj_TestRegistryAbsence(g->d) == 0) return 0;
        g->d = 0;
    }
    return 1;
}
