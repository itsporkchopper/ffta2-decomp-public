#include "types.h"
typedef struct { u8 pad[0xd]; u8 st; u8 pad2[6]; u8 b14; u8 pad3; s16 h16; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern struct { u32 f0, f4; R *f8; u32 fc, f10, f14; } gEventMessageSegmentedTextPanelExitRequested;
extern R *EventScript_CreateTask(s32 a, void *b, s32 c, s32 d);
extern void EventMessage_UpdateSegmentedTextPanelTask(void);
void EventMessage_StartSegmentedTextPanelTask(u8 b)
{
    O *o;
    R *r;
    if (gEventMessageSegmentedTextPanelExitRequested.f8 != 0) return;
    r = EventScript_CreateTask(0x1c, EventMessage_UpdateSegmentedTextPanelTask, 0x84, 0);
    gEventMessageSegmentedTextPanelExitRequested.f8 = r;
    o = r->o;
    o->st = 0;
    o->b14 = b;
    o->h16 = 0;
}
