#include "types.h"

typedef struct N { struct N *next; } N;

extern N *Battle_GetCurrentAiActionList(void *);

N *Battle_GetAiActionCandidateByIndex(void *a, s32 idx)
{
    N *n = Battle_GetCurrentAiActionList(a)->next;
    s32 i = 0;
    goto cond;
body:
    if (i == idx) return n;
    n = n->next;
    i++;
cond:
    if (n != 0) goto body;
    return 0;
}
