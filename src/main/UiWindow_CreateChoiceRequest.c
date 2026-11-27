#include "types.h"

extern u32 UiObj_Create(u32 a, u32 b, void *fn, void *s);
extern void UiWindow_HandleChoiceRequest();
extern void UiObj_SetRect(u32 h, u32 a, u32 b, u32 c, u32 d);

u32 UiWindow_CreateChoiceRequest(u32 o)
{
    struct { u32 a; u32 o; u32 c; } s;
    u32 h;
    s.o = o;
    h = UiObj_Create(0, 0x104, UiWindow_HandleChoiceRequest, &s);
    UiObj_SetRect(h, 0, 0, 0x100, 0xc0);
    return h;
}
