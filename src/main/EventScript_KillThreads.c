#include "types.h"
typedef struct { s32 f0; s32 s[12]; } G;
extern G *data_0212eec8;
extern void EventScript_DestroyTask();
void EventScript_KillThreads(void)
{
    s32 i = 0;
    goto cond;
body:
    EventScript_DestroyTask(data_0212eec8->s[i]);
    data_0212eec8->s[i] = -1;
    i++;
cond:
    if (i < 12) goto body;
}
