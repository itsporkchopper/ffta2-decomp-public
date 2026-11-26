#include "types.h"

extern void MenuWidget_HandleTextChoiceMessage();
extern u32 UiObj_Create(u32 a, u32 b, void *c, void *d);

typedef struct { u8 a; u8 b; } A;
typedef struct { u32 x; void *p; u32 y; } B;

u32 MenuWidget_CreateTextChoice(u8 a, u8 b)
{
    A s;
    B t;
    s.a = a;
    s.b = b;
    t.p = &s;
    return UiObj_Create(0, 0x1cc, MenuWidget_HandleTextChoiceMessage, &t);
}
