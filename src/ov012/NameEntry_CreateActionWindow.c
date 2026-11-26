#include "types.h"

extern void NameEntry_HandleActionWindowMessage(void);
extern void UiObj_Create(u32, u32, void *, void *);

void NameEntry_CreateActionWindow(u8 a, u8 b, u32 c, u32 d, u32 e)
{
    struct {
        u8 a;
        u8 b;
        u32 c;
        u32 d;
        u32 e;
        u32 pad;
        void *p;
        u32 pad2;
    } s;
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    s.e = e;
    s.p = &s;
    UiObj_Create(0, 0x98, NameEntry_HandleActionWindowMessage, &s.pad);
}
