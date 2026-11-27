#include "types.h"
typedef struct { u8 b0; } T;
typedef struct { u8 f : 1; u8 b : 7; u8 pad[5]; } E;
extern struct { u32 pad; T *p; } gMenuWidgetTimedEntryFlowState;
extern void MenuWidget_BuildPackedChoiceAvailabilityList(void *);
#pragma opt_strength_reduction off
void MenuWidget_InitializeHostChoiceSelection(u8 *o)
{
    E *e;
    s32 i;
    MenuWidget_BuildPackedChoiceAvailabilityList(o + 0x88);
    if (gMenuWidgetTimedEntryFlowState.p->b0 != 6) return;
    gMenuWidgetTimedEntryFlowState.p->b0 = 4;
    i = 0;
    goto cond;
body:
    if (((E *)(o + 0x8a))[i].f) {
        gMenuWidgetTimedEntryFlowState.p->b0 = ((E *)(o + 0x8a))[i].b;
        return;
    }
    i++;
cond:
    if (i < *(volatile u8 *)(o + 0x88)) goto body;
}
