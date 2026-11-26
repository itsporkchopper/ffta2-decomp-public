#include "types.h"
typedef struct { u8 a; u32 b; } A;
typedef struct { u32 x; A *p; u32 c; } B;
extern void MenuWidget_HandleListSelectionMessage(void);
extern void UiObj_Create(u32 a, u32 b, void *c, void *d);
void MenuWidget_CreateListSelectionHost(u8 a, u32 b, u32 c)
{
    A s;
    B t;
    s.a = a;
    s.b = b;
    t.p = &s;
    t.c = c;
    UiObj_Create(0, 0xbc, MenuWidget_HandleListSelectionMessage, &t);
}
