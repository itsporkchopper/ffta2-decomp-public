#include "event_script_runtime_state.h"
extern void Mem_Free(void *ptr);
void EventScript_FreeStateBuffer(void)
{
    if (gEventScriptState.stateBuffer == 0) return;
    Mem_Free(gEventScriptState.stateBuffer);
    gEventScriptState.stateBuffer = 0;
}
