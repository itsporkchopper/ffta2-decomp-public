#include "types.h"
typedef struct { u8 pad[0x18]; u32 panelObject; } SegmentedTextPanelContext;
extern s32 UiObj_TestRegistryAbsence(u32 targetAddress);
BOOL EventMessage_PollSegmentedTextPanelAbsent(SegmentedTextPanelContext *panelContext)
{
    if (panelContext->panelObject != 0) {
        if (UiObj_TestRegistryAbsence(panelContext->panelObject) == 0) return 0;
        panelContext->panelObject = 0;
    }
    return 1;
}
