#include "types.h"
typedef struct { s32 primaryTask; s32 threadTasks[12]; } G;
extern G *gEventScriptManagerControl;
void EventScript_ResetThreadSlots(void)
{
    s32 i;
    if (gEventScriptManagerControl == 0) return;
    i = 0;
    goto cond;
body:
    gEventScriptManagerControl->threadTasks[i] = -1;
    i++;
cond:
    if (i < 12) goto body;
}
