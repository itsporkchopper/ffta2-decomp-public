#include "types.h"
typedef struct { u8 pad[0xd]; u8 st; } O;
typedef struct { u8 pad[8]; O *o; } R;
extern struct { u32 f0; R *f4; u32 f8, fc, f10, f14; } gEventMessageSegmentedTextPanelExitRequested;
BOOL EventScript_TryMarkInputFadeOutTaskExitReady(void)
{
    if (gEventMessageSegmentedTextPanelExitRequested.f4 == 0) return 0;
    gEventMessageSegmentedTextPanelExitRequested.f4->o->st = 4;
    return 1;
}
