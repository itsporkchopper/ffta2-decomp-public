#include "types.h"

extern void MenuWidget_HandleListMessage();
extern u32 UiObj_Create(u32 a, u32 b, void *c, void *d);

typedef struct { u8 a; u8 b; u32 c; } A;
typedef struct { u32 x; void *p; u32 y; } B;

u32 MenuWidget_CreateList(u8 a, u8 b, u32 c)
{
    A s;
    B t;
    s.a = b;
    s.b = a;
    s.c = c;
    t.p = &s;
    return UiObj_Create(0, 0x1dc, MenuWidget_HandleListMessage, &t);
}
