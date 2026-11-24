#include "types.h"

typedef struct {
    u32 w0, w4;
    u32 w8, wc;
    s32 *buf;
    s32 size;
    s32 first;
    s32 count;
} Q;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void OS_WakeupThread(void *);

u32 func_0200781c(Q *q, s32 *out, u32 block)
{
    u32 s = OS_DisableInterrupts();

    while (q->count == 0) {
        if (!(block & 1)) {
            OS_RestoreInterrupts(s);
            return 0;
        }
        OS_SleepThread(&q->w8);
    }
    if (out != 0) {
        *out = q->buf[q->first];
    }
    q->first = (q->first + 1) % q->size;
    q->count--;
    OS_WakeupThread(q);
    OS_RestoreInterrupts(s);
    return 1;
}
