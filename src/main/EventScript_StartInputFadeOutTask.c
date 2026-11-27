#include "types.h"
typedef struct { u8 pad[0xd]; u8 st; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern struct { u32 f0; R *f4; u32 f8, fc, f10, f14; } gEventMessageSegmentedTextPanelExitRequested;
extern R *EventScript_CreateTask(s32 a, void *b, s32 c, s32 d);
extern void EventScript_UpdateInputFadeOutTask(void);
void EventScript_StartInputFadeOutTask(void)
{
    R *r;
    O *o;
    if (gEventMessageSegmentedTextPanelExitRequested.f4 != 0) return;
    r = EventScript_CreateTask(0x14, EventScript_UpdateInputFadeOutTask, 0x84, 0);
    gEventMessageSegmentedTextPanelExitRequested.f4 = r;
    o = r->o;
    gEventMessageSegmentedTextPanelExitRequested.f0 = 0;
    gEventMessageSegmentedTextPanelExitRequested.f14 = 1;
    o->st = 0;
}
