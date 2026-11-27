#include "types.h"

typedef struct N { struct N *next; u32 pad[3]; u32 id; } N;

N *Battle_FindNextFollowupActionForSameUnit(N *a)
{
    N *p = a->next;
    goto cond;
body:
    if (p->id == a->id) return p;
    p = p->next;
cond:
    if (p != 0) goto body;
    return 0;
}
