#include "types.h"

extern void UiObj_Create(u32 a, u32 b, void *fn, void *c);
extern void NameEntry_HandleTextSlotsMessage(void);

void NameEntry_CreateTextSlotsWindow(u8 v, u32 a, u32 b)
{
    struct {
        u8 b;
        u8 pad[3];
        u32 f4;
        u32 f8;
        u32 fc;
        u8 *p;
        u32 f14;
    } s;
    s.b = v;
    s.f4 = a;
    s.f8 = b;
    s.p = &s.b;
    UiObj_Create(0, 0xbc, NameEntry_HandleTextSlotsMessage, &s.fc);
}
