#include "event_script_runtime_state.h"
void EventScript_SetTransitionQueuedScriptId(u8 scriptId)
{
    gEventScriptState.transitionQueuedScriptId = scriptId;
}
