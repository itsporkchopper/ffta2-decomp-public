#include "types.h"

extern struct { u8 pad[0x28]; void *currentThread; } gOsThreadState;

extern void OS_DisableInterrupts(void);
extern void OSi_ExitThread_ArgSpecified(void *, u32);

void OS_ExitThread(void)
{
    OS_DisableInterrupts();
    OSi_ExitThread_ArgSpecified(gOsThreadState.currentThread, 0);
}
