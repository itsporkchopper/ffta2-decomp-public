#include "types.h"
extern void *UiObj_Create(s32, s32, void *, void *);
extern s32 MenuWidget_HandlePackedChoiceHostMessage();
void *MenuWidget_CreatePackedChoiceHost(u8 a, u32 b, u32 c)
{
    struct { u32 pad; void *p; u32 pad2; } t;
    struct { u8 a; u32 b; u32 c; } s;
    s.a = a;
    s.b = b;
    s.c = c;
    t.p = &s;
    return UiObj_Create(0, 0x94, MenuWidget_HandlePackedChoiceHostMessage, &t);
}
