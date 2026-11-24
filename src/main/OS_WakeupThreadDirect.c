#include "types.h"

typedef struct { u8 pad[0x64]; u32 state; } T;

extern u32 OS_DisableInterrupts(void);
extern void OSi_RescheduleThread(void);
extern void OS_RestoreInterrupts(u32);

void OS_WakeupThreadDirect(T *t)
{
    u32 s = OS_DisableInterrupts();

    t->state = 1;
    OSi_RescheduleThread();
    OS_RestoreInterrupts(s);
}
