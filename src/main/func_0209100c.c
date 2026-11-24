#include "types.h"
extern void *gEventScriptManagerControl;
extern void EventScript_KillThreads();
extern void Mem_Free();
void func_0209100c(void)
{
    if (gEventScriptManagerControl == 0) return;
    EventScript_KillThreads();
    Mem_Free(gEventScriptManagerControl);
    gEventScriptManagerControl = 0;
}
