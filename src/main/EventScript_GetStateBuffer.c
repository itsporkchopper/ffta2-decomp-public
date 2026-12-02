#include "event_script_runtime_state.h"
void * EventScript_GetStateBuffer(void)
{
    return gEventScriptState.stateBuffer;
}
