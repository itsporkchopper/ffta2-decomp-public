#include "types.h"
typedef struct { u8 pad[0x18]; u32 f18; } O;
extern s32 UiObj_TestRegistryAbsence(u32 a);
BOOL EventMessage_PollSegmentedTextPanelAbsent(O *o)
{
    if (o->f18 != 0) {
        if (UiObj_TestRegistryAbsence(o->f18) == 0) return 0;
        o->f18 = 0;
    }
    return 1;
}
