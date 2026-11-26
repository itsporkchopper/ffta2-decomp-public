#include "types.h"

extern void MenuWidget_HandleIndexedTextPanelMessage();
extern u32 UiObj_Create(u32 a, u32 b, void *c, void *d);

typedef struct { u8 a; } A;
typedef struct { u32 x; void *p; u32 y; } B;

u32 MenuWidget_CreateIndexedTextPanel(u8 a)
{
    A s;
    B t;
    s.a = a;
    t.p = &s;
    return UiObj_Create(0, 0x88, MenuWidget_HandleIndexedTextPanelMessage, &t);
}
