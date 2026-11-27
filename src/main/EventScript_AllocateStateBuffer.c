#include "types.h"
typedef struct { u32 a0; u32 a1; u32 a2; void *f0c; } S;
extern S gEventScriptState;
extern void *Mem_AllocHeap6(u32 n);
void EventScript_AllocateStateBuffer(void)
{
    if (gEventScriptState.f0c != 0) return;
    gEventScriptState.f0c = Mem_AllocHeap6(0x8000);
}
