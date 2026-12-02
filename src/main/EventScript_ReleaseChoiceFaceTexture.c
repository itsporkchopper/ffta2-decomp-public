#include "event_message_task.h"
#include "types.h"
extern void UiTexture_ReleaseIfPresent(u32 texture);
void EventScript_ReleaseChoiceFaceTexture(void)
{
    if (gEventMessageTaskState.choiceFaceTexture == 0) return;
    UiTexture_ReleaseIfPresent((u32)gEventMessageTaskState.choiceFaceTexture);
    gEventMessageTaskState.choiceFaceTexture = 0;
}
