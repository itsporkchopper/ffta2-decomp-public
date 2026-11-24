#include "types.h"

typedef struct T T;
typedef struct { u32 w0, w4; T *owner; s32 count; } M;

extern struct { u32 w0; T *cur; } gOsThreadInfo;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern void OSi_DequeueItem(T *, M *);

void OS_UnlockMutex(M *m)
{
    u32 s = OS_DisableInterrupts();
    T *t = gOsThreadInfo.cur;

    if (m->owner == t) {
        if (--m->count == 0) {
            OSi_DequeueItem(t, m);
            m->owner = 0;
            OS_WakeupThread(m);
        }
    }
    OS_RestoreInterrupts(s);
}
