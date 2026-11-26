#include "types.h"

typedef struct { u32 a; u32 backTexture; u32 initialTexture; u32 windowId; } StaffRollContextAccess;
extern StaffRollContextAccess gStaffRoll;
extern s32 StaffRoll_WindowProc(void *a, void *b);
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);

void StaffRoll_CreateWindow(void)
{
    struct { u32 a; u32 b; u32 c; } constructorData;
    constructorData.b = gStaffRoll.backTexture;
    constructorData.c = gStaffRoll.initialTexture;
    gStaffRoll.windowId = UiObj_Create(0, 0x94, StaffRoll_WindowProc, &constructorData);
}
