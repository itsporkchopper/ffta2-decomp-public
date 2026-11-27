#include "types.h"
extern struct { u32 pad[4]; void *p; } gEventMessageSegmentedTextPanelExitRequested;
void *EventScript_GetChoiceFaceTexture(void)
{
    return gEventMessageSegmentedTextPanelExitRequested.p;
}
