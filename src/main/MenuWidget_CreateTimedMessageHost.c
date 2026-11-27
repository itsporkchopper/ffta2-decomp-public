#include "types.h"
extern void *UiObj_Create(s32, s32, void *, void *);
extern s32 MenuWidget_HandleTimedMessageHostMessage();
void *MenuWidget_CreateTimedMessageHost(u8 a, u32 b)
{
    struct { u32 pad; void *p; u32 pad2; } t;
    struct { u8 a; u32 b; } s;
    s.a = a;
    s.b = b;
    t.p = &s;
    return UiObj_Create(0, 0xa0, MenuWidget_HandleTimedMessageHostMessage, &t);
}
