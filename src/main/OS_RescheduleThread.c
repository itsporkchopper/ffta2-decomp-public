#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void func_02006e24(void);
extern void OS_RestoreInterrupts(u32);

void OS_RescheduleThread(void)
{
    u32 s = OS_DisableInterrupts();

    func_02006e24();
    OS_RestoreInterrupts(s);
}
