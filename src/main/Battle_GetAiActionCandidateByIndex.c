#include "types.h"

typedef struct N { struct N *next; } N;

extern N *func_020ca0dc(void *);

N *Battle_GetAiActionCandidateByIndex(void *a, s32 idx)
{
    N *n = func_020ca0dc(a)->next;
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
