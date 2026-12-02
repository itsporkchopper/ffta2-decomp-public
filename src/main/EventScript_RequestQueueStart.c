#include "event_script_runtime_state.h"
extern s32 EventScript_GetQueueCount(void);
extern void EventScript_SetNormalSpriteAnimationStepOverride(s32);
void EventScript_RequestQueueStart(void)
{
    if (EventScript_GetQueueCount() == 0) return;
    gEventScriptState.queuePhase = 1;
    EventScript_SetNormalSpriteAnimationStepOverride(1);
}
