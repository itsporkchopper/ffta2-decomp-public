#include "types.h"

extern void NameEntry_HandleLayout10WindowMessage(void);
extern void UiObj_Create(u32, u32, void *, void *);

void NameEntry_CreateLayout10Window(u32 a, u32 b)
{
    u32 s[3];
    s[1] = a;
    s[2] = b;
    UiObj_Create(0, 0x88, NameEntry_HandleLayout10WindowMessage, s);
}
