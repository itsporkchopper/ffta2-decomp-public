#include "types.h"
typedef struct { u8 pad[0x14]; u8 b14; u8 pad2[3]; u32 f18; } O;
extern u32 UiObj_Create(s32 a, s32 b, void *c, void *d);
extern void EventMessage_HandleSegmentedTextPanelMessage(void);
void EventMessage_CreateSegmentedTextPanel(O *o)
{
    struct { u32 a; O *o; u32 n; } s;
    s.o = o;
    s.n = o->b14 + 1;
    o->f18 = UiObj_Create(0, 0x7c, EventMessage_HandleSegmentedTextPanelMessage, &s);
}
