#include "types.h"
extern void *gEventScriptManagerControl;
extern void EventScript_KillThreads();
extern void Mem_Free();
void EventScript_ReleaseManager(void)
{
    if (gEventScriptManagerControl == 0) return;
    EventScript_KillThreads();
    Mem_Free(gEventScriptManagerControl);
    gEventScriptManagerControl = 0;
}
