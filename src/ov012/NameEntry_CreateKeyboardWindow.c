#include "types.h"

extern void NameEntry_HandleKeyboardWindowMessage(void);
extern void UiObj_Create(u32, u32, void *, void *);

void NameEntry_CreateKeyboardWindow(u8 a, u8 b, u8 c, u32 d, u32 e, u32 f, u32 g)
{
    struct {
        u8 a;
        u8 b;
        u8 c;
        u32 d;
        u32 e;
        u32 f;
        u32 g;
        u32 pad;
        void *p;
        u32 pad2;
    } s;
    s.a = a;
    s.b = b;
    s.c = c;
    s.d = d;
    s.e = e;
    s.f = f;
    s.g = g;
    s.p = &s;
    UiObj_Create(0, 0xb4, NameEntry_HandleKeyboardWindowMessage, &s.pad);
}
