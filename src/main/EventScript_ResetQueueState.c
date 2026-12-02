#include "event_script_runtime_state.h"
extern void EventScript_SetNormalSpriteAnimationStepOverride(s32);
void EventScript_ResetQueueState(void) { gEventScriptState.queuePhase = 0; EventScript_SetNormalSpriteAnimationStepOverride(0); }
