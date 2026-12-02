#include "event_message_task.h"
#include "types.h"
extern void UiTexture_DrawPairedRectList(void *texture, u32 x, u32 y, u32 depthValue, u32 unused, u32 renderContextAddress);
void EventScript_DrawChoiceFaceTexture(u32 x, u32 y, u32 depthValue)
{
    if (gEventMessageTaskState.choiceFaceTexture == 0) return;
    UiTexture_DrawPairedRectList(gEventMessageTaskState.choiceFaceTexture, x, y, depthValue, 0, 0);
}
