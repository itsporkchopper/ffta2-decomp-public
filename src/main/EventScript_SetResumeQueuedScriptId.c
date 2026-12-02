#include "event_script_runtime_state.h"
void EventScript_SetResumeQueuedScriptId(u16 scriptId)
{
    gEventScriptState.resumeQueuedScriptId = scriptId;
}
