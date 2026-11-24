#include "types.h"

typedef struct T {
    u8 pad[0x84];
    void *wait;
} T;

typedef struct { u32 w0, w4; T *owner; s32 count; } M;

extern struct { u32 w0; T *cur; } gOsThreadInfo;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void OSi_EnqueueTail(T *, M *);

void OS_LockMutex(M *m)
{
    u32 s = OS_DisableInterrupts();
    T *t = gOsThreadInfo.cur;

    for (;;) {
        if (m->owner == 0) {
            m->owner = t;
            m->count++;
            OSi_EnqueueTail(t, m);
            break;
        }
        if (m->owner == t) {
            m->count++;
            break;
        }
        t->wait = m;
        OS_SleepThread(m);
        t->wait = 0;
    }
    OS_RestoreInterrupts(s);
}
