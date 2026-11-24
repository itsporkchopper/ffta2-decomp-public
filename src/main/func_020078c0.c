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

u32 func_020078c0(Q *q, s32 msg, u32 block)
{
    u32 s = OS_DisableInterrupts();

    while (q->size <= q->count) {
        if (!(block & 1)) {
            OS_RestoreInterrupts(s);
            return 0;
        }
        OS_SleepThread(q);
    }
    q->first = (q->first + q->size - 1) % q->size;
    q->buf[q->first] = msg;
    q->count++;
    OS_WakeupThread(&q->w8);
    OS_RestoreInterrupts(s);
    return 1;
}
