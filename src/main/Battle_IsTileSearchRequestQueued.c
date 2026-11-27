#include "types.h"
#pragma opt_propagation off
typedef struct N { struct N *next; } N;
extern N *gBattleTileSearchQueueAndWorkerStack;
BOOL Battle_IsTileSearchRequestQueued(N *n)
{
    N *p;
    if (n == 0) {
        BOOL r;
        return gBattleTileSearchQueueAndWorkerStack == 0 ? 0 : (r = 0, 1);
    }
    p = gBattleTileSearchQueueAndWorkerStack;
    goto cond;
body:
    if (p == n) return 1;
    p = p->next;
cond:
    if (p != 0) goto body;
    return 0;
}
