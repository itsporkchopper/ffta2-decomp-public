#include "types.h"

typedef struct E { u32 fn; u32 fn2; u32 arg; u32 id; } E;
typedef struct Q { s32 head; s32 pad; E e[32]; } Q;
typedef struct Hd { u32 h; u32 a, b, c; } Hd;
extern Q gCallbackQueueFirstHeadIndex[];

BOOL CallbackQueue_IsHandlePending(Hd s)
{
    u32 x = s.h;
    Q *q = &gCallbackQueueFirstHeadIndex[(x << 29) >> 30];
    E *e = &q->e[(x << 24) >> 27];
    if ((x >> 8) == (e->id >> 8)) {
        if (e->fn != 0) return 1;
    }
    return 0;
}
