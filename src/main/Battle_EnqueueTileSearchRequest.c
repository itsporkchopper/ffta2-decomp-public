#include "types.h"
typedef struct N { struct N *next; struct N *prev; } N;
extern N *gBattleTileSearchQueueAndWorkerStack;
void Battle_EnqueueTileSearchRequest(N *n)
{
    N *p;
    N *q;
    if (gBattleTileSearchQueueAndWorkerStack == 0) {
        gBattleTileSearchQueueAndWorkerStack = n;
        return;
    }
    p = gBattleTileSearchQueueAndWorkerStack;
    goto cond;
body:
    p = q;
cond:
    q = p->next;
    if (q != 0) goto body;
    p->next = n;
    n->prev = p;
}
