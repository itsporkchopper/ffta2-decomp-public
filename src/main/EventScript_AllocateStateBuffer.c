#include "event_script_runtime_state.h"
extern void *Mem_AllocHeap6(u32 sizeBytes);
void EventScript_AllocateStateBuffer(void)
{
    if (gEventScriptState.stateBuffer != 0) return;
    gEventScriptState.stateBuffer = Mem_AllocHeap6(0x8000);
}
