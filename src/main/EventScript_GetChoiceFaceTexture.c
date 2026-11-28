#include "types.h"
extern struct { u32 pad[4]; void *choiceFaceTexture; } gEventMessageSegmentedTextPanelExitRequested;
void *EventScript_GetChoiceFaceTexture(void)
{
    return gEventMessageSegmentedTextPanelExitRequested.choiceFaceTexture;
}
