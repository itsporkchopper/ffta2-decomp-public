#include "types.h"
typedef struct { s32 f0; s32 s[12]; } G;
extern G *gEventScriptManagerControl;
extern void EventScript_DestroyTask();
void EventScript_KillThreads(void)
{
    s32 i = 0;
    goto cond;
body:
    EventScript_DestroyTask(gEventScriptManagerControl->s[i]);
    gEventScriptManagerControl->s[i] = -1;
    i++;
cond:
    if (i < 12) goto body;
}
