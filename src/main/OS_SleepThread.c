#include "types.h"

typedef struct T {
    u8 pad0[0x64];
    u32 state;
    u8 pad68[0x10];
    void *q78;
} T;

extern struct { u8 pad[8]; T **cur; } gOsThreadState;

extern u32 OS_DisableInterrupts(void);
extern void OSi_InsertLinkToQueue(void *, T *);
extern void OSi_RescheduleThread(void);
extern void OS_RestoreInterrupts(u32);

void OS_SleepThread(void *n)
{
    u32 s = OS_DisableInterrupts();
    T *t = *gOsThreadState.cur;

    if (n != 0) {
        t->q78 = n;
        OSi_InsertLinkToQueue(n, t);
    }
    t->state = 0;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(s);
}
