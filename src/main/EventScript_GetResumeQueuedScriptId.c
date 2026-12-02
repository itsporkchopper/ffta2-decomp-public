#include "event_script_runtime_state.h"
u16 EventScript_GetResumeQueuedScriptId(void)
{
    return gEventScriptState.resumeQueuedScriptId;
}
