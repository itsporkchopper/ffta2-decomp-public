#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void OSi_RescheduleThread(void);
extern void OS_RestoreInterrupts(u32);

void OS_RescheduleThread(void)
{
    u32 s = OS_DisableInterrupts();

    OSi_RescheduleThread();
    OS_RestoreInterrupts(s);
}
