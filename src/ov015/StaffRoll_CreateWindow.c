#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 d; } G;
extern G gStaffRoll;
extern s32 StaffRoll_WindowProc(void *a, void *b);
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);

void StaffRoll_CreateWindow(void)
{
    struct { u32 a; u32 b; u32 c; } s;
    s.b = gStaffRoll.b;
    s.c = gStaffRoll.c;
    gStaffRoll.d = UiObj_Create(0, 0x94, StaffRoll_WindowProc, &s);
}
