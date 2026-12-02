#include "types.h"

typedef struct Th { u8 pad[0x64]; u32 f64; } Th;
extern Th **gOsCurrentThreadPointer;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 s);
extern void OS_RescheduleThread(Th *t, u32 a);

void Thread_YieldToThread(Th *thread)
{
    u32 s = OS_DisableInterrupts();
    Th *p;
    thread->f64 = 1;
    p = *gOsCurrentThreadPointer;
    p->f64 = 0;
    OS_RescheduleThread(p, 0);
    OS_RestoreInterrupts(s);
}

void Thread_YieldToTwoThreads(Th *a, Th *b)
{
    u32 s = OS_DisableInterrupts();
    Th *p;
    a->f64 = 1;
    b->f64 = 1;
    p = *gOsCurrentThreadPointer;
    p->f64 = 0;
    OS_RescheduleThread(p, 0);
    OS_RestoreInterrupts(s);
}
