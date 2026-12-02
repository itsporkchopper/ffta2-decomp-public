#include "event_script_runtime_state.h"
u8 EventScript_GetTransitionQueuedScriptId(void)
{
    return gEventScriptState.transitionQueuedScriptId;
}
