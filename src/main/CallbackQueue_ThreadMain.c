#include "types.h"

typedef struct E { void (*fn)(u32); void (*fn2)(u32); u32 arg; u32 pad; } E;
typedef struct Q { s32 head; s32 pad; E e[32]; } Q;
extern Q gCallbackQueueFirstHeadIndex[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 s);
extern void OS_SleepThread(u32 a);

void CallbackQueue_ThreadMain(s32 idx)
{
    Q *q = &gCallbackQueueFirstHeadIndex[idx];
    E *e;
    s32 h;
    s32 cnt;
    u32 s;
    for (;;) {
        cnt = 0;
        goto cond;
body:
        h = q->head;
        e = &q->e[h];
        if (e->fn == 0) goto L80;
        e->fn(e->arg);
        s = OS_DisableInterrupts();
        if (e->fn2 != 0) {
            e->fn2(e->arg);
        }
        q->head = (h + 1) % 32;
        e->fn = 0;
        OS_RestoreInterrupts(s);
        cnt++;
cond:
        if (cnt < 0x20) goto body;
L80:
        OS_SleepThread(0);
    }
}
