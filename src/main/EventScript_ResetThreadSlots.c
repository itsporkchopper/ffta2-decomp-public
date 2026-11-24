#include "types.h"
typedef struct { s32 f0; s32 s[12]; } G;
extern G *gEventScriptManagerControl;
void EventScript_ResetThreadSlots(void)
{
    s32 i;
    if (gEventScriptManagerControl == 0) return;
    i = 0;
    goto cond;
body:
    gEventScriptManagerControl->s[i] = -1;
    i++;
cond:
    if (i < 12) goto body;
}
