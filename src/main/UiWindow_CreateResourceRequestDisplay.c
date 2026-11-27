#include "types.h"
extern void *UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void UiObj_SetRect(void *o, s32 a, s32 b, s32 c, s32 d);
extern void UiWindow_HandleResourceRequestDisplayMessage(void);
void *UiWindow_CreateResourceRequestDisplay(u32 arg)
{
    struct { u32 a; u32 v; u32 c; } s;
    void *r;
    s.v = arg;
    r = UiObj_Create(0, 0xec, UiWindow_HandleResourceRequestDisplayMessage, &s);
    UiObj_SetRect(r, 0, 0, 0x100, 0xc0);
    return r;
}
