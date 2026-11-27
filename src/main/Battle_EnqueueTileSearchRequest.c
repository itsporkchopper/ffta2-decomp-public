#include "types.h"
typedef struct N { struct N *next; struct N *prev; } N;
extern N *data_0212ef14;
void Battle_EnqueueTileSearchRequest(N *n)
{
    N *p;
    N *q;
    if (data_0212ef14 == 0) {
        data_0212ef14 = n;
        return;
    }
    p = data_0212ef14;
    goto cond;
body:
    p = q;
cond:
    q = p->next;
    if (q != 0) goto body;
    p->next = n;
    n->prev = p;
}
