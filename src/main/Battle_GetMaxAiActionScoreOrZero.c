#include "types.h"

typedef struct N { struct N *next; u8 pad[0x10]; s32 f14; } N;

extern N *Battle_GetCurrentAiActionList(void *);

s32 Battle_GetMaxAiActionScoreOrZero(void *a)
{
    s32 m = 0;
    N *n = Battle_GetCurrentAiActionList(a)->next;
    goto cond;
body:
    {
        s32 v = n->f14;
        n = n->next;
        if (m < v) m = v;
    }
cond:
    if (n != 0) goto body;
    return m;
}
