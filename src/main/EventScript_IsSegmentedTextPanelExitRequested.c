#include "types.h"
extern s32 EventMessage_IsSegmentedTextPanelExitRequested(void);
s32 EventScript_IsSegmentedTextPanelExitRequested(void)
{
    return EventMessage_IsSegmentedTextPanelExitRequested() != 0;
}
