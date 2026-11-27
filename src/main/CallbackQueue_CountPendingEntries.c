#include "types.h"

typedef struct E { u32 fn; u32 fn2; u32 arg; u32 id; } E;
typedef struct Q { s32 head; s32 pad; E e[32]; } Q;
extern Q gCallbackQueueFirstHeadIndex[];

s32 CallbackQueue_CountPendingEntries(s32 idx)
{
    Q *q = &gCallbackQueueFirstHeadIndex[idx];
    s32 n = 0;
    s32 i = 0;
    goto cond;
body:
    if (q->e[i].fn != 0) n++;
    i++;
cond:
    if (i < 0x20) goto body;
    return n;
}
