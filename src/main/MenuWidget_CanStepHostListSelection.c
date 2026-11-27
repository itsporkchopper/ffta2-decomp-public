#include "types.h"
typedef struct { u8 b0; u8 b1; u8 b2; u8 pad3[9]; u8 bc; u8 bd; } T;
extern struct { u32 pad; T *p; } gMenuWidgetTimedEntryFlowState;
extern s32 MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(s32);
s32 MenuWidget_CanStepHostListSelection(void *o)
{
    T *p;
    if (o == 0) return 0;
    p = gMenuWidgetTimedEntryFlowState.p;
    if (p->bc == 0) return 0;
    switch (p->b2) {
    case 0:
    case 7:
        return 0;
    }
    if (p->b0 == 3) {
        if (MenuWidget_IsPackedChoiceAvailableWithoutEntryReference(3) == 0) return 0;
    }
    p = gMenuWidgetTimedEntryFlowState.p;
    if (*(u16 *)((u8 *)p + p->bd * 12 + 0x412) < 2) return 0;
    return 1;
}
