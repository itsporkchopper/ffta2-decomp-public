#include "types.h"
extern s32 EventMessage_IsSegmentedTextPanelExitRequested(void);
s32 func_02113c54(void)
{
    return EventMessage_IsSegmentedTextPanelExitRequested() != 0;
}
